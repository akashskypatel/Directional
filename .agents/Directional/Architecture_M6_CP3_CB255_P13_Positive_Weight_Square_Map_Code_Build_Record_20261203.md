# CB-255 — Positive-weight square map (2026-12-03 UTC)

## Situation

`M6-CP3-CB-255-P13-POSITIVE-WEIGHT-SQUARE-MAP` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Region_Lift_Validity_20261203.md), [adversarial review](Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md), [exact manifest](gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md). Frozen diff SHA-256 `d74a9b0f836f896b66e66a760f74187fa5e4e3b7bb84f2bc45083cd790f07420` (49,896 bytes; +570/−158). Four preimages and postimages match the manifest. Forward and reverse application, whitespace check and full-index diff equality PASS. No adaptation to the frozen diff.

The square map uses positive mean-value weights from exact source positions with GNU Multiple Precision (GMP) arithmetic. Degenerate source neighbourhoods have a typed refusal; boundary placement, breakpoints and the certificate are unchanged. The frozen row 1051 contract and row 1085 independent uniform-weight comparison are applied, and rows 1112–1114 compile. The geometric hypothesis, source-dependence check, counterfactual and permutation result are not measured. No validator, optimizer, pipeline, caller, option, gate or fixture changes.

| Path | Preimage blob | Postimage blob |
|---|---|---|
| `include/directional/geometry/RegionSquareMap.h` | `a01b9097592e26311037b62aa5c36abd92c57913` | `286b718ddce3d3cc86ba83fdd1f4296cbb79d274` |
| `src/geometry/RegionSquareMap.cpp` | `f44c76bc16c9d86601e6f6fb4893c95f532aa2cd` | `2e1ccb7493d27cd24818f62a301a881cec48c352` |
| `src/geometry/RegionQuadMeshChain.cpp` | `d88fd15176ba03bb62cc41f21a1bdcc7fc0fc2e6` | `8ee694606b940ef1a962d2749f5b5ffc550e707d` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `d5b97288256841cd9fc25498e6a2bf669e1e9c23` | `fc7b7b2250d5e38f5b5105e293842c1f87302bce` |

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `47025092444`, job `143976038245`, artifact `15680318226`, source `bf95e75d9312d65cf68c35f1706a9afe27ad6ff0`, ZIP `e806091a7d25acca6a9d44105c06b9b01c7b7d5c7fee15787eeffb3c560e4cb4`, archive `8407d7414819e3ffcbadbe0d7a83e7c0a293ba059cab68fccbd614a92ad322ea`, 6120/6120 checks. |
| Apply | Run `47025499518`, job `143977541446`, event `ad5fbaa46db6d03d3857941f6ce4bf440271c188`, receipt `15680913637` ZIP `4cf5690f486e6938bc4beef66bee408ef78efbfc6286745f4fa318b53301da3d`, log `15680814263` ZIP `e45e966257ddcada00d35c45950e65ffbba0c3202e6940751dc8b8ed19aaadc0`; transport `9c5f32637aad2fcd0cfc2e8add62f1fba391e5a5a1b5a4758c2739152f9c85a9`. Apply/push PASS; owner-side Drive deletion PASS. |
| Source | `31e71fdd6c23a3e7eda99b4821fdc83b18ab3101`; four authorized paths, 570 additions and 158 deletions, four remote postimage blobs match. |
| Compile | Event `d1a431ed7c8d1a340364c5a175bf26c72bcba332`, mailbox `m6-cp3-cb255-compile`, run `47025741039`, job `143978278534`, success; log `15681576463` ZIP `ec3d82757819705526648f9c174be14a1377ea3e78d7abe957e8cdac8a3418b7`. |
| Candidate | Artifact `15682165220`, ZIP `3e876aa3a306ab4d271ec0b4540b2334109df2acdb81105f9c702b074c1695a7`, 49,499,765 bytes, 28/28 checks and exact inventory. Manifest SHA-256 `6743f03849144163da51cc8446d997127509e1785e56edac6ff701a4e8b63243`; source archive `3db1ee670c5399c08492e1ceceb78c6df3c9a9b335893aff1b25ca7cc5adf569`. Archive PAX commit matches. All 1438 archived regular files match the patched snapshot (dispatcher request checked against the exact apply request). |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0; five clean source-status records; GMP ON, GMPXX and GMP link evidence, PRE_TEST discovery, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. All six executable modes verified. No runtime credit.

TB212 independently accepted 1109/1109 on the frozen gate only. TB213 STOP (1110/1111 PASS, row 1110 RED, OO4 remains open); TB209 STOP and historical CE4 RED retained. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. No production or CP3/497/D0/H4/V5 promotion. Owner Certified-vs-D1 pending.

Procedural miss: initial direct document inspection preceded snapshot materialization; frozen source checks and editing used the verified snapshot. Local Git initially rejected the extracted directory ownership; command-scoped safe.directory corrected this before successful verification. Full tool-call ledger is unavailable after context compaction.

## Recommendation

After formal closeout, `M6-CP3-TB-EXEC-214`: use immutable candidate `15682165220` and the exact manifest only. TSV SHA-256 `606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22` (1114 rows, membership 1195, 81 deferred); TB213 comparator result `15653730204`; N1/N2 only, row 1085 N1 only. All per-row expectations and STOP rules remain binding, including source-dependence and counterfactual falsifiers and the 600 s cost limit. No rebuild, relink, product, fixture, test, validator or gate edits. No successor work started.
