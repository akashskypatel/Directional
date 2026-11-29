# CB-228 — Region square map (2026-11-29 UTC)

## Situation

`M6-CP3-CB-228-P13-REGION-SQUARE-MAP` passes the compile-only gate. Root STATUS governs formal closeout. Authorized successor `M6-CP3-CB-229-P13-QUAD-VERTEX-SUPPORT` did not start in this turn.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md), [composition definition](Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md), RC1–RC4. [Frozen diff](Architecture_M6_CP3_CB228_P13_Region_Square_Map_Exact.diff): SHA-256 `0c48f470664afcee34b497463fd6c3aaf1557792bae2b4e8f8089878ccc1ea24`, 31,126 bytes, +672/−0. Four expected paths only; all preimages and postimages match the manifest. Exact application, reverse application and whitespace checks passed. No adaptation.

The isolated map uses exact rational arithmetic, an explicit work budget, strictly ordered square boundary positions and positive triangle image orientations. These are compiled contracts, not runtime evidence. Sphere only; no production caller.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46231451402`, job `141247992661`, artifact `15297174947`, source `2c117217e4958bda042b3b627aa6b4e09b651e59`, ZIP `3da278d6613b555d711d3419743f81b7b797b9214c040a57cc8f14f6b31a0568`, source archive `e69a7e927ef8f7080ed43a5d11ce9404c3d94e2ba163fdce874b1e13c6e7068d`, 5965/5965 checks. |
| Application | Run `46231717594`, job `141248856755`, event `b11c7778d4b7cc3669cd944ca17a208b8cba4ac4`, result `15298490716` ZIP `fc81bfd0dafef89dca44336d32d97c2852cf5dd8a2154d7b862bd20c2ad4920d`. Transport `ad0aaffc64b3d3a26b127de55ab28b294a925c2abab0c6a5f99b4b777e9bb3e2`, body `18a0e6c63142916be168da5c163a2e5c3e115c83183cd72a188269ea82893351`; apply/push passed; owner-authorized Drive deletion passed. |
| Source | `f1ae3e65102ea6fe295efb86cf9facd70a6face0`. Four paths, +672/−0. |
| Compile request | Commit `f9b917fc269117d89a761d208350d60363c86eb9`; request/mailbox `m6-cp3-cb228-compile`. |
| Compile | Run `46231854866`, job `141249278518`, mailbox success; log `15298650805` ZIP `b4a6b15d309fc8c4ac8296165f204c561f027b2dd0f7a7478aa9046436f0f403`. |
| Candidate | Artifact `15298471175`, 47,624,744 bytes, expiry `2026-12-06T06:06:26Z`; ZIP SHA-256 `66e4b97d0cba91e3f3470690f483646efaeefb95ea34d1d330c4af1eaf0a733f`; SHA256SUMS 28/28, manifest `febe347394a76432aa484ff28331e1c00d01a1c54b217dcc468e0fd17bfe758f`, source archive `2db9a0b5aed287d554fca774594dff77884d010641add6f332ff525ad26f54ef`. Four source postimages, unchanged harness, gate manifest and deferred ledger verified. |
| Cleanup | Run `46232086759`, receipt `15298262909` ZIP `084f27ffcfb7b2c853b2301d2d23a22b193095234baa4e61880379aea89b6f44`, commit `388c51d2891e211b273939e1bff0910c3c81695d`. Snapshot marker removed, runtimeExecution=false. Dispatcher slot retained. |

Eight targets; preflight and build exit 0; empty source-status files; GMP/GMPXX linkage evidence. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-199R remains 1041/1041 (membership 1122); CP2 491/491; stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. O53/HH1/HH2, II5, GG3 and other carried obligations remain.

Documentation audit: baseline 0 errors, one existing orientation-size warning. No policy, design, fixture, selector, harness or workflow change. Initial navigation reads preceded the verified snapshot; timer started after initial retrieval; the complete start checklist and cumulative tool-call count are not independently attested. No runtime or successor work.

## Recommendation

Next `M6-CP3-CB-229-P13-QUAD-VERTEX-SUPPORT` only, Code + Build. Use the exact manifest and frozen 31,607-byte diff SHA-256 `a8b2a7665d2bd7b69700163350249dcb1025fc00deb2f82547f488865bdff6f4`. Stop on hash, path, patch or compile mismatch; do not adapt. No production caller. After CB-229, TB-EXEC-200 uses its immutable package, unchanged harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, 1051-row manifest `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`, 81 deferred `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (membership 1132). Inherited 1041 rows N1–N3 equal to TB199R `15295435625`; ten new rows PASS; record receipts 1045 and 1050 verbatim. No test execution in CB-229.
