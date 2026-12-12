# TB-EXEC-207 — fill capacity and component order (2026-12-01 UTC)

## Situation

Execution PASS: 1091/1091. All frozen execution criteria pass; independent review pending. Last independently accepted gate remains TB-REV-206 (1089/1089). Root STATUS governs formal completion. No new gate credit, production acceptance, tier decision or V5/CP3/497/D0/H4 promotion.

## Background

Authority: [CB-244 build](Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Code_Build_Record_20261201.md), [frozen gate](gates/Architecture_M6_CP3_CB243_CB244_TB207_Fill_Capacity_Component_Order_Exact_Manifest.md), [definition](Architecture_M6_CP3_DEFN_P13_Admission_Capacity_Component_Order_20261130.md), [TB206 comparator](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md).

| Item | Exact authority |
|---|---|
| Candidate | 15439687740; ZIP SHA-256 `7ca8ca4ff2025490dd132d7b397b6fb8f77c35e4599ede293794bdb6808295d8`; root manifest `5996c6033ed9f98972a5a7b4b82f947ae9e3133bc6a0476eb920508ead1d2bbc`; source archive `c238eeeb1a95e6a2d999bb9817fe8d59b2f49bd1636c561ddd23ae300db86bb8`. |
| Source and executor | `9883777f6a61e6457c7aa5cb0777442207d3f269` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Gate | 1091 rows; TSV `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`; 81 deferred, membership 1172. Deferred ledger SHA-256 `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`. |
| Comparator | TB206 result 15409955915; ZIP `b65cea89624419647ccfe64e7fe92d4e853db7ca82acb7d7d5285bbc894f3443`; manifest `d341101d18941a44f408b4038cca56e028a9baf40a3c1cc859554b84e1295362`. |
| Snapshot | Source/event `530f9cb3cbd951ae9c3b985e6d16cade84fc0b91`; run 46551292649, job 142315108912, artifact 15441895319; ZIP `f7f383b42e0ca87e4fe244ce714eaea7cf23a2cc60cbe49b89c746d2b3e238b4`; 6051/6051 checks. |
| Dispatch | Event `f369a5ba4eb4af7a746c36face3e0945a5224eba`; key/request ID `m6-cp3-tb207-exec`; request SHA-256 `6b0b2da9498d3bb44acbf717b5e08b9885c93c09c2342b7050a1b27f64189e2e`; blob `487fa99f41362050fec0c71caad3f1c07dd9b563`. |
| Runtime | [run 46551817415](https://github.com/akashskypatel/Directional/actions/runs/46551817415), attempt 1, job 142317058557; schema validators, parser, runtime and mailbox passed. Compile, drive_apply and noop skipped. Wrapper 01:15:34Z–02:03:06Z. |
| Result | 15443438599; ZIP `1362ef7648d7ea2b41f3979fb6bfc7214f2e40b4d1d351a612707b66e41132c0`; manifest `2beebcfbdda22153a37d317c985108397482caa1b1be6e3628c0206360b6854e`; 2190/2190 checks. |
| Logs | Harness 15443323822 ZIP `d8cf825452de18f3bd76db69d58d46fdd3ecc371abf4877dde2f50417e2efbc9`; wrapper 15444371318 ZIP `f13650f82c916c2bdda3bace751eab0c7212e00aab8506ffcb79de71a2ce0030`. |
| Temporary-state cleanup | Run 46552026842, commit `beb66edee4236ef1ceced19abb8cc8c1e768d5e9`; removed snapshot trigger and cleanup manifest. |

## Assessment

TB-REV-207 independently verified the executor path `.agents/Directional/tools/m6_cp3_targeted_artifact_harness.sh` and its recorded hash. The gate passes within its frozen scope; UU3 remains open (see [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md)).

Candidate 28/28, comparator 2186/2186 and result 2190/2190 checks passed. Five candidate source-status records empty; GMP/GMPXX link evidence; compile package runtimeExecution=false. Wrapper verifies executor/source/harness and exit 0; terminal mailbox matches event, request digest, source, run and attempt. Result and both log ZIP digests match mailbox and artifact inventory. Boundary and harness summary agree: planned/executed/passed 1091 each; membership 1172; postflight true; all failure counters zero; compile/configure/relink/benchmark false. All 1091 ordered CASE records agree with ledger; frozen identities, binary, single selection, exit, raw log SHA-256 and resource records checked. Membership equals 1091 gated plus 81 deferred unique pairs. No local project binary execution, rebuild or source/test/fixture/selector/harness/workflow mutation.

### Inherited evidence

All 1086 inherited ledger rows match all non-log-hash fields. Raw logs: 623 exact, 459 N1 (GoogleTest elapsed-time-only), zero N2, four N3 (164, 172, 176, 179), zero material. Both sets contain 3706 `M3_CP4AB_FRAGMENT_DIAG record=region_support_projection` records; N3 permits only complete diagnostic record multiset equality with all other bytes in order after N1/N2. Source `GlobalTopologyPlan.cpp:1879–1900` emits these records to stderr. No semantic difference detected.

| Receipt row | Lines | SHA-256 (no terminal LF) | Comparison |
|---|---:|---|---|
| 1045 | 8 | `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` | byte-identical |
| 1050 | 8 | `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` | byte-identical |
| 1056 | 1 | `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f` | byte-identical |
| 1067 | 1 | `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c` | byte-identical |
| 1072 | 1 | `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad` | byte-identical |
| 1083 | 10 | `9e2da4783993b1fae06c643289f4a5a48c18049be06093897851f1b104572845` | byte-identical |
| 1084 | 2 | `511d151913a9aa14563738aaf6321c8f9a06c5e1a5657e14bc7dc86dab07c592` | byte-identical |
| 1085 | 20 | `db1cc427c6e4d84c43c04103bf8954e2f64447fc5bac18ac196554765e72c5e3` | byte-identical |
| 1086 | 3 | `513c6c1a24e1c4b346718b4dce993cdd4d26f962a12fc4be7ed361c0fd56efcf` | byte-identical |

### AC1: two-stage fill admission

Rows 1087–1090 PASS. Measured bound/actual logical record ratios on pinned sphere are below 10× for all categories, not a general proof or byte-memory bound. Fragment stage 6207/984 vertices, 192/192 triangles, 14995/3346 exact numbers; triangulation 12010/3316 vertices, 8858/1336 triangles, 12547/2742 exact numbers. Largest ratio 6.63024 (triangles). No Vase fill receipt. Verbatim row 1087 records:

```text
SphereFillAdmission region=0 ringVertices=172 fillVertices=178 fillTriangles=194 boundary=160 breakpointIds=136
SphereFillAdmission region=1 ringVertices=114 fillVertices=181 fillTriangles=200 boundary=160 breakpointIds=138
SphereFillAdmission region=2 ringVertices=54 fillVertices=83 fillTriangles=84 boundary=80 breakpointIds=70
SphereFillAdmission region=3 ringVertices=152 fillVertices=175 fillTriangles=188 boundary=160 breakpointIds=136
SphereFillAdmission region=4 ringVertices=54 fillVertices=83 fillTriangles=84 boundary=80 breakpointIds=70
SphereFillAdmission region=5 ringVertices=152 fillVertices=178 fillTriangles=194 boundary=160 breakpointIds=136
SphereFillAdmission region=6 ringVertices=172 fillVertices=178 fillTriangles=194 boundary=160 breakpointIds=136
SphereFillAdmission region=7 ringVertices=114 fillVertices=180 fillTriangles=198 boundary=160 breakpointIds=138
SphereFragmentAdmission demand vertices=6207 triangles=192 exactNumbers=14995 actual vertices=984 triangles=192 exactNumbers=3346 ratio vertices=6.30793 triangles=1 exactNumbers=4.48147 shape sourceFaces=192 pathPieces=116 largestFacePieces=2 largestEdgePoints=2
SphereTriangulationAdmission demand vertices=12010 triangles=8858 exactNumbers=12547 actual vertices=3316 triangles=1336 exactNumbers=2742 ratio vertices=3.62183 triangles=6.63024 exactNumbers=4.57586
[       OK ] QuadAssemblyResourceAdmission.FillDemandBoundsTheBuiltSphereFill (13713 ms)
```

- Row 1087: Stage bounds versus built sphere logical counts. Raw SHA-256 `ad7e2f77faa8a3d61b63149800c8f31bf32300a99164d1ec75556634c3307d17`. PASS.
- Row 1088: Fragment-stage budget, overflow and mismatch refusals. Raw SHA-256 `3a13d87d3a96f0fa85d03809fdcfb29fd62c3140e8fa067d1ba79337c8110d41`. PASS.

```text
[       OK ] QuadAssemblyResourceAdmission.RefusesFillDemandOverBudgetOverflowingOrMismatched (14042 ms)
```

- Row 1089: Both fill stages and aggregate admit separately; sum admits under unchanged default budget. Raw SHA-256 `4891a9ff4e7c93831ceb73a6b99b469a985d12bec93bae7f672d62ecf9fef1a6`. PASS.

```text
[       OK ] QuadAssemblyResourceAdmission.SphereFillAndAggregateAdmitUnderTheDefaultBudget (13700 ms)
```

- Row 1090: Triangulation-stage budget, overflow and mismatch refusals. Raw SHA-256 `29731b13cb263d3b656592aa5afda4f5f95fd2497783727898a79cce479a1b22`. PASS.

```text
[       OK ] QuadAssemblyResourceAdmission.RefusesTriangulationDemandOverBudgetOverflowingOrMismatched (13802 ms)
```

- Row 1091: AC3/UU3: serial-versus-parallel pinned two-component comparison of specified outcomes, region identities and canonical boundaries, arc/rail counts, completed patches and reachable product/rejection fields. Raw SHA-256 `2d57aaf39d3c3daf083d16ae88b2065f7ad6290dc5dda8019895dccc3d3558fc`. PASS.

```text
[       OK ] SurfaceCellAuthorityContractCutover.SerialAndParallelComponentExecutionProduceIdenticalOutputs (7382 ms)
```


Row 1091 took 7.38 s, 9.45 s CPU (127%), peak 30684 KiB. Its assertions permit matched rejection; PASS does not prove certified mesh production or equality of omitted fields. Review must assess reach and non-vacuity before closing UU3. N3 recurrence is diagnostic-only in this comparison; static worker emission is a candidate cause, not a proved exclusive cause.

### Resource observations and regression disposition

Inherited wall sum 2300.07 → 2777.52 s (+20.76%); total gate 2335.74 → 2840.15 s (+21.60%, includes 62.63 s for rows 1087–1091). New/changed rows 13.71/14.04/13.70/13.80/7.38 s. Peak process RSS 91252 → 91244 KiB, row 899 both. Hosted runners uncontrolled; admission helper unwired. Non-stable timing observation, cause unknown; no demonstrated product slowdown. UU3 N3 recurrence (164/172/176/179) remains candidate diagnostic-order evidence. No material output difference, accepted-green loss or new stable event. CP2 491/491; stable 67/17/50, debt1/deferred81; last accepted TB-REV-206 1089/1089. SA3/AC2/UU1/HH2 global pre-allocation admission, OO4/RR3, WW2, owner tier and production obligations remain open.

Procedure: one uninterrupted dispatch. Reused verified snapshot after commit comparisons established no source/test/fixture/selector/harness/workflow drift; exact interim report preimage reconciled. Offline comparator passed terminal evidence and six prior controls. Initial document reads preceded snapshot materialization and first response timer started after library retrieval; exact snapshot subsequently verified. Full startup checklist and cumulative tool ledger not independently attested. Documentation only; no successor work.

## Recommendation

Next `M6-CP3-TB-REV-207` only after formal closeout. Independently re-derive artifact and gate identity, membership, 1086 inherited comparisons, nine exact receipt groups and rows 1087–1091 evidence/assertion scope. Assess stage bounds, typed refusals, summed default budget, serial/parallel witness reach and non-vacuity, UU3 and timing. No new gate credit before review. Owner Certified-vs-D1 pending; AC2/SA3 before allocation, 27-row timing and option-off, flip after UU3 closure. No rebuild, rerun, adaptation or later implementation. PR #8 remains draft, open, unmerged.
