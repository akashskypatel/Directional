# M6-CP3-CB-266 / TB-EXEC-225 region support location work — exact manifest (2026-12-04 UTC)

Base: `9fef0b8ba`, STATUS-only successor of `1337d5a6c`. Comparator: TB224 result `15892879673` (ZIP `ff90057317ced3e8e89aa9bc3852e7ce614f0567907fc12b14d1bff4a2d77aab`).

## Files

| Item | Path | SHA-256 | Bytes |
|---|---|---|---|
| DEFN | `.agents/Directional/Architecture_M6_CP3_DEFN_P13_Region_Support_Location_Work_20261204.md` | `e716931de9948360f56f2c0790650a8293dfe9906f99d52c8e300968bb9a3692` | 9309 |
| CB-266 diff | `.agents/Directional/Architecture_M6_CP3_CB266_P13_Region_Support_Location_Work_Exact.diff` | `89a9a48ffcd1553585a0c7e53a66face455d268f8a59263dd26fa7a606eab0b5` | 8557 |
| Slice TSV | `.agents/Directional/gates/Architecture_M6_CP3_CB266_TB225_Region_Support_Location_Work_Slice_Case_Manifest.tsv` | `214863dc09c57b8d3f3cdfb90de212ea7b5ae99501fe9b737580b05078950e5e` | 4885 |
| CB-265 slice TSV (rows 1–23, byte-equal prefix) | `.agents/Directional/gates/Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Slice_Case_Manifest.tsv` | `115f0b8d9a5e94342955447b30aa032ceaf0643ff9fc63e18975a5036f1166c7` | 4483 |

## CB-266 blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/RegionQuadSupport.h` | `175c54205e4d881e0adafb76aa00e2d2683600b4` | `5e2e4a2220fd98b9330f2fea75d2dd1eb6211baf` | `ad3d6030dee86e9b8a28a04dc703e8946ac329d138e49e909bb909b47c6ada55` | `70b6c5261ca637dd2f5ada9a78c49dccfe401f5fef88155567ce0615a7afbe4c` | 7564 → 7709 | +3/−1 |
| `src/geometry/RegionQuadSupport.cpp` | `611edf3b20203982f0b0e1a03b0e5f905e8ee75d` | `6a4fee34f9a07462b2e884c8fd91918938fe0848` | `ecb4c42a4845279a3d9973ff5f0eed8179e3811427409b7c2b9cebc1844defb5` | `d9c193a5c33078b3fda5dc3000a68690a63f534f5f8a919c8847fe0ffedb54e3` | 16997 → 17924 | +21/−2 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `a021aed5fe5ae087515cbd857c5063c87e4609d5` | `2a1f424cbf3329838b8dab68e07ea6b240a3c83f` | `dda21bc1fcfae1e4f433716e0c697df05600dfa9bd7b81b43060b068e5d4126e` | `ef3c162fc3a2f0db3ba1db5bf9cc6a47f025b06e39626af8a2a275c206bd540b` | 508494 → 512517 | +84/−0 |

No other path changes. The diff applies to the base and reverses cleanly (second worktree). Under clang and g++-16 `-fsyntax-only` (GMP), both changed .cpp files have 0 errors and warning multisets equal to the base; a negative control errors. This is not compile evidence. Added lines are ≤ 100 columns and carry no plan identifiers.

## Slice rows (TB-EXEC-225-SUPPORT-LOCATION-SLICE)

The normalizer is TB224's: CRLF → LF, `(N ms)` → `(ms)` on OK lines, `(N ms total)` → `(ms total)`. No other normalization.

| Row | Test | Predicted relation | Comparator raw SHA-256 | Predicted normalized SHA-256 |
|---|---|---|---|---|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | normalized-equal to TB224 row 1 | `dd9a2a40b009f2c500eeefbef2874348c589da585ef6a42d24e2e28b245744ef` | `ce3158b9239f23a7cd9e94e356c96e974443a9a6937301fc06d0578f6cbbe982` |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | normalized-equal to TB224 row 2 | `964738d29ad9bf0946dc1c47f178caa39e719c4601a959c12e2cdadd7b6517a4` | `85d7e38275058dcd7a5c138696e532e20d107baf7f13bac338cd5fae9d7db416` |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | normalized-equal to TB224 row 3 | `b360429d283e744d776a3df8fab4eed88b4bde296ca5e34e93fa66521b44dec7` | `8630a5adc9e99f8a41027368e50bb0bc61bc4afb157a54dd36f634a8da41afc2` |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | normalized-equal to TB224 row 4 | `c875e64c38d780a9f390236f4e9cfa0590765b0822a22e25f56dbff805c26291` | `d0ceba86414f9ec424e39eae1f79108ae9d043faea821f879d2e4f33a040e8df` |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | normalized-equal to TB224 row 5 | `9d82b8b0c32522d2bbe19ba56fa6f8a284109dae1bbec1b58f666c548c7ad6dc` | `90d233f5ecc7fd1eaf4f9cfbd308589f3ef94cfce9be7fd4bf3e2f11e33746cc` |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | normalized-equal to TB224 row 6 | `b376d70c6161a18d179b6239b93a84377d699aa857c4a53905bf6005aec15004` | `43df8a0a046d3b796c54188ace8c3715b2b7c5b26d3eaa469597bb795171736f` |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | normalized-equal to TB224 row 7 | `2ab1a8d43a7eacf0d01d5e79f0d1079af1377d271b25f6477c62bf3a0535524a` | `3f22dfb95810fe0009dc68f021197908fec8a6883d2d2dc7e41a23c127971e53` |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | normalized-equal to TB224 row 8 | `6838510fd29a990d8440d223feeafe797fd479ad6876993274797a0032fd66ea` | `5a9919f1ab8ec739615eac3cc2dbfa37f14ea9fd5d551eb6a4ea9e81dd3cb4c7` |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | normalized-equal to TB224 row 9 | `3ec5fc8916ffd2b24692793e0b75756624572bd994e7e1c7906c028da1e13f88` | `0c05b1d5514aaf76e78d83b93b8013b9b4297b9ae81ab28a83b66418d6fc6ae7` |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | normalized-equal to TB224 row 10 | `744783becf39c2566e7c64a4a5267983f498b4fb18d98eb5c32f9935f8a32282` | `f153de242d5dfc376f81f9a3f03a9b90569442ea76f88c4e1f1c485a4cb54dfd` |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | normalized-equal to TB224 row 11 | `5ca7ada78891d41e9469eff83258edd09ede7207091f2ef89e00290249deab3b` | `a5db957bbbc7861be12fc4cb82a6eebc2a0de07de7defea0897a29ad096c870f` |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | normalized-equal to TB224 row 12 | `09be923c8f0fa15f0cbdd4d27fd270df64e150cd55d17cd4f02d48d7dee54ba4` | `393f79c52138f38dc4525c8f66b5c9e1962def3d3ac89b073ffa7930ac405963` |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | normalized-equal to TB224 row 13 | `b050cb866cb924bd6c3a1128423088a873333ee9ce3ff1d7bc7edb558a39f268` | `f6c5d5810e4843056360bf17445e18a649ab76742308a9d3ecf4a6819c749ad3` |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | normalized-equal to TB224 row 14 | `e22b1a06f404f9240c49dd6d8682f2f5f1742b47007655f2c41a4409dcaa18fd` | `421cca3e13ad892c122493eb5c9eb10aba5e5e8b218f2e0c03c2f28091343e46` |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | normalized-equal to TB224 row 15 | `fd389c73dcf04e16bacd7f024095bf05038e7fa225433d3e29a3b4d9727cf876` | `0d2a2c00203c529a0b15c9944734f1634f0c7c6008c9df50e508db1e4728415b` |
| 16 | `RegionQuadSupportCharge.SphereRegion0IsPublished` | normalized-equal to TB224 row 16 | `5bb8c9ddf53f867755169f2062c6dc56d609c02597488d3e31dbd0f4729d5851` | `c3a751fe17cfe5faccc3c85ff5b76379eac8afdb1e1d604adc0060116f4d1311` |
| 17 | `RegionQuadSupportCharge.SphereRegion1IsPublished` | normalized-equal to TB224 row 17 | `8323ad5fd4720a105d42c44a29d2aa03bc86372592015557c7a98b5fd4a1c130` | `e4f96c24382920c84d58d3ec95e7940bc2056706e247fd30866e274ac47893fb` |
| 18 | `RegionQuadSupportCharge.SphereRegion2IsPublished` | normalized-equal to TB224 row 18 | `0790dc408ba0da8e9bc6c175c9c5a2ab2f725e0d7fd283f6490dc3bd7b82fc11` | `cc23403c4b68e1e3e1f2acf5440b7ebe65f30fb6d489c83c7954aa1c2b653708` |
| 19 | `RegionQuadSupportCharge.SphereRegion3IsPublished` | normalized-equal to TB224 row 19 | `fe17803e86d334db9f88dada424ca5b5f4394c1893a42526680f6747f1ffcf85` | `3538a6fcd8d9ec661f1ecd881758f9fb173201d1477e64070ab9957b8ce67fe3` |
| 20 | `RegionQuadSupportCharge.SphereRegion4IsPublished` | normalized-equal to TB224 row 20 | `b0a8677aeb47e86b0572bdce04a84c3a8214cee97d05c9173ee74d2555bf3c59` | `03e15fba7749f42e25df79db47414593f9e6197411d2a6e157746b6399813199` |
| 21 | `RegionQuadSupportCharge.SphereRegion5IsPublished` | normalized-equal to TB224 row 21 | `32d69741b6d9bcb05d0b35b351298231d1e5809978fcadc9c865214d9be091c2` | `cc49fac66762e704dfb7b1fc09b9c966b6b5cf2029e4a6f7bcd54b7c211ad57b` |
| 22 | `RegionQuadSupportCharge.SphereRegion6IsPublished` | normalized-equal to TB224 row 22 | `124e20b614bb5d14cadddd65b793074d46dfae6b68e6d8ec9e04f86c1922991a` | `3c0c355f4ddf1d568521bfce83399774fc711b02adc22ccdec13f646804e7dce` |
| 23 | `RegionQuadSupportCharge.SphereRegion7IsPublished` | normalized-equal to TB224 row 23 | `fd944475b4bc4e0b3058feda5677bf867c3138d43aa4bd72f83b6af588150bfa` | `301d6015105dcbfb19856efef1b14cdaea1805c618e9f7cff156ca8ee5b9a54e` |
| 24 | `RegionQuadSupport.APairOutsideItsImageBoxHasANegativeWeight` | new: TB224 row 15 log, names substituted (346 lines) | — | `ac70b1f56b7e7f219fcd7053499ae30e27e866ac635fffbb82d10549c22a22ca` |
| 25 | `RegionQuadSupport.AQuadVertexOnItsImageBoxBoundaryIsLocated` | new: TB224 row 15 log, names substituted (346 lines) | — | `ff91779be496e869daf8a6e41e8c269d06f1088f79fa0151549bf4aa0247c6c2` |

## Pessimistic time

| Row | Pessimistic | Margin to 600 s |
|---|---|---|
| 24 | 21 s | 28× |
| 25 | 45 s | 13× |
| 1–23 | TB224 measured (row 7 61.98 s; others ≤ 34.33 s); the filter only removes work | 9.7× (row 7, inherited), ≥ 17× |

## Later-turn hashes

- TB-EXEC-225 consumes TSV `214863dc09c57b8d3f3cdfb90de212ea7b5ae99501fe9b737580b05078950e5e` (25 rows) and the CB-266 commit.
- TB-REV-225 judges against DEFN D2–D5.
- Next full gate: membership 1215 → 1233.
