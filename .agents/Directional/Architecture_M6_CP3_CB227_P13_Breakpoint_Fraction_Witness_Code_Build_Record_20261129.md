# CB-227 — Scheduled breakpoint fraction witness (2026-11-29 UTC)

## Situation

`M6-CP3-CB-227-P13-BREAKPOINT-FRACTION-WITNESS` passes the compile-only gate. Root `STATUS` governs formal closeout. The authorized successor is `M6-CP3-TB-EXEC-199R`; it did not start in this turn.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB227_TB199R_Breakpoint_Fraction_Witness_Exact_Manifest.md), [TB-REV-199 adversarial review](Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md) MM1–MM4. [Frozen diff](Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Exact.diff): SHA-256 `1dd7af1a2d55305775982e8a46c7b008dcd81bd0355e46e3755697bc1a10a71c`, 6,058 bytes, +58/−19. Only `tests/SurfaceCellTracingDisplayTests.cpp` changed. Preimage `50388b549f2df3139f16dd87bf22efa05d47968178ba81e6be8afcb11c90b2ec`; postimage `383f2e3d21ddf8b3bfb96e550462be281c4236045e81d9da8450943a156162df`. Exact application, reverse-application and whitespace checks passed; GitHub comparison confirmed the one expected path. No adaptation.

Row 1033 keeps exact face-fraction equality and adds exact edge-parameter equality. Sphere requires positive face reach and an interior non-midpoint; genus_two requires zero face reach and positive edge reach. Every ordinal must resolve. These are test criteria, not new runtime results.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46220583789`, job `141214143360`, artifact `15293452755`, source `32de1b0f6525adacf609d28aefb8b1c7cfc2933f`, ZIP `fc7f9eaf566fca8ef43d2363545f0896181c76620e2ab49e8523e2b2dcfd3494`, source archive `6b6fa1a1d511da73be92ae1cafc985b70607f42ca3a4a32670b137c8690b217d`, 5956/5956 checks. |
| Application | [Run 46220823745](https://github.com/akashskypatel/Directional/actions/runs/46220823745), job `141214970599`, event `11adf2a77aba866eb8c77bec8afad81172d4e167`, result `15293304379` ZIP `54b2467ea7d423cfbce4c7087e5d2a79cfd2297a230d6ad3c953e73f0a986e67`. Transport `92d88123df1c3b7186542065168480f263544ce3ddf17085510bc14a0597f8a3`, body `092eba7e2eef8f6234d0e2e16030844ec5b375b950ceb813f236ce454e24b29f`; apply/push succeeded; owner-authorized Drive deletion succeeded. |
| Source | `884d644f29e2f1529b7e4f8b971835921f941b1f`. One test path, +58/−19. |
| Compile request | Commit `de9bac2e0548934f518b28eb81ad1546293c2e94`; request/mailbox `m6-cp3-cb227-compile`. |
| Compile | [Run 46221004574](https://github.com/akashskypatel/Directional/actions/runs/46221004574), job `141215585854`, mailbox success; log `15293633098` ZIP `505290506631e3c0b06e8aa27863782cce31feb41a7949389137b4e3116be224`. |
| Candidate | Artifact `15293702950`, 47493973 bytes, expiry `2026-12-06T03:36:43Z`; ZIP SHA-256 `e6cc10c88ed43f6476653d177c0ad999d1a92a4af85cf3673eabc32b8b2227f1`; SHA256SUMS 28/28, manifest `41b8fa5faf7fea434e0671f659ad173ce9d15fab299c445fd6f407b9df1ed33a`, source archive `8ce25cd12c8802c9a51ced553a966a7a103ee41e2dd6bcdee8645e27c4d09b76`. Test postimage, unchanged harness and gate manifest verified in source archive. |
| Cleanup | Run `46221098043`, receipt `15293602060`, ZIP `e61be0bdf9c8a544339b08b332b98e4190b109172c5a2915985aa1acec6d7b65`, commit `129665973605f068ccd347bbcbf2ab19336b5bae`; snapshot marker removed, runtimeExecution=false. |

Eight targets; build and preflight exit 0; empty source-status files; GMP/GMPXX linkage evidence. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. TB-REV-198 stays accepted for the pinned 1030/1030 gate (membership 1111). TB199 valid RED 1040/1041 (membership 1122). TB199-KK2 remains open until runtime and independent review. LL4, JJ4, O53/HH1/HH2, II5, GG3 and other carried obligations remain. No production or V5/CP3/497/D0/H4 promotion.

Documentation audit baseline: 0 errors, 1 existing orientation-size warning. No policy, design, fixture, selector, harness or workflow change. Initial navigation reads preceded the verified snapshot; timer started after initial retrieval; the complete start checklist and cumulative tool-call count are not independently attested. No runtime or successor work.

## Recommendation

Next `M6-CP3-TB-EXEC-199R` only. Artifact-only execution on candidate `15293702950`, source and executor `884d644f29e2f1529b7e4f8b971835921f941b1f`; unchanged 1041-row manifest `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`, membership 1122; rows 1–1030 N1–N3 equal to TB198 `15281799637`; other rows N1–N3 equal to TB199 `15290977872`; row 1033 PASS and only expected log change; row 1040 receipt identical. STOP on discrepancy, preserve exact evidence, no retry or repair. Then TB-REV-199R before composition.

Use the unchanged harness `.agents/Directional/tools/m6_cp3_targeted_artifact_harness.sh` SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; exact candidate ZIP, manifest and archive hashes above. The previous TB199 dispatch commit `37e99315f25ed4bd8fbdf9e7bb0d248cac3b1130` owns the executable request shape; replace only turn/request/mailbox/artifact identities and exact candidate source/package hashes. Use the same case manifest and membership ledger `.agents/Directional/gates/Architecture_M6_CP3_RP01_Off_Gate_Deferred_Ledger_v5.tsv` SHA-256 `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81 deferred). No rebuild, source/test/fixture/gate/harness changes or extra execution. Preserve full logs, identity ledger, resource records and immutable postflight. A sphere witness failure, edge-fraction mismatch, genus face-support reach, missing ordinal or unexpected carrier is a STOP; record fixture/span/ordinal/carrier. No acceptance before TB-REV-199R.
