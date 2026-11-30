# TB-EXEC-204 — sphere quality census and region-draft determinism execution (2026-11-30 UTC)

## Situation

Execution request committed. Terminal runtime evidence is pending. This record is an incomplete execution checkpoint, not an acceptance record. Resume M6-CP3-TB-EXEC-204; do not dispatch a duplicate or start TB-REV-204.

## Background

Authority: [CB-239 build](Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Code_Build_Record_20261130.md), [exact manifest](gates/Architecture_M6_CP3_CB238_CB239_TB204_Sphere_Quality_Census_Exact_Manifest.md), [TB203R comparator](Architecture_M6_CP3_TB203R_Resource_Overflow_Witness_Execution_Report_20261130.md).

| Item | Exact authority |
|---|---|
| Source and executor | `86011e0db824c1a9646bfcfa154dff3fde466842` |
| Candidate | 15360482361; ZIP `b529693af05c92c1892297f3aae1ba7f463b9e82489d65c8b095b879e83c7259` |
| Root manifest | `f9316b5dc798e3007476ff96285e0efc364ba12867dddbee2e73b28b956481f3` |
| Source archive | `638abcde3ec15aa3de7344deb6bdcb7c2c6cea58bf33ea23e9d61ac53a3b073a` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Gate | `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`, 1084 rows |
| Deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 deferred, 1165 total |
| Comparator | 15352096042; ZIP `908f7815dc7946de4523c3fa31d4362e807afcd15641bbe44b998aa8d979c085` |
| Snapshot | Source `63cdaa95572f7e16778487275f0a3bd27aa140b4`, run 46388349214, job 141744392366, artifact 15361931855, ZIP `2ff1f487bd3050459f1870393d1ff232e208e01feffc92e4c85249216f004572` |
| Dispatch | Event commit `a05bc099ec0dda1f6a2385f99886f39c61f78953`, request/mailbox key `m6-cp3-tb204-exec`, request SHA-256 `a5fdf576909e2a96ecf3dfcfde9118327d601882bddcd9221c7102e94c02cbd4` |

## Assessment

Snapshot 6025/6025 file checks passed. Candidate ZIP and manifest 28/28 checks passed; source archive hash, compile exit 0, GMP compile authority, archived executable mode bits, both frozen test postimages, harness, gate and deferred ledger match. Extracted with unzip without mode repair. Comparator ZIP and 2172/2172 checks passed; its boundary records 1082/1082 PASS, membership 1163 and postflight true. The new gate prefix matches TB203R byte for byte. The 1084 row identities and 1165 combined gate/deferred binary-test pairs and identities are unique. No candidate runtime executed locally.

The validated request uses the durable artifact-only dispatcher and its existing harness at the exact candidate source. Readback at the event commit matched the generated request. The initial mailbox was absent. At continuation, the Actions run collection for exact event SHA confirms [run 46388780957](https://github.com/akashskypatel/Directional/actions/runs/46388780957), created 09:15:18Z. Both schema validation jobs and parser passed. Runtime job [141745965375](https://github.com/akashskypatel/Directional/actions/runs/46388780957/job/141745965375) entered the immutable gate step; compile, drive_apply and noop skipped. At 09:42 UTC the run was still in progress and its job log archive was not available (BlobNotFound). No terminal runtime verdict, result artifact, receipt, or new gate credit is established. The continuation reused the verified snapshot; comparison with head `e55902daf64ba66ace233db8515a1c1705738ca9` shows changes only to this report, dispatcher request and STATUS. An offline comparison parser verified all 1082 baseline case identities, raw-log hashes, exact test selection, PASS records and resource exit receipts; 3640 projection records. No candidate binary executed locally. The current run must not be duplicated. Last accepted TB-REV-203R 1082/1082, CP2 491/491, stable 67/17/50, debt1/deferred81. No tier or production decision.

The initial connector document reads preceded the verified snapshot. Snapshot mode was subsequently used. Full start-checklist compliance is not attested. Local documentation drift audit: 0 errors, one existing ORIENTATION size warning. No product, test, fixture, selector, harness, workflow or PR metadata change. Snapshot trigger `.agents/connector-triggers/source-snapshot/m6-cp3-tb-exec-204.txt` remains for cleanup after the execution evidence is collected.

## Recommendation

Resume run 46388780957, runtime job 141745965375. Read `.workflow-mailbox/m6-cp3-tb204-exec/latest.json` on ref `workflow-mailbox` after the workload can reach final publication. Match event/source/request digest before consuming the run. Inspect terminal jobs, result and log artifacts. Do not re-dispatch solely because the mailbox is absent. Verify complete gate identities, membership, individual process evidence, immutable postflight and all hashes. Compare rows 1–1082 with TB203R under the frozen N1–N3 normalization only; preserve all five receipt groups byte for byte. Record every row-1083 SphereQualityHit and SphereQualityCensus line, and complete row-1084 output, verbatim. Record any mismatch without adaptation. Update tracker, report, handoff and TODO, and perform authorized cleanup and drift audit before the final beacon. TB-REV-204 is the frozen successor, not started. No tier decision, no rebuild, no production or V5/CP3/497/D0/H4 promotion.
