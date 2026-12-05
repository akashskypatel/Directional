# M6-CP3-CB-264 / TB-EXEC-223 region map bit-cost admission — exact manifest (2026-12-04 UTC)

Base: `78b0db5a1`, whose parent `3bda209d7` differs only in STATUS. Comparators: TB222 result `15855043626` (ZIP `0874e97921b1d641a8246a5cf409a31d57d29927c1fb18ae8e479b3730e47a63`) and TB221 result `15834833236` (ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`).

## Files

| Item | Repo path | SHA-256 | Bytes |
|---|---|---|---|
| DEFN | `.agents/Directional/Architecture_M6_CP3_DEFN_P13_Region_Map_Bit_Cost_Admission_20261204.md` | `c02df99d3a1e18440a1bd10effe6bab2d372f88e3554b14e9f015c148aa91c8d` | 20942 |
| CB-264 diff | `.agents/Directional/Architecture_M6_CP3_CB264_P13_Region_Map_Bit_Cost_Admission_Exact.diff` | `3372016327993e5fce8e06bb0258009a01f7befed3086d9c7deb56136f61f221` | 14189 |
| Slice TSV | `.agents/Directional/gates/Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Slice_Case_Manifest.tsv` | `9463082e7bd0563e9b69d9ea1342221d0b1446e0d6fbf5d27539658bba2b1b87` | 3011 |
| CB-263 slice TSV (rows 1–13, byte-equal prefix) | `.agents/Directional/gates/Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Slice_Case_Manifest.tsv` | `54a050789aed4d1dea71a81ac3ce1342ce42fc63812408d92e2dfec36fe7d365` | 2563 |

## CB-264 blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/RegionSquareMap.h` | `286b718ddce3d3cc86ba83fdd1f4296cbb79d274` | `fd5cc90f5a6212a432cf5088a1d5e5959c948a04` | `ee132e404c4241f64b2004189e78178214142dbf4e594faaad97dea4de70dca4` | `312fc8146cc83ebb62143d33992cd2670c234ee05873f1c0e534e7135d97d21b` | 5899 → 6475 | +12/−2 |
| `src/geometry/RegionSquareMap.cpp` | `2e1ccb7493d27cd24818f62a301a881cec48c352` | `63a40ff1b208187630ed821db93eee90f38c7aba` | `c24c0fce8ea8eba77c564dcdfdadd88b4f17f50bc696f4a265dc02baa229cd1a` | `cf880193c2cf85c923b508a8bef0a859f7d98bd76340b064b84fb10358032b6f` | 16174 → 19484 | +90/−19 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `953cfcdfcd8e9c1aa3300aab008197d582465998` | `2f2c46f5ba54acf072b63ce8b85bd7b353ebca4a` | `334f373d0b6a62fcf9d26d2f62326d9bea9fae16b038b6de6e10aedc72b3eae7` | `a9ea0f0a89c24eb567e4e258a8c0cdc51c3df532809f8e39f9a3c0829739cfc3` | 489494 → 491177 | +52/−13 |

No other path changes. The diff applies to the base and reverses cleanly. Under clang and g++-16 `-fsyntax-only` (GMP), both `RegionSquareMap.cpp` and the tests file have 0 errors, and their warning multisets equal the base. A negative control errors at the new helper. This is not compile evidence.

## Slice rows (TB-EXEC-223-MAP-BIT-COST-SLICE)

N1 removes only GoogleTest elapsed fields (`(N ms)`, `(N ms total)`). N2 maps CRLF to LF. No other normalization.

| Row | Test | Predicted relation | Comparator raw SHA-256 | Predicted N1/N2 SHA-256 |
|---|---|---|---|---|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | exact vs TB222 row 1 | `dd9a2a40b009f2c500eeefbef2874348c589da585ef6a42d24e2e28b245744ef` | `ce3158b9239f23a7cd9e94e356c96e974443a9a6937301fc06d0578f6cbbe982` |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | exact vs TB222 row 2 | `964738d29ad9bf0946dc1c47f178caa39e719c4601a959c12e2cdadd7b6517a4` | `85d7e38275058dcd7a5c138696e532e20d107baf7f13bac338cd5fae9d7db416` |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | exact vs TB222 row 3 | `b360429d283e744d776a3df8fab4eed88b4bde296ca5e34e93fa66521b44dec7` | `8630a5adc9e99f8a41027368e50bb0bc61bc4afb157a54dd36f634a8da41afc2` |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | exact vs TB222 row 4 | `c875e64c38d780a9f390236f4e9cfa0590765b0822a22e25f56dbff805c26291` | `d0ceba86414f9ec424e39eae1f79108ae9d043faea821f879d2e4f33a040e8df` |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | exact vs TB222 row 5 | `9d82b8b0c32522d2bbe19ba56fa6f8a284109dae1bbec1b58f666c548c7ad6dc` | `90d233f5ecc7fd1eaf4f9cfbd308589f3ef94cfce9be7fd4bf3e2f11e33746cc` |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | N1/N2 vs TB222 row 6 | `4aa3ac32ccb959055442899a1653db59a966dd46d7ba4476e125fb8661c315b5` | `43df8a0a046d3b796c54188ace8c3715b2b7c5b26d3eaa469597bb795171736f` |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | N1/N2 vs TB222 row 7 | `d7fb8bab3d22ed65e54bc2d3687873e81372985e05f4117d01588ef2f47fe0c5` | `3f22dfb95810fe0009dc68f021197908fec8a6883d2d2dc7e41a23c127971e53` |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | declared receipt change vs TB222 row 8: work=398 -> work=59690, rest N1/N2 | — | `5a9919f1ab8ec739615eac3cc2dbfa37f14ea9fd5d551eb6a4ea9e81dd3cb4c7` |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | declared receipt change vs TB222 row 9: work=2883 -> work=1674978, rest N1/N2 | — | `0c05b1d5514aaf76e78d83b93b8013b9b4297b9ae81ab28a83b66418d6fc6ae7` |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | declared receipt change vs TB222 row 10: work=23112 -> work=46418764, rest N1/N2 | — | `f153de242d5dfc376f81f9a3f03a9b90569442ea76f88c4e1f1c485a4cb54dfd` |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | declared receipt change vs TB222 row 11: work=434 -> work=64031, rest N1/N2 | — | `a5db957bbbc7861be12fc4cb82a6eebc2a0de07de7defea0897a29ad096c870f` |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | declared receipt change vs TB222 row 12: work=3416 -> work=2073330, rest N1/N2 | — | `393f79c52138f38dc4525c8f66b5c9e1962def3d3ac89b073ffa7930ac405963` |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | declared receipt change vs TB222 row 13: work=27429 -> work=90948797, rest N1/N2 | — | `f6c5d5810e4843056360bf17445e18a649ab76742308a9d3ecf4a6819c749ad3` |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | new: TB222 row 8 log, receipt line removed, test name substituted; N1/N2 | — | `421cca3e13ad892c122493eb5c9eb10aba5e5e8b218f2e0c03c2f28091343e46` |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | new: TB221 row 1042 log (same fixture accessors), test name substituted; N1/N2 | — | `0d2a2c00203c529a0b15c9944734f1634f0c7c6008c9df50e508db1e4728415b` |

### Census receipts after CB-264 (rows 8–13; exact; only `work=` differs from TB222)

```text
RegionSquareMapScaling order=row side=4 freeVertices=9 triangles=32 work=59690 maxNumeratorBits=339 maxDenominatorBits=340 minDenominatorBits=334 totalBits=12079
RegionSquareMapScaling order=row side=6 freeVertices=25 triangles=72 work=1674978 maxNumeratorBits=943 maxDenominatorBits=944 minDenominatorBits=935 totalBits=93943
RegionSquareMapScaling order=row side=9 freeVertices=64 triangles=162 work=46418764 maxNumeratorBits=2401 maxDenominatorBits=2402 minDenominatorBits=2392 totalBits=613538
RegionSquareMapScaling order=hash side=4 freeVertices=9 triangles=32 work=64031 maxNumeratorBits=339 maxDenominatorBits=340 minDenominatorBits=334 totalBits=12079
RegionSquareMapScaling order=hash side=6 freeVertices=25 triangles=72 work=2073330 maxNumeratorBits=943 maxDenominatorBits=944 minDenominatorBits=935 totalBits=93943
RegionSquareMapScaling order=hash side=9 freeVertices=64 triangles=162 work=90948797 maxNumeratorBits=2401 maxDenominatorBits=2402 minDenominatorBits=2392 totalBits=613538
```

### Pessimistic time (26 ns per charged unit, 10× the slowest measured side-9 rate)

| Row | Basis | Pessimistic | Margin to 600 s |
|---|---|---|---|
| 8 | 2 × 59690 units | 0.003 s | 193306× |
| 9 | 2 × 1674978 units | 0.087 s | 6889× |
| 10 | 2 × 46418764 units | 2.414 s | 249× |
| 11 | 2 × 64031 units | 0.003 s | 180201× |
| 12 | 2 × 2073330 units | 0.108 s | 5565× |
| 13 | 2 × 90948797 units | 4.729 s | 127× |
| 14 | < 2^30 units before refusal (the mirror refuses after 1,073,716,311 units) | 27.9 s | 21.5× |
| 15 | fixture ≤ 9.14 s (TB221 rows 1042–1046) + 8 × 2^27 units | 37.0 s | 16.2× |
| 6, 7 | inherited, unchanged code path; measured in TB222 | 46.23 s, 83.29 s (measured) | 13.0×, 7.2× (measured) |

## Mirror (scratch only, not for commit)

| File | SHA-256 |
|---|---|
| `map_model.py` | `0ccb5ccde02f29411972a6dda1291120e2cd93c6da5ed57867c89a30da33d336` |
| `calibrate.py` | `bde6388c85118f7a79b54e0da15861093c88ea3a0c1714af3c1360f6bdb78f5e` |
| `measured_tb222.txt` | `41bf9caa6bc31b9fc1d1661d63970269fe001030c5e0034c548e2192d261f3bd` |
| `census_new.json` | `a9856efc5fb2b9f217af70ecca2a75e8a360bb6b571e9c569daf24cc4d78ac6b` |
| `sphere_bound.py` | `af41a019a5e0489c388d535260fed1ca2bdc5b154e4fc95838551d4993b35ac6` |
| `sphere_regions.py` | `22b95d58a4a0996cefa1806906a04afdccf02af496c59f25e311364736e092de` |
| `predict_logs.py` | `fbd2a58005b5c8b6754ad2161e9cedb6b3973d81fa159fad025c5bd832da7776` |

Calibration: `calibrate.py` replays the six census rows with the HEAD count and asserts byte equality with the six TB222 measured receipts (`measured_tb222.txt`). All six match. The same replay produces the new charges.

## Later-turn hashes

- TB-EXEC-223 consumes the slice TSV `9463082e7bd0563e9b69d9ea1342221d0b1446e0d6fbf5d27539658bba2b1b87` (15 rows) and the CB-264 commit, whose post-blobs are listed above.
- TB-REV-223 judges the result against DEFN D6–D8 and the STOP list in the Recommendation.
- Next full gate: register the 6 census tests and the 2 new tests (membership 1215 → 1223).
