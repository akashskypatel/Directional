# CB-239 — Region-draft determinism (2026-11-30 UTC)

## Situation

`M6-CP3-CB-239-P13-REGION-DRAFT-DETERMINISM` passes the compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB238_CB239_TB204_Sphere_Quality_Census_Exact_Manifest.md); [frozen diff](Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Exact.diff), SHA-256 `f2ba0c6f41ce12f0342abf4ee8b3e086bbd63d377f0a3b728e7509b96bd6a8c3`, 11,657 bytes, +239/−0, one path `tests/SurfaceCellsPhase10Tests.cpp`. Preimage `5ee06553b733f49258fd21ed6b1b7d63e28e63ce205d477c3d77ee6cd2ae2c9a`, postimage `0adc2d24ce87a0dd96e58381360ed662e6d28a791bb90c0f5a2e280a1b4789ef`. Forward/reverse application and whitespace checks passed. No adaptation. `SurfaceCellAuthorityContractCutover.RegionBoundariesAreRunStableAndSourceFaceRowPermutationInvariant` asserts fixed-input region ids and canonical boundaries in order, and canonical boundary multiset under source-row permutation. Permuted id order is a receipt measurement only.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46384690234`, job `141732054016`, artifact `15359329469`, source `41edc0de1def73ece12a83dd6db8cd7dd1723ac6`, ZIP `633a0012ab68a6856ee218b1510006e669f4ea6b3513ecda5db4f7c56cd12d7a`, 6024/6024 checks. |
| Apply | Run `46385185505`, job `141733809649`, event `2dc6950f40e636cd00ff059203b68bb3c82c975f`, receipt `15360392610` ZIP `3f263a433c1fb09f130ddcd3cf3d5c1f3bebd53f709435be1217a5acd6ff3d29`, log `15360770699` ZIP `c531b618ba030f7b25bffe157803a05bb80fa9683159dc2dae6f458a0ea552c1`. Transport `7eabf054e868fe189f4b32ef163d897542959dab22b638a988ceea2e33527716`, body `6deed9db4fa6b768b80238f210c6ed54261402f7735ca422e5050b35f121d591`. Apply/push and remote blob `9523d172bb4794d7285d115e7159b245875dcc1c` verified. One changed path. Owner-authorized Drive deletion succeeded. |
| Source | `86011e0db824c1a9646bfcfa154dff3fde466842`, exactly one test file, +239/−0. |
| Compile request | Commit `410007c3394136e272a3826c1860746626f50a3d`, request/mailbox `m6-cp3-cb239-compile`. |
| Compile | Run `46385796711`, job `141735956529`, mailbox success. Log `15360233493`, ZIP `bdbc96ad70cb60e17136c2f4513bc9103e2b409e06702defce083c17a78a602e`. |
| Candidate | Artifact `15360482361`, ZIP `b529693af05c92c1892297f3aae1ba7f463b9e82489d65c8b095b879e83c7259`, 48,363,400 bytes; 28/28 checks; manifest `f9316b5dc798e3007476ff96285e0efc364ba12867dddbee2e73b28b956481f3`; source archive `638abcde3ec15aa3de7344deb6bdcb7c2c6cea58bf33ea23e9d61ac53a3b073a`. 1341/1342 archived regular files match the locally patched snapshot; only dispatcher request differs. Both frozen test postimages verified; all archived frozen manifests and harness unchanged. |
| Cleanup | Run `46386259895`, receipt `15359429497`, ZIP `bba898306456e1551b5615c8520dd0757be38d118a6897a85b0c53d869e7951d`, commit `e7eb01837ddeca1b8071ae4f2cd3b0a5535958da`. Snapshot trigger removed; 0 PR comments deleted; runtimeExecution=false. |

Eight targets compiled. Preflight and build exit 0. Clean source status, GMP/GMPXX linkage and GMP ON verified. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-203R 1082/1082 (membership 1163); CP2 491/491; stable 67/17/50, debt1/deferred81. QC1/QC2, UU2/UU3 runtime and review pending. HH2 remains open; no tier decision, production or V5/CP3/497/D0/H4 promotion.

Initial direct authority reads preceded verified snapshot acquisition. Corrected to snapshot mode. Full start-checklist compliance and cumulative tool-call ledger are not independently attested. No policy, design, product, fixture, selector, harness or workflow change.

## Recommendation

Next `M6-CP3-TB-EXEC-204` only after formal closeout. Use immutable combined candidate `15360482361`; no rebuild. Follow the exact manifest: 1084-row gate `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`, harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81; membership 1165). All rows PASS; rows 1–1082 N1–N3-equal to TB203R `15352096042`; five receipts byte-identical; rows 1083 and 1084 receipts verbatim. Independent TB-REV-204 owns acceptance.
