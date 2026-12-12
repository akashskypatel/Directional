# TB226 — Region support box storage slice (artifact-only execution)

## Situation

`M6-CP3-TB-EXEC-226-SUPPORT-BOX-STORAGE-SLICE`: 26/26 frozen rows PASS; 25 inherited logs equal (6 raw, 19 N1/N2), row 26 template equal; immutable preflight/postflight PASS; no STOP; result `15911850124`. Independent review pending. Start `2026-12-05T02:40:23Z`. No successor execution.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Box_Storage_20261205.md) D2–D4; [exact manifest](gates/Architecture_M6_CP3_CB267_TB226_Region_Support_Box_Storage_Exact_Manifest.md); [compile record](Architecture_M6_CP3_CB267_P13_Region_Support_Box_Storage_Code_Build_Record_20261205.md).

Repository `akashskypatel/Directional`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`, draft PR #8. Candidate `15909514673`, semantic source `b261f19c76dafebc2cba76564979364e730568d1`, ZIP SHA-256 `996b8c8bdce25bf04c6ab3cf3578faa0410200d41826e93561d283e124e107f1`; 28/28 checks, six executable modes, eight GMP/GMPXX targets, source archive `eb3b146c0f808875231f9066b15ae25fe59c48be6b118e1e089de8f72a34de2b`, internal manifest `ad4c893b2a2c49416055bcf45b83ea26adc5c9582b5cd6b08bfc4d47f81b4c24`. Comparator TB225 `15903679124`, ZIP `c211a47984f0210bf37cc2a2eac19a6bd2abf017ae7c205118e1a3f212a02a25`, 78/78 checks. Slice TSV `3b9218543523e02d65b0af3f68ba6d80a3fac075fa1f6360199721730f9afea6`; exact manifest `edc96e92c53af67d71f21d003cf226acb15b19999a7161a500ba79fd106224ee`. All 26 predictions verified before runtime; rows 1–25 TSV byte-equal to TB225.

Snapshot `0f6f0d1a1e2b731e7894b28bbc521e0e3cb7e20a`, run `47468969676`, job `145512711932`, artifact `15911170886`, ZIP `33be2167d2fb48402a1dd90151feffa9d2c69227e1f29ebf5b6e4fe68e97e74f`, source archive `7f371a464d0cad42c5a13b50c6154b55ce3d17ce0f6c016a5a68f36f7955b021`; 6211/6211 checks. Harness `.agents/Directional/tools/support_box_storage_slice_artifact_harness.sh`, executor `b2fd319d85c299c4ee20cb83c6d3d08f67667e30`, blob `bc906c00555d2905bc5d052437877145f92b8ba6`, SHA-256 `f19d852482519bcf4a474e7aaededa3ba219c159dd630f325b079ed0e84daa00`. Preservation patch SHA-256 `c10edd5645a116e69b505c14dbb3b68dac8eddfb9e71be2a8afc5b5f3e31edcf`, Library `libfile_6d40e1a515dc81919346d8473439888e`. Apply run `47469341491`, job `145514024460`, result `15911285478` ZIP `316773488e37a63448fabadc27940da51a2af657c41692bfe52cd39b4429d940`; Drive copy retired. Runtime event `230010919bc6ea63012f64515ab4d2ee646d09fb`, run `47469604913`, job `145514819643`, mailbox `m6-cp3-tb226-support-box-storage-slice`. Cleanup run `47469694673`, commit `ef04642f34eec580e875d074bc64de0d366c97b1`, result `15910912461` ZIP `5b87642862e027f3692edf642b0faf412248dc64a2947ceb7617e1d9fdde6b01`, log `15910479675` ZIP `20f1e01f6ab3b11199ad827970f237c6a3d719f04170b53342ea39b26a78cbd6`; digests verified, snapshot trigger and cleanup manifest removed, zero PR comments deleted.

## Assessment

Result `15911850124`, ZIP SHA-256 `144fab045885426d5a81e7eb0c6c67b11423c76cbe1d05bbed76073ba54decc6`, 81/81 inventory checks. Harness log `15911795228`, ZIP `19f73390898053909117d62ec65480325b28a32e42024d352118ef089455220c`; wrapper log `15910593282`, ZIP `c5fa29b693528a16a4a87c6a213195c7edc957c844e726e180d19a1bde85c84c`; digests verified. Wrapper exit 0, exact executor and semantic source match. Raw log hashes, normalized hashes, all frozen inherited comparisons, the new template and each selected test identity were rechecked from the downloaded result. N1 replaces only GoogleTest elapsed fields; N2 maps CRLF to LF. No other normalization. No local binary execution, build, relink, repair, product/test/fixture/gate changes or full gate.

| Row | Test | Result | Equality | Wall s |
|---:|---|---|---|---:|
| 1 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | PASS | exact | 0.00 |
| 2 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | PASS | exact | 0.00 |
| 3 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | PASS | exact | 0.00 |
| 4 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | PASS | exact | 0.00 |
| 5 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | PASS | exact | 0.00 |
| 6 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | PASS | N1/N2 | 12.29 |
| 7 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | PASS | N1/N2 | 15.38 |
| 8 | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | PASS | exact | 0.00 |
| 9 | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | PASS | N1/N2 | 0.02 |
| 10 | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | PASS | N1/N2 | 0.24 |
| 11 | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | PASS | N1/N2 | 0.00 |
| 12 | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | PASS | N1/N2 | 0.02 |
| 13 | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | PASS | N1/N2 | 0.46 |
| 14 | `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit` | PASS | N1/N2 | 1.36 |
| 15 | `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` | PASS | N1/N2 | 9.22 |
| 16 | `RegionQuadSupportCharge.SphereRegion0IsPublished` | PASS | N1/N2 | 17.29 |
| 17 | `RegionQuadSupportCharge.SphereRegion1IsPublished` | PASS | N1/N2 | 13.19 |
| 18 | `RegionQuadSupportCharge.SphereRegion2IsPublished` | PASS | N1/N2 | 9.25 |
| 19 | `RegionQuadSupportCharge.SphereRegion3IsPublished` | PASS | N1/N2 | 15.77 |
| 20 | `RegionQuadSupportCharge.SphereRegion4IsPublished` | PASS | N1/N2 | 9.24 |
| 21 | `RegionQuadSupportCharge.SphereRegion5IsPublished` | PASS | N1/N2 | 17.53 |
| 22 | `RegionQuadSupportCharge.SphereRegion6IsPublished` | PASS | N1/N2 | 17.48 |
| 23 | `RegionQuadSupportCharge.SphereRegion7IsPublished` | PASS | N1/N2 | 13.02 |
| 24 | `RegionQuadSupport.APairOutsideItsImageBoxHasANegativeWeight` | PASS | N1/N2 | 14.02 |
| 25 | `RegionQuadSupport.AQuadVertexOnItsImageBoxBoundaryIsLocated` | PASS | N1/N2 | 15.69 |
| 26 | `QuadAssemblyResourceAdmission.SupportDemandIsTheExactNumbersTheSupportHolds` | PASS | template | 9.87 |

Execution boundary:

```json
{
  "artifact": 15909514673,
  "source": "b261f19c76dafebc2cba76564979364e730568d1",
  "comparator": 15903679124,
  "planned": 26,
  "executed": 26,
  "passed": 26,
  "exact_equal": 6,
  "normalized_equal": 19,
  "template_equal": 1,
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

Total case wall time 191.34 s; longest row 21 (17.53 s). Timings are information only. Row 26 passes the independently written exact storage count (5096 for region 0), exact-number budget, one-short typed refusal and unchanged support checks. The test cannot inspect the anonymous struct; review must confirm storage members and the aggregate demand contract. No observed new regression candidate or accepted-green loss. TB220 1127/1127 remains last strict accepted gate; TB221 prospective comparator only. Membership 1215 (1234 at next full gate); CP2 491/491; stable 67/17/50, debt1/deferred81. Production `accepted=false`; no CP3/497/D0/H4/V5 promotion. SL1 pending independent review; BG1 size-aware support/certificate charge, AT-4 scale risk, D5b production region sizes, D2 inequality correction, HH2, replay omission risk and owner bounded precision/route B remain open. No independent review verdict claimed.

Procedural gaps: initial policy/handoff reads preceded verified snapshot; cleanup manifest was published after marker creation; snapshot artifact downloaded before job/inventory reconciliation; full start checklist and tool-call ledger not established. The correction for the PR-info call and workflow-run lookup was non-semantic. No acceptance criterion changed. Older evidence retained because review still requires it.

## Recommendation

After formal STATUS closeout, independent `M6-CP3-TB-REV-226` judges D2–D4 and STOP conditions against the immutable result and frozen manifest. Verify the anonymous storage members and aggregate charge independently. Then the support charge definition re-entry covers slice 2b. No successor work started.
