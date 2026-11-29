# TB-EXEC-199R — scheduled breakpoint fraction witness (artifact-only execution)

## Situation

2026-11-29 UTC. 1041/1041 PASS; membership 1122 (81 deferred). All 1030 inherited rows match TB198 (778 exact, 252 N1); ten unchanged new rows match TB199 (one exact, nine N1); row1033 PASS with unchanged diagnostic body; row1040 eight-region receipt identical. Run `46222669019`, result `15295435625`, ZIP `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba`, 2090/2090 checks. TB199-KK2 correction passes execution; independent review pending. Last accepted TB-REV-198 1030/1030; CP2 491/491; stable 67/17/50, debt1/deferred81. No production, V5 or CP3/497/D0/H4 promotion. This report supersedes the execution-pending record. No successor work started.

## Background

Authority: [CB-227 record](Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Code_Build_Record_20261129.md), [exact manifest](gates/Architecture_M6_CP3_CB227_TB199R_Breakpoint_Fraction_Witness_Exact_Manifest.md), [MM1–MM4](Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md). CB-227 changes only the row1033 test. The prior session verified all 28 candidate package checks before dispatch. Candidate `15293702950`, compile run `46221004574`, source and executor `884d644f29e2f1529b7e4f8b971835921f941b1f`.

| Immutable evidence | SHA-256 |
|---|---|
| Candidate ZIP | `e6cc10c88ed43f6476653d177c0ad999d1a92a4af85cf3673eabc32b8b2227f1` |
| Candidate root manifest | `41b8fa5faf7fea434e0671f659ad173ce9d15fab299c445fd6f407b9df1ed33a` |
| Candidate source archive | `8ce25cd12c8802c9a51ced553a966a7a103ee41e2dd6bcdee8645e27c4d09b76` |
| 1041-row manifest | `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24` |
| Deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Dispatch request | `afd36e1a6ad09bff909a02df9e0c20bc4c4522a2c418bee25849e12da90f8fc1` |

Dispatch `e6cad37177f1cfdfb29dc9732729af9304ef6015`, mailbox `m6-cp3-tb199r-exec` on `workflow-mailbox`. [Run 46222669019](https://github.com/akashskypatel/Directional/actions/runs/46222669019), attempt 1, runtime job `141220793293`, successful terminal receipt at 04:18:32Z. Both validators and parser passed; compile, drive apply and no-op skipped. No duplicate dispatch on resumption.

## Assessment

| Archive | ID | ZIP SHA-256 | Internal checksum checks |
|---|---|---|---|
| TB198 | `15281799637` | `a497c365b5226193430667935389897a957a29234fdeda1d0f26871921061620` | 2068/2068 |
| TB199 | `15290977872` | `a496b4c3db0b6980ac8a11c398ed535ccbc1a2af453d15337808eb4fd663095d` | 2090/2090 |
| TB199R | `15295435625` | `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba` | 2090/2090 |
| Harness log | `15294314743` | `c5d3055388addbc1da3f8ee3db66c97dee561c391937b0ef7f5f87903b958885` | ZIP verified |

Result SHA256SUMS `7f11d074f61ca2bdca0d21bbed37514063e8147c4919c36931f35d996d17481c`; ledger `158c62857eb5d6299e1145bc6d95e8fabfe1a51f78f25004de72fd875155ba70`; membership `a9f519ba5aa09d6d161f88fbad63254ed6a921093c65f9c313763c45dd503d95` (identical to TB199); execution boundary `72d926afe723ea85524a4af0e22eaa09657fb53a612ab31dcac8fb867c81a60b`. Wrapper log artifact `15295555308`, mailbox digest `19f3c9fd958f73687eae230e74126e367fdd10306055dcc3ae4879480a810ea0` (metadata, not separately downloaded).

All 1041 planned rows executed once with the exact filter, one pass and exit 0. No missing, duplicate, skipped, unexpected, red or abnormal result; postflight true. Five packaged binaries; compile, configure, relink and benchmark false. No product, test, fixture, selector, harness, build or workflow change during execution.

| Comparison | Exact | N1 | N2 | N3 | Unexplained |
|---|---:|---:|---:|---:|---:|
| Calibration: TB198 to TB199, 1–1030 | 584 | 442 | 0 | 4 | 0 |
| TB198 to TB199R, 1–1030 | 778 | 252 | 0 | 0 | 0 |
| TB199 to TB199R, 1031–1041 excluding 1033 | 1 | 9 | 0 | 0 | 0 |

N1 removes GoogleTest time values only; N2 normalizes CRLF; N3 compares only the complete region-support-projection diagnostic multiset (including multiplicity) and preserves the order of the remainder. Calibration reproduces historical N3 rows 164, 172, 174, 176. All unchanged non-hash ledger fields agree. The corrected row1033 is `BreakpointSourcePoint.EveryFacePieceBreakpointIsItsScheduledFraction`. Old raw SHA `bd868ccf4da13108c4e6fa6cb89eb1dcfab45d83c25684a8a6db6ad8dde63431`; new `455dca4c10d2b0117db85d547a1638866547ddf18ea8be26e21141a7984df719`. Diagnostic body is byte-equal; only the expected old assertion failure and test-result summaries differ. The test checks every scheduled ordinal, valid resolved carrier, exact face fraction and exact edge parameter. Sphere has positive face reach and positive non-midpoint interior reach; genus_two has zero face reach and positive edge reach. Both have positive total reach. Numeric counts are not printed; these are assertion outcomes, not measured counts. Negative warp control row1034 and all five triangulation guards pass unchanged.

Row1040: exact eight-record receipt, SHA-256 `ec4bb90c7ebfde2b660b4d3e4aae6b24cd9fdf7ed9ad8a75eebbfefc43e85148` (LF separators, no final LF):

```text
SphereRegionFillTriangulation region=0 built=1 triangles=194 vertices=178 interiorVertices=18 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:12
SphereRegionFillTriangulation region=1 built=1 triangles=200 vertices=181 interiorVertices=21 midpointSplits=12 boundaryEndedInteriorEdges=sameSide:0,differentSides:25
SphereRegionFillTriangulation region=2 built=1 triangles=84 vertices=83 interiorVertices=3 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:18
SphereRegionFillTriangulation region=3 built=1 triangles=188 vertices=175 interiorVertices=15 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:9
SphereRegionFillTriangulation region=4 built=1 triangles=84 vertices=83 interiorVertices=3 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:4
SphereRegionFillTriangulation region=5 built=1 triangles=194 vertices=178 interiorVertices=18 midpointSplits=3 boundaryEndedInteriorEdges=sameSide:0,differentSides:12
SphereRegionFillTriangulation region=6 built=1 triangles=194 vertices=178 interiorVertices=18 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:9
SphereRegionFillTriangulation region=7 built=1 triangles=198 vertices=180 interiorVertices=20 midpointSplits=11 boundaryEndedInteriorEdges=sameSide:0,differentSides:27
```

Summed per-row wall time 1157.25 s; peak reported per-row resident memory 91320 KiB (row899). Historical TB198 1077.14 s / 91172 KiB and TB199 1779.67 s / 91200 KiB. Not a controlled performance comparison; no performance claim.

## Recommendation

Independent `M6-CP3-TB-REV-199R` must re-verify exact artifact authority, all 1041 rows, carrier and ordinal census assertions, negative controls, the sole authorized row1033 result difference and row1040 receipt. Close TB199-KK2 only if independent review accepts. Do not start composition before that decision; sphere only when authorized. Preserve all existing production prohibitions, O53/HH1/HH2, LL4/JJ4, B1/B2 and remaining obligations. The previous accepted gate and stable counts stay unchanged. PR #8 remains draft/open. No successor work performed.
