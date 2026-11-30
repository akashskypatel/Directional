# TB-EXEC-203 — production readiness execution (2026-11-30 UTC)

## Situation

`M6-CP3-TB-EXEC-203` passes the frozen artifact-only gate, 1082/1082. All 1072 inherited cases match TB202R. The ten new guard cases pass. Independent review `M6-CP3-TB-REV-203` owns acceptance. No production, checkpoint or tier promotion.

## Background — immutable authority

Authority: [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md) HR1–HR4; [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md) RR1–RR4; [CB-236 compile record](Architecture_M6_CP3_CB236_P13_Aggregate_Resource_Admission_Code_Build_Record_20261129.md); [TB202R comparator](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md).

| Item | Exact value |
|---|---|
| Semantic and executor source | `e52f327cff10df2b1d5f58705e6fc556259ab375` |
| CB-236 compile run / candidate | 46324069766 / 15335445782 |
| Candidate ZIP SHA-256 | `d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d` |
| Candidate root manifest | `9086248ca00f5ae06db476ac0c07c56f65508dff057703dc36d562350a484f8b` |
| Candidate source archive | `31b67bd57bc23c081b80c29b253cc9ec1634c682b79b0f11c289cbe714d7d152` |
| Frozen 1082-row gate | `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455` |
| Unchanged harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` |
| TB202R comparator | 15325175434, ZIP `ff86176432a180e6661c615e0cca7ad5b68a3ce238a51605fa0ba1f8a3784699` |
| Request and mailbox key | `m6-cp3-tb203-exec` |
| Dispatch event SHA | `477eb00de7386e34005573cb1cbe3a7c9871947d` |
| Request SHA-256 | `b47c66abadd1ea69e571443fb82a7dc9a1645fd98a9f724e81956905394874a8` |

[Run 46325938599](https://github.com/akashskypatel/Directional/actions/runs/46325938599), attempt 1; [runtime job 141544741040](https://github.com/akashskypatel/Directional/actions/runs/46325938599/job/141544741040). Both schema validators, parser, runtime and mailbox passed. Compile, drive_apply and noop skipped. Wrapper 23:56:23Z–00:35:37Z, harness exit 0. Mailbox `.workflow-mailbox/m6-cp3-tb203-exec/latest.json` and `runs/46325938599-attempt-1.json` on `workflow-mailbox`; publication 2026-11-30T00:36:02Z. Event, source, request digest and artifact metadata match. The uninterrupted full gate executed once.

## Assessment

| Archive | ID | ZIP SHA-256 | Checks |
|---|---:|---|---:|
| Candidate | 15335445782 | `d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d` | 28/28 |
| Comparator | 15325175434 | `ff86176432a180e6661c615e0cca7ad5b68a3ce238a51605fa0ba1f8a3784699` | 2152/2152 |
| TB203 result | 15337362463 | `374a324c971f3277bb207fba82d4650e7e9d0c4a8ab83d2fdeee0031b319a9e3` | 2172/2172 |
| Harness log | 15337148143 | `51e9133520e7a901aeca65e70884440e1b06d26568f04b8af1aa7d29100f7706` | ZIP verified |
| Wrapper log | 15337342494 | `0362743c0f066e17bf54dc216e2cc3907505552ac48d1771f78dac8e66535707` | ZIP verified |

Result `SHA256SUMS` `cc873a92973ed77c713e6cc3aa99457a8c2102a443cb6c40842421368d95c59f`; ledger `df40f7af2b1e18ca89aefbfcb6259e151a8b4d7e31f75d009181f931565e68d4`; membership `62015729fa0dbd6b837cab3273012107a64bd86f2f52f0038d6ee717eb20895b`; boundary `8dd5116cdd59e83856e4a3a1e4cb7edb4eb111f8cce8a5b0e6d5d696a07e68da`.

Preflight from [execution progress record](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-203-folded-tb203-progress): verified exact candidate source, 12 frozen CB-236 postimages, GMP/GMPXX compile authority, executable modes, gate prefix and unique rows, identities and binary/test pairs, unchanged harness and deferred ledger. No repair of package, executable mode, fixture, test, selector or source. The prior source snapshot and cleanup receipts are retained there. The runtime dependency logs show GMP and no missing dependencies for all five binaries. Boundary: configure=false, compile=false, relink=false, benchmark=false, postflight=true. No generated binary ran locally.

All 1082 ledger rows match the frozen identity, binary, test and kind. Each raw log hash matches; each exact GoogleTest filter selects one test, with one RUN, OK and PASSED; each resource receipt binds the binary, filter and exit 0. All 1082 harness CASE lines match the ledger. Result inventory equals the self-excluding checksums. Membership equals 1082 gated and 81 deferred tuples, 1163 total. Zero RED, abnormal, missing, skipped, duplicate, bad control, unexpected pass, later-positive RED or bad red site. CP2 prefix 491/491 PASS.

| Inherited comparison | Rows | Exact | N1 | N2 | N3 | Unexplained |
|---|---:|---:|---:|---:|---:|---:|
| TB202R → TB203 | 1072 | 583 | 485 | 0 | 4 | 0 |
| 1016–1019 disc rotation dispatch | 4 | 2 | 2 | 0 | 0 | 0 |
| 1042–1072 region composition/assembly | 31 | 0 | 31 | 0 | 0 | 0 |

Every inherited non-hash ledger field matches. N1 changes only elapsed GoogleTest status times, N2 only CRLF to LF, N3 compares complete source-emitted `M3_CP4AB_FRAGMENT_DIAG record=region_support_projection` records as a multiset with multiplicity and ordered non-record remainder preserved. Each side contains 3464 projection record prefixes in the inherited rows. N3-only rows: 164, 174, 176, 179. Offline controls cover elapsed time, line ending and complete-record reorder; they refuse removed, duplicated or changed records and changed test names. No new normalization or semantic exception. The five specified receipt groups (1045, 1050, 1056, 1067, 1072) match byte-for-byte in their source-emitted lines; the complete logs match under the same frozen rules.

### New guards

| Row | Frozen test | Verdict | Wall (s) | Peak resident memory (KiB) |
|---:|---|---|---:|---:|
| 1073 | `SeamReciprocity.RefusesASharedArcBothSchedulesOmit` | PASS | 20.18 | 32196 |
| 1074 | `SeamReciprocity.RefusesASeamNamedForAWrongOwner` | PASS | 20.15 | 31868 |
| 1075 | `SeamReciprocity.RefusesAnUnderConsumedSide` | PASS | 20.06 | 32172 |
| 1076 | `CertifiedQuadComplexAssembly.OriginAuditRefusesADuplicateThatCancelsAnOmission` | PASS | 20.10 | 35436 |
| 1077 | `CertifiedQuadComplexAssembly.RefusesARegionWithReversedOrientation` | PASS | 20.13 | 34696 |
| 1078 | `CertifiedQuadComplexAssembly.SourceFaceRowPermutationLeavesTheComplexUnchanged` | PASS | 40.50 | 56944 |
| 1079 | `QuadAssemblyResourceAdmission.DiscDemandIsTheConstructionsExactSize` | PASS | 11.72 | 31788 |
| 1080 | `QuadAssemblyResourceAdmission.RefusesAnOverflowingSizeProductBeforeAllocating` | PASS | 11.75 | 32092 |
| 1081 | `QuadAssemblyResourceAdmission.RefusesOverBudgetAggregatesAndStages` | PASS | 21.78 | 38752 |
| 1082 | `CertifiedQuadComplexAssembly.ExhaustsItsWorkLimitPartWayThroughAssembly` | PASS | 20.16 | 35276 |

HR1/RR2/PP1: rows 1073–1077 pass the frozen refusal witnesses, including the duplicate origin with an omission and reversed orientation. The omitted-both witness discriminates the refusal reason, not refusal versus acceptance, as specified by HR1. Exact span binding still belongs to the baseline validator. The chained-span under-consumption issue remains latent; no chain occurs on the sphere. HR2/RR1: row 1078 passes the fixed source-face row permutation, exact canonical vertex-point multiset, quad cycles, seam classes and census as asserted by the frozen test. This is a pinned determinism witness, not a general permutation theorem. HR3/HH2: 1079–1082 pass the exact disc demand, overflow, aggregate/stage budget and mid-assembly work-limit witnesses. No general resource or production proof is claimed. All frozen execution falsifiers stay false; independent review must verify witness discrimination and actual coverage before accepting credit.

### Unchanged receipt groups

Row 1045:

```text
SphereRegionSquareMap region=0 built=1 freeVertices=18 minTwiceArea=0.000303 maxDenominatorBits=75
SphereRegionSquareMap region=1 built=1 freeVertices=21 minTwiceArea=0.000000 maxDenominatorBits=46
SphereRegionSquareMap region=2 built=1 freeVertices=3 minTwiceArea=0.007133 maxDenominatorBits=11
SphereRegionSquareMap region=3 built=1 freeVertices=15 minTwiceArea=0.000446 maxDenominatorBits=67
SphereRegionSquareMap region=4 built=1 freeVertices=3 minTwiceArea=0.006735 maxDenominatorBits=10
SphereRegionSquareMap region=5 built=1 freeVertices=18 minTwiceArea=0.000017 maxDenominatorBits=71
SphereRegionSquareMap region=6 built=1 freeVertices=18 minTwiceArea=0.000419 maxDenominatorBits=73
SphereRegionSquareMap region=7 built=1 freeVertices=20 minTwiceArea=0.000000 maxDenominatorBits=45
```

Row 1050:

```text
SphereRegionQuadSupport region=0 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=131 faceInterior=1248
SphereRegionQuadSupport region=1 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=131 faceInterior=1242
SphereRegionQuadSupport region=2 built=1 quads=32 quadVertices=66 boundaryVertices=66 onSharedImageEdgeOrVertex=64 faceInterior=62
SphereRegionQuadSupport region=3 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=130 faceInterior=1248
SphereRegionQuadSupport region=4 built=1 quads=32 quadVertices=66 boundaryVertices=66 onSharedImageEdgeOrVertex=64 faceInterior=62
SphereRegionQuadSupport region=5 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=131 faceInterior=1248
SphereRegionQuadSupport region=6 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=130 faceInterior=1248
SphereRegionQuadSupport region=7 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=131 faceInterior=1242
```

Row 1056:

```text
SphereSeamReciprocity certified=1 seams=18 seamPoints=480 chainedSpanArcs=0
```

Row 1067:

```text
SphereQuadComplexAssembly built=1 V=7272 E=14540 F=7270 chi=2 components=1 valences=3:14,4:7252,5:6, originsPerVertex=1:6816,2:444,3:12,
```

Row 1072:

```text
SphereQuadMeshGeometry pureQuads=1 nonManifold=0 inverted=0 degenerate=0 tJunctions=0 selfIntersecting=3 chi=2 edgeLength=[0.0121309,0.653221] quadArea=[1.08852e-05,0.0231879] quadsOpposingSourceNormal=1 doubleArithmeticDiffers=11575
```

### Timing and memory

The sum of 1082 per-process wall measurements is 2341.30 s (39 min 1.30 s). Peak resident memory is 91276 KiB at row 899 (TB202R 91268 KiB). New rows total 206.53 s. The same 1072 inherited cases total 2134.77 s versus 1317.52 s in TB202R (+62.03%).

| Inherited group | TB202R wall sum (s) | TB203 wall sum (s) |
|---|---:|---:|
| 1–491 (CP2 prefix) | 222.69 | 358.60 |
| 492–1015 | 616.38 | 985.55 |
| 1016–1041 | 114.13 | 190.50 |
| 1042–1072 | 364.32 | 600.12 |

Classify the slowdown as an unadjudicated non-stable performance observation, not an established product regression. The slowdown is broad, including the CP2 prefix, and the runs are on separate hosted runners. The exact host and load are not controlled; neither a hardening cost nor an infrastructure cause is established. The gate has no timing acceptance threshold. Falsifier for a product-specific explanation: a controlled same-runner paired comparison of the exact packages fails to reproduce a differential after accounting for the unchanged prefix. Owner TB-REV-203 for classification, with a separately authorized controlled benchmark if needed. Do not rerun or repair in this execution turn.

### Regression and acceptance boundary

No accepted-green loss, unexpected semantic output change or new stable regression. Stable 67/17/50, debt1/deferred81; CP2 491/491. Last independent acceptance TB-REV-202 1072/1072. OO3 counts are unchanged for the pinned sphere. OO4 persists: three `SelfIntersectingFace` issue records and one non-positive source-normal dot product, not necessarily four distinct faces. The receipt does not locate offending faces or prove a cause. No geometric validity or Certified/D1 tier claim. Exact chart injectivity does not imply non-crossing straight three-dimensional chords; preserve the [TB202R interpretation](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md#interpretation-and-regression-disposition). The quality census must locate and classify each issue against DESIGN §2.1 and A8. Do not assume a cause, relax validation or repair here. PP1/RR1/HH2 pending review; GG3 chained spans and boundary-phase budget control remain carried. O53/HH1, O50/O52, B1/B2 and J6 remain at prior dispositions. No V5/CP3/497/D0/H4 promotion.

## Recommendation

Next `M6-CP3-TB-REV-203` only after formal closeout. Runtime-free independent review of candidate 15335445782, result 15337362463, comparator 15325175434 and exact source. Re-derive 1082 identities and membership, 1072 inherited comparisons, five receipt groups and all ten new witnesses against HR1–HR4 and RR1–RR4; evaluate the omitted-both reason witness, exact-once owner/side/origin proofs, permutation scope, aggregate counts, overflow and work-limit accounting. Adjudicate the timing observation separately without altering gate membership. Preserve OO4 quality census and owner Certified-vs-D1 question, staged 65D dispatch, O53/HH1, GG3, Vase, O50 and O41/switch order. No production wiring, change to A3 counts/breakpoints or corner ownership, sliver deletion, B1/fallback repair, validator weakening, dispatch/veto change or milestone promotion.

Procedure: two earlier responses yielded before the full gate finished. No second runtime request. Documentation closeout uses the verified 000b2038 snapshot and reconciles the intended paths against current branch commit d6689561e31945c73ad7df7362f5048deb916dfc. The only changed intended preimage is the progress record, refreshed and verified at exact blob 103aec0f12665aa6c6697161af7ba9c3ea187531. All other intended preimages are unchanged. The earlier full start checklist and cumulative tool-call ledger are not independently attested; initial policy/read-mode ordering was not fully satisfied. No product or policy bytes changed. PR #8 remains draft/open.
