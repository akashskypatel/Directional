# TB209R execution — summed admission witness correction (2026-12-01)

## Situation

`M6-CP3-TB-EXEC-209R` is IN_PROGRESS. Do not start `M6-CP3-TB-REV-209R`. Do not dispatch the gate again. The original execution is running; the next continuation must observe that execution and verify its terminal evidence. No candidate runtime result or acceptance is claimed.

## Background — exact authority

- CB-250 compile-only candidate artifact `15507548501`; source and executor `881336779d93912cf021201ecdec2913dcc5f2ce`; ZIP SHA-256 `08f3d941779cc7f10548e191df0b54ac72593f3773099edba9dae72f1115e00a`; root manifest SHA-256 `5ae45f5acba108a77b5f833be2b12dafa43559e0feff3e6be6d25aafa281b4db`; source archive SHA-256 `f4015011cdcc81a9eaa625f7672d0e62a52dcdaf61b199042b2ad99b3a933ec5`.
- Exact gate manifest `gates/Architecture_M6_CP3_CB248_CB249_TB209_Summed_Resource_Admission_Full_Gate_Case_Manifest.tsv`, SHA-256 `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`, 1098 rows. Deferred ledger `gates/Architecture_M6_CP3_RP01_Off_Gate_Deferred_Ledger_v5.tsv`, SHA-256 `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 rows; total membership 1179.
- Harness `.agents/Directional/tools/m6_cp3_targeted_artifact_harness.sh`, SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`.
- TB209 reference result artifact `15501335286`, ZIP SHA-256 `314e9816c119ac7ba24dfc3e110818a2fb0d19ed0ccb31e6b274f793183aabb6`, root manifest SHA-256 `9813e5ec214d5e430a0ce8d7513f9ef1d19fdef65b9d862fc439ce905384256a`. TB209 STOP remains authoritative. No retrospective credit.
- Scope: [exact manifest](gates/Architecture_M6_CP3_CB250_TB209R_Summed_Admission_Witness_Correction_Exact_Manifest.md), [WC2 definition](Architecture_M6_CP3_DEFN_P13_Summed_Admission_Witness_Correction_20261201.md), [build record](Architecture_M6_CP3_CB250_P13_Summed_Admission_Witness_Correction_Code_Build_Record_20261201.md).

## Assessment — completed checks and active execution

Candidate and reference ZIPs were downloaded and independently verified. Candidate: 28/28 manifest checks; archive hash, source identity, executable modes, compile exit 0, runtimeExecution=false and GMP evidence verified. Harness, manifest and deferred ledger hashes match. Reference: 2204/2204 manifest checks; all 1098 row identities, raw log hashes, RUN/OK/PASS records, resource command/exit records and all 1179 membership entries match the frozen authority. Reference postflight true, exit 0. Reference resource logs total approximately 1981 seconds, so the original uninterrupted corrected gate can exceed one bounded chat turn.

| Control | Exact value |
|---|---|
| Entry beacon | `26c4e8be95ef972fe519037a0580ee65e1a6fde8` |
| Request/event commit | `607cddce5e4efef40b4992acadfefd3ce4be16c1` |
| Request ID / mailbox key | `m6-cp3-tb209r-witness-correction` |
| Request file SHA-256 | `5de8f37b9dc740dd6d48d6831ade498d456c343b4ecfdcefe0c679ebf714f98b` |
| Run | [46688949411](https://github.com/akashskypatel/Directional/actions/runs/46688949411) |
| Runtime job | `142791107211` |
| Result/log artifacts | Not yet published at observation |
| Observed state | Both schema checks, request parse, executor checkout and harness contract passed; gate execution in progress |
| Snapshot | Run `46689011412`, artifact `15509293131`, source `d0965ba62379e45ec1fe3f174390bfe887549c9e`; 6084 manifest checks |

No product, test, selector, gate manifest, harness or build change. No local binary execution. No successor work. No change to stable counts 67/17/50, debt 1, deferred 81, CP2 491/491, or accepted gate. UU3 remains open; owner Certified-vs-D1 remains pending. No promotion or benchmark claim.

## Recommendation — resume this turn only

1. Read the existing run and terminal mailbox `.workflow-mailbox/m6-cp3-tb209r-witness-correction/latest.json` on ref `workflow-mailbox`. Do not restart it while running or after successful execution. Confirm event, executor, semantic source, request, job and artifact identities; obtain terminal result and logs.
2. Verify artifact digests, complete manifests, source identity, execution boundary, 1098 PASS/zero nonzero exit/zero missing or skipped, exact frozen row identity and 1179 membership. Compare every raw log to TB209 artifact 15501335286. Permit N1 (GoogleTest elapsed-time suffix removal) and N2 (CRLF to LF) only. Preserve every other byte. Zero tolerance: no N3, line reorder, line removal or line-count substitution. Record differences with their raw hashes. STOP on any mismatch or nonzero exit.
3. Row 1095 checks full admitted total and stage count before/after every refusal; 1098 has a comment-only correction and does not prove ordering before allocation; 1097 establishes composition equality only.
4. Record terminal evidence, apply the required handoff/tracker/changelog updates and final cleanup, then publish COMPLETE only if the frozen gate passes. Otherwise retain the exact stop evidence and follow the governing policy. Do not start the review in this turn.

The durable dispatcher slot and this report retain the execution identity. The existing handoff still selects TB209R; its full terminal update is deferred until the original gate finishes. Do not treat its pre-dispatch wording as permission for a duplicate run.
