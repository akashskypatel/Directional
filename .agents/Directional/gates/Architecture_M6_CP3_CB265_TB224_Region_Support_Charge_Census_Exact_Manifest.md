# M6-CP3-CB-265 / TB-EXEC-224 region support charge census — exact manifest (2026-12-04 UTC)

Base: `8398f2156`, which differs from `01f9dbcba` only in STATUS. Comparator: TB223 result `15872548102` (ZIP `28a1f3358317c7faa35e9c178c52c706b8846c6ef18ed050a56a0ef6992ff488`). Size sources: TB221 result `15834833236` (ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`) and TB220 result `15811638805` (ZIP `daedccc79c5312c9160c27aa57a194382dd870edfc7b5a61d5988427237cb5e1`).

## Files

| Item | Repo path | SHA-256 | Bytes |
|---|---|---|---|
| DEFN | `.agents/Directional/Architecture_M6_CP3_DEFN_P13_Region_Support_Bit_Cost_Admission_20261204.md` | `e9fbb72f7281ecc3d436fd71a17deac86f3033542fdb639e50d6a3c60bd39f1f` | 21380 |
| CB-265 diff | `.agents/Directional/Architecture_M6_CP3_CB265_P13_Region_Support_Charge_Census_Exact.diff` | `19a536de244cbd20f2dcf7b106994dcfde7685c33ada589bb483917b038874dc` | 18296 |
| Slice TSV | `.agents/Directional/gates/Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Slice_Case_Manifest.tsv` | `115f0b8d9a5e94342955447b30aa032ceaf0643ff9fc63e18975a5036f1166c7` | 4483 |
| CB-264 slice TSV (rows 1–15, byte-equal prefix) | `.agents/Directional/gates/Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Slice_Case_Manifest.tsv` | `9463082e7bd0563e9b69d9ea1342221d0b1446e0d6fbf5d27539658bba2b1b87` | 3011 |

## CB-265 blob

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `2f2c46f5ba54acf072b63ce8b85bd7b353ebca4a` | `a021aed5fe5ae087515cbd857c5063c87e4609d5` | `a9ea0f0a89c24eb567e4e258a8c0cdc51c3df532809f8e39f9a3c0829739cfc3` | `dda21bc1fcfae1e4f433716e0c697df05600dfa9bd7b81b43060b068e5d4126e` | 491177 → 508494 | +350/−0 |

No other path changes; no product file changes. The pre-blob is CB-264's committed post-blob. The diff applies to the base and reverses cleanly (checked in a second worktree). Under clang and g++-16 `-fsyntax-only` (GMP) the tests file has 0 errors and a warning multiset equal to the base; a negative control errors. This is not compile evidence. Added lines are ≤ 100 columns and contain no plan identifiers.

## Slice rows (TB-EXEC-224-SUPPORT-CHARGE-CENSUS-SLICE)

The normalizer is TB-EXEC-223's, unchanged: CRLF → LF; on `[       OK ]` lines `(N ms)` → `(ms)`; on the two `1 test from` lines `(N ms total)` → `(ms total)`. No other normalization. Rows 1–15 are predicted equal to TB223 under it. For rows 16–23 the hash is the predicted log with its single receipt line (line index 340) removed. The receipt line must match the D7 shape and relations.

| Row | Test | Predicted relation | Comparator raw SHA-256 | Predicted normalized SHA-256 |
|---|---|---|---|---|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | normalized-equal to TB223 row 1 | `dd9a2a40b009f2c500eeefbef2874348c589da585ef6a42d24e2e28b245744ef` | `ce3158b9239f23a7cd9e94e356c96e974443a9a6937301fc06d0578f6cbbe982` |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | normalized-equal to TB223 row 2 | `964738d29ad9bf0946dc1c47f178caa39e719c4601a959c12e2cdadd7b6517a4` | `85d7e38275058dcd7a5c138696e532e20d107baf7f13bac338cd5fae9d7db416` |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | normalized-equal to TB223 row 3 | `b360429d283e744d776a3df8fab4eed88b4bde296ca5e34e93fa66521b44dec7` | `8630a5adc9e99f8a41027368e50bb0bc61bc4afb157a54dd36f634a8da41afc2` |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | normalized-equal to TB223 row 4 | `c875e64c38d780a9f390236f4e9cfa0590765b0822a22e25f56dbff805c26291` | `d0ceba86414f9ec424e39eae1f79108ae9d043faea821f879d2e4f33a040e8df` |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | normalized-equal to TB223 row 5 | `9d82b8b0c32522d2bbe19ba56fa6f8a284109dae1bbec1b58f666c548c7ad6dc` | `90d233f5ecc7fd1eaf4f9cfbd308589f3ef94cfce9be7fd4bf3e2f11e33746cc` |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | normalized-equal to TB223 row 6 | `6e2f6ea770fe0053a11b3649f872f90c7b8e2eac15b0df118e99315dcbe0e3a6` | `43df8a0a046d3b796c54188ace8c3715b2b7c5b26d3eaa469597bb795171736f` |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | normalized-equal to TB223 row 7 | `d54d94362ddd9431e21b5bbb725f688e100dfc46f88de796781986402dfd832e` | `3f22dfb95810fe0009dc68f021197908fec8a6883d2d2dc7e41a23c127971e53` |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | normalized-equal to TB223 row 8 | `6838510fd29a990d8440d223feeafe797fd479ad6876993274797a0032fd66ea` | `5a9919f1ab8ec739615eac3cc2dbfa37f14ea9fd5d551eb6a4ea9e81dd3cb4c7` |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | normalized-equal to TB223 row 9 | `e569120f53bf263f2764ae31d8d9990d0293a1d63f8e0e64eb41d171c433cbfe` | `0c05b1d5514aaf76e78d83b93b8013b9b4297b9ae81ab28a83b66418d6fc6ae7` |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | normalized-equal to TB223 row 10 | `0a994756bc175f6db5e4ad6287ba5ee4000db816b9f26dea6e987e4013118041` | `f153de242d5dfc376f81f9a3f03a9b90569442ea76f88c4e1f1c485a4cb54dfd` |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | normalized-equal to TB223 row 11 | `5ca7ada78891d41e9469eff83258edd09ede7207091f2ef89e00290249deab3b` | `a5db957bbbc7861be12fc4cb82a6eebc2a0de07de7defea0897a29ad096c870f` |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | normalized-equal to TB223 row 12 | `3acad495f5becac190676406916e4dddcba319b7aaedd673dfb8ed6d5ecee10b` | `393f79c52138f38dc4525c8f66b5c9e1962def3d3ac89b073ffa7930ac405963` |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | normalized-equal to TB223 row 13 | `1ebf200a448d2c35772ed6da017ba9c96726308f9444d54a9a30177f8d768d24` | `f6c5d5810e4843056360bf17445e18a649ab76742308a9d3ecf4a6819c749ad3` |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | normalized-equal to TB223 row 14 | `eb56afc68a6c75985c6ce78560807153dbc380b87baa9d903258c330460e2f7f` | `421cca3e13ad892c122493eb5c9eb10aba5e5e8b218f2e0c03c2f28091343e46` |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | normalized-equal to TB223 row 15 | `b91b731dec02b16845b7c37b5748070b516408ca5bfa84c5553fb6b7f7da5735` | `0d2a2c00203c529a0b15c9944734f1634f0c7c6008c9df50e508db1e4728415b` |
| 16 | `RegionQuadSupportCharge.SphereRegion0IsPublished` | new: TB223 row 15 log, names substituted, plus one receipt line at index 340 (347 lines); hash without the receipt line | — | `5ec986943fa90e5dc38867f33c8673f8f5190815d3fb8346c1c9c00a660a05de` |
| 17 | `RegionQuadSupportCharge.SphereRegion1IsPublished` | new: TB223 row 15 log, names substituted, plus one receipt line at index 340 (347 lines); hash without the receipt line | — | `283313a0a983d804d46adc396bd9e32558b7b98a77b5cffe694dea0eb128d8b4` |
| 18 | `RegionQuadSupportCharge.SphereRegion2IsPublished` | new: TB223 row 15 log, names substituted, plus one receipt line at index 340 (347 lines); hash without the receipt line | — | `ce7adef8ccc9c6b3ed215ae27444fb733fe852c8fdf77f97df0790890533de16` |
| 19 | `RegionQuadSupportCharge.SphereRegion3IsPublished` | new: TB223 row 15 log, names substituted, plus one receipt line at index 340 (347 lines); hash without the receipt line | — | `0a4d24d359a77e586f372dce915b98eba47211e84cd0304fdd90bdc06d68ac7d` |
| 20 | `RegionQuadSupportCharge.SphereRegion4IsPublished` | new: TB223 row 15 log, names substituted, plus one receipt line at index 340 (347 lines); hash without the receipt line | — | `55fd5b6775e4aa257a0b1eddf3a10c59cfab42edf455b4749719d4942f6334c4` |
| 21 | `RegionQuadSupportCharge.SphereRegion5IsPublished` | new: TB223 row 15 log, names substituted, plus one receipt line at index 340 (347 lines); hash without the receipt line | — | `621f38948245e3ce20581674713672cdd54a25c5ebc0b8cf198b548c6c6c3950` |
| 22 | `RegionQuadSupportCharge.SphereRegion6IsPublished` | new: TB223 row 15 log, names substituted, plus one receipt line at index 340 (347 lines); hash without the receipt line | — | `8d119e14a7f66f206da422062aee07d3665f2552c75730b898718441f46289ae` |
| 23 | `RegionQuadSupportCharge.SphereRegion7IsPublished` | new: TB223 row 15 log, names substituted, plus one receipt line at index 340 (347 lines); hash without the receipt line | — | `17ea2d5e5d74b80db6572f817091f35c0a72e32b6f52c5e59ee2e2f91375b758` |

### Receipt relations (rows 16–23)

One line per row, with this shape:

```text
SphereRegionSupportCharge region=<r> quadVertices=<Q> triangles=<T> pairs=<Q·T> boxedPairs=<B> liftPairs=<L> mapLimbs=<M> discLimbs=<D> sourceLimbs=<S> area=<units> location=<units> lift=<units> certificate=<units> total=<units> boxTests=<units> boxedLocation=<units>
```

Fixed fields (row 16 + r for region r): Q = 1052, 1052, 66, 1052, 66, 1052, 1052, 1052; T = 194, 200, 84, 188, 84, 194, 194, 198; pairs = Q·T; discLimbs = 2 (exact disc mirror). Ranges and relations: DEFN D7 table, verbatim. Additionally liftPairs ≤ boxedPairs ≤ pairs, boxedLocation ≤ location, total = area + location + lift + certificate.

### Pessimistic time

| Row | Basis | Pessimistic | Margin to 600 s |
|---|---|---|---|
| 16, 17, 19, 21, 22, 23 | fixture ≤ 9.14 s + product location ≤ 12 s + replay ≤ 24 s + certificates ≤ 2.6 s | 47.7 s | 12.6× |
| 18, 20 | 5,544 pairs | ≤ 12 s | ≥ 50× |
| 1–5, 8–15 | measured in TB223 | ≤ 9.07 s | ≥ 66× |
| 6, 7 | inherited, unchanged; measured in TB223 | 46.19 s, 83.12 s | 13.0×, 7.2× (measured) |

Open risk: the 12 s per region apportions TB221 row 1047's 36.0 s of support time. Region 0 was measured at about 7.5 s (rows 1051, 1060). If one region took all 36.0 s, its row would take 119.7 s, a 5.0× margin.

## Mirror (scratch only, not for commit)

| File | SHA-256 |
|---|---|
| `disc.py` (exact embedding mirror) | `b09be3b07585414306675c247bcbb09d24e84657a4f40f773b81ae5f1137de90` |
| `disc_sizes.py` | `49587073e775b0c3be2f1c2d2bd39ad645052efb5d44dec7efe73dd94156ace6` |
| `bounds.py` | `1d64f11ca5163bde8bab4b99fe4045225da67295e5fdbe6186dc3156d3e990a5` |
| `relations.py` | `0e427e47f66a13a9f125ebc2fab18e236f0f9a0be50defa7b54174fd401ac294` |
| `predict.py` | `0d092ed6dcf66a36683e12e37c2f878ddc97b6dc928bcc50901e3dbfe9381700` |

Checks:
- `disc_sizes.py` reproduces TB221 rows 1050 and 1124 for every region: vertex counts, quad counts, rotation and spokes.
- `predict.py` reproduces TB223's `log_sha256` and `normalized_sha256` for all 15 rows before deriving the templates.

## Later-turn hashes

- TB-EXEC-224 consumes the slice TSV `115f0b8d9a5e94342955447b30aa032ceaf0643ff9fc63e18975a5036f1166c7` (23 rows) and the CB-265 commit, whose post-blob is listed above.
- TB-REV-224 judges the result against DEFN D5–D7 and the STOP list in the Recommendation.
- The DEFN re-entry applies D6 to the receipts.
- Next full gate: register 6 census, 2 CB-264 and 8 CB-265 tests (membership 1215 → 1231).
