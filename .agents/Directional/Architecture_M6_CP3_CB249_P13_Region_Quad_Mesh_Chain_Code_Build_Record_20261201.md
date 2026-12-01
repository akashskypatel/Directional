# CB-249 — region quad mesh chain (2026-12-01 UTC)

## Situation

`M6-CP3-CB-249-P13-REGION-QUAD-MESH-CHAIN` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_20261201.md) SR2 and [exact manifest](gates/Architecture_M6_CP3_CB248_CB249_TB209_Summed_Resource_Admission_Exact_Manifest.md). Frozen diff SHA-256 `2acdd1f4d0e7adfae06ad9c0fb729fff084ed2c7550a8e5516f59c2895887903`, 20,101 B, +392/−0. The three CB-248 postimages and all manifest preimages match the verified source snapshot. Forward/reverse apply and whitespace checks passed. All four postimages match locally, remotely and in the candidate archive.

`build_region_quad_mesh` composes the region operations and admits the fragment, triangulation and aggregate stages before their allocation. The two frozen chain witnesses (1097/1098) compiled but did not run. No pipeline caller, tier decision, resource-budget increase or production claim.

## Assessment

| Path | Full Git postimage | SHA-256 |
|---|---|---|
| `CMakeLists.txt` | `4d0f10a92c370bc959634021cdbaa5d56d9fcd23` | `1ded2be72609ffaa7336af8039d87be44fcea47f9c6fb60efaf6c8e808d1f19d` |
| `include/directional/geometry/RegionQuadMeshChain.h` | `1f536152f0c64d57aca7c3e56dc4d1b6757006ad` | `57a0239b040f9584c59fa8aaa62a177b4a95888746c708774e760d066e0a3cc4` |
| `src/geometry/RegionQuadMeshChain.cpp` | `315a21350f8a2b8cf961cdbbefdd972b826f2852` | `4c9f0307a1db338290e1111478676e433d51e6172493fbd8d63cb26635da5ecb` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `0516e2acb1481ebda5e42c74e3a46707670a8836` | `ef6cb59d413dac6ed930235bbfd259e2fca96819a4b4e4c706c0bb7dd596da9b` |

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46657185124`, job `142676791462`, artifact `15492791209`, source `521d4028bdc1dffd096bc61cf6665bae2434db51`, ZIP `db7ce9170b35b55f305bb7df5026643070bd494bcd3aa220ae0f9f50a40856d7`, 6074/6074 checks. |
| Apply | Run `46657864604`, job `142679488529`, event `9737f9c6ed5e7f2cb9c043e850e61076e60d0e5b`, receipt `15492409732` ZIP `b2684a677a307475cd028251be6b84c8853f131751ac606917706be95c53237f`, log `15491809978` ZIP `bff3177a5e457f4e0e726e719416e2f65936cc9cd9d0330b5e322cf11d8d56ee`. Transport `c5e244565d42f040404046b0e2102ee8e8c227273d9495e2aca3a7b986338ee6`, body `03f116bff4d3eda1278555e3194274b3faf96712a699fac81060b9d4039ada89`. Apply/push and owner-side Drive retirement passed. |
| Source | `550f4b533fed55f6440ab89c538f627e14d115f6`; commit API confirms only four authorized source/test paths. |
| Compile | Event `68e186b65c49ac3bc8f574b833cde688c22a1d66`, mailbox `m6-cp3-cb249-compile`, run `46658520311`, job `142681809117`, job success; log `15492862515` ZIP `4e13470fdefe53bdc6b9d48a1f8bfa5443474030fa7f597978b3dc181531ea3b`. |
| Candidate | Artifact `15492822742`, ZIP `ac3961a5427be8398622746390bf36cd8678708587d5db9c2e07e8df323001e0`, 48942800 bytes, 28/28 checks. Manifest SHA-256 `13ce9e7f921a57d98d1e757c9a1235783527952f7678df6b90286a6ccc30db86`; source archive `63e754a20ca75fb4890159b9516a1e7bad505c0b7e433c4a7e32612ef13d7d9b`. Archive PAX commit matches. All 1394 archived regular files match the locally patched snapshot except the dispatcher request; all four source SHA-256 postimages match. |
| Cleanup | Run `46658604594`, job `142681922970`, event `1aa13a85ea0f7afd93a0555e5d821c7a14d7090d`, receipt `15492513868` ZIP `3e9d79259a517541df7af314132d7ab76e35145a7964027680c5647bd071b3ad`, commit `2f520a2547d460999dc33653b5f03d3cdfcb2a2f`. Snapshot trigger and cleanup manifest removed. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0. All five source-status records empty. GMP ON with GMPXX and GMP link evidence, discovery PRE_TEST, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran.

TB209 frozen TSV SHA-256 `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`, 1098 rows, membership 1179 (81 deferred), pending. CP2 491/491; last strict predecessor TB-REV-207 1091/1091; TB208R replay 1093/1093 only; historical CE4 RED. Scoped UU3 closure unchanged. Stable 67/17/50, debt1/deferred81 unchanged. No production or V5/CP3/497/D0/H4 promotion.

Procedure: initial handoff and policy reads preceded snapshot materialization; the entry beacon was the first repository mutation. The complete start-checklist and cumulative tool-call ledger are not independently attested. A request draft syntax error did not mutate the repository; the corrected request succeeded. No other code, tests, fixtures, selectors, harnesses or workflows changed.

## Recommendation

Close CB-249 after durable publication. Next `M6-CP3-TB-EXEC-209`: immutable package only, under the exact manifest. Do not start it in this turn. Owner Certified-vs-D1 decision stays pending.
