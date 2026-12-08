# TB-EXEC-247 — Chain isolation-sheet reachability execution (2026-12-08 UTC)

## Situation

IN_PROGRESS. This report records preflight and the execution harness, not a runtime verdict. TB-REV-247 is not started. No full gate, registration, promotion or production acceptance. Root STATUS is authoritative for completion.

## Background

- Frozen [exact manifest](gates/Architecture_M6_CP3_CB288_TB247_Chain_Isolation_Sheet_Reachability_Exact_Manifest.md) SHA-256 `7f62862af3d2b54149a7d8b23a2067916fd8774f8bc20ce630a70496abaae9cd`; [case manifest](gates/Architecture_M6_CP3_CB288_TB247_Chain_Isolation_Sheet_Reachability_Slice_Case_Manifest.tsv) `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0`; frozen diff `ccc4db3bdfd36c429aea724b08373b0fbf063ddc96a58420ab33ba133f2bd1c1`. Rows 1–81 exactly match TB246. Frozen test post blob `b3e77c9efbf9b4f952708da78fda3dbf8d500f37` matches.
- Source snapshot run 48157497418, job 147800981530, artifact 16214111275, commit `27165fbef351f33f4ed8e00b99dd72c317fcf994`, ZIP SHA-256 `aa75d7dd37a48d887057596832ce733330b47d75ec68ffe7cb9fcca331a457f4`; 6365/6365 checksums match.
- CB288 compile run 48153572664, candidate 16212067695, source `fa450ff09188ea0cfce09688e5450c07d88f1421`; ZIP `2885b887d380b85c980f76e5cae8d9c4d6d9d84d3ac052647ee47a0d2aeb558f`, manifest `bf5b015803276a75daadb0b6810d751e7e70adb8e5f23055867364ef2c3883cc`, source archive `0e8e928359833e3bfc41e471846099f8a580cb6394e4b636f065b08c4043ede5`. All 25 checksums, five empty source-status files, compile and preflight exit 0, GMP linkage evidence and archived executable modes match. Source archive project source/test/fixture inventories match inspection snapshot. No local Directional runtime executed.
- TB246 result artifact 16200776788; ZIP `8164dd15a24d373007dffe71b7e23a337c5cbe58c8f74bbaaf930690d4291bbe`, manifest `7c70c5e9ced56214cea0068d33b632a888d38e8b73c36e8144153bd7fc40aaf6`; 248/248 checksums; 81/81 prior PASS and normalized logs independently reproduced.
- Artifact-only [harness](tools/chain_isolation_sheet_reachability_artifact_harness.sh) SHA-256 `b8ba5dce4f0cdc3c01fb4d6e5d634f88cbec5dc031d5772f8275254067c6fd12`. Shell and embedded Python syntax checks passed. Runtime request and evidence pending.

## Assessment

Row 82 must run `RegionQuadMeshChainIsolationSheets.TorusMultiSheetRegionIsDeclinedBeforeAnySheetIsRead` from the frozen producer test executable. PASS expected, exact stage, reason, region and normalized log not predicted. Capture the actual `ISOLATION_SHEET_CHAIN_RECEIPT` and hash. Stop on any failed assertion, carried verdict or log mismatch, abnormal run or per-row elapsed time above 600 seconds. This witness does not prove Mesh isolation-seam discrimination or a seam certificate. No semantic result claimed.

Membership 1215; no registration or promotion. CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; TB213 RED; production accepted=false; route B open. All standing obligations remain.

## Recommendation

Dispatch the artifact-only harness via the durable dispatcher, mailbox key `m6-cp3-tb-exec-247-runtime`, exact applied harness executor SHA, frozen semantic source SHA and harness SHA above. If a request already exists, observe that exact run instead of dispatching again. Verify terminal result/log artifact ZIP digests, inventory, actual receipt, and all 81 inherited logs; record results including STOP if any. Update durable/live records only for this turn, then verify cleanup and publish the final STATUS. Do not start TB-REV-247. Snapshot marker `.agents/connector-triggers/source-snapshot/TB247-20261208.txt` remains for approved cleanup at turn closeout. No successor action.
