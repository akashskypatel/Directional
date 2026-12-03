# M6-CP3-TB-EXEC-214 — positive-weight square map

## Situation

IN_PROGRESS as of 2026-12-03 03:38 UTC. Run [47028457496](https://github.com/akashskypatel/Directional/actions/runs/47028457496), runtime job 143987362277, was executing the immutable artifact-only gate. Both workflow schema validations, request parsing, exact executor checkout and harness contract validation passed. Compile, drive_apply and noop were skipped. No terminal result or row verdict has been measured. Resume the existing run; do not dispatch again, rerun, or start TB-REV-214.

## Background

Initial authority 9996cf0e9f52543e3b90ac8f8697f7f98972859c recorded CB-255 COMPLETE and TB-EXEC-214 next. Entry STATUS commit a675e567b6bd7b85297dd94540698bff9ab94e20; turn start 2026-12-03T03:29:28Z. Exact dispatch event 0d413f13e90569c502a31e143d7b17e50c34dd5e; request and mailbox key `m6-cp3-tb214-positive-weight-square-map`; request SHA-256 8583d73bb61bf227a29ca8f99a3addfac9d7a3ed9382a814d3fdb4c72d3469c1. Retain the durable dispatcher slot. No product, test, fixture, harness or workflow change. No local build or product execution.

## Assessment

- Candidate 15682165220; source and executor 31e71fdd6c23a3e7eda99b4821fdc83b18ab3101; ZIP SHA-256 3e876aa3a306ab4d271ec0b4540b2334109df2acdb81105f9c702b074c1695a7. Verified 28/28 checksum entries, exact inventory, six executable modes, source archive, five clean source-status records, compile exits, GMP/GMPXX, PRE_TEST discovery, compile-only boundary. Seven pinned source archive paths equal the verified snapshot.
- Snapshot run 47028123572, job 143986119960, artifact 15682181752; exact event/source c005ca862ac9fdd7fb01ae7f290b8f0f23009b0c; ZIP SHA-256 fbba312d130fcc1ccb9fe053cc57e081a246e3b43a5b2fd85b385d97f6bfc8d0; 6121 checksum entries verified. Initial mailbox stale; exact push-run lookup identified the correct snapshot.
- Frozen manifest, TSV, harness and deferred-ledger hashes match. Harness-only self-test 30/30 and self-check passed, not runtime evidence. Gate 1114, deferred 81, membership 1195. First 1111 rows exactly match TB213.
- TB213 comparator result 15653730204: 2230/2230 checksum entries, 1111 verdict/log/resource records verified. Historical 1110 PASS, one RED (row 1110). TB212 expected-PASS reference 15588641665: 2226/2226 checksum entries verified.
- Derived expected raw log SHA-256 (before allowed normalization): row 1110 from TB212 row 1108: 606af4b4bdeabd384fe8863b32a3a8231230c7c2fe1f45b2b70a77efc2da33d0; row 1112 from TB213 row 1097: cf38aff1744d1f4b324211a268a47354f23e57d157d125898487f606b0007cef; row 1113 from TB213 row 1046: 6a24404f52b4c0cf9317b2af51e1f01b6fbb66c0dacaa3d3f21d3c87c3481681; row 1114 from TB213 row 1078: 8f0405296f6132d89824012466fc886c004d8e9da7a9f5ece638096a12c1d21c.
- Cleanup run 47029207868, event 5d479980e0a8ce8df6d2c5ad70595e270da7e121, succeeded; mailbox source 8c21f82fac3fb1b80b3b31c0b82e2b9d41c4e652. Exact commit diff removes only the snapshot trigger and cleanup manifest. Configured PR-comment cleanup steps passed. No PR metadata change requested.
- No acceptance or promotion. OO4/RR3 remain open. Accepted scope, debt, deferred count and owner Certified-vs-D1 decision unchanged.
- Procedure deviations: initial direct document reads preceded exact snapshot verification. Full start checklist completion is not certified. Turn-based-coding-agent skill root SKILL.md lookup returned 404. An initial local metadata check used the wrong CMake cache key, corrected to DIRECTIONAL_ENABLE_GMP and reverified. Tool-call ledger incomplete after context compaction.

## Recommendation

1. Resume the same turn and existing run. Query its status or the mailbox on branch workflow-mailbox at .workflow-mailbox/m6-cp3-tb214-positive-weight-square-map/latest.json. Match request, event, source, executor and run. No duplicate request. If not terminal, preserve IN_PROGRESS.
2. On terminal, fetch exact result/log artifacts, verify ZIP and internal SHA-256 sums, inventory, package/source identity, membership, row/exit/log/resource authority. Compare all 1114 rows against the frozen exact manifest, N1/N2 only (1085 N1 only). Do not infer PASS from workflow conclusion. Check every elapsed wall time; over 600 s or missing verdict is cost STOP, not a rerun. Check 1110 expected PASS, 1112 geometry, 1085 counterfactual, 1113 typed refusal, 1114 permutation, 1051 source-dependence. Check permitted field differences on rows 1045/1050/1072/1083/1086 and all other inherited logs exactly. Apply frozen STOP classification without modifying assertions.
3. Complete this report, preserve evidence and update required records under handoff and patch policies only when terminal evidence is measured. Update STATUS last. Do not start the independent review successor.

Authority: [frozen manifest](gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md), [build record](Architecture_M6_CP3_CB255_P13_Positive_Weight_Square_Map_Code_Build_Record_20261203.md), Future_Chat_Session_Handoff.md.
