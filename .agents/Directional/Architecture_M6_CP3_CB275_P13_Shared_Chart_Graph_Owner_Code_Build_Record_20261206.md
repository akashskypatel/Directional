# CB-275 — Shared chart graph for the owner check (Code + Build)

## Situation

The exact frozen wrapper and three tests are committed. Compile-only verification passed. Runtime verification remains pending. First entry beacon: 2026-12-06T17:54:00Z. No successor work.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Shared_Chart_Graph_Owner_20261206.md), [exact manifest](gates/Architecture_M6_CP3_CB275_TB234_Shared_Chart_Graph_Owner_Exact_Manifest.md), manifest SHA-256 `78bbac02d5a3496445cd4d407fa1936b635f340168db95d8a9069386d403ee8e`, slice TSV SHA-256 `b77bc5bc6f429cf78b17e8dbf7df76e485c5569b62a0d4322188f79d6fb69805`.

## Assessment

- Snapshot source `7e460ed598404866a700cae5abcbe66089ec2b40`, run `47687122456`, job `146201129032`, artifact `16002888840`; ZIP SHA-256 `361bd6a2f4d457143dda4e21be6d38bfbc8aafef510203152551634dc188f375`; source archive SHA-256 `9031db3342e0c5a0f90712a1f15f2f51d133f348547e2a472f0b00c7650bd659`; 6271 file checks passed. PR #8 open, draft, unmerged. Entry beacon commit `9ea4917399a4e44c9c2da894336becbfe2eb8792`.
- Frozen diff SHA-256 `263e68edd32f950d21baa9a73dcb956e050a756216833c453d77a3f88bc19f20`, 9704 B. Pre/post blobs match the exact manifest for all three paths: header `0f10a7a15088b3c760fd9765c907859eecc6db57` -> `ffcb099cb8025ab2ae29c9b28a91f90e5de4157b`; implementation `85187c83e0bedb36614ac694fe63310d8a6d70db` -> `358817e8c4d8aba7c0fe3dd0f2f9c063313be1fb`; tests `601489479e9c2005f94061376107ed8b70e5ee6a` -> `d70e037023966ca6f0e9758710fce92d2c29d338`. Local apply and whitespace checks passed. Remote source commit changes only these paths (+143/-7). Existing call sites unchanged. Three new count/identity/refusal witnesses; not executed.
- Work-preservation patch: SHA-256 `00a31db989f6f60df9d5dcdddafecaff89ce56990876a31551f212df960652bf`, 10541 B; diff-body SHA-256 `0e345dff5efdbf5433148a2797b525e75180cdc693d3fcdbf1e39ea38400d923`; library `libfile_67fa1a2860008191a9e4b97d5f1e09d6`. Drive `10D1ju8Fmex58U54I6NDHblBLDmXS7a99` deleted after verification. Apply event `391dc62784701390922867ecb52b6520c84c186b`, run `47687412900`, job `146202103793`, result `16004010670` ZIP SHA-256 `4b0555f6bde7887509c0ddc3a1d71105d41793e7b7a1d081869479e221372407`, log `16003199803` ZIP SHA-256 `8898faffe51e8f6061ae134273d39a6dc52e5f32ef4ffac9b2d96611cca7cffc`; both verified. Source `afb48d7c88e152a2576828a0f42a0c7470d80fe9`.
- Cleanup event `4bf9cd38dbbada84eea4ef5eff87e911f177914b`, run `47687772562`, job `146203211429`, cleanup commit `c8e6e910792002a0905d20db3e12174b400b26ab`; result `16002674088` ZIP SHA-256 `7783fa952b4508d8ddafda3ec3103676af21a18f57f2f3454af0b95cb339084e`, log `16003108215` ZIP SHA-256 `279174c67a512e4ccb37a12e2f803caf9a9690186de2f907662b224e08b473ac`; both verified. Snapshot trigger and cleanup manifest removed. No PR comments removed. Snapshot-to-cleanup comparison includes only frozen diff, dispatcher request and removed trigger. Durable workflows unchanged.
- Membership 1215, projected 1250 (35 prospective filters, not registered); TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. CA-4 runtime proof, CA-6b, relation-owner refusal, H and production V remain open.

### Compile verification

candidate=16003248949

Compile run [47687574341](https://github.com/akashskypatel/Directional/actions/runs/47687574341), job `146202604651`, mailbox success at 2026-12-06T18:53:34Z; event `a5548d2b58b5d0a482b54738e43fae8642cbbf19`, mailbox key `m6-cp3-cb-275-compile` on `workflow-mailbox`. Candidate `16003248949` (`cb275-shared-chart-graph-owner-result-47687574341`, 25685894 bytes), ZIP SHA-256 `65a694886461aacd7543473987ba3f62b9759861047470d82427c7a357e5af87`; log `16003802868` (3887 bytes), ZIP SHA-256 `880c655256d00997c948b0197961d19d2a1850f596999449ef47c92cd9f68125`; both verified. Artifacts expire 2026-12-13. Manifest SHA-256 `c9b134d9da485d229df2b8f14a13e697412a86ec77cd6c794df523ce83b32522`; all 23 checks pass, archive membership exactly manifest plus SHA256SUMS. Source archive SHA-256 `5e77cfe659ab8570512dbcb4c2503ac1a93bf8ee8368e2ce87e051ce6dc724f3`; Git archive comment matches the source, all 1589 regular files match verified snapshot, frozen diff and exact source dispatcher request. Five source-status files empty. One executable `directional_compiled_api_tests` (14827152 bytes, archived mode 100755, SHA-256 `b23e936dc11084caa7ec837af81123808dec3584397fe57a078f93efa93ed94b`) and two static libraries. Preflight/build exit 0, Release/static/PRE_TEST, GMP ON. Generated link command contains GMP and GMPXX; static ELF inspection confirms NEEDED `libgmpxx.so.4` and `libgmp.so.10`. Fixed compiler cache key, 256 MiB cap, hit 104/122 (85.25%), refresh ready. `runtimeExecution=false`. No local build or runtime.

### Procedural limitations

Some repository documents were read before the snapshot-mode gate. The external skill lookup returned 404; Library skills were read. Full start-checklist compliance and the cumulative tool ledger cannot be attested. The entry timestamp used the initial request time rather than the container clock; it is retained unchanged. The timer was started after initial reads and the cleanup inventory was written at cleanup initiation. The baseline documentation audit had 0 errors and one existing ORIENTATION size warning (25040 B vs 24000 B). No out-of-scope repair of that warning. These procedural gaps do not establish a product failure or invalidate the verified compile artifact.

## Recommendation

Only after formal closeout: `M6-CP3-TB-EXEC-234` on candidate `16003248949`, source `afb48d7c88e152a2576828a0f42a0c7470d80fe9`. Verify immutable package; preserve archived executable mode; provide GMP runtime libraries without repair or relink. Execute only the eleven frozen TSV rows, one fresh process per identity; eight inherited normalized logs and three new templates. STOP at a mismatch or >600 s per row; no rerun, rebuild, repair, full gate, source/test/fixture/selector mutation or promotion. Independent TB-REV-234 remains necessary. No runtime or production acceptance is claimed.
