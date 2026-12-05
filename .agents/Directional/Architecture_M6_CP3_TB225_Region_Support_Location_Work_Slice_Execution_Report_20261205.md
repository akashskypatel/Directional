# TB225 — Region support location work slice (artifact-only execution)

## Situation

`M6-CP3-TB-EXEC-225-SUPPORT-LOCATION-SLICE`: 25/25 frozen rows PASS; 23/23 inherited logs equal (6 raw, 17 N1/N2), 2/2 new templates equal; immutable preflight/postflight PASS; no STOP; result `15903679124`. Independent review pending. Start `2026-12-05T00:13:01Z`. No successor execution.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Location_Work_20261204.md) D2–D5; [exact manifest](gates/Architecture_M6_CP3_CB266_TB225_Region_Support_Location_Work_Exact_Manifest.md); [compile record](Architecture_M6_CP3_CB266_P13_Region_Support_Location_Work_Code_Build_Record_20261204.md).

Repository `akashskypatel/Directional`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`, draft PR #8. Candidate `15900793828`, semantic source `7a21318f975b7524660b24438383fdfecd67a7e1`, ZIP SHA-256 `b0ec61063831c9b62d56332991f15d19ab1cd9a1ed66865ef4fd580ef4de2293`; 28/28 checks, six executable modes, eight GMP/GMPXX targets, source archive `74c28909afb483009e5fb27ec98f1bdbbe28f8aa71e8996fa56c661a50f3a909`, manifest `dd0ed59631dc9c9a199f96de2992899874deca7472431ffed9975aa32191c615`. Comparator TB224 `15892879673`, ZIP `ff90057317ced3e8e89aa9bc3852e7ce614f0567907fc12b14d1bff4a2d77aab`; 57/57 checks. Slice TSV `214863dc09c57b8d3f3cdfb90de212ea7b5ae99501fe9b737580b05078950e5e`; exact manifest `1c0ce4dfd28dc4fe9c8e316ba1b8ac1559c5538efd6d0ef84586bd579c5198c5`; all 25 predictions verified before runtime. The prefix is byte-identical to TB224 TSV.

Snapshot `144fb66e1fc34574b8c6b335eec4ee3e554fa881`, run `47452819923`, job `145458799866`, artifact `15901859854`, ZIP `0e412159335e148f0cade15a07029eccc796beca480d33ede6252045cce4ec19`; 6204/6204 checks. Harness `.agents/Directional/tools/support_location_slice_artifact_harness.sh`, executor `c66c72f2b6b060ff7066cece264febf09cbe0862`, blob `db799c24bef8610a7dffb9f16e113bb13343baf3`, SHA-256 `69f0900540ee97fb9681ff80c45b96b9bf43d5e4883e82330f5615d6fc97e29b`. Preservation patch SHA-256 `fae3de4563995eb00dd9ca289749a4b76d45a90467f455083b0ac6838f225c59`, Library `libfile_e9f59ce7c4e88191a9c822aa8ebcc1f5`. Apply run `47453712099`, result `15904070999`, log `15903842444`; digests verified and Drive patch retired. Runtime event `8088a3f5e01d894fb63e747c830844ca3d745c58`, run `47453903449`, job `145462579396`, mailbox `m6-cp3-tb225-support-location-slice`. Cleanup run `47453931847`, commit `8845dcfa9afd16bccd300ed6eea6851ee5e7e6a6`, result `15903252367`, log `15903097623`; digests verified, snapshot marker and cleanup manifest removed, no PR comments deleted. No semantic input changed.

## Assessment

TB-REV-225 correction: the candidate ZIP digest in the original report omitted `cd9a1`. The corrected full digest above matches the downloaded candidate, CB-266 record and frozen execution harness. No runtime or manifest value changed. Independent disposition: [TB-REV-225](Architecture_M6_CP3_TB_REV_225_Region_Support_Location_Work_Independent_Review_20261205.md).

Result `15903679124`, ZIP SHA-256 `c211a47984f0210bf37cc2a2eac19a6bd2abf017ae7c205118e1a3f212a02a25`, 78/78 inventory checks; harness log `15903629271`, ZIP `7732a03f0745cc9dba77147e855490d153704c18c3ae943f0b804f5f0f67fc65`; wrapper log `15903956825`, ZIP `909ec5906d4d499dac1d2bc79e0754132841d065526ed4d0e47c951d4a42084d`. Wrapper exit 0, exact executor and source match. Raw log hashes, normalized hashes, all frozen inherited comparisons and both new template hashes rechecked from the downloaded result. N1 rewrites only GoogleTest elapsed fields; N2 maps CRLF to LF. No other normalization. No local binary execution, build, relink, repair, product/test/fixture/gate changes or full gate.

| Row | Test | Result | Equality | Wall s |
|---:|---|---|---|---:|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | PASS | exact | 0.00 |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | PASS | exact | 0.00 |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | PASS | exact | 0.00 |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | PASS | exact | 0.00 |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | PASS | exact | 0.00 |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | PASS | N1/N2 | 14.74 |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | PASS | N1/N2 | 17.61 |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | PASS | exact | 0.00 |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | PASS | N1/N2 | 0.02 |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | PASS | N1/N2 | 0.23 |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | PASS | N1/N2 | 0.00 |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | PASS | N1/N2 | 0.02 |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | PASS | N1/N2 | 0.45 |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | PASS | N1/N2 | 1.38 |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | PASS | N1/N2 | 11.76 |
| 16 | `RegionQuadSupportCharge.SphereRegion0IsPublished` | PASS | N1/N2 | 19.18 |
| 17 | `RegionQuadSupportCharge.SphereRegion1IsPublished` | PASS | N1/N2 | 15.26 |
| 18 | `RegionQuadSupportCharge.SphereRegion2IsPublished` | PASS | N1/N2 | 11.79 |
| 19 | `RegionQuadSupportCharge.SphereRegion3IsPublished` | PASS | N1/N2 | 17.60 |
| 20 | `RegionQuadSupportCharge.SphereRegion4IsPublished` | PASS | N1/N2 | 11.61 |
| 21 | `RegionQuadSupportCharge.SphereRegion5IsPublished` | PASS | N1/N2 | 19.16 |
| 22 | `RegionQuadSupportCharge.SphereRegion6IsPublished` | PASS | N1/N2 | 19.20 |
| 23 | `RegionQuadSupportCharge.SphereRegion7IsPublished` | PASS | N1/N2 | 15.26 |
| 24 | `RegionQuadSupport.APairOutsideItsImageBoxHasANegativeWeight` | PASS | template | 16.01 |
| 25 | `RegionQuadSupport.AQuadVertexOnItsImageBoxBoundaryIsLocated` | PASS | template | 17.63 |

Execution boundary:

```json
{
  "artifact": 15900793828,
  "source": "7a21318f975b7524660b24438383fdfecd67a7e1",
  "comparator": 15892879673,
  "planned": 25,
  "executed": 25,
  "passed": 25,
  "exact_equal": 6,
  "normalized_equal": 17,
  "template_equal": 2,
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

Total case wall time 208.91 s; longest row 22 (19.20 s). Timings are information only. No observed new regression candidate or accepted-green loss. TB220 1127/1127 remains the last strict accepted gate; TB221 prospective comparator only. Membership 1215 (1233 at next full gate); CP2 491/491; stable 67/17/50, debt1/deferred81. Production `accepted=false`; no CP3/497/D0/H4/V5 promotion. BG1 size-blind support/certificate charge, AT-4 scale risk, D5b production region sizes, replay omission risk and owner bounded precision/route B remain open. No independent review verdict claimed.

Procedural gaps: initial policy/handoff reads preceded verified snapshot; cleanup manifest was published after marker creation; complete initial checklist and tool-call ledger were not established. The read-only documentation audit reported no errors and one existing ORIENTATION size warning before closeout. No acceptance criterion changed.

## Recommendation

After formal STATUS closeout, independent `M6-CP3-TB-REV-225` judges D2–D5 and STOP conditions against the immutable result and frozen manifest. Then the support bit-cost definition re-entry covers slice 2. No successor work started.
