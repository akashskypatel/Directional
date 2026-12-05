# TB227 — Region support exact arithmetic charge slice (artifact-only execution)

## Situation

`M6-CP3-TB-EXEC-227`: 32/32 frozen rows PASS; 5 exact, 25 N1/N2, 2 template. Immutable preflight and postflight PASS. Result `15946492790`. No STOP. Independent review pending. No successor execution.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Charge_20261205.md), including template pin reconciliation; [exact manifest](gates/Architecture_M6_CP3_CB268_TB227_Region_Support_Charge_Exact_Manifest.md); [compile record](Architecture_M6_CP3_CB268_P13_Region_Support_Charge_Code_Build_Record_20261205.md); [original preflight stop](Architecture_M6_CP3_TB227_Region_Support_Charge_Preflight_Stop_20261205.md). The original attempt executed zero rows; it remains invalid-attempt provenance. The definition and manifest pins were reconciled before resumption, not from candidate runtime.

- Repository `akashskypatel/Directional`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`, draft PR #8. Original start `2026-12-05T04:37:13Z`; current resumption `2026-12-05T18:07:49Z`; entry beacon commit `c81c94df7f7e4cc89c3d7171569ae8c7bfb6149e`.
- Source snapshot `4ab219672f8ac3612f4805b27ea2cb1c85692fc4`, run `47549698763`, job `145766357399`, artifact `15945496002`, ZIP `5c1a0a4ed69800cc1da04065d17da816d03aef9ad4d715994ccf1941b3cf2b22`, source archive `95fa525e94663632f7722ec100b29d65b1a0a77c2f944096838d5b1f417005d0`; 6219/6219 checks. The subsequent entry commit changes only STATUS. Candidate/archive and snapshot have byte-equal `src`, `include`, `tests`, `benchmarks`, `cmake`, and `CMakeLists.txt` (443 files).
- CB268 candidate `15915406645`, source `0b8d2fe6639bf9dcf82a1a7fb16645f0bc1dbc5c`, ZIP `3d19edf216807bfecf46ebbacf1b3e7a3371c6436d5213b0b145c5f31e575711`; 28/28 internal checks, 6 executable modes, 2 static libraries, GMP/GMPXX links, clean compile-only boundary. Source archive `8bf07b84b7400fd90682bd54b2c8327f9d9e32025f592bf2be48d2eda894a04f`. TB226 comparator `15911850124`, ZIP `144fab045885426d5a81e7eb0c6c67b11423c76cbe1d05bbed76073ba54decc6`, 81/81 checks; TB221 prospective comparator `15834833236`, ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`, 2276/2276 checks.
- Slice TSV `90b5c685725a5b45c8803a820baa22fb54ae3bd83806e38dce8542e70053d39e`; exact manifest `b714fb0a6f598fad72c1fe8e2f5d7c4b0184beed870d45b5c6c953dca3546d81`; reconciled definition `726b04ce243268ac27f108957273712aef9919c72c9d6425f5572d1787187865`. All 32 pins re-derived from independent immutable comparator artifacts before candidate execution. Rows 1–26 TSV byte-equal prefix of TB226. The compiled archive retains the original definition/manifest; their historical digests and the reconciled executor digests were checked separately. No package bytes repaired.
- Harness `.agents/Directional/tools/support_arithmetic_charge_slice_artifact_harness.sh`, executor `a4405c29152d44d0e2d946809e530ac2db6479c9`, Git blob `84b52e067cef9a437ef4b2330efe99d861674001`, SHA-256 `2fb4957d6d8aa8c35300950767974def8521afc215cd4d30fe4a40767fe0c935`. Preservation patch `6fe419cd700aa0e5b0cd13e456dd82cc216847ca3a83c107c31f364d062bcc86`, Library `libfile_efcb18eeef408191af2322a62aaa5a2e`; Drive copy `1KdfrA2qLtam4c1-NuXHDNxsf2eJpXhkB` retired successfully. Apply run `47552261068`, job `145774590180`, result `15946740589` ZIP `ffebbcfcef5e8fc11bd20356e046e2d5b1460f7c95a816badfe1946b4a527646`, log `15946655907` ZIP `a4e82eb37701a3db109e4bf445e65db9c5acedfcfe8e9812984038a253581907`; verified.
- Runtime event `1e673e2245ca38cb33f355cc1375a468f708ebd0`, run `47552416393`, job `145775019850`, mailbox `m6-cp3-tb227-resumed-runtime`. Result `15946492790`, ZIP `322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf`, 99 internal checks. Harness log `15946945928`, ZIP `2c868ad24df1dc59fbd0ee0cf735c420a85814abf56961f261e4d9172807ab6c`; wrapper log `15946801343`, ZIP `a76ef88de65a6318b0b0411eb658ec0583ae82fdc72c7961ac163a1ffd33fb47`. Archive hashes verified.
- Cleanup: Snapshot marker removal requested by cleanup event cf7b22c0c67c67c56fddab479d7c9d6fd9479a2a; final beacon requires successful cleanup verification.

## Assessment

The executor retained all six packaged executable modes and used the compiled API test binary with executable-relative archived fixtures. Only the exact selected compiled API test ran in each fresh process. No local product execution, configure, compile, relink, repair, source/test/fixture/selector edits, benchmark or full gate. N1 normalizes integer elapsed times in the three GoogleTest footer lines; N2 maps CRLF to LF. The downloaded result was checked independently against the original frozen row order, identities, raw comparator logs, normalized pins, process results, and result inventory.

| Row | Test | Result | Log equality | Wall s |
|---:|---|---|---|---:|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | PASS | exact | 0.0 |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | PASS | exact | 0.0 |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | PASS | exact | 0.0 |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | PASS | exact | 0.0 |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | PASS | exact | 0.0 |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | PASS | N1/N2 | 17.98 |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | PASS | N1/N2 | 21.68 |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | PASS | N1/N2 | 0.0 |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | PASS | N1/N2 | 0.02 |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | PASS | N1/N2 | 0.3 |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | PASS | N1/N2 | 0.0 |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | PASS | N1/N2 | 0.03 |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | PASS | N1/N2 | 0.57 |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | PASS | N1/N2 | 1.72 |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | PASS | N1/N2 | 14.03 |
| 16 | `RegionQuadSupportCharge.SphereRegion0IsPublished` | PASS | N1/N2 | 23.67 |
| 17 | `RegionQuadSupportCharge.SphereRegion1IsPublished` | PASS | N1/N2 | 18.61 |
| 18 | `RegionQuadSupportCharge.SphereRegion2IsPublished` | PASS | N1/N2 | 14.15 |
| 19 | `RegionQuadSupportCharge.SphereRegion3IsPublished` | PASS | N1/N2 | 21.76 |
| 20 | `RegionQuadSupportCharge.SphereRegion4IsPublished` | PASS | N1/N2 | 13.95 |
| 21 | `RegionQuadSupportCharge.SphereRegion5IsPublished` | PASS | N1/N2 | 23.83 |
| 22 | `RegionQuadSupportCharge.SphereRegion6IsPublished` | PASS | N1/N2 | 23.77 |
| 23 | `RegionQuadSupportCharge.SphereRegion7IsPublished` | PASS | N1/N2 | 18.49 |
| 24 | `RegionQuadSupport.APairOutsideItsImageBoxHasANegativeWeight` | PASS | N1/N2 | 19.69 |
| 25 | `RegionQuadSupport.AQuadVertexOnItsImageBoxBoundaryIsLocated` | PASS | N1/N2 | 21.74 |
| 26 | `QuadAssemblyResourceAdmission.SupportDemandIsTheExactNumbersTheSupportHolds` | PASS | N1/N2 | 14.73 |
| 27 | `RegionQuadSupport.ABudgetSpentPartwayThroughLocationIsRefused` | PASS | N1/N2 | 15.17 |
| 28 | `RegionQuadSupport.RefusesEachTamperForItsOwnReason` | PASS | N1/N2 | 14.45 |
| 29 | `RegionQuadSupport.UniformWeightLiftIsRefusedAtACensusQuadHit` | PASS | N1/N2 | 14.83 |
| 30 | `AssembledQuadMeshGeometry.SphereQualityDiagnosisBindsImplicatedFacesToPhi` | PASS | N1/N2 | 14.85 |
| 31 | `RegionQuadSupport.EverySphereRegionIsChargedItsReplayedArithmetic` | PASS | template | 23.95 |
| 32 | `RegionQuadSupport.EverySphereRegionIsSupportedWithinAnEighthOfTheWorkLimit` | PASS | template | 17.91 |

Execution boundary:

```json
{
  "artifact": 15915406645,
  "source": "0b8d2fe6639bf9dcf82a1a7fb16645f0bc1dbc5c",
  "comparator": 15911850124,
  "prospective_comparator": 15834833236,
  "planned": 32,
  "executed": 32,
  "passed": 32,
  "exact_equal": 5,
  "normalized_equal": 25,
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

Sum of measured case wall times 371.88 s. Timing is information only. Row 27 passes its declared location-boundary re-pin. Rows 28–30 preserve refusal/geometry witnesses; row 31 passes all eight regions at the replay-derived arithmetic and unit-charge bounds; row 32 passes all eight supports at one eighth of the work limit. These are runtime observations of the frozen tests, not independent static review or production acceptance. The overflow branch remains unmeasured, as declared in D4. No observed new regression candidate or accepted-green loss.

TB220 1127/1127 strict; TB221 prospective comparator only; membership 1215; next full gate projection 1236 vs 1240 remains unresolved. CP2 491/491; stable 67/17/50, debt1/deferred81; production `accepted=false`. No promotion. Certificate charge (slice 2c), production pair counts, route B and bounded precision remain open.

Procedural gaps: relevant repository policy and evidence were inspected, but the full mandatory start-checklist/skill review and tool-call ledger cannot be attested. The source snapshot and artifacts were verified without changing frozen acceptance authority.

## Recommendation

After formal closeout only, `M6-CP3-TB-REV-227` independently evaluates the frozen scope, D1–D8 and the STOP conditions against this immutable result. Do not run a candidate or start slice 2c in the review until its authority permits.
