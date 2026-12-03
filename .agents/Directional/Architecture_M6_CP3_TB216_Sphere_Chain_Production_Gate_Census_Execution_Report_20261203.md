# M6-CP3-TB-EXEC-216 — sphere chain production gate census execution record

## Situation

All 1119 frozen cases PASS. The production gate census row records the complete receipt, including `accepted=false`. This is a measurement result, not a failing test. Independent review must judge the receipt and select the CH3 route. No rerun.

## Background

- Branch: agent/surface_cell_quad/p5-recover-bridge-healing; PR #8 remains draft.
- Candidate: artifact 15711345525; semantic source and executor a834782e668e6a75ad8dd33903707d13b5854392; compile run 47091113177, job 144200244354.
- Candidate ZIP SHA256 ba3e8244d9d585a4784165dd9f14d7b300ebe3def997511d442bf63568a6b409; root manifest e3e19f48f5d88b08c2bd6ba378bdfafa197ee46eb4570f0db3b9aa8ffbf56f95; source archive f8e77af44ce676c19c58d8aaa7c7601d82a24575ee8d796aed3c068b22f683b5.
- Comparator: artifact 15700898951, candidate 15695477419, source 4992a71ecd33fef9366286c4b4f8c35d55cd8fec; ZIP SHA256 65f5a9508a6498b64da893db67b087ad1948f23a9f8355380ff01bf88f52a295; root manifest 67ed2f1583330006bc4299a1587b97d2ca7ef8067a9957127098ddd985efefab.
- Exact manifest: gates/Architecture_M6_CP3_CB257_TB216_Sphere_Chain_Production_Gate_Census_Exact_Manifest.md; SHA256 3aa745e07edf3eb9dcc802f85846be0cd1e6494adb53013b57be804324e30c15.
- Case TSV SHA256 62016608a4fb98423337aa7fd863d4b4ee41e7737ceb2a0955d51b88ebc3d10f; prior TSV prefix SHA256 af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6.
- Deferred ledger SHA256 fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce; harness SHA256 423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c.

Authority: [CB-257 build](Architecture_M6_CP3_CB257_P13_Sphere_Chain_Production_Gate_Census_Code_Build_Record_20261203.md), [exact manifest](gates/Architecture_M6_CP3_CB257_TB216_Sphere_Chain_Production_Gate_Census_Exact_Manifest.md), [definition](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Production_Gate_Census_20261203.md), [adversarial review CH1–CH5](Architecture_M6_CP3_TB_REV_215_Adversarial_Review_20261203.md).

## Assessment

Candidate checks 28/28, comparator checks 2244/2244, source snapshot checks 6135/6135 passed. The candidate records GMP/GMPXX linkage, no runtime execution, clean source statuses and eight build targets. Harness self-test 30/30 and manifest self-check passed. No local product binary execution. The gate contains 1118 unchanged inherited rows and row 1119 RegionQuadMeshChain.SphereChainMeshFinalSurfaceGateReceipt; 81 deferred rows; membership 1200.

Snapshot run 47102092068, artifact 15716471464, source acfe2dbb3761070e0729bf74cf6b39f1f32a8110, ZIP SHA256 b86027798c8cc9596ebf89c326781f944e9b97a0b0e2a9b2c31f333401230bc7. Cleanup run 47102839573 succeeded; commit ef7ed901d366b3f8e2285918e5837f48e9895d4b removes only the snapshot trigger and cleanup manifest.

Execution request commit `42390b6b5c03f55362504abc48fd80bef9848b09`; request SHA-256 `2fe7eae9e96829d1218887691b492c49c31bc5fa35047d72c470838b0b155831`; mailbox key `m6-cp3-tb216-sphere-chain-production-gate-census`. [Run 47102687342](https://github.com/akashskypatel/Directional/actions/runs/47102687342), attempt 1, runtime job `144240539593`, mailbox job `144287899020`. Both schema validations, parse, executor checkout and harness contract verification PASS. Runtime completed 2026-12-03T13:29:27Z; mailbox success published 13:29:56Z. No duplicate dispatch.

### Terminal evidence

- Result artifact `15724976759`; ZIP SHA-256 `615b706bf900b0d68e8a4301e18b740575cf95da8aaed758f86d100ff670a3be`; root manifest `0245613f913b3b04aa33d21d5b1cbe91daff92eaae9e8db4d29d860c3fe7795d`. Exact ZIP inventory and all 2246/2246 checksums match. Harness diagnostic `15724542257`, ZIP `11293b6ac94efec82e3e1f329235f22649842a7001167907fdd5035c10ac898e`; wrapper diagnostic `15724881872`, ZIP `0c42530685f5b90c1742cb315e8f46a15b67d091d2983cbb786528890f8d4cda`. All three outer digests match the mailbox and run artifact inventory. Wrapper confirms event, executor, source, turn and harness; exit 0. Boundary: compile/relink/configure/benchmark false; postflight true. No abnormal, missing, skipped, duplicate, control-bad, unexpected-pass, later-positive-red or red-site-bad records.
- All 1119 ledger rows match the frozen manifest identities, binaries, filters and verdicts. Each raw log hash matches its ledger entry. Each row has exit 0, one RUN, one OK, one PASS, no skip, and resource records match the execution command and exit. Membership is exactly 1119 gated + 81 deferred = 1200. All 1118 inherited logs equal TB215: 793 raw-exact and 325 equal after N1 (GoogleTest timing fields only) and N2 (CRLF to LF). Independent diff inspection finds no other changed line classes. No premise, inherited-difference or derivation STOP. Row 1110 PASS; row 1119 PASS, 64 lines, no issue or missing-rail entries. The post-run premise fields are present: strict and provenance validation true, source-authoritative validation true, eight singularity targets for eight singularities, positive sample counts. Ordered boundaries, authoritative rails and local sheet compatibility true.
- Cost: 4476.00 s -> 4477.14 s for 1118 common rows (+0.0255%), all TB216 rows 4806.74 s. Largest common-row increase and maximum common-row wall: row 1111 156.25 -> 158.03 s (+1.78 s). Row 1119 elapsed 329.60 s (user 329.50 s; system 0.07 s; max RSS 58660 KiB). This exceeds the definition estimate of 120–250 s; it is a new measurement, not a proven regression. No row >600 s, timeout marker, exit 124 or missing verdict. Hosted runners uncontrolled; retain BG1 scaling risk and the census cost observation for Review. No new stable event or recurrence. No root cause for the timing estimate miss is established.
- No source, test, fixture, manifest, harness, workflow or threshold edit; no rebuild, relink, local product execution, optimizer run or promotion. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. Prior accepted gate remains TB-REV-215 1118/1118. The production receipt is run-only evidence; `accepted=false` is not an execution regression. No CH3 route or tier decision.

### Complete row 1119 receipt

```text
SphereChainFinalGate quads=7270
SphereChainFinalGate vertices=7272
SphereChainFinalGate singularities=8
SphereChainFinalGate optionsTargetSize=0.037180947090814431
SphereChainFinalGate accepted=false
SphereChainFinalGate quadToSourceP95=0.047898322594206864
SphereChainFinalGate quadToSourceMax=1.2465989265383721
SphereChainFinalGate sourceToOutputP95=1.1242337143404433
SphereChainFinalGate sourceToOutputMax=1.310748515107689
SphereChainFinalGate surfaceP95=1.1242337143404433
SphereChainFinalGate surfaceMax=1.310748515107689
SphereChainFinalGate normalP95Degrees=10.21427369894014
SphereChainFinalGate featureP95=0
SphereChainFinalGate featureMax=0
SphereChainFinalGate featureTangentP95Degrees=0
SphereChainFinalGate fieldMedianDegrees=24.757159993146672
SphereChainFinalGate fieldP95Degrees=43.298026395853292
SphereChainFinalGate sizeP5=0.69058834852475626
SphereChainFinalGate sizeP95=1.8028309694025939
SphereChainFinalGate angleMinDegrees=4.1990790903752577
SphereChainFinalGate angleMaxDegrees=178.28370664078284
SphereChainFinalGate angleP5Degrees=26.073373937463415
SphereChainFinalGate angleP95Degrees=154.51535359252023
SphereChainFinalGate warpageP95Degrees=27.354352657831679
SphereChainFinalGate warpageMaxDegrees=132.44361894481244
SphereChainFinalGate aspectP95=8.0270024939134395
SphereChainFinalGate aspectP99=12.464171930890595
SphereChainFinalGate scaledJacobianMin=0.0016364763564114676
SphereChainFinalGate scaledJacobianP5=0.29931050774590345
SphereChainFinalGate tJunctions=0
SphereChainFinalGate nonManifold=0
SphereChainFinalGate degenerate=0
SphereChainFinalGate inverted=0
SphereChainFinalGate selfIntersecting=0
SphereChainFinalGate nonConvex=0
SphereChainFinalGate boundaryValenceTargetCount=0
SphereChainFinalGate boundaryValenceMismatchCount=0
SphereChainFinalGate requiredSingularityValenceTargetCount=8
SphereChainFinalGate requiredSingularityValenceMismatchCount=0
SphereChainFinalGate quadToSourceSampleCount=65430
SphereChainFinalGate sourceToOutputSampleCount=1344
SphereChainFinalGate topologyHashFixed=true
SphereChainFinalGate featureParametersOrdered=true
SphereChainFinalGate projectionStayedOnComponents=true
SphereChainFinalGate optimizerTimeWithinGate=true
SphereChainFinalGate strictValidationUsed=true
SphereChainFinalGate authoritativeBoundaryUsed=false
SphereChainFinalGate authoritativeFeatureRailsUsed=true
SphereChainFinalGate provenanceValidationUsed=true
SphereChainFinalGate sourceAuthoritativeValidationUsed=true
SphereChainFinalGate spatialAccelerationUsed=true
SphereChainFinalGate orderedBoundaryCyclesPassed=true
SphereChainFinalGate authoritativeFeatureRailsPassed=true
SphereChainFinalGate localSheetCompatibilityPassed=true
SphereChainFinalGate connectedComponentMismatchCount=0
SphereChainFinalGate eulerCharacteristicMismatchCount=0
SphereChainFinalGate boundaryCycleMismatchCount=0
SphereChainFinalGate featureRailMismatchCount=0
SphereChainFinalGate provenanceFailureCount=0
SphereChainFinalGate localSheetMismatchCount=0
SphereChainFinalGate duplicateFaceCount=0
SphereChainFinalGate bowTieVertexCount=0
SphereChainFinalGate strictValidationIssues=0
SphereChainFinalGate missingFeatureRailIds=0
```

### Closeout authority

The prior verified snapshot is reused. Comparison from snapshot source `acfe2dbb3761070e0729bf74cf6b39f1f32a8110` to resume commit `06d572519af7a2c377126d64f6dc9b2390495bcf` shows only the report, handoff, dispatcher request, STATUS and removal of the source-snapshot trigger. The two changed intended-path preimages were reconstructed from exact pinned connector contents and verified against Git blob IDs; all other intended paths are unchanged from the snapshot. No new temporary repository path. Prior attempts did not fully certify the start checklist or cumulative tool-call ledger. Retain this limitation.

## Recommendation

Next `M6-CP3-TB-REV-216`, independent review only. Verify immutable artifact provenance, all inherited comparisons, full receipt, non-vacuity premises and constraint derivation (CH1–CH2), then choose the pre-registered CH3 route based on every production conjunct. Verify CH4/CH5 and preserve cost observations. Do not rerun, rebuild, change thresholds, run the optimizer, implement a caller, decide the owner tier or promote. Carry the pair slices, scaling, OO4/RR3, R5d and the owner decision under the conditional sequence in the handoff.
