# TB223 — Region map bit-cost admission slice (artifact-only execution)

## Situation

`M6-CP3-TB-EXEC-223-MAP-BIT-COST-SLICE`: 15/15 frozen rows PASS; no STOP; 5/5 raw exact, 3/3 N1/N2 equal, 6/6 declared charge-only equal, 1/1 refusal equal; immutable postflight PASS; result `15872548102`. Independent review pending. Start `2026-12-04T18:00:24Z`. No successor execution.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Region_Map_Bit_Cost_Admission_20261204.md) D6–D8; [exact manifest](gates/Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Exact_Manifest.md); [compile record](Architecture_M6_CP3_CB264_P13_Region_Map_Bit_Cost_Admission_Code_Build_Record_20261204.md).

Repository `akashskypatel/Directional`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`, draft PR #8. Candidate `15869922273`, semantic source `d9121a9f5dcdc8867827c7f007b9e2b6616f965f`, ZIP `a232805910c7426828164c080ca5e12c2faac958e270ec9ef0866174d7e46a54`; 28/28 checks, source archive `6757258aa2b59eae0267b7e5fca5c24004d028df779663ee314a86abf8023552`. Frozen manifest SHA-256 `699d23127b1e942f0f0a5aac5ec697117fb21ab893c667cd9066f673603b4d25`; slice TSV `9463082e7bd0563e9b69d9ea1342221d0b1446e0d6fbf5d27539658bba2b1b87`. TB222 comparator `15855043626`, ZIP `0874e97921b1d641a8246a5cf409a31d57d29927c1fb18ae8e479b3730e47a63` (35/35); TB221 comparator `15834833236`, ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca` (2276/2276). All 15 predicted complete log hashes independently derived from comparator logs and match frozen manifest.

Snapshot `349cc0a00dd4c8e5dd31b8ee7346cdc3e66370b9`, run `47393238140`, job `145252029057`, artifact `15872355886`, ZIP `fe5afbc2a0e353e41216e910b50af45eba695411971657d5fdc9285af9df547f`, 6190/6190 checks. Harness `.agents/Directional/tools/map_bit_cost_slice_artifact_harness.sh`, executor commit `7c7d4a5f31b4bf822c581ac0f2baf1c591b3940a`, blob `54127a20ca60c2e19cccd93c8fa39315bcc7d242`, SHA-256 `933eb6bcd54bdd67165c5585a29fa59a59d15a24727f479948d2cbc3cd9cf835`. Preservation patch SHA-256 `cd93d9e8df12c415e02c55def1bd3d6b6c16cd513a7332f812422eaeb4be8ed5`, Library `libfile_2de0a21e164c8191884859ac7db23e9a`. Apply run `47394221166`, result `15871487557`, Drive patch deleted by owner connector. Runtime event `a57ecc1710267a22d204a81b5e3dbf530e548df9`, run `47394592363`, job `145257001154`, mailbox `m6-cp3-tb223-map-bit-cost-slice`. Cleanup: run 47395017845, success; cleanup commit 080d0a89d399ac6cc244baf4efd00e28480b4b93; comparison confirms trigger removed and all document preimages unchanged.

## Assessment

Result `15872548102`, ZIP SHA-256 `28a1f3358317c7faa35e9c178c52c706b8846c6ef18ed050a56a0ef6992ff488`, 39/39 inventory checks; harness log `15872072847`, ZIP `62a7881bc36bc8a4092a466e723efb41a3eb67dd95cb7242bc50d12eb7a28ecb`; wrapper log `15871903206`, ZIP `64434be3ad3a6ee7ed04363301ee1760736f4d0862e5d809e3559236183c0a96`. N1 removes only GoogleTest elapsed fields; N2 maps CRLF to LF. No other normalization. Rows 8–13 change only the declared work charge. Resource timings are information, not acceptance criteria. No local binary execution, build, relink, repair, product/test/fixture/gate changes or full gate.

| Row | Test | Result | Equality | Wall s |
|---:|---|---|---|---:|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | PASS | exact | 0.0 |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | PASS | exact | 0.0 |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | PASS | exact | 0.0 |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | PASS | exact | 0.0 |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | PASS | exact | 0.0 |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | PASS | N1/N2 | 46.19 |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | PASS | N1/N2 | 83.12 |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | PASS | exact | 0.0 |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | PASS | N1/N2 | 0.02 |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | PASS | N1/N2 | 0.24 |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | PASS | exact | 0.0 |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | PASS | exact | 0.02 |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | PASS | N1/N2 | 0.46 |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | PASS | N1/N2 | 1.35 |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | PASS | N1/N2 | 9.07 |

Measured census receipts:

```text
RegionSquareMapScaling order=row side=4 freeVertices=9 triangles=32 work=59690 maxNumeratorBits=339 maxDenominatorBits=340 minDenominatorBits=334 totalBits=12079
RegionSquareMapScaling order=row side=6 freeVertices=25 triangles=72 work=1674978 maxNumeratorBits=943 maxDenominatorBits=944 minDenominatorBits=935 totalBits=93943
RegionSquareMapScaling order=row side=9 freeVertices=64 triangles=162 work=46418764 maxNumeratorBits=2401 maxDenominatorBits=2402 minDenominatorBits=2392 totalBits=613538
RegionSquareMapScaling order=hash side=4 freeVertices=9 triangles=32 work=64031 maxNumeratorBits=339 maxDenominatorBits=340 minDenominatorBits=334 totalBits=12079
RegionSquareMapScaling order=hash side=6 freeVertices=25 triangles=72 work=2073330 maxNumeratorBits=943 maxDenominatorBits=944 minDenominatorBits=935 totalBits=93943
RegionSquareMapScaling order=hash side=9 freeVertices=64 triangles=162 work=90948797 maxNumeratorBits=2401 maxDenominatorBits=2402 minDenominatorBits=2392 totalBits=613538
```

Execution boundary (result artifact):

```json
{
  "artifact": 15869922273,
  "source": "d9121a9f5dcdc8867827c7f007b9e2b6616f965f",
  "comparator": 15855043626,
  "full_comparator": 15834833236,
  "planned": 15,
  "executed": 15,
  "passed": 15,
  "exact_equal": 5,
  "normalized_equal": 3,
  "charge_equal": 6,
  "refusal_equal": 1,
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

TB220 1127/1127 remains the last strict accepted gate. TB221 is prospective comparator only. Membership 1215 (1223 at next full gate); CP2 491/491; stable 67/17/50, debt1/deferred81. Production `accepted=false`; no CP3/497/D0/H4/V5 promotion. D5b production region sizes and owner bounded-precision decision remain open. No independent review verdict claimed.

Procedural gaps: initial policy and handoff reads preceded verified snapshot; cleanup manifest was not published at marker creation; complete mandatory start checklist and tool ledger not established. Relevant named Library skills could not be retrieved. No scope or evidence relaxation.

## Recommendation

After formal STATUS closeout, independent `M6-CP3-TB-REV-223` judges D6–D8 and STOP conditions against the immutable result and frozen manifest. Preserve all outstanding obligations. No successor work started.
