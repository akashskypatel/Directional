# CB-229 — Quad vertex support (2026-11-29 UTC)

## Situation

`M6-CP3-CB-229-P13-QUAD-VERTEX-SUPPORT` passes the compile-only gate. Root STATUS governs formal closeout. Authorized successor `M6-CP3-TB-EXEC-200` did not start in this turn.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md), [composition definition](Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md), RC1–RC4. [Frozen diff](Architecture_M6_CP3_CB229_P13_Quad_Vertex_Support_Exact.diff): SHA-256 `a8b2a7665d2bd7b69700163350249dcb1025fc00deb2f82547f488865bdff6f4`, 31,607 bytes, +627/−0. Four expected paths only. Preimages and postimages match. Exact application, reverse application and whitespace checks passed. No adaptation.

The isolated function locates each quad vertex in the exact square map and returns its canonical face-barycentric source point. NN2 requires exact boundary conformity; NN3 requires a unique source point across incident triangles. Missing or ambiguous locations, nonconforming boundaries, input mismatch and work-limit exhaustion have typed refusals. These are compiled contracts, not runtime evidence. Sphere only; no production caller.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46233203292`, job `141253455564`, artifact `15298384631`, source `83919b2109ff90a050cf2fe90181c9c556a2f586`, ZIP `9da2042f899da332da1fe2998334a2579c57e1482ae8b106b220dac90b4f6ba3`, source archive `cf50eea3b0acaf6aa08816303d94d8ae2fd70925d6254d772f7dea708903a946`, 5968/5968 checks. |
| Application | Run `46233473108`, job `141254331272`, event `b3295aa82bae08a53218edfedaca744d6013f8d6`, result `15299400687` ZIP `5aeac9e8cf670bd6562ae6c8696eca6e9605333f0eee0d860acd5fd4fd984358`. Transport `1f76b8efb06c2ec3bfd928ce32bd7172d344443e8118de0a63a9e3db08c9310e`, body `d1ec2eaf255f047c3c0e00242ebd2b5ef9d70ef512a1d2a8497d1b94fc661a69`; apply/push passed; owner-authorized Drive deletion passed. |
| Source | `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d`. Four paths, +627/−0. |
| Compile request | Commit `4b3f0b13c6e98ad10dac3f3c1348689586f5d232`; request/mailbox `m6-cp3-cb229-compile`. |
| Compile | Run `46233725609`, job `141255143293`, mailbox success; log `15298608553` ZIP `fb1a30f3dbcc0c8d344a86ff5159d0b69d1237d4e796b221b3fdf84a67ea6c87`. |
| Candidate | Artifact `15299291615`, 47689647 bytes, expiry `2026-12-06T06:31:45Z`; ZIP SHA-256 `a956dd43149559677fb6bbb93a3cdbad6345ce8ece9bc1680fcdfe78058c9d2e`; SHA256SUMS 28/28, manifest `a38d27dbec8f5fbd8b7d7e0f6c2771e51047af8f9090191722aae0a9f3d62642`, source archive `98aa99fd9154df26de90fcef98a033709b2e7e31b8f022d8a91dc21303194d5c`. Four source postimages, unchanged harness, gate manifest and deferred ledger verified. |
| Cleanup | Run `46234016535`, receipt `15299425620` ZIP `7754808e9147a06b72fe5888d0215de8ae10134f0e39061437eb87ef81fc102a`, commit `5b886b62a08b8a656f32c5cfb0d5102e7695c900`. Snapshot marker removed, runtimeExecution=false. Dispatcher slot retained. |

Eight targets; preflight and build exit 0; empty source-status files; GMP/GMPXX linkage evidence. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-199R remains 1041/1041 (membership 1122); CP2 491/491; stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. O53/HH1/HH2, II5, GG3 and other carried obligations remain.

Documentation audit: baseline 0 errors, one existing orientation-size warning. No policy, design, fixture, selector, harness or workflow change. Initial handoff read preceded the verified snapshot; timer started after initial retrieval; the external turn-based skill lookup returned 404; complete start checklist and cumulative tool-call count are not independently attested. No runtime or successor work.

## Recommendation

Next `M6-CP3-TB-EXEC-200` only, Test + Benchmark. Use the immutable candidate above, unchanged harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, 1051-row manifest `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`, 81 deferred `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (membership 1132). Inherited 1041 rows N1–N3 equal to TB199R `15295435625`; ten new rows PASS; record receipts 1045 and 1050 verbatim. Stop on manifest falsifiers. No source, test, fixture, selector, harness or workflow changes. No rebuild. Independent review follows.
