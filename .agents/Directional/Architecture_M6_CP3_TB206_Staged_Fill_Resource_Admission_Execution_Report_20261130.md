# TB-EXEC-206 — staged fill resource admission execution (2026-11-30 UTC)

## Situation

Execution request committed. GitHub confirms the exact dispatcher run and active runtime job. Terminal execution evidence is pending. Do not dispatch again. Root STATUS governs the current turn. The last accepted gate remains TB-REV-205 (1086/1086). No new gate credit, production acceptance, tier decision or V5/CP3/497/D0/H4 promotion.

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
| Live runtime | [run 46478537871](https://github.com/akashskypatel/Directional/actions/runs/46478537871), job 142059519634; event SHA matches dispatch; both schema validators and parser passed, runtime active, compile/drive_apply/noop skipped. |

## Assessment

Local immutable preflight: 28/28 candidate and 2180/2180 comparator manifest checks passed. Both ZIP hashes match authority. The candidate has the exact source archive and harness. Executable modes are preserved by unzip. Compile metadata records GMP/GMPXX, clean source and runtimeExecution=false. The manifest contains 1089 unique row IDs, identities and binary/test pairs. Its first 1086 rows and header match TB205 byte for byte. The deferred ledger contains 81 rows and its digest matches authority. The dispatcher request uses the repository SHA-256 payload writer; the event commit contains the expected JSON. No project binary ran locally. No product, test, fixture, selector, harness or workflow edits. No terminal result or regression classification yet. The TB205 comparator was rechecked: all 1086 ledger rows, exact membership, raw log digests and resource exits pass; sum of case wall times 1870.53 s. The local result checker verifies ledger, membership, raw-log identities, exact receipt groups, and only the frozen N1–N3 comparisons. Its negative controls reject missing, duplicate and modified diagnostic records and modified receipt values; its permutation and timing-only controls pass. Stable 67 events / 17 categories / 50 recurrences; debt 1, deferred 81; CP2 491/491 unchanged.

## Recommendation

Resume this same turn. Read `.workflow-mailbox/m6-cp3-tb206-exec/latest.json` on ref `workflow-mailbox`. Require event/source authority to match the dispatch above. Do not infer failure from an absent mailbox before the full gate finishes. Do not dispatch again. If the mailbox is absent, inspect the known run 46478537871; the absence of a terminal mailbox does not establish failure. Fetch terminal jobs and artifacts once, verify outer and inner checksums, source/execution boundary, exact ledger and membership. Compare rows 1–1086 under frozen N1–N3; compare receipt groups at rows 1045, 1050, 1056, 1067, 1072, 1083–1086 byte for byte. Record rows 1087–1089 receipts verbatim. Stop on RED or mismatch; do not adapt. Update the owning execution report, tracker, TODO, handoff and changelog only after evidence exists. TB-REV-206 owns independent acceptance. Do not start it in this turn. The owner tier decision and SA3 remain pending.
