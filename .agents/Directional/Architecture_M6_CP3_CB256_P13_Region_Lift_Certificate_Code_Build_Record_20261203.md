# CB-256 — Region lift certificate (2026-12-03 UTC)

## Situation

`M6-CP3-CB-256-P13-REGION-LIFT-CERTIFICATE` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Region_Lift_Certificate_20261203.md), [adversarial review](Architecture_M6_CP3_TB_REV_214_Adversarial_Review_20261203.md), [exact manifest](gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Exact_Manifest.md). Frozen diff SHA-256 `fe4ba56f0221c17f1ef94f91481c069437baef0013f9c763d5ed782714adb9bc` (23,074 bytes; +314/−9). Five preimages and postimages match the manifest. Forward and reverse application, whitespace check and full-index diff equality PASS. No adaptation.

QuadSupports certifies each region's lifted quad corners on the emitted double positions with exact GMP signs. It rejects non-positive orientation and proper projected self-intersection with typed reasons and a quad index. One work step per quad; no new budget or allocation. The chain applies the certificate before locating the next region. Row 1103's classifier contract and rows 1115–1118 compile. H0 and the uniform-map invalid-lift witnesses are unmeasured. No pair-intersection slice, production caller, option, map weight, precision, validator, optimizer, pipeline or gate change.

| Path | Preimage blob | Postimage blob |
|---|---|---|
| `include/directional/geometry/RegionQuadMeshChain.h` | `ffb43a6516b26f4e1baa24b5348a134b213fa54b` | `852f8974384f89bc5d4db0876f6fc75bf5151957` |
| `include/directional/geometry/RegionQuadSupport.h` | `9fc791123dd2bc51849625696fcfe0badfa97b8b` | `175c54205e4d881e0adafb76aa00e2d2683600b4` |
| `src/geometry/RegionQuadMeshChain.cpp` | `8ee694606b940ef1a962d2749f5b5ffc550e707d` | `0c738709959ec290313e2e4f0d4a6a8f7c68f1fe` |
| `src/geometry/RegionQuadSupport.cpp` | `ac0b482fd30e1bc176389b42878fab857da9f482` | `611edf3b20203982f0b0e1a03b0e5f905e8ee75d` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `fc7b7b2250d5e38f5b5105e293842c1f87302bce` | `5a952a10d027fa915dfd9fec5cf31710769bf352` |

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `47055911352`, job `144079170755`, artifact `15694902460`, source `6590ecb0561c58526129f511567089a5fca3d250`, ZIP `90757e5d629ec75dc551fc2a5c487aaf11f28a1223ffb1371c18f0cdffbbae62`, archive `75ca9714c18825070b809e45b99d6c8a93a4fcaae30367dffb8c76e5e9abfb82`, 6127/6127 checks. |
| Apply | Run `47056443508`, job `144081121790`, event `451c8bb73d5aede91b7198a09eda1f1609a4bd20`, receipt `15695062804` ZIP `39c63e34bb895ba9d61d62713f1dc0c3dea6f8ef2f49ff2615be4322c2eaf763`, log `15695298612` ZIP `a58a8d5780c143eb41de659541c2f69ef5b32497b31a3bc0f57b034172b7d47e`, transport `779d72e04e57f2304f03c1d1b03ec8dea3712d29324cc60797bebab0c5bfc5e8`. Apply/push PASS; owner-side Drive deletion PASS. |
| Source | `4992a71ecd33fef9366286c4b4f8c35d55cd8fec`; five authorized paths, 314 additions, 9 deletions; five remote postimage blobs match. |
| Compile | Event `5cf61e6abc22aa217c7e27327c86ea9cf6abbba8`, mailbox `m6-cp3-cb256-compile`, run `47056856292`, job `144082461294`, success; log `15695641734` ZIP `7275f3233defd96b07c8a7e843e09852adab8254e9b2d5232f32b9bbfb795d24`. |
| Candidate | Artifact `15695477419`, ZIP `460d9fc84b9fb46cee6983b1180ceb90cbd3ad60d5ddb4ea98eef654ddfaec8b`, 49,575,077 bytes, 28/28 checks and exact inventory. Manifest SHA-256 `1c38a21808ccf013b501511351963a3011e97c1e9192d06ae265da0fc4752155`; source archive `5110c98ece80589bcc7e152380188c0ae9ed57360453a900268b74f0615f3e85`. Archive PAX commit matches. All 1445 archived regular files match the patched snapshot (dispatcher request checked against the exact apply request). |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0; 5 clean source-status records; GNU Multiple Precision (GMP) ON, GMPXX and GMP link evidence, PRE_TEST discovery, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. All six executable modes verified. No runtime credit.

TB-REV-214 accepts 1114/1114 for the frozen test gate on the CB-255 package only. Historical TB213 RED, TB209 STOP, CE4 RED and UU3 frozen-scope ruling retained. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. OO4 and production threshold census open. No production or CP3/497/D0/H4/V5 promotion. Owner Certified-vs-D1 pending.

Procedural miss: initial direct document inspection preceded snapshot materialization; all frozen source checks and editing used the verified snapshot. The snapshot run was obtained from the current authoritative mailbox; the observer was skipped. Full tool-call ledger unavailable after context compaction.

## Recommendation

After formal closeout, `M6-CP3-TB-EXEC-215`: use immutable candidate `15695477419` and the exact manifest only. TSV SHA-256 `af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6` (1118 rows, membership 1199, 81 deferred); TB214 comparator result `15686780617` under N1/N2 only. All 1114 inherited logs must match. A premise failure is STOP. H0 or 1116 (i)/(ii) RED falsifies the certificate hypothesis; non-lift reason, 1103/1117/1118 RED past premise or inherited byte difference is a derivation error. Elapsed >600 s, exit 124, or job ends without verdict is cost STOP, no rerun. No rebuild, relink, source, fixture, test, validator or gate edits. No successor work started.
