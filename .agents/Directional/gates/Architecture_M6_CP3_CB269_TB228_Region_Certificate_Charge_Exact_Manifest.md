# M6-CP3-CB-269 / TB-EXEC-228 region certificate charge — exact manifest (2026-12-05 UTC)

Base `887f63d91`. Comparator TB227 result `15946492790` (ZIP `322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf`). Supersedes the withdrawn draft (diff `378c73ca…`).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| DEFN `Architecture_M6_CP3_DEFN_P13_Region_Certificate_Charge_20261205.md` | `e1072eb06504e66dbbf56be0ede451c8b466174a5977cf444da5e16546434d75` | 8454 |
| Diff `Architecture_M6_CP3_CB269_P13_Region_Certificate_Charge_Exact.diff` | `5f4320983a872bc339b8e4b5355d6bfcd042d3de79b4bf3d34128e514ffc03d4` | 26129 |
| Slice TSV `gates/Architecture_M6_CP3_CB269_TB228_Region_Certificate_Charge_Slice_Case_Manifest.tsv` | `9e99149614dcbac03458a3066a39f416e4971cedc4f6b2a8ec5f498d3e146bcb` | 7022 |
| CB-268 TSV (rows 1–32, byte-equal prefix) | `90b5c685725a5b45c8803a820baa22fb54ae3bd83806e38dce8542e70053d39e` | 6338 |

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/AssembledQuadMeshGeometry.h` | `7fd8eaed542f0c05aa913ba9107f90149a8f51ab` | `81ab06b7cf151332ec1caf846564cafa2fcc5036` | `808fc2b9e112b4af497847202935160d1218201437f42eb8b751b4af2961174e` | `57a5479dc2441f7addf3464b1c9aebb9f1c1415d287ad0bf3d8fe9f8d8c66041` | 7605 → 9197 | +35/−0 |
| `include/directional/geometry/RegionQuadSupport.h` | `419f0a227872ba4e2407c08c728ef13e91a28253` | `ea69614b217df3525e13cb2f1a1f50bb89ba4f56` | `d2292bcb1c05b072e987c39dcdda00b735bf030677ffac100a85b93931173c8f` | `7465e907ed5a0d6124d4ad73ac96673303e9002c0dd01c81634e5efb8795cd34` | 8421 → 8971 | +10/−2 |
| `src/geometry/AssembledQuadMeshGeometry.cpp` | `aa5192630b1e57cde8130c52ec7d45a011452590` | `9c28425a2880290e5ea0b3b5b911dc8fd47e4fca` | `54741205e2a6299d95094028a75dc0c9c95359fecfde22de521e18623f02fa09` | `c8a9443ef4fa5c59dc0de8b061d2123cdba3f842b05798044efeaed7e3c66885` | 21459 → 23698 | +59/−11 |
| `src/geometry/RegionQuadSupport.cpp` | `dc8fbd6e783a27b03cf14fcac3de1cff27f71f0c` | `7a552afedc640c88e0360105e23bd5b1caca177f` | `ef3555847e14c927e719019e9f2d65f4ac97a3adc2c5c3a0180a9e16e0548ae9` | `9eb9e5b665dc997a9988924ce5e861f3a8112d4700c724c81bca3013ac9e2e66` | 24705 → 27839 | +96/−33 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `605b6dd5ac22da049925df52bd77a50237e8ae2a` | `c2b79d3b145643c775d474557de39f372436201d` | `dddb0b9f1d2224ca4e8fb518be4b775cb9f91cee933aae593e386684c4dc4e24` | `87a8e9ab44eecac9b6732209530fb1e0943913df7d8c9c1ae7a052a0e82f21ba` | 521369 → 526836 | +119/−0 |

No other path changes. The diff applies to the base and reverses cleanly (checked in a second worktree). clang and g++-16 `-fsyntax-only` (GMP) on RegionQuadSupport.cpp, AssembledQuadMeshGeometry.cpp, RegionSquareMap.cpp and the test file: 0 errors, and the warning multisets equal the base. This is not compile evidence. No plan IDs; added lines ≤ 100 columns.

## Linkage audit

`src/geometry/AssembledQuadMeshGeometry.cpp` and `RegionQuadSupport.cpp` are in `directional_core` (CMakeLists.txt:193/196), which every test binary links. All 35 slice rows (binary `directional_compiled_api_tests`) link the changed evaluator, and all of them are predicted log-unchanged or template below.

## Template derivation (recomputed from source)

Command: `python3 -I CLAUDE_cert_author/template.py <TB227 artifact>/raw/15.log RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit RegionQuadSupport.EverySphereRegionIsChargedItsReplayedArithmetic RegionQuadSupport.EverySphereRegionIsSupportedWithinAnEighthOfTheWorkLimit RegionQuadSupport.EverySphereLiftIsCertifiedAtExactlyItsReplayedCharge RegionQuadSupport.EverySphereLiftIsCertifiedWithinAnEighthOfTheWorkLimit AssembledQuadMeshGeometry.ChargedSourcePointEvaluationMatchesTheUnchargedBitwise`. The artifact was re-fetched for this revision and its ZIP SHA-256 checked again.
The command replaces the full identity, then the suite name on the `[----------] 1 test from` lines (at line end and before ` (`), and normalizes with TB227's normalizer.
Script SHA-256 `552c313ed10dd940b0459f0b4386d884970dacecef5c90c832e81d38b9efc47d`; output SHA-256 `dfe6c104d60f04ca629fb6241b3a7e8d7db94e898e7efe370170d03ae7baa9b9`.
Source normalized `0d2a2c00203c529a0b15c9944734f1634f0c7c6008c9df50e508db1e4728415b` (equals TB227 row 15). Control: reproduces TB227 observed rows 31 `745f34a4abcce00ba9362d094ce53a71698c0f11f6f6b11abe9b2ad5fda93324` and 32 `a38b89c1b3c448c9e5e98683f81b4fed8acd4ed4034ec5ac386a1b58319baa18`.

## Slice rows (normalizer: TB227's)

| Row | Test | Relation | Comparator raw SHA-256 | Predicted normalized SHA-256 |
|---|---|---|---|---|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | normalized-equal to TB227 row 1 | `dd9a2a40b009f2c500eeefbef2874348c589da585ef6a42d24e2e28b245744ef` | `ce3158b9239f23a7cd9e94e356c96e974443a9a6937301fc06d0578f6cbbe982` |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | normalized-equal to TB227 row 2 | `964738d29ad9bf0946dc1c47f178caa39e719c4601a959c12e2cdadd7b6517a4` | `85d7e38275058dcd7a5c138696e532e20d107baf7f13bac338cd5fae9d7db416` |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | normalized-equal to TB227 row 3 | `b360429d283e744d776a3df8fab4eed88b4bde296ca5e34e93fa66521b44dec7` | `8630a5adc9e99f8a41027368e50bb0bc61bc4afb157a54dd36f634a8da41afc2` |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | normalized-equal to TB227 row 4 | `c875e64c38d780a9f390236f4e9cfa0590765b0822a22e25f56dbff805c26291` | `d0ceba86414f9ec424e39eae1f79108ae9d043faea821f879d2e4f33a040e8df` |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | normalized-equal to TB227 row 5 | `9d82b8b0c32522d2bbe19ba56fa6f8a284109dae1bbec1b58f666c548c7ad6dc` | `90d233f5ecc7fd1eaf4f9cfbd308589f3ef94cfce9be7fd4bf3e2f11e33746cc` |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | normalized-equal to TB227 row 6 | `c347e77f80e47946d18bc58609367ba70789c83ac301fe8e4f7b92846747779d` | `43df8a0a046d3b796c54188ace8c3715b2b7c5b26d3eaa469597bb795171736f` |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | normalized-equal to TB227 row 7 | `a58f34339a0d6b8b73dfa41c90457b14c71fe2a64c52a7504d0538126295e6d3` | `3f22dfb95810fe0009dc68f021197908fec8a6883d2d2dc7e41a23c127971e53` |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | normalized-equal to TB227 row 8 | `320e0b90c33e686f06276e42494c5c6221042d49e40d632e090e1f8f40ff67d3` | `5a9919f1ab8ec739615eac3cc2dbfa37f14ea9fd5d551eb6a4ea9e81dd3cb4c7` |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | normalized-equal to TB227 row 9 | `31c361234db56bf561ea680ba0534ffc90d71f793315306c2142fff864b589c2` | `0c05b1d5514aaf76e78d83b93b8013b9b4297b9ae81ab28a83b66418d6fc6ae7` |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | normalized-equal to TB227 row 10 | `89655394d96be7e0f8b97c4a08d117ad85f9e671cc0de36d1e686f7539599b59` | `f153de242d5dfc376f81f9a3f03a9b90569442ea76f88c4e1f1c485a4cb54dfd` |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | normalized-equal to TB227 row 11 | `373f02fc2361c0a82bc6a246b7a77138528754695c75c4b6874175a38c73308b` | `a5db957bbbc7861be12fc4cb82a6eebc2a0de07de7defea0897a29ad096c870f` |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | normalized-equal to TB227 row 12 | `52f629fa3e44b37822a13fc296acad4b78fc8d57be345d17fee8c7682db96675` | `393f79c52138f38dc4525c8f66b5c9e1962def3d3ac89b073ffa7930ac405963` |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | normalized-equal to TB227 row 13 | `fcf129c65861ba38ef93c497d32ec33e1d08eaf5954336717451aca26b676316` | `f6c5d5810e4843056360bf17445e18a649ab76742308a9d3ecf4a6819c749ad3` |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | normalized-equal to TB227 row 14 | `99d723fc2c48c99ca6ef0d132987f48ab7fd4103d10070dae4a79983b14ad570` | `421cca3e13ad892c122493eb5c9eb10aba5e5e8b218f2e0c03c2f28091343e46` |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | normalized-equal to TB227 row 15 | `ec113aaf18bc8de8e63d112d90f3027c406f2824eef34cbecd16d62d2634e82f` | `0d2a2c00203c529a0b15c9944734f1634f0c7c6008c9df50e508db1e4728415b` |
| 16 | `RegionQuadSupportCharge.SphereRegion0IsPublished` | normalized-equal to TB227 row 16 | `1db1d92e2d9c7ca8ccf66f3f7b36fe665b5e1c26129641e9647d23799ebe2a1a` | `c3a751fe17cfe5faccc3c85ff5b76379eac8afdb1e1d604adc0060116f4d1311` |
| 17 | `RegionQuadSupportCharge.SphereRegion1IsPublished` | normalized-equal to TB227 row 17 | `4899ca62b3b44b0fb903bf62823e2a072750cf6ca61af015b54106165d6f5f74` | `e4f96c24382920c84d58d3ec95e7940bc2056706e247fd30866e274ac47893fb` |
| 18 | `RegionQuadSupportCharge.SphereRegion2IsPublished` | normalized-equal to TB227 row 18 | `b69d47b626ee0eb40db494ee448b726488a019779c7a7bccd48d97ef9d6e2d58` | `cc23403c4b68e1e3e1f2acf5440b7ebe65f30fb6d489c83c7954aa1c2b653708` |
| 19 | `RegionQuadSupportCharge.SphereRegion3IsPublished` | normalized-equal to TB227 row 19 | `8d7fdad667a6be30bc67b2d96da992585b8350eac3669f8f836548efad38cdd4` | `3538a6fcd8d9ec661f1ecd881758f9fb173201d1477e64070ab9957b8ce67fe3` |
| 20 | `RegionQuadSupportCharge.SphereRegion4IsPublished` | normalized-equal to TB227 row 20 | `d01c155fb5c82dd93388216e97653ddef95e157aee9a9d490cf1a6671a3d656c` | `03e15fba7749f42e25df79db47414593f9e6197411d2a6e157746b6399813199` |
| 21 | `RegionQuadSupportCharge.SphereRegion5IsPublished` | normalized-equal to TB227 row 21 | `592a73db7d06300e5371d4068667f5acaaf1bbdbe934f03347c338ddb93c32cc` | `cc49fac66762e704dfb7b1fc09b9c966b6b5cf2029e4a6f7bcd54b7c211ad57b` |
| 22 | `RegionQuadSupportCharge.SphereRegion6IsPublished` | normalized-equal to TB227 row 22 | `d5f6ec42b803bdde17c9e990ae0cc03e9dcf496b932cce62164265245a9f71c0` | `3c0c355f4ddf1d568521bfce83399774fc711b02adc22ccdec13f646804e7dce` |
| 23 | `RegionQuadSupportCharge.SphereRegion7IsPublished` | normalized-equal to TB227 row 23 | `6e25daf6c6e055e68a2763baa0d65369e210626b56bf23ea6c0476dd1973eb82` | `301d6015105dcbfb19856efef1b14cdaea1805c618e9f7cff156ca8ee5b9a54e` |
| 24 | `RegionQuadSupport.APairOutsideItsImageBoxHasANegativeWeight` | normalized-equal to TB227 row 24 | `a3228f21689a726d13c1dc5b770ed4cdc8f255cf4452fcf87a027ea330252ea1` | `ac70b1f56b7e7f219fcd7053499ae30e27e866ac635fffbb82d10549c22a22ca` |
| 25 | `RegionQuadSupport.AQuadVertexOnItsImageBoxBoundaryIsLocated` | normalized-equal to TB227 row 25 | `79ae32bea7b87e0d7dba3dea242893fb636be9cff719ab15382a7c77a9e5d76e` | `ff91779be496e869daf8a6e41e8c269d06f1088f79fa0151549bf4aa0247c6c2` |
| 26 | `QuadAssemblyResourceAdmission.SupportDemandIsTheExactNumbersTheSupportHolds` | normalized-equal to TB227 row 26 | `51684bcbbf2c9058d95e800eb2290c06acba54cc2ecbedc9b9153052510841fd` | `1c924552d62e92f05feb2212fd66b3c0caa93f6afb67c98de18c605fb8ef45f4` |
| 27 | `RegionQuadSupport.ABudgetSpentPartwayThroughLocationIsRefused` | normalized-equal to TB227 row 27 | `2f31fce0afef9634e2faa7a3547638a5b536255bec70ac8bf952e7db0e2c4824` | `d13e0bbe8c9c596cd5f2098a2c0718bf77fd07ea51c7b90806a44cff783f6d45` |
| 28 | `RegionQuadSupport.RefusesEachTamperForItsOwnReason` | normalized-equal to TB227 row 28 | `2fa8376f29c72864ce4d80186e43fe562a92a9812ed7adceccccb1f090499eb4` | `4ec4a21ca8eee1c7cb63e14ab40447a9421b425a4ad9c7afb5f05e28316d32d5` |
| 29 | `RegionQuadSupport.UniformWeightLiftIsRefusedAtACensusQuadHit` | normalized-equal to TB227 row 29 | `655e88df97059ef2913cdb3940a56ac4d8c99b2e8a3924f5fadd27b841a792ce` | `2353b3150471558755d4500818b9901553272069872f34648a696fe8df1d55e4` |
| 30 | `AssembledQuadMeshGeometry.SphereQualityDiagnosisBindsImplicatedFacesToPhi` | normalized-equal to TB227 row 30 | `b683467d77cd1b663e6122aa51ae7bdb935cfb7d765760525c25c17d685fe8bf` | `569e89e79eacf0a6ebfca60b1b62fcd93a525cd3f3343bdaec55b4fcd2671236` |
| 31 | `RegionQuadSupport.EverySphereRegionIsChargedItsReplayedArithmetic` | normalized-equal to TB227 row 31 | `8b8c4943e1e69c22ff5ea23391bfd82c53d2ee0a5cca8aa495b63d740fb0baaa` | `745f34a4abcce00ba9362d094ce53a71698c0f11f6f6b11abe9b2ad5fda93324` |
| 32 | `RegionQuadSupport.EverySphereRegionIsSupportedWithinAnEighthOfTheWorkLimit` | normalized-equal to TB227 row 32 | `4e4a1721e736075cb8b785cfed18f72ad1badd0a5ea0d0ddd37b4f4ce880b94b` | `a38b89c1b3c448c9e5e98683f81b4fed8acd4ed4034ec5ac386a1b58319baa18` |
| 33 | `RegionQuadSupport.EverySphereLiftIsCertifiedAtExactlyItsReplayedCharge` | new: template recomputed from TB227 row 15 (346 lines) | — | `b8ecebef02e0edda0b759c3d67b45f030ac851496867068ac6c51165db0c3e62` |
| 34 | `RegionQuadSupport.EverySphereLiftIsCertifiedWithinAnEighthOfTheWorkLimit` | new: template recomputed from TB227 row 15 (346 lines) | — | `a7f6e075904c1952c73f8b02b352af3c619dbf2226ba1eda96c9f52b59ab5561` |
| 35 | `AssembledQuadMeshGeometry.ChargedSourcePointEvaluationMatchesTheUnchargedBitwise` | new: template recomputed from TB227 row 15 (346 lines) | — | `d977683da1327f4db8b53479f8614dfd47b9c1752aad4de485bb67e6e0f8692a` |

Pessimistic times: ≤ 2× TB227 measured (max 23.95 s), so ≤ 48 s per row and ≥ 12.5× under the 600 s cap.

Later-turn hashes: TB-EXEC-228 consumes TSV `9e99149614dcbac03458a3066a39f416e4971cedc4f6b2a8ec5f498d3e146bcb` and the CB-269 commit. Next full gate: membership 1236 → 1239.
