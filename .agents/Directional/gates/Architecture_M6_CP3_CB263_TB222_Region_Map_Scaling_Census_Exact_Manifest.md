# M6-CP3-CB-263 / TB-EXEC-222 region map scaling census — exact manifest (2026-12-04 UTC)

Base `59e986734892ceb553806e752a822600076c83a3` (origin). The tests blob is equal at the local HEAD `2cce1448c`, which changes only `STATUS`.

## Files

| Item | Repo path | SHA-256 | Bytes |
|---|---|---|---|
| DEFN | `.agents/Directional/Architecture_M6_CP3_DEFN_P13_Region_Map_Scaling_Census_20261204.md` | `382807495b3b750e337ba0bad53815ac318b2abf56e954d1194bbdd537c70321` | 24351 |
| CB-263 diff | `.agents/Directional/Architecture_M6_CP3_CB263_P13_Region_Map_Scaling_Census_Exact.diff` | `536595594a5993275fbf3c9a7f061831e4940f6fa8e321679ccb03dd8f4f8f74` | 9449 |
| Slice TSV | `.agents/Directional/gates/Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Slice_Case_Manifest.tsv` | `54a050789aed4d1dea71a81ac3ce1342ce42fc63812408d92e2dfec36fe7d365` | 2563 |
| TB221 full TSV (rows 1–7 source) | `.agents/Directional/gates/Architecture_M6_CP3_CB262B_TB221_Region_Pair_Intersection_Full_Gate_Case_Manifest.tsv` | `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296` | — |
| TB221 result zip | artifact `15834833236` | `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca` | 2,308,044 |

## CB-263 blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes pre → post | +/− |
|---|---|---|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `8f91ad712ec9dbba3206037b7a84e7c23c0eb677` | `953cfcdfcd8e9c1aa3300aab008197d582465998` | `9967f3df9571fd111c7c3bc7019886fee30ae127b497c1b6fdc939c2bfd9fa0f` | `334f373d0b6a62fcf9d26d2f62326d9bea9fae16b038b6de6e10aedc72b3eae7` | 480,723 → 489,494 | +164/−0 |

No other path changes. The diff applies to the base, reverses cleanly, and passes `git diff --check`. Under clang and g++-16 `-fsyntax-only` (GMP) it has 0 errors, and the warning multisets equal the base. This is not compile evidence.

## Slice rows (TB-EXEC-222-MAP-SCALING-SLICE)

Comparison scope: N1 removes only the GoogleTest elapsed fields `(N ms)` and `(N ms total)`. N2 maps CRLF to LF. No N3 and no other normalization.

| Slice row | TB221 row | Test | TB221 raw bytes | TB221 raw SHA-256 | N1/N2-normalized SHA-256 |
|---|---|---|---|---|---|
| 1 | 1128 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | 700 | `dd9a2a40b009f2c500eeefbef2874348c589da585ef6a42d24e2e28b245744ef` | `ce3158b9239f23a7cd9e94e356c96e974443a9a6937301fc06d0578f6cbbe982` |
| 2 | 1129 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | 685 | `964738d29ad9bf0946dc1c47f178caa39e719c4601a959c12e2cdadd7b6517a4` | `85d7e38275058dcd7a5c138696e532e20d107baf7f13bac338cd5fae9d7db416` |
| 3 | 1130 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | 673 | `b360429d283e744d776a3df8fab4eed88b4bde296ca5e34e93fa66521b44dec7` | `8630a5adc9e99f8a41027368e50bb0bc61bc4afb157a54dd36f634a8da41afc2` |
| 4 | 1131 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | 670 | `c875e64c38d780a9f390236f4e9cfa0590765b0822a22e25f56dbff805c26291` | `d0ceba86414f9ec424e39eae1f79108ae9d043faea821f879d2e4f33a040e8df` |
| 5 | 1132 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | 676 | `9d82b8b0c32522d2bbe19ba56fa6f8a284109dae1bbec1b58f666c548c7ad6dc` | `90d233f5ecc7fd1eaf4f9cfbd308589f3ef94cfce9be7fd4bf3e2f11e33746cc` |
| 6 | 1133 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | 43548 | `aadbd6a54cf619cd980c0929545c4fc2bb03645c20419e640c9c8f6ba96b1cb1` | `43df8a0a046d3b796c54188ace8c3715b2b7c5b26d3eaa469597bb795171736f` |
| 7 | 1134 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | 42883 | `d3bc60b064554e06057d9e3ddb1fb0f29d300a086f8e475dd0c85e581542c3bc` | `3f22dfb95810fe0009dc68f021197908fec8a6883d2d2dc7e41a23c127971e53` |

Rows 8–13 have no TB221 baseline. The expected log for each is 13 lines: the 12 GoogleTest lines, equal under N1/N2 to any single-test PASS log with that filter, plus exactly this receipt line, after `[ RUN      ]`. The pessimistic time and margin come from DEFN D5.

| Slice row | Test | Receipt line (exact) | Pessimistic s | Margin to 600 s |
|---|---|---|---|---|
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | `RegionSquareMapScaling order=row side=4 freeVertices=9 triangles=32 work=398 maxNumeratorBits=339 maxDenominatorBits=340 minDenominatorBits=334 totalBits=12079` | 0.064 | 9379.5 |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | `RegionSquareMapScaling order=row side=6 freeVertices=25 triangles=72 work=2883 maxNumeratorBits=943 maxDenominatorBits=944 minDenominatorBits=935 totalBits=93943` | 1.278 | 469.5 |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | `RegionSquareMapScaling order=row side=9 freeVertices=64 triangles=162 work=23112 maxNumeratorBits=2401 maxDenominatorBits=2402 minDenominatorBits=2392 totalBits=613538` | 29.628 | 20.3 |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | `RegionSquareMapScaling order=hash side=4 freeVertices=9 triangles=32 work=434 maxNumeratorBits=339 maxDenominatorBits=340 minDenominatorBits=334 totalBits=12079` | 0.066 | 9085.0 |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | `RegionSquareMapScaling order=hash side=6 freeVertices=25 triangles=72 work=3416 maxNumeratorBits=943 maxDenominatorBits=944 minDenominatorBits=935 totalBits=93943` | 1.465 | 409.4 |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | `RegionSquareMapScaling order=hash side=9 freeVertices=64 triangles=162 work=27429 maxNumeratorBits=2401 maxDenominatorBits=2402 minDenominatorBits=2392 totalBits=613538` | 52.242 | 11.5 |

## Model evidence (scratch only, not for commit)

| File | SHA-256 |
|---|---|
| `map_model.py` | `0a9a48ecb31533d370fd1cbd85af1a0a6b1f45bb86dfb7b86011f47d41b9bb1e` |
| `charge.py` | `98024fa57fd14329326636f8a3b156c55bedb45aa8d7441b767a3057978c5d54` |
| `closed_form.py` | `9f0620a2ade849b7ecdbdb7061e633583552083ec26891d7d8c0826ad70715c0` |
| `refusal.py` | `8eee6fdf028849302dbd926d9a912e0227dda2244c1c9877c0bf767e1e25b5e2` |
| `refusal_s.py` | `7fcb90a4caf2aa3a432543e4090a160afff961a85cdb73eb8ad263b5573765a0` |
| `admit.py` | `5db3cca4def8fafcdaea63347cbad3bb4a67bbf7bf57ee66121a1e9838a33424` |
| `admit.json` | `de4a9b89d1a1c15e1f621d9474b443a9b55d9850010cfbe99cd65d6c982e36c8` |
| `n12.py` | `ae45acb6e8d97a9bd8ea2ef226766c3966d8d4c52ff6d5891c8260b832869314` |

`map_model.py` mirrors `map_region_to_unit_square` exactly, using gmpy2 rationals: the weights, rounding, elimination, back substitution, certificate and spend. It also computes the pessimistic limb cost of D5 (`pcost`). `admit.py` applies the D5 rate, overhead and 600 s cap. `charge.py` and `closed_form.py` give the charge closed form. `refusal*.py` give the refusing sizes. `n12.py` is the N1/N2 normalizer.

## Later-turn hashes

- TB-EXEC-222 consumes the slice TSV `54a050789aed4d1dea71a81ac3ce1342ce42fc63812408d92e2dfec36fe7d365` (13 rows) and the CB-263 commit, whose tests post-blob is `953cfcdfcd8e9c1aa3300aab008197d582465998`.
- TB-REV-222 applies DEFN D6 against the receipts above. Each receipt mismatch takes branch EXACT-SOLVE.
- Next full gate: register the 6 census tests (membership 1215 → 1221).
