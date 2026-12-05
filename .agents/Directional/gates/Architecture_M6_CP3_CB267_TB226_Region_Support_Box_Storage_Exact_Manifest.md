# M6-CP3-CB-267 / TB-EXEC-226 region support box storage — exact manifest (2026-12-05 UTC)

Base `65199ab6c` (STATUS-only successor of `c446df633`). Comparator TB225 result `15903679124` (ZIP `c211a47984f0210bf37cc2a2eac19a6bd2abf017ae7c205118e1a3f212a02a25`).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| DEFN `Architecture_M6_CP3_DEFN_P13_Region_Support_Box_Storage_20261205.md` | `e671cac4b1ae5060b23992e98c6799ab043780ac413daf75101fb8b98ba0c997` | 7139 |
| Diff `Architecture_M6_CP3_CB267_P13_Region_Support_Box_Storage_Exact.diff` | `99f7ffbddb4eb2539ae42af0f33892d7587f54f627b95d2c06df717527a28746` | 5975 |
| Slice TSV `gates/Architecture_M6_CP3_CB267_TB226_Region_Support_Box_Storage_Slice_Case_Manifest.tsv` | `3b9218543523e02d65b0af3f68ba6d80a3fac075fa1f6360199721730f9afea6` | 5116 |
| CB-266 TSV (rows 1–25, byte-equal prefix) | `214863dc09c57b8d3f3cdfb90de212ea7b5ae99501fe9b737580b05078950e5e` | 4885 |

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `src/geometry/RegionQuadSupport.cpp` | `6a4fee34f9a07462b2e884c8fd91918938fe0848` | `a5d2db902b194007f1dc30f1f066b4d844544e5f` | `d9c193a5c33078b3fda5dc3000a68690a63f534f5f8a919c8847fe0ffedb54e3` | `9b3d0ec7b75690e03e745f8ee0f4039d573a35aac678dea7e4aa8175dfbffd4f` | 17924 → 18086 | +14/−12 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `2a1f424cbf3329838b8dab68e07ea6b240a3c83f` | `ec62411a58d9b830931b3390833d79357bf99c78` | `ef3c162fc3a2f0db3ba1db5bf9cc6a47f025b06e39626af8a2a275c206bd540b` | `8797213eb5e05fed0645f4b27a5a8137f5b25300551076b8a782970645941747` | 512517 → 514720 | +40/−0 |

No other path changes. The diff applies to the base and reverses cleanly (second worktree). clang and g++-16 `-fsyntax-only` (GMP) report 0 errors and warning multisets equal to the base. This is not compile evidence. No plan IDs; added lines ≤ 100 columns.

## Slice rows (normalizer: TB225's)

| Row | Test | Relation | Comparator raw SHA-256 | Predicted normalized SHA-256 |
|---|---|---|---|---|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | normalized-equal to TB225 row 1 | `dd9a2a40b009f2c500eeefbef2874348c589da585ef6a42d24e2e28b245744ef` | `ce3158b9239f23a7cd9e94e356c96e974443a9a6937301fc06d0578f6cbbe982` |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | normalized-equal to TB225 row 2 | `964738d29ad9bf0946dc1c47f178caa39e719c4601a959c12e2cdadd7b6517a4` | `85d7e38275058dcd7a5c138696e532e20d107baf7f13bac338cd5fae9d7db416` |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | normalized-equal to TB225 row 3 | `b360429d283e744d776a3df8fab4eed88b4bde296ca5e34e93fa66521b44dec7` | `8630a5adc9e99f8a41027368e50bb0bc61bc4afb157a54dd36f634a8da41afc2` |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | normalized-equal to TB225 row 4 | `c875e64c38d780a9f390236f4e9cfa0590765b0822a22e25f56dbff805c26291` | `d0ceba86414f9ec424e39eae1f79108ae9d043faea821f879d2e4f33a040e8df` |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | normalized-equal to TB225 row 5 | `9d82b8b0c32522d2bbe19ba56fa6f8a284109dae1bbec1b58f666c548c7ad6dc` | `90d233f5ecc7fd1eaf4f9cfbd308589f3ef94cfce9be7fd4bf3e2f11e33746cc` |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | normalized-equal to TB225 row 6 | `4709e23209e048480af7766563d76fca8509b4b9ec977ab143b0146279888836` | `43df8a0a046d3b796c54188ace8c3715b2b7c5b26d3eaa469597bb795171736f` |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | normalized-equal to TB225 row 7 | `f179ae6f955c5949c1aa76c1ba4f38552c6a43dbf3e24456d9d52e04240c0b6a` | `3f22dfb95810fe0009dc68f021197908fec8a6883d2d2dc7e41a23c127971e53` |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | normalized-equal to TB225 row 8 | `6838510fd29a990d8440d223feeafe797fd479ad6876993274797a0032fd66ea` | `5a9919f1ab8ec739615eac3cc2dbfa37f14ea9fd5d551eb6a4ea9e81dd3cb4c7` |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | normalized-equal to TB225 row 9 | `2284a057a82c47535fec4e652d600c5acaadc71a4ec8b89a38915ce991816d05` | `0c05b1d5514aaf76e78d83b93b8013b9b4297b9ae81ab28a83b66418d6fc6ae7` |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | normalized-equal to TB225 row 10 | `a17eef042e4c66edb40d31b9dabcb7704ed29814cfe2a9f13afd84fd89f6bbff` | `f153de242d5dfc376f81f9a3f03a9b90569442ea76f88c4e1f1c485a4cb54dfd` |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | normalized-equal to TB225 row 11 | `373f02fc2361c0a82bc6a246b7a77138528754695c75c4b6874175a38c73308b` | `a5db957bbbc7861be12fc4cb82a6eebc2a0de07de7defea0897a29ad096c870f` |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | normalized-equal to TB225 row 12 | `b8b214fae3aa1d69f8adfe30e1e26eaa9b676f15ad58385063805ff5310b6052` | `393f79c52138f38dc4525c8f66b5c9e1962def3d3ac89b073ffa7930ac405963` |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | normalized-equal to TB225 row 13 | `28ca05fa051768c279df25f23259a14903f6358ece7dda7e9e86eb0696770453` | `f6c5d5810e4843056360bf17445e18a649ab76742308a9d3ecf4a6819c749ad3` |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | normalized-equal to TB225 row 14 | `70ffe24eab6c206412a27004f75abe5586078d55bb1b9fc0dec07fc57ed2338b` | `421cca3e13ad892c122493eb5c9eb10aba5e5e8b218f2e0c03c2f28091343e46` |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | normalized-equal to TB225 row 15 | `24df39efea13e3bb169df4d4253b1f712ef321c7981d5e3057fb9c465a8ae96b` | `0d2a2c00203c529a0b15c9944734f1634f0c7c6008c9df50e508db1e4728415b` |
| 16 | `RegionQuadSupportCharge.SphereRegion0IsPublished` | normalized-equal to TB225 row 16 | `2b9edf993f6170ac702bf201f19cc3ae032695b67203dd83bf2822b7ba4b4ad6` | `c3a751fe17cfe5faccc3c85ff5b76379eac8afdb1e1d604adc0060116f4d1311` |
| 17 | `RegionQuadSupportCharge.SphereRegion1IsPublished` | normalized-equal to TB225 row 17 | `848957b17f65ac10b597b8c90e92771a0e1fc7ceb83a76cd1321624a0be0c611` | `e4f96c24382920c84d58d3ec95e7940bc2056706e247fd30866e274ac47893fb` |
| 18 | `RegionQuadSupportCharge.SphereRegion2IsPublished` | normalized-equal to TB225 row 18 | `b8c8515533026f5ccbb7ffb8a56713eaa52039945c9c3f95cd04fd6a258fcbc1` | `cc23403c4b68e1e3e1f2acf5440b7ebe65f30fb6d489c83c7954aa1c2b653708` |
| 19 | `RegionQuadSupportCharge.SphereRegion3IsPublished` | normalized-equal to TB225 row 19 | `03a49ba4f396516cd7ed31bbe4a8c2fb4dc0cfc8c32cac769aac7e51b01d8ec8` | `3538a6fcd8d9ec661f1ecd881758f9fb173201d1477e64070ab9957b8ce67fe3` |
| 20 | `RegionQuadSupportCharge.SphereRegion4IsPublished` | normalized-equal to TB225 row 20 | `2d69cfdcd40567156dec55ef2bc4db2c74f3fad8ab6028c71a4e56274a603cb8` | `03e15fba7749f42e25df79db47414593f9e6197411d2a6e157746b6399813199` |
| 21 | `RegionQuadSupportCharge.SphereRegion5IsPublished` | normalized-equal to TB225 row 21 | `3572a0cc73ec3f68eec35ffc08ec6ea41129899ca91f6cdb5878d5f22d28c73f` | `cc49fac66762e704dfb7b1fc09b9c966b6b5cf2029e4a6f7bcd54b7c211ad57b` |
| 22 | `RegionQuadSupportCharge.SphereRegion6IsPublished` | normalized-equal to TB225 row 22 | `564ccd8744114eb0c67f6c4523fd1136891ecb5562533d93519fceecc63d955b` | `3c0c355f4ddf1d568521bfce83399774fc711b02adc22ccdec13f646804e7dce` |
| 23 | `RegionQuadSupportCharge.SphereRegion7IsPublished` | normalized-equal to TB225 row 23 | `2e1567a8c73e8ae3383cffa1692d4eddea38ab1e0a77f7f660d636612070961c` | `301d6015105dcbfb19856efef1b14cdaea1805c618e9f7cff156ca8ee5b9a54e` |
| 24 | `RegionQuadSupport.APairOutsideItsImageBoxHasANegativeWeight` | normalized-equal to TB225 row 24 | `cd10a6fb16dc983dbeeb1b0ea1015336a18d67449dc5f3c23df1633723e6d494` | `ac70b1f56b7e7f219fcd7053499ae30e27e866ac635fffbb82d10549c22a22ca` |
| 25 | `RegionQuadSupport.AQuadVertexOnItsImageBoxBoundaryIsLocated` | normalized-equal to TB225 row 25 | `d477a62b7e0b11739ce2828efb4a335c91ae95256e35b0c7836ccb2ef4320dff` | `ff91779be496e869daf8a6e41e8c269d06f1088f79fa0151549bf4aa0247c6c2` |
| 26 | `QuadAssemblyResourceAdmission.SupportDemandIsTheExactNumbersTheSupportHolds` | new: TB225 row 15 log, names substituted (346 lines) | — | `1c924552d62e92f05feb2212fd66b3c0caa93f6afb67c98de18c605fb8ef45f4` |

Pessimistic times: row 26 is 36 s (16.7×); rows 1–25 are measured in TB225 at ≤ 19.2 s (≥ 31×).

Later-turn hashes: TB-EXEC-226 consumes TSV `3b9218543523e02d65b0af3f68ba6d80a3fac075fa1f6360199721730f9afea6` and the CB-267 commit. Next full gate: membership 1215 → 1234.
