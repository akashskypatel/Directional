# TB222 — Region map scaling census slice (artifact-only execution)

## Situation

`M6-CP3-TB-EXEC-222-MAP-SCALING-SLICE`: 13/13 PASS, seven inherited logs equal (five exact, two N1/N2), six exact census receipts and six exact log shapes, no STOP. Start `2026-12-04T15:12:00Z`. No successor execution.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Region_Map_Scaling_Census_20261204.md) D4–D7; [exact manifest](gates/Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Exact_Manifest.md); [compile record](Architecture_M6_CP3_CB263_P13_Region_Map_Scaling_Census_Code_Build_Record_20261204.md).

Branch `agent/surface_cell_quad/p5-recover-bridge-healing`, repository `akashskypatel/Directional`, draft PR #8. Candidate `15854196850`, source `53b30bb01cb940d6c41dbc55f176f34c0c76c536`, ZIP SHA-256 `73f9225e6060f7e3692156c1cf9f1e7e8f299bec47c08f8f0803bf75335db1c6`; manifest `4aa319e7a96dbc3391caa40736cb0fa62dd7404051129c999c9127322c84e44b` (28/28); source archive `1bf0a75db847ce290d8b070b7c4f71a0a1f5309c0d2c835a125ff1b8b71a4306`. Source metadata/PAX commit, five clean source-status files and GMP compile-only boundary verified. Comparator `15834833236`, ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`, manifest `52ef338c7cca62c45716991b59fe4f91fc26150931343ae8e945cb6735be7dae` (2276/2276). All seven inherited raw/normalized checksums matched the frozen baseline.

Snapshot: `82b767c0e9b680dceeb097e78ed8caf14818da01`; run `47362447458`, job `145143425779`, artifact `15854752060`, ZIP `86670e440234f44c1f62bc6c4fde58c2c36c0ad1ac57b9a6e366f519b77f6e62`; source archive `41fb0729552b3eb42861dc8115b9dc39361aa3903b5a8d8d7ea3257a46cdf4e5`; 6182/6182 checks. Exact manifest SHA-256 `eb9d54ed9590989f666dbb5ae4cbadaa64d39642e8b439a18e6a79b811b194e9`; frozen 13-row TSV `54a050789aed4d1dea71a81ac3ce1342ce42fc63812408d92e2dfec36fe7d365`. Prior 1134-row TSV `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`.

Harness `.agents/Directional/tools/map_scaling_slice_artifact_harness.sh`, executor commit `8620f72bbd5d2db9413ae3b7a756c217c2057f27`, blob `f267da1232dbf38d88da453ab88aa9a8e573ccd0`, SHA-256 `8772c79b214b900f40e6f978841b2a24c9b277ed32538968b03735255417e2b3`. Syntax and patch checks passed. Preservation patch `Directional__M6-CP3-TB-EXEC-222-MAP-SCALING-SLICE__base-82b767c0e9b6__work-preservation.patch`, SHA-256 `8eeea6bd3264020705b9a168a004e72039d0cf3f5074769fa3c8e339de32a5e4`, Library `libfile_6787c4330ca4819199d7932ed05eed7a`. Apply event `6621870c49098a56a3cc05237c6b5b2c37af0b1b`, run `47363918715`, job `145148730160`, mailbox `m6-cp3-tb222-harness` success. Result `15854818621`, ZIP `b8fe09fb432e56ef7b9d9cd09139e0833cd517ca9f4648703fea57337ee01d25`; log `15854528790`, ZIP `836f03eb416db751e9b73127f2f0c90580955abc6ca6116b16d07bd0ad720cb4`; both verified. Owner deletion of Drive patch ID `1eO2ZCDW0d2E1mcskBENktIV_2s6wgLUa` succeeded.

Runtime event `cd41a628adb31fc5b3acfcec8b3ef19e353c4bb0`; run `47364201435`, runtime job `145149846661`, mailbox `m6-cp3-tb222-map-scaling-slice`. Dispatcher request slot is durable and must not be removed. The frozen harness downloads and verifies both artifacts, compares complete logs, applies the 600 s timeout, saves all receipts and preserves a postflight inventory. No local product execution, rebuild, relink, test/product/fixture edits or full-gate run. No promotion; TB220 1127/1127 remains accepted; TB221 comparator only; CP2 491/491, stable 67/17/50, debt1/deferred81, production accepted=false.


## Assessment

Runtime attempt 1, mailbox success, event/source identity match. Result artifact `15855043626`, ZIP SHA-256 `0874e97921b1d641a8246a5cf409a31d57d29927c1fb18ae8e479b3730e47a63`, exact inventory 35/35. Harness log `15856361494`, ZIP `bd82090fef341487a3b6109473301dfa9b0c83f4502535521445e986514ebf62`; wrapper log `15855043635`, ZIP `523b7517b5cb99b01c14a97fa530681ee53fc9c097e2cb1d44291e35c0e7cb9a`; all three ZIP hashes verified. Runtime job `145149846661` success, harness exit 0. Local verification independently checks ordered identities, exit markers, raw SHA-256, complete inherited logs and census receipts. Preflight and postflight PASS. Exact package/source/fixture bytes unchanged. Total case wall time 130.26 s; peak reported resident memory 45740 KiB; no causal hosted-runner performance attribution. Each row below 600 s. N1 timing fields only; N2 CRLF only. No other normalization. Row 7 retains the full prior log, including the 334 existing fixture diagnostics.

| Row | Comparator | Test | Result | Equality | Wall s |
|---:|---:|---|---|---|---:|
| 1 | 1128 | `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` | PASS | exact | 0.00 |
| 2 | 1129 | `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` | PASS | exact | 0.00 |
| 3 | 1130 | `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` | PASS | exact | 0.00 |
| 4 | 1131 | `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` | PASS | exact | 0.00 |
| 5 | 1132 | `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` | PASS | exact | 0.00 |
| 6 | 1133 | `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` | PASS | N1/N2 | 46.23 |
| 7 | 1134 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | PASS | N1/N2 | 83.29 |
| 8 | - | `RegionSquareMapScaling.RowOrderedDiscOfSide4` | PASS | receipt exact; shape exact | 0.00 |
| 9 | - | `RegionSquareMapScaling.RowOrderedDiscOfSide6` | PASS | receipt exact; shape exact | 0.02 |
| 10 | - | `RegionSquareMapScaling.RowOrderedDiscOfSide9` | PASS | receipt exact; shape exact | 0.24 |
| 11 | - | `RegionSquareMapScaling.HashOrderedDiscOfSide4` | PASS | receipt exact; shape exact | 0.00 |
| 12 | - | `RegionSquareMapScaling.HashOrderedDiscOfSide6` | PASS | receipt exact; shape exact | 0.02 |
| 13 | - | `RegionSquareMapScaling.HashOrderedDiscOfSide9` | PASS | receipt exact; shape exact | 0.46 |

### Measured receipts (byte for byte equal to D4)

```text
RegionSquareMapScaling order=row side=4 freeVertices=9 triangles=32 work=398 maxNumeratorBits=339 maxDenominatorBits=340 minDenominatorBits=334 totalBits=12079
RegionSquareMapScaling order=row side=6 freeVertices=25 triangles=72 work=2883 maxNumeratorBits=943 maxDenominatorBits=944 minDenominatorBits=935 totalBits=93943
RegionSquareMapScaling order=row side=9 freeVertices=64 triangles=162 work=23112 maxNumeratorBits=2401 maxDenominatorBits=2402 minDenominatorBits=2392 totalBits=613538
RegionSquareMapScaling order=hash side=4 freeVertices=9 triangles=32 work=434 maxNumeratorBits=339 maxDenominatorBits=340 minDenominatorBits=334 totalBits=12079
RegionSquareMapScaling order=hash side=6 freeVertices=25 triangles=72 work=3416 maxNumeratorBits=943 maxDenominatorBits=944 minDenominatorBits=935 totalBits=93943
RegionSquareMapScaling order=hash side=9 freeVertices=64 triangles=162 work=27429 maxNumeratorBits=2401 maxDenominatorBits=2402 minDenominatorBits=2392 totalBits=613538
```

No accepted-green loss, receipt discrepancy, new diagnostic or new product regression observed. The six synthetic tests are not production-region size evidence. Stable 67/17/50, debt1/deferred81; CP2 491/491; TB220 1127/1127 last strict accepted full gate, TB221 prospective comparator only. Membership remains 1215; six new tests register only at the next full gate. Production `accepted=false`, route B pending in parallel. No CP3/497/D0/H4/V5 promotion. D6 decision is owned by independent TB-REV-222; do not claim a review verdict here.

Temporary state: Cleanup trigger `ebf07ea087b28d7726356019e5117843910b7af7`; verification remains required before STATUS COMPLETE.

Procedural gaps: initial policy/handoff reads preceded verified snapshot; cleanup inventory was not published at marker creation; complete mandatory start checklist and turn-wide tool ledger not established. Evidence checks passed independently of these gaps. No change to product, tests, fixtures, manifests, thresholds, validators or reusable workflow permissions. No local product binary execution or compile.

## Recommendation

Only after formal STATUS closeout, `M6-CP3-TB-REV-222` independently reviews the frozen result, D6 preconditions and exact receipts, then applies the D6 decision rule. Preserve TB221 row 1134 prospective full-log authority and all carried obligations. No successor work started.
