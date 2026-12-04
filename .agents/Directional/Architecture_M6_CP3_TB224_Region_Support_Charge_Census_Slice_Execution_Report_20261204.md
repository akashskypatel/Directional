# TB224 — Region support charge census slice (artifact-only execution)

## Situation

`M6-CP3-TB-EXEC-224-SUPPORT-CHARGE-CENSUS-SLICE`: 23/23 frozen rows PASS; 15/15 inherited logs equal (7 exact, 8 N1/N2), 8/8 new templates and D7 receipts PASS; immutable preflight/postflight PASS; no STOP or census cost-model miss; result `15892879673`. Independent review pending. Start `2026-12-04T21:42:30Z`. No successor execution.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Bit_Cost_Admission_20261204.md) D5–D7; [exact manifest](gates/Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Exact_Manifest.md); [compile record](Architecture_M6_CP3_CB265_P13_Region_Support_Charge_Census_Code_Build_Record_20261204.md).

Repository `akashskypatel/Directional`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`, draft PR #8. Candidate `15891611730`, semantic source `775cb10c32955815449282e84a1fc28ece5d90ac`, ZIP SHA-256 `cdd225a46d18d0b5f711ff50cb1725c2f415b21e2d6fd4279589afcd999c4ef6`; 28/28 checks, six executable modes, source archive `f4da74a8de04665493fbc7ec511ba73d69f0d0115851d753d6dbc2a541f43354`. Comparator TB223 result `15872548102`, ZIP `28a1f3358317c7faa35e9c178c52c706b8846c6ef18ed050a56a0ef6992ff488`; 39/39 checks. Slice TSV `115f0b8d9a5e94342955447b30aa032ceaf0643ff9fc63e18975a5036f1166c7`; exact manifest `72ec199e68bc295afa8754123d45125626e8195ce8cc9225d80fc5dc41fec843`; all 23 predictions derived and checked before runtime.

Snapshot `f5c26a4f9b61d547277911e09b99af7cea096451`, run `47431332133`, job `145385290243`, artifact `15893468040`, ZIP `76024b509007894863952f1ffa21daebb0e1d254f179f1e3cee85856f247d99f`; 6197/6197 checks. Harness `.agents/Directional/tools/support_charge_slice_artifact_harness.sh`, executor `91f6727dd3066fbe0231bca9c9797a32b0202c6c`, blob `0e3eccd199a59661b14c31214a81adb916b307d0`, SHA-256 `eb3f2758d52b4b599ac9f61714a36708a626c27b10844d2dc8301604eb838181`. Preservation patch SHA-256 `bde64ad8ef591c2b980e5f725bf20d8a46419b3759f451fb897c8147200ef9c5`, Library `libfile_4955ce5d8ec88191be6e1711bed0a86e`. Apply run `47431986224`, result `15891608954`, log `15891618854`; digests verified and Drive patch retired. Runtime event `44ad027cd418583ab64f70b41e8882d7a0d0b3f2`, run `47432362580`, job `145389012237`, mailbox `m6-cp3-tb224-support-charge-census-slice`. Cleanup run `47432441427`, commit `1ff0aee88d15d0e7601870de8a9c0d325cba5111`, result `15893214675`, log `15892199475`; digests verified, snapshot marker and cleanup manifest removed, no PR comments deleted. No semantic input changed.

## Assessment

Result `15892879673`, ZIP SHA-256 `ff90057317ced3e8e89aa9bc3852e7ce614f0567907fc12b14d1bff4a2d77aab`, 57/57 inventory checks; harness log `15894405713`, ZIP `859eab0fbee8a54ce369a63b741b07aa1c68a0f86aee7b3bfa3122d51a48b0a7`; wrapper log `15893961244`, ZIP `edc3954127e09264c0583c055ae29e61ed4a1b907505faf296e222650b1ca017`. Wrapper exit 0, exact executor and source match. Raw log hashes, normalized hashes, frozen inherited comparisons, new template hashes and D7 receipt relations rechecked from downloaded result. N1 rewrites only GoogleTest elapsed fields; N2 maps CRLF to LF. No other normalization. No local binary execution, build, relink, repair, product/test/fixture/gate changes or full gate.

| Row | Test | Result | Equality | Wall s |
|---:|---|---|---|---:|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | PASS | exact | 0.00 |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | PASS | exact | 0.00 |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | PASS | exact | 0.00 |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | PASS | exact | 0.00 |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | PASS | exact | 0.00 |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | PASS | N1/N2 | 34.33 |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | PASS | N1/N2 | 61.98 |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | PASS | exact | 0.00 |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | PASS | N1/N2 | 0.01 |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | PASS | N1/N2 | 0.19 |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | PASS | exact | 0.00 |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | PASS | N1/N2 | 0.02 |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | PASS | N1/N2 | 0.36 |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | PASS | N1/N2 | 1.08 |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | PASS | N1/N2 | 7.09 |
| 16 | `RegionQuadSupportCharge.SphereRegion0IsPublished` | PASS | template | 18.19 |
| 17 | `RegionQuadSupportCharge.SphereRegion1IsPublished` | PASS | template | 12.23 |
| 18 | `RegionQuadSupportCharge.SphereRegion2IsPublished` | PASS | template | 6.66 |
| 19 | `RegionQuadSupportCharge.SphereRegion3IsPublished` | PASS | template | 15.50 |
| 20 | `RegionQuadSupportCharge.SphereRegion4IsPublished` | PASS | template | 6.60 |
| 21 | `RegionQuadSupportCharge.SphereRegion5IsPublished` | PASS | template | 18.36 |
| 22 | `RegionQuadSupportCharge.SphereRegion6IsPublished` | PASS | template | 18.37 |
| 23 | `RegionQuadSupportCharge.SphereRegion7IsPublished` | PASS | template | 11.83 |

Measured census receipts (exact raw lines):

```text
SphereRegionSupportCharge region=0 quadVertices=1052 triangles=194 pairs=204088 boxedPairs=4101 liftPairs=1190 mapLimbs=24 discLimbs=2 sourceLimbs=28 area=696154 location=1508303511 lift=7477173 certificate=37624063 total=1554100901 boxTests=16904785 boxedLocation=38106722
SphereRegionSupportCharge region=1 quadVertices=1052 triangles=200 pairs=210400 boxedPairs=5666 liftPairs=1210 mapLimbs=14 discLimbs=2 sourceLimbs=18 area=195081 location=434359081 lift=3105196 certificate=16762437 total=454421795 boxTests=9243650 boxedLocation=12761844
SphereRegionSupportCharge region=2 quadVertices=66 triangles=84 pairs=5544 boxedPairs=541 liftPairs=148 mapLimbs=6 discLimbs=2 sourceLimbs=4 area=17133 location=2483181 lift=53794 certificate=179941 total=2734049 boxTests=173351 boxedLocation=208389
SphereRegionSupportCharge region=3 quadVertices=1052 triangles=188 pairs=197776 boxedPairs=3999 liftPairs=1192 mapLimbs=20 discLimbs=2 sourceLimbs=24 area=480528 location=1042024109 lift=6040499 certificate=30002631 total=1078547767 boxTests=15070100 boxedLocation=27025837
SphereRegionSupportCharge region=4 quadVertices=66 triangles=84 pairs=5544 boxedPairs=352 liftPairs=134 mapLimbs=2 discLimbs=2 sourceLimbs=4 area=6120 location=1032389 lift=46652 certificate=180980 total=1266141 boxTests=114115 boxedLocation=63023
SphereRegionSupportCharge region=5 quadVertices=1052 triangles=194 pairs=204088 boxedPairs=4828 liftPairs=1193 mapLimbs=26 discLimbs=2 sourceLimbs=30 area=771545 location=1651943849 lift=8504146 certificate=41990703 total=1703210243 boxTests=17589418 boxedLocation=47016736
SphereRegionSupportCharge region=6 quadVertices=1052 triangles=194 pairs=204088 boxedPairs=3583 liftPairs=1193 mapLimbs=24 discLimbs=2 sourceLimbs=28 area=704660 location=1539917681 lift=7256545 certificate=37348699 total=1585227585 boxTests=16212005 boxedLocation=36409257
SphereRegionSupportCharge region=7 quadVertices=1052 triangles=198 pairs=208296 boxedPairs=5766 liftPairs=1209 mapLimbs=14 discLimbs=2 sourceLimbs=18 area=195723 location=438151594 lift=3120451 certificate=16684950 total=458152718 boxTests=9298429 boxedLocation=13632210
```

Execution boundary:

```json
{
  "artifact": 15891611730,
  "source": "775cb10c32955815449282e84a1fc28ece5d90ac",
  "comparator": 15872548102,
  "planned": 23,
  "executed": 23,
  "passed": 23,
  "exact_equal": 7,
  "normalized_equal": 8,
  "template_equal": 8,
  "receipt_valid": 8,
  "cost_model_misses": [],
  "preflight": true,
  "postflight": true,
  "compile": false,
  "configure": false,
  "relink": false,
  "repair": false,
  "benchmark": false,
  "unexecuted": []
}
```

Total case wall time 212.80 s; maximum census row 18.37 s (row 22); no census >60 s. Row 7 is inherited (61.98 s, previously 83.12 s), not a census cost-model miss. No new observed regression or stable event. TB220 1127/1127 remains the last strict accepted gate; TB221 prospective comparator only. Membership 1215 (1231 at next full gate); CP2 491/491; stable 67/17/50, debt1/deferred81. Production `accepted=false`; no CP3/497/D0/H4/V5 promotion. D5b production region sizes, support charge definition and owner bounded precision/route B remain open. No D6 branch decision or independent review verdict claimed.

Procedural gaps: initial policy/handoff reads preceded verified snapshot; cleanup manifest not published at marker creation; full start checklist and tool-call ledger not established. Continuation handoff apply run 47432872059 failed before commit because I used commas instead of semicolons in intended_paths; result 15892419916 and log 15894800718 verified. Superseded by the complete closeout patch. No acceptance criterion relaxed.

## Recommendation

After formal STATUS closeout, independent `M6-CP3-TB-REV-224` judges D5–D7 and STOP conditions against the immutable result and frozen manifest. Then the support bit-cost definition re-entry applies D6. No successor work started.
