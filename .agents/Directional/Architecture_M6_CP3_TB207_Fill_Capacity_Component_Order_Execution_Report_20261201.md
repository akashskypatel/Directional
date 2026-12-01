# TB-EXEC-207 — fill capacity and component order (2026-12-01 UTC)

## Situation

The frozen artifact-only gate request is submitted. Runtime completion is not yet measured. Do not submit another request while this one is pending. Root STATUS governs the active turn. The last independently accepted gate remains TB-REV-206 (1089/1089).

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
| Runtime and result | Pending matching terminal mailbox. No execution verdict. |

## Assessment

Candidate 28/28 and comparator 2186/2186 checksum checks pass. The candidate has all five empty source-status records, GMP and GMPXX link evidence, and runtimeExecution=false. The exact source archive contains the frozen harness, gate and deferred ledger; their SHA-256 values match the verified inspection snapshot. The harness manifest self-check passes for 1091 gated and 81 deferred rows. This is a static check; no project binary ran locally.

The dispatch commit returned the exact expected request blob. No rebuild, source, test, fixture, selector, harness or workflow mutation occurred. The predecessor TB206 took about 39 minutes. A bounded response can end before the execution finishes. No regression or new gate credit is established by preflight. Stable 67 events / 17 categories / 50 recurrences; CP2 491/491, debt1/deferred81 unchanged. Owner tier decision remains pending. No production or V5/CP3/497/D0/H4 promotion.

Procedure: initial document reads preceded snapshot materialization. The snapshot subsequently supplied verified exact authority. The timer began after library retrieval.

## Recommendation

Resume the same TB-EXEC-207 turn. Read the durable request slot and `.workflow-mailbox/m6-cp3-tb207-exec/latest.json` **on ref workflow-mailbox**; require event SHA and source SHA above. A missing mailbox is not a reason to submit another request. Once terminal, inspect exact jobs and artifact metadata, download result and logs once, and verify their manifests, boundary, ledger, membership, raw logs and resource records. Compare rows 1–1086 against TB206 using N1–N3, preserve nine exact receipt groups (1045, 1050, 1056, 1067, 1072, 1083–1086), and record rows 1087–1091 verbatim. N3 is allowed only for M3_CP4AB_FRAGMENT_DIAG stderr. Stop on a material mismatch or RED; classify any observed regression in the tracker. Row 1091 RED requires a UU3 fix definition before 65D. Finish the execution report, tracker, handoff, changelog and cleanup before the final beacon. Independent review TB-REV-207 is the authorized successor only after formal completion; do not start it during this turn.

### Execution and cleanup receipt

- Dispatcher run [46551817415](https://github.com/akashskypatel/Directional/actions/runs/46551817415), attempt 1, matches event commit `f369a5ba4eb4af7a746c36face3e0945a5224eba`. Both workflow schema checks and request parsing passed. Runtime job `142317058557` passed exact-executor checkout and harness-contract validation; immutable gate execution is in progress (attempt 1; observed again on 2026-12-01 at 01:42 UTC). Compile and Drive apply jobs were skipped. No runtime verdict yet.
- Cleanup run [46552026842](https://github.com/akashskypatel/Directional/actions/runs/46552026842) succeeded. Commit `beb66edee4236ef1ceced19abb8cc8c1e768d5e9` removed exactly the source-snapshot trigger and cleanup manifest, verified by commit comparison. The durable dispatch request remains in place.
- The existing handoff remains the turn authority. Do not dispatch a second execution. Defer terminal handoff and regression tracker updates until the runtime evidence is available. The complete startup-checklist and cumulative tool-call ledger are not independently attested.

### Continuation preflight

Remote comparison of verified snapshot `530f9cb3cbd951ae9c3b985e6d16cade84fc0b91` to resume commit `8da925b3035e5ecd98f9241ba58cb011abf1e903` shows seven descendant commits and exactly four changed paths: this report, the durable request slot, the removed source-snapshot trigger, and root STATUS. No product, test, fixture, selector, harness or workflow drift. Reuse the snapshot and retained artifacts; do not request another snapshot merely for these control/documentation changes.

The offline result reader validated all 2186 comparator manifest entries, 1089 baseline ledger/raw/resource records, nine exact reference receipt groups, the frozen 1091-row gate and its 1089-row prefix, and 81 deferred memberships. Baseline case-wall sum is 2335.74 s. Six local comparator controls passed: elapsed-time-only, CRLF-only, complete diagnostic-record reorder, and rejection of deletion, duplication or changed non-diagnostic evidence. The read-only helper `check_results.py` (SHA-256 `d97afcb056d5153acd55cea220056121eda3453d67f616754cf07821b06fdd1f`) is supplied as a continuation attachment, not repository code or a new gate authority. Its TB207 result path is unexecuted because the result does not yet exist. No project binary ran locally. No new runtime or regression verdict.
