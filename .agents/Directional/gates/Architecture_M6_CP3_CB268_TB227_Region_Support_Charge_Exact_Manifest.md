# M6-CP3-CB-268 / TB-EXEC-227 region support charge — exact manifest (2026-12-05 UTC)

Base `85d02f1d9`. Comparator TB226 result `15911850124` (ZIP `144fab045885426d5a81e7eb0c6c67b11423c76cbe1d05bbed76073ba54decc6`); rows 27–30 compare against TB221 result `15834833236` (ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| DEFN `Architecture_M6_CP3_DEFN_P13_Region_Support_Charge_20261205.md` | `cd6a7997a75cdb375a0d3e078d4b92181a528fae2c1440a11db16fef3db098b0` | 7004 |
| Diff `Architecture_M6_CP3_CB268_P13_Region_Support_Charge_Exact.diff` | `a5d7a41ccb965ec376f38857035829e067f0b317509ce0b4fd16c61831320bae` | 25687 |
| Slice TSV `gates/Architecture_M6_CP3_CB268_TB227_Region_Support_Charge_Slice_Case_Manifest.tsv` | `90b5c685725a5b45c8803a820baa22fb54ae3bd83806e38dce8542e70053d39e` | 6338 |
| CB-267 TSV (rows 1–26, byte-equal prefix) | `3b9218543523e02d65b0af3f68ba6d80a3fac075fa1f6360199721730f9afea6` | 5116 |

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `src/geometry/RegionQuadSupport.cpp` | `a5d2db902b194007f1dc30f1f066b4d844544e5f` | `dc8fbd6e783a27b03cf14fcac3de1cff27f71f0c` | `9b3d0ec7b75690e03e745f8ee0f4039d573a35aac678dea7e4aa8175dfbffd4f` | `ef3555847e14c927e719019e9f2d65f4ac97a3adc2c5c3a0180a9e16e0548ae9` | 18086 → 24705 | +160/−27 |
| `include/directional/geometry/RegionQuadSupport.h` | `5e2e4a2220fd98b9330f2fea75d2dd1eb6211baf` | `419f0a227872ba4e2407c08c728ef13e91a28253` | `70b6c5261ca637dd2f5ada9a78c49dccfe401f5fef88155567ce0615a7afbe4c` | `d2292bcb1c05b072e987c39dcdda00b735bf030677ffac100a85b93931173c8f` | 7709 → 8421 | +15/−5 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `ec62411a58d9b830931b3390833d79357bf99c78` | `605b6dd5ac22da049925df52bd77a50237e8ae2a` | `8797213eb5e05fed0645f4b27a5a8137f5b25300551076b8a782970645941747` | `dddb0b9f1d2224ca4e8fb518be4b775cb9f91cee933aae593e386684c4dc4e24` | 514720 → 521369 | +130/−8 |

No other path changes. The diff applies to the base and reverses cleanly (second worktree). clang and g++-16 `-fsyntax-only` (GMP) report 0 errors and warning multisets equal to the base. This is not compile evidence. No plan IDs; added lines ≤ 100 columns.

## Slice rows (normalizer: TB226's)

| Row | Test | Relation | Comparator raw SHA-256 | Predicted normalized SHA-256 |
|---|---|---|---|---|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | normalized-equal to TB226 row 1 | `dd9a2a40b009f2c500eeefbef2874348c589da585ef6a42d24e2e28b245744ef` | `ce3158b9239f23a7cd9e94e356c96e974443a9a6937301fc06d0578f6cbbe982` |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | normalized-equal to TB226 row 2 | `964738d29ad9bf0946dc1c47f178caa39e719c4601a959c12e2cdadd7b6517a4` | `85d7e38275058dcd7a5c138696e532e20d107baf7f13bac338cd5fae9d7db416` |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | normalized-equal to TB226 row 3 | `b360429d283e744d776a3df8fab4eed88b4bde296ca5e34e93fa66521b44dec7` | `8630a5adc9e99f8a41027368e50bb0bc61bc4afb157a54dd36f634a8da41afc2` |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | normalized-equal to TB226 row 4 | `c875e64c38d780a9f390236f4e9cfa0590765b0822a22e25f56dbff805c26291` | `d0ceba86414f9ec424e39eae1f79108ae9d043faea821f879d2e4f33a040e8df` |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | normalized-equal to TB226 row 5 | `9d82b8b0c32522d2bbe19ba56fa6f8a284109dae1bbec1b58f666c548c7ad6dc` | `90d233f5ecc7fd1eaf4f9cfbd308589f3ef94cfce9be7fd4bf3e2f11e33746cc` |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | normalized-equal to TB226 row 6 | `b1941f6a756ddd165cf283f2fba746b7352cfac0d732cd4bfb687f9fe7a0e4f5` | `43df8a0a046d3b796c54188ace8c3715b2b7c5b26d3eaa469597bb795171736f` |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | normalized-equal to TB226 row 7 | `08713f52b9768dad5bcf23fb41ae38eb5b291942c522ea12b5ef349571622586` | `3f22dfb95810fe0009dc68f021197908fec8a6883d2d2dc7e41a23c127971e53` |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | normalized-equal to TB226 row 8 | `6838510fd29a990d8440d223feeafe797fd479ad6876993274797a0032fd66ea` | `5a9919f1ab8ec739615eac3cc2dbfa37f14ea9fd5d551eb6a4ea9e81dd3cb4c7` |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | normalized-equal to TB226 row 9 | `e569120f53bf263f2764ae31d8d9990d0293a1d63f8e0e64eb41d171c433cbfe` | `0c05b1d5514aaf76e78d83b93b8013b9b4297b9ae81ab28a83b66418d6fc6ae7` |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | normalized-equal to TB226 row 10 | `b56b31d9374b37421a6899778715fe84a6bd9cf4948398070efafd8aaa03f505` | `f153de242d5dfc376f81f9a3f03a9b90569442ea76f88c4e1f1c485a4cb54dfd` |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | normalized-equal to TB226 row 11 | `5ca7ada78891d41e9469eff83258edd09ede7207091f2ef89e00290249deab3b` | `a5db957bbbc7861be12fc4cb82a6eebc2a0de07de7defea0897a29ad096c870f` |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | normalized-equal to TB226 row 12 | `3acad495f5becac190676406916e4dddcba319b7aaedd673dfb8ed6d5ecee10b` | `393f79c52138f38dc4525c8f66b5c9e1962def3d3ac89b073ffa7930ac405963` |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | normalized-equal to TB226 row 13 | `f79dcf3e1ac346305e01be71d65ed4fdf0edd1dccb65aea2e280afe5d537d35f` | `f6c5d5810e4843056360bf17445e18a649ab76742308a9d3ecf4a6819c749ad3` |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | normalized-equal to TB226 row 14 | `d2cb6bd60bf47d1f6ca5121e1a5a0f85285bd4d4e7f3cf68c293b5ba52ace767` | `421cca3e13ad892c122493eb5c9eb10aba5e5e8b218f2e0c03c2f28091343e46` |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | normalized-equal to TB226 row 15 | `a926ffa1e75045c1ee62c35e2ab74c78af3f3c30b2d523fb1b69f66cb405ec8c` | `0d2a2c00203c529a0b15c9944734f1634f0c7c6008c9df50e508db1e4728415b` |
| 16 | `RegionQuadSupportCharge.SphereRegion0IsPublished` | normalized-equal to TB226 row 16 | `6b55bce50ffbe9e75ab4e6c0c0d6ab745145372ea04d25b9241b3131b6747d41` | `c3a751fe17cfe5faccc3c85ff5b76379eac8afdb1e1d604adc0060116f4d1311` |
| 17 | `RegionQuadSupportCharge.SphereRegion1IsPublished` | normalized-equal to TB226 row 17 | `aac44d91f322b70617bd17a5187c5159cbabc51f98fd1e25421b186bf1b5dc60` | `e4f96c24382920c84d58d3ec95e7940bc2056706e247fd30866e274ac47893fb` |
| 18 | `RegionQuadSupportCharge.SphereRegion2IsPublished` | normalized-equal to TB226 row 18 | `410f5940ac8e26c1f6fc1e5403670b48ef15c55524fa94165bf6039aa56d885a` | `cc23403c4b68e1e3e1f2acf5440b7ebe65f30fb6d489c83c7954aa1c2b653708` |
| 19 | `RegionQuadSupportCharge.SphereRegion3IsPublished` | normalized-equal to TB226 row 19 | `949f75dfba7453faf60a1640b3a929935a9544a8eb7c064cb64cb313dccf624e` | `3538a6fcd8d9ec661f1ecd881758f9fb173201d1477e64070ab9957b8ce67fe3` |
| 20 | `RegionQuadSupportCharge.SphereRegion4IsPublished` | normalized-equal to TB226 row 20 | `54bf4226c6b5dd5c3e5c0b025f84828c6bc4b872233077d2f64d66df08606c0e` | `03e15fba7749f42e25df79db47414593f9e6197411d2a6e157746b6399813199` |
| 21 | `RegionQuadSupportCharge.SphereRegion5IsPublished` | normalized-equal to TB226 row 21 | `c3b1e93b70d89c44f4973b52ac4e40efd10aacc416e88ee01d419f5ff44211ae` | `cc49fac66762e704dfb7b1fc09b9c966b6b5cf2029e4a6f7bcd54b7c211ad57b` |
| 22 | `RegionQuadSupportCharge.SphereRegion6IsPublished` | normalized-equal to TB226 row 22 | `e3ba81ee9c439a617f9d701fb1eb628341086886baa9bc57ce499709464163c1` | `3c0c355f4ddf1d568521bfce83399774fc711b02adc22ccdec13f646804e7dce` |
| 23 | `RegionQuadSupportCharge.SphereRegion7IsPublished` | normalized-equal to TB226 row 23 | `9a0957310fe6953370b650e50c35175672d53947d0d0ca0570968d24f8e9725d` | `301d6015105dcbfb19856efef1b14cdaea1805c618e9f7cff156ca8ee5b9a54e` |
| 24 | `RegionQuadSupport.APairOutsideItsImageBoxHasANegativeWeight` | normalized-equal to TB226 row 24 | `6fabdeba77a1125758c513ccad4f93fb2ae5b543a95f1f89f8c4aaac603ca747` | `ac70b1f56b7e7f219fcd7053499ae30e27e866ac635fffbb82d10549c22a22ca` |
| 25 | `RegionQuadSupport.AQuadVertexOnItsImageBoxBoundaryIsLocated` | normalized-equal to TB226 row 25 | `8dc49d7066dad32a1c13fd5aa3821c4e817d38856282734c9434f57aa79453e2` | `ff91779be496e869daf8a6e41e8c269d06f1088f79fa0151549bf4aa0247c6c2` |
| 26 | `QuadAssemblyResourceAdmission.SupportDemandIsTheExactNumbersTheSupportHolds` | normalized-equal to TB226 row 26 | `c8f9ac9c32d3ce8b66d68c7f7fe5d0e645f81adc3e483693beb40b9b407da5af` | `1c924552d62e92f05feb2212fd66b3c0caa93f6afb67c98de18c605fb8ef45f4` |
| 27 | `RegionQuadSupport.ABudgetSpentPartwayThroughLocationIsRefused` | declared re-pin; normalized-equal to TB221 row 1060 | `c6375558251b20435791e7d195496ec4c11cf3b674c6fa71f2453b1d46eeb88f` | `d13e0bbe8c9c596cd5f2098a2c0718bf77fd07ea51c7b90806a44cff783f6d45` |
| 28 | `RegionQuadSupport.RefusesEachTamperForItsOwnReason` | normalized-equal to TB221 row 1051 | `de94b5290133297a095bf3fe5def4b044db05e74669a89cbbeb6ad1ad2066fd9` | `4ec4a21ca8eee1c7cb63e14ab40447a9421b425a4ad9c7afb5f05e28316d32d5` |
| 29 | `RegionQuadSupport.UniformWeightLiftIsRefusedAtACensusQuadHit` | normalized-equal to TB221 row 1116 | `99b0ea389942ca906678d89f0a1218ddf8cba3b5f689d8d53792054c76157110` | `2353b3150471558755d4500818b9901553272069872f34648a696fe8df1d55e4` |
| 30 | `AssembledQuadMeshGeometry.SphereQualityDiagnosisBindsImplicatedFacesToPhi` | normalized-equal to TB221 row 1085 | `ce5180f2872c637906cf94b5aa0cb93ee0bfcd9a903c1546fbedb78d73a39a25` | `569e89e79eacf0a6ebfca60b1b62fcd93a525cd3f3343bdaec55b4fcd2671236` |
| 31 | `RegionQuadSupport.EverySphereRegionIsChargedItsReplayedArithmetic` | new: TB226 row 15 log, names substituted (346 lines) | — | `5c6f13129a73a8da51759949b309c5fbe14b60ed23e88fc55599c923aea538e2` |
| 32 | `RegionQuadSupport.EverySphereRegionIsSupportedWithinAnEighthOfTheWorkLimit` | new: TB226 row 15 log, names substituted (346 lines) | — | `e215ee7591cac22a782145b0d5ae5b1e9e3d689157af88f8d2199cac92c371db` |

Pessimistic times: ≤ 2× the measured comparator (TB226 max 17.53 s; TB221 rows 1060/1051/1116/1085 at 20.24/16.63/14.62/14.69 s), and for row 31 fixture + 5 eight-region supports at 4 s; ≤ 41 s per row, ≥ 14.6× to the 600 s cap.

Later-turn hashes: TB-EXEC-227 consumes TSV `90b5c685725a5b45c8803a820baa22fb54ae3bd83806e38dce8542e70053d39e` and the CB-268 commit. Next full gate: membership 1215 → 1236 (+2 tests).
