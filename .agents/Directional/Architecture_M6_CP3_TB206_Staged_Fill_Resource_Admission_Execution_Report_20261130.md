# TB-EXEC-206 — staged fill resource admission execution (2026-11-30 UTC)

## Situation

Execution PASS: 1089/1089. All frozen execution criteria pass. Independent review is pending. Root STATUS governs the current turn. The last accepted gate remains TB-REV-205 (1086/1086). No new gate credit, production acceptance, tier decision or V5/CP3/497/D0/H4 promotion.

## Background

Authority: [CB-242 build](Architecture_M6_CP3_CB242_P13_Staged_Fill_Resource_Admission_Code_Build_Record_20261130.md), [frozen gate](gates/Architecture_M6_CP3_CB242_TB206_Staged_Fill_Resource_Admission_Exact_Manifest.md), [definition](Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md), [TB205 comparator](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md).

| Item | Exact authority |
|---|---|
| Candidate | 15403395363; ZIP `7db0cd5b375d38ee84daf80d45f7dec85e437df84272385c9384b57d3517a9c4`; root manifest `0faa06bdf646a09ec753da8cad4cf0a43138de6c6e926f5220f4833fd1d988de`; source archive `10f708159e83b7c5a9214e26261a81b13f84df060d324294ca0d238822a7c763`. |
| Source and executor | `d06f547500a6f2885681a3ef6c8278fb8d22cc6a` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Gate | 1089 rows; TSV `d4c9f764c5b58bff8e01713a7b7a6eaa35c332f84f4c69739b847afe4803ae4d`; 81 deferred, membership 1170 |
| Comparator | 15386196133; ZIP `8965f5857712938700203e73cedaf565fcacafad119d1644335f39e245c479fb` |
| Snapshot | Source/event `6246057ae7f850e6cc4a3dcbd820315295b3fd0d`; run 46478301110, job 142058466591, artifact 15405762851; ZIP `74556adaa478663eb3f4043aecaf7d9edc90bcd7ba760e211a79f7be16e3fe20`; 6042/6042 checks. |
| Dispatch | Event `9866c4c46ee653110572bb2369d2ff346ad6dea4`; key/request ID `m6-cp3-tb206-exec`; request SHA-256 `6d0fb879feabf9cd8bc90f0b4792c136f65c021bf81d2515d215c855831da015`; blob `7b112a1b06cb16a9aae65c6b0751bcdc8dc09980`. |
| Runtime | [run 46478537871](https://github.com/akashskypatel/Directional/actions/runs/46478537871), job 142059519634; both schema validators, parser, runtime and mailbox passed. Compile, drive_apply and noop skipped. Wrapper start 17:55:24Z, finish 18:34:33Z. |
| Result | 15409955915; ZIP `b65cea89624419647ccfe64e7fe92d4e853db7ca82acb7d7d5285bbc894f3443`; manifest `d341101d18941a44f408b4038cca56e028a9baf40a3c1cc859554b84e1295362`, 2186/2186 checks. |
| Logs | Harness 15410151124 ZIP `ede9e5a8c5f6c6549cc6e43b1d72bfdd1977f1d7fb89f20c3b8c88885113c1f5`; wrapper 15410070644 ZIP `23aaf0d4c0453cc41ee0f7aeccd980d9037f214dbee43cf18ed48df6a170f0de`. |
| Temporary-state cleanup | Run 46479045669, job 142061129911, commit `b479aa90bae746984018aa16d44acba9a9f77851`; snapshot trigger and cleanup manifest removed. |

## Assessment

The immutable candidate and comparator passed 28/28 and 2180/2180 checksum checks. Result and log ZIP hashes match the terminal mailbox and artifact inventory. The wrapper confirms the exact executor, semantic source, harness SHA-256, and exit 0. Boundary and terminal harness summary agree: planned/executed/passed 1089 each, membership 1170, postflight true; all failure counters zero. Compile, configure, relink and benchmark flags are false. Each ledger row matches its frozen row identity, binary, test, single selection, exit 0 and PASS. All 1089 ordered harness CASE records match the ledger. Each raw log digest and resource exit matches. Membership is exactly 1089 unique gated pairs plus 81 deferred pairs. No project binary ran locally. No product, test, fixture, selector, harness or workflow edit.

All 1086 inherited ledger rows match every non-log-hash field. Raw logs: 660 exact, 424 N1 (GoogleTest elapsed-time-only), zero N2, two N3 (rows 176 and 1084), zero material. Both sets contain 3706 projection records; N3 compares complete projection records as a multiset, with all other bytes in order after N1/N2. UU3 remains open. No semantic loss.

| Prior receipt row | Lines | SHA-256 (no terminal LF) | Comparison |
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

### SA1 — rows 1087–1089

Row 1087: PASS. The measured logical record counts are below the admitted bound in all three categories. This is a pinned sphere witness, not a general bound proof or measured memory limit. Raw receipts:

```text
SphereFillAdmission region=0 ringVertices=172 fillVertices=178 fillTriangles=194 boundary=160 breakpointIds=136
SphereFillAdmission region=1 ringVertices=114 fillVertices=181 fillTriangles=200 boundary=160 breakpointIds=138
SphereFillAdmission region=2 ringVertices=54 fillVertices=83 fillTriangles=84 boundary=80 breakpointIds=70
SphereFillAdmission region=3 ringVertices=152 fillVertices=175 fillTriangles=188 boundary=160 breakpointIds=136
SphereFillAdmission region=4 ringVertices=54 fillVertices=83 fillTriangles=84 boundary=80 breakpointIds=70
SphereFillAdmission region=5 ringVertices=152 fillVertices=178 fillTriangles=194 boundary=160 breakpointIds=136
SphereFillAdmission region=6 ringVertices=172 fillVertices=178 fillTriangles=194 boundary=160 breakpointIds=136
SphereFillAdmission region=7 ringVertices=114 fillVertices=180 fillTriangles=198 boundary=160 breakpointIds=138
SphereFillAdmission bound vertices=83724 triangles=134344 exactNumbers=121648 actual vertices=4300 triangles=1528 exactNumbers=6088 shape sourceFaces=192 pathPieces=116 breakpoints=960
[       OK ] QuadAssemblyResourceAdmission.FillDemandBoundsTheBuiltSphereFill (11955 ms)
```

- Row 1087 raw SHA-256 `25a8cf4dad249e42c563271115596183d2cf9dfd9fd4a8111a847747d043a789`. The nine printed admission records appear above.
- Row 1088 raw SHA-256 `3b826d151a512256e200ffd73924ccde7aea50a9885b69c69e68559b35488104`. PASS: assertions check exact-budget admission, each one-below count, zero quads, overflow, missing schedule and reordered schedule refusals. No separate admission receipt is printed; verbatim terminal record:

```text
[       OK ] QuadAssemblyResourceAdmission.RefusesFillDemandOverBudgetOverflowingOrMismatched (11800 ms)
```

- Row 1089 raw SHA-256 `ae32a12713a2a4d985de34cf5145c22c9b4e6c7dea08e2e1ae4f67e087cdf19b`. PASS: both fill and aggregate admission separately succeed under the existing default budget. No separate admission receipt is printed; verbatim terminal record:

```text
[       OK ] QuadAssemblyResourceAdmission.SphereFillAndAggregateAdmitUnderTheDefaultBudget (11909 ms)
```

### Resource observations and regression disposition

Inherited case-wall sum 1870.53 s (TB205) → 2300.07 s (+22.96%); total 2335.74 s (+24.87%, including 35.67 s in new rows). New rows 1087/1088/1089 take 11.96/11.80/11.91 s. Peak recorded process RSS 91352 → 91252 KiB (row 899 in both). Hosted runners are uncontrolled. The cause of the timing increase is not established; classify it as a non-stable performance observation. CB-242's new admission helper is unwired; this run does not prove a product slowdown. UU3 projection-order recurrence (176/1084) remains a candidate determinism obligation; no new stable event or semantic loss. Stable 67 events / 17 categories / 50 recurrences; CP2 491/491, debt1/deferred81 unchanged. SA3/UU1/HH2 remain open: fill before fragments, aggregate before disc, sum both against one global budget. No production, tier or V5/CP3/497/D0/H4 promotion. Last accepted test gate remains TB-REV-205 1086/1086.

Procedure: initial and continuation responses published an incomplete beacon while the uninterrupted run executed; one dispatch only. Verified snapshot reused after commit comparisons proved intended paths unchanged except the exact interim report, reconciled to its current blob. Full start-checklist and cumulative tool-call ledger across all responses are not independently attested. Documentation drift audit: zero errors; authorized handoff update and pre-existing ORIENTATION navigation-size warning only. No source/test change.

## Recommendation

Next `M6-CP3-TB-REV-206` only after formal closeout. Independently re-derive artifact identity, frozen 1089-row gate, membership, 1086 inherited comparisons, nine exact receipt groups and SA1 witness/refusal/budget coverage. Review the timing observation and UU3 recurrence without claiming a stable regression or production admission. Do not rebuild, rerun, adapt or implement successor work during review. Owner Certified-vs-D1 decision remains pending. SA3 stays in 65D. PR #8 remains draft, open and unmerged.
