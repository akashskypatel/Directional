# CB-238 — Sphere quality census (2026-11-30 UTC)

## Situation

`M6-CP3-CB-238-P13-SPHERE-QUALITY-CENSUS` passes the compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB238_CB239_TB204_Sphere_Quality_Census_Exact_Manifest.md); [frozen diff](Architecture_M6_CP3_CB238_P13_Sphere_Quality_Census_Exact.diff), SHA-256 `80def0e243decf8469a17ab525058f8d8ddf77d603ef4f81e80020c0758e797b`, 11,256 bytes, +213/−0, one path `tests/SurfaceCellTracingDisplayTests.cpp`. Preimage `b583f60563b39663a4dd467622a4826e9103c1022741c62900e9a1630d6a1559`, postimage `da6d2e62b9a3c8b6098e381e45b2f8290549228b9b6d1fd50f0f5e6fa98348ca`; forward/reverse application and whitespace checks passed. No adaptation. The appended `AssembledQuadMeshGeometry.SphereQualityCensusNamesEveryHit` test uses the public validator for per-quad and non-adjacent face-pair checks, records predicate hits and origin regions, and checks that the census covers the whole-mesh validator findings. No tier or zero-count assertion.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46380967062`, job `141719834595`, artifact `15358208323`, source `78d294893ac185d4176e0d2df365a856796fe9fd`, ZIP `94767f53b811fd12103d9fd5523601f44cc7f229f386c22bfe32e85624b8a2eb`, 6023/6023 checks. |
| Apply | Run `46381507117`, job `141721714675`, event `1525eabd2f167e6b5907a94e5f4c8a47aaf8083e`, receipt `15358343661` ZIP `7143c50282627dead36cc308ef5c0b27656e2363dfb627d68fd7655d0b471427`, log `15358298811` ZIP `b14cd49a30c1b60a4ed1742d3ce37622dbe3cd30090d5daaa9a5ba48de143f54`. Transport `4cc5c4b923ec149cbe305a94769b6e24b80c01b7bd6700362b34722d6c4f7ce5`, body `5dc107af9a2b9faecbfe4bcabb49b1d5670501dd30b76cbb1d028a8abb5afc9d`. Apply/push and remote blob `dc449d4055578992e5d0bbf2316d6e952c3c8124` verified. One changed path. Owner-authorized Drive deletion succeeded. |
| Source | `3dc9bfd8f5b0a2d877a363ba7ea73147433d7fc1`, exactly one test file, +213/−0. |
| Compile request | Commit `697714bde8e4593e90531ca802ac32e9075003c0`, request/mailbox `m6-cp3-cb238-compile`. |
| Compile | Run `46382125463`, job `141723717609`, mailbox success. Log `15358084463`, ZIP `353b41b306951a660ef5b697518d2b3318d4bc4681160b6eaa8aa0dc4813f171`. |
| Candidate | Artifact `15359625318`, ZIP `32ed2db07a9e5b06d4de80d4fd26e293b1ec1a2c926ea478c4af86d91250d619`, 48,319,692 bytes; 28/28 checks; manifest `1a30c01abfa79d0465b442cd67b812dc6cbb0f2723f89bd28d00178e016ebab7`; source archive `2aa7c4bfdf6bde044da0f59d3b789393d7804aef4759b3bf9eedcfa1a62a44c7`. 1340/1341 archived regular files match the locally patched snapshot; only dispatcher request differs. Exact postimage verified; all frozen manifests and harness unchanged. |
| Cleanup | Run `46382177782`, receipt `15358902433`, ZIP `b4c64f82b61912ff9dda94e97233f4e03992eb86b13aaaf225f9926025f88494`, commit `86f6d566d109d29a941a69204a3082aab0a44165`. Snapshot trigger removed; zero PR comments deleted; runtimeExecution=false. |

Eight targets compiled. Preflight and build exit 0. Clean source status, GMP/GMPXX linkage and GMP ON verified. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-203R 1082/1082 (membership 1163); CP2 491/491; stable 67/17/50, debt1/deferred81. QC1/UU2 runtime and review pending. HH2 remains open; no tier decision, production or V5/CP3/497/D0/H4 promotion.

Initial direct authority reads preceded verified snapshot acquisition. Corrected to snapshot mode. Full start-checklist compliance and cumulative tool-call ledger are not independently attested. No policy, design, product, fixture, selector, harness or workflow change.

## Recommendation

Next `M6-CP3-CB-239-P13-REGION-DRAFT-DETERMINISM` only after formal closeout. Apply the exact CB-239 test-only diff on CB-238; compile the eight targets, no runtime. STOP on mismatch; do not adapt. TB-EXEC-204 then uses the combined package, 1084-row gate `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`, harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81; membership 1165). Rows 1–1082 N1–N3-equal to TB203R `15352096042`; five receipts byte-identical; rows 1083 and 1084 PASS and receipts verbatim. Independent TB-REV-204 owns acceptance.
