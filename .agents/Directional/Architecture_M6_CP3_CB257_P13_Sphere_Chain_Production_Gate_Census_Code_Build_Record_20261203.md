# CB-257 — Sphere-chain production gate census (Code + Build)

## Situation

`M6-CP3-CB-257-P13-SPHERE-CHAIN-PRODUCTION-GATE-CENSUS` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Production_Gate_Census_20261203.md), [adversarial review](Architecture_M6_CP3_TB_REV_215_Adversarial_Review_20261203.md), [exact manifest](gates/Architecture_M6_CP3_CB257_TB216_Sphere_Chain_Production_Gate_Census_Exact_Manifest.md). Frozen diff SHA-256 `2bfa2c4855cea41f883639ccaa117537595da9da7bac3f4ebf6285c9a393782b` (12,083 bytes; +207/−0). `git apply --check`, application, whitespace check and full-index diff equality PASS. No adaptation. Only `tests/SurfaceCellTracingDisplayTests.cpp` changed; preimage `5a952a10d027fa915dfd9fec5cf31710769bf352`, postimage `56764b53df841b21cc3b7e993de8fc4fa5465218`, post SHA-256 `c25cdb591bdb93ca64be023bdd040dcf8fb96ce5142cc2b711a3843bcffac833`.

The new test `RegionQuadMeshChain.SphereChainMeshFinalSurfaceGateReceipt` calls the source-authoritative pre-optimizer gate on row 1110's sphere chain inputs and prints the 58 report fields, issue and rail records with the manifest's non-vacuity premises. No production, validator, optimizer, threshold, CMake, other test or fixture bytes changed. Values and route remain unmeasured.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `47090036418`, job `144196379341`, artifact `15709968449`, source `55d99e574e5079ac089e4906e1a7711b6860cbac`, ZIP `41d6797f87c7e180d34b862d7b0173f5c1c0c8dee736f5256886b2402181ed88`, archive `63c8a6017533a0e03c8eca1194755f3484076a49205318fa74c5acc460041795`, 6134/6134 checks. |
| Apply | Run `47090666136`, job `144198698739`, event `95abc6b4d4e239991b236290a23b0a890b6d19dc`, receipt `15711485651` ZIP `71c519725473a71c7289198477b0b6b76233b062bcb51da61d5c2f3c6c559878`, log `15709964103` ZIP `34548beb37a1e7355c3eb393445f32b8cf143d5ad7ba6e2123a3247679cf2efe`, transport `d34e6eff26ebf585063656889c75aff4a28d0f617bcbe6e2265ad03a4e3563b7`. Apply/push PASS; owner-side Drive trash PASS. |
| Source | `a834782e668e6a75ad8dd33903707d13b5854392`; one authorized path, 207 additions, no deletions; remote postimage matches. |
| Compile | Event `0b6bff00e652a637941d25faa222292ea4f9cee9`, mailbox `m6-cp3-cb257-compile`, run `47091113177`, job `144200244354`, success; log `15712215319` ZIP `8205b47220429152460ee5435fd7421ed1acb328f023efb3dcc4d535984af5f2`. |
| Candidate | Artifact `15711345525`, ZIP `ba3e8244d9d585a4784165dd9f14d7b300ebe3def997511d442bf63568a6b409`, 49,638,151 bytes, 28/28 checks and exact inventory. Manifest SHA-256 `e3e19f48f5d88b08c2bd6ba378bdfafa197ee46eb4570f0db3b9aa8ffbf56f95`; source archive `f8e77af44ce676c19c58d8aaa7c7601d82a24575ee8d796aed3c068b22f683b5`. Archive PAX commit matches. All 1452 archived regular files match the patched snapshot (dispatcher slot matches the exact apply request). |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0; 5 clean source-status records; GNU Multiple Precision (GMP) ON, GMPXX and GMP link evidence, PRE_TEST discovery, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. All six executable modes verified. No runtime credit.

TB-REV-215 accepts 1118/1118 for the frozen test gate and slice 1 only. Historical TB213 RED, TB209 STOP, CE4 RED retained. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. OO4/RR3, production threshold census, pair slices and scaling open. No production or CP3/497/D0/H4/V5 promotion. Owner Certified-vs-D1 pending.

Procedural miss: initial direct document inspection preceded snapshot materialization; all frozen source checks and editing used the verified snapshot. Full tool-call ledger unavailable after context compaction.

## Recommendation

After formal closeout, `M6-CP3-TB-EXEC-216`: use immutable candidate `15711345525` and the exact manifest only. TSV SHA-256 `62016608a4fb98423337aa7fd863d4b4ee41e7737ceb2a0955d51b88ebc3d10f` (1119 rows, membership 1200, 81 deferred); TB215 comparator result `15700898951` under N1/N2 only. All 1118 inherited logs must match; row 1119 must PASS with a complete receipt. Record, do not judge, its values. Premise or derivation failure is STOP; elapsed >600 s, exit 124 or job ends without verdict is cost STOP, no rerun. No rebuild, relink, source, fixture, test, validator or gate edits. TB-REV-216 owns CH3 route A/B/C. No successor work started.
