# Required Green Selector Manifest

**Purpose — DURABLE, DO NOT DELETE.** One auditable index of every byte-frozen `Required_Green_Selector` file:
its identity count, its LF-normalized SHA-256, its prefix parent, what it appended, and its role.

This file is **derived and additive**. It changes no selector byte and grants no authority. Where it disagrees with
a selector file, **the selector file wins** — recompute with
`.agents/Directional/tools/selector_probe.py hash <n>`.

## Current focused slice

[REV258](../../CHANGELOG.md#2026-12-13-pacific--tb-rev-258-side-span-carrier-accepted-scoped) accepts the 168-row CB299/TB258 slice only for BH-1a. The selector has 35,039 bytes and SHA256 `76c71f22a0c68ea0bcf6e4d8bdc1c17192ea748999fb151f41780ca8acb1167f`. All 156 actual predecessor normalized outputs match; all twelve new tests pass.

[TB259](../../CHANGELOG.md#2026-12-13-utc--tb259-bounded-disk-side-route-witness-execution) executed all 170 rows. [REV259](../../CHANGELOG.md#2026-12-13-pacific--tb-rev-259-bounded-side-route-omission-confirmed) independently confirms 168 PASS and two semantic RED results, with all 168 original TB258 normalized outputs equal. The selector has 35,505 bytes and SHA256 `009477c7fe7aa00103e06b7800fede02e434f68e3fd5a0f590039e57478c22d6`. Its first 35,039 bytes equal the complete 168-row selector. The two new tests prove the bounded route omission and its downstream event effect. They remain unregistered requirements.

The complete [side-carrier definition](Architecture_M6_Frozen_Definitions.md#bounded-disk-directed-side-carriers) freezes the [prospective 172-row selector](turn-payloads/bounded-disk-side-carriers/bounded_disk_side_carrier_selector.tsv). It has 35,949 bytes and SHA256 `656f0489376a53a72ae49f5b62294db2572c32156850762cba625a23770c4ad7`. Its first 35,505 bytes equal the entire TB259 selector. All 172 requirements remain `PASS`. The [170 inherited result records](turn-payloads/bounded-disk-side-carriers/bounded_disk_side_carrier_inherited_results.json) retain 168 actual PASS and two known RED results; expected RED does not satisfy a requirement. The two new carrier tests have no prior output prediction. TB260R executed all 172:170 PASS and two unchanged RED. [REV260](../../CHANGELOG.md#2026-12-13-pacific--tb-rev-260-bounded-side-carriers-accepted-on-tested-scope) accepts the carrier representation on the tested scope only. All 170 actual TB259 normalized outputs match. These focused slices change no registered selector bytes. Membership remains1,215.

The [bounded route definition](Architecture_M6_Frozen_Definitions.md#bounded-disk-directed-side-routes) produced the [175-row selector](turn-payloads/bounded-disk-side-routes/bounded_disk_side_route_selector.tsv): 36,600 bytes, SHA256 3b7e1f0afe43e22ccc42d5e3938c287f24513d308589181d8e23c2a924ce4c30. Its first 35,949 bytes equal the complete 172-row predecessor. TB261 executed all 175 PASS. [REV261](../../CHANGELOG.md#2026-12-14-pacific--tb-rev-261-bounded-side-routes-accepted-on-tested-scope) accepts only the tested bounded route scope: 170 unchanged outputs, both repairs and three new PASS. The [172 original baseline records](turn-payloads/bounded-disk-side-routes/bounded_disk_side_route_inherited_results.json) and original RED evidence remain retained. This focused selector remains unregistered.

The [periodic witness definition](Architecture_M6_Frozen_Definitions.md#periodic-chart-side-route-witness) produced the [177-row selector](turn-payloads/periodic-chart-side-route-witness/periodic_chart_side_route_witness_selector.tsv): 37,078 bytes, SHA256 `16171af587d60b46a555999c4e2ac6012582858acaaf705716a01d7fbfacff39`. Its first 36,600 bytes equal the entire TB261 selector. The [175 baseline records](turn-payloads/periodic-chart-side-route-witness/periodic_chart_side_route_witness_inherited_results.json) come from actual TB261 logs. TB262 ran all 177 cases: 175 unchanged PASS outputs and two new semantic RED results. [REV262](../../CHANGELOG.md#2026-12-14-pacific--tb-rev-262-periodic-route-omission-confirmed) confirms that both new tests reach their required A4/A5 assertions. These are valid failures with the same upstream BI-1 cause. Both required verdicts remain PASS. No periodic product requirement is accepted.

The completed [publication definition](Architecture_M6_Frozen_Definitions.md#periodic-chart-side-route-publication) freezes the [179-row executed selector](turn-payloads/periodic-chart-side-branch/periodic_chart_side_branch_selector.tsv) for CB304. It has 37,528 bytes and SHA256 `87aac80473abb671afd05bcf0e0d1744471230235d73e633e657e84f86ffb165`. Its first 37,078 bytes equal the complete 177-row selector. The distribution is 66 API, 10 completion and 103 producer tests. All 179 requirements remain PASS.

| Row | Appended requirement |
|---|---|
| 178 | `SurfaceCellChartSideRoutes.PeriodicChartPublishesDirectedSourceBranches` |
| 179 | `SurfaceCellChartSideRoutes.PeriodicChartSideBranchesRespectFaceGauge` |

The [177 inherited records](turn-payloads/periodic-chart-side-branch/periodic_chart_side_branch_inherited_results.json) come from actual TB262 result 16793986595. The file has 111,595 bytes and SHA256 `1159f7c925d8eaba09db1ae5c9f369a6690c91c321d7805f6bf702b04d20e669`. Its ordered normalized digest is `cc8fd7e074fe8219949b04d34b441713dcce9b3c27d582b7ce24ae56f8094174`. The [execution harness](tools/periodic_chart_side_branch_artifact_harness.sh) requires all 175 old PASS results and both old RED results to remain exact after the existing timing normalization. It retains the original RED raw logs. The two new branch tests require PASS and have no invented observed baseline. A valid execution with retained failures remains `REVIEW_REQUIRED`, exit 1; it is not a full PASS.

CB304, TB263 and [REV263](../../CHANGELOG.md#2026-12-14-pacific--tb-rev-263-periodic-side-branches-accepted-on-tested-scope) are complete. All 179 cases ran: 177 PASS and two unchanged route RED. All 177 prior normalized outputs, verdicts and exits match. Both new tests pass; side-branch acceptance is limited to their scope. The selector remains unregistered.

The [corner definition](Architecture_M6_Frozen_Definitions.md#periodic-corner-branch-binding) freezes the [182-row selector](turn-payloads/periodic-chart-corner-branch/periodic_chart_corner_branch_selector.tsv): 38,206 bytes, SHA256 `532cc40104dfa1e5ef554f553e279bf54c1e06238fb4b81c7de5ae1e95e46462`. Its first 37,528 bytes are the full 179-row predecessor. It has 66 API, 10 completion and 106 producer cases. All requirements remain PASS.

| Row | New required test in SurfaceCellChartSideRoutes |
|---|---|
| 180 | `PeriodicChartPublishesCornerSourceBranches` |
| 181 | `PeriodicChartCornerBranchesRespectFaceGauge` |
| 182 | `PeriodicChartRejectsIncorrectCornerBranch` |

The [179 actual TB263 records](turn-payloads/periodic-chart-corner-branch/periodic_chart_corner_branch_inherited_results.json) have 112,879 bytes and SHA256 `e3188b2570300fc0f75f42b4fab74e9ed9b1ea6bce790f18d7845856e4e4177d`. The ordered normalized digest is `a4713e1ff2a9a28581f159d9039acf93202291f018893534ec20c2a69bc01c78`. Preserve all 179 outcomes, including both known RED rows. The three new tests have no observed baseline. The [harness](tools/periodic_chart_corner_branch_artifact_harness.sh) retains 553 result records and returns `REVIEW_REQUIRED` while any requirement fails. CB-305, TB-EXEC-264 and TB-REV-264 are complete. All 182 cases ran: 180 PASS, two unchanged route RED. All 179 prior results match. REV264 accepts only the tested corner and A4/A5 scope. No registered selector bytes, membership or checkpoint changes; membership remains 1,215.

The [periodic carrier definition](Architecture_M6_Frozen_Definitions.md#periodic-side-carriers) freezes the [184-row selector](turn-payloads/periodic-side-carriers/periodic_side_carrier_selector.tsv): 38,644 bytes, SHA256 `07f6cd98950ebd6fc0f50832074b66652d2664ff6e5765c8fa10059c8a8407e5`. Its complete 38,206-byte TB264 prefix is unchanged. It has 66 API, 10 completion and 108 producer tests. Rows 183 and 184 are `PeriodicChartBindsCellInteriorSideCarriers` and `PeriodicChartSideCarriersRespectFaceGauge`, both in `SurfaceCellChartSideRoutes`. All 184 requirements remain PASS.

The [182 actual TB264 records](turn-payloads/periodic-side-carriers/periodic_side_carrier_inherited_results.json) have 114,808 bytes and SHA256 `526a0a5ed6b5b4ee2ae358fb3dbb5fcafa617ba9030a9b8bb9f75a4b81335a61`. Their ordered normalized digest is `8579a5c70701f14cbe49d64ad97529b4f026f4d8a16f4fab7826b5e600859873`. The [carrier harness](tools/periodic_side_carrier_artifact_harness.sh) preserves all 182 actual outcomes, including two route RED results, and requires both new tests to PASS. It retains 560 result records. CB-306, TB-EXEC-265 and [TB-REV-265](../../CHANGELOG.md#2026-12-15-pacific--tb-rev-265-periodic-side-carriers-accepted-on-tested-scope) are complete. All 184 cases ran: 182 PASS and two unchanged route RED. All 182 prior verdicts, exits and normalized outputs match. Both new carrier tests PASS. The review accepts carrier binding and gauge conversion only on this tested scope. Cut-mismatch refusal and periodic local routes remain open.

The completed [periodic local-route definition](Architecture_M6_Frozen_Definitions.md#periodic-local-side-routes) freezes the [prospective 188-row selector](turn-payloads/periodic-local-side-routes/periodic_local_side_route_selector.tsv): 39,612 bytes, SHA256 `fb559d9a10b486bba9e8b39e178cf714762e188059b4ca559478014b7b6883ba`. Its first 38,644 bytes are the complete 184-row TB265 selector, unchanged, with SHA256 `07f6cd98950ebd6fc0f50832074b66652d2664ff6e5765c8fa10059c8a8407e5`. It selects 66 API, 10 completion and 112 producer cases. All 188 requirements are PASS.

| Row | Appended selection | Source status |
|---|---|---|
| 185 | `SurfaceCellChartSideRoutes.PeriodicChartPublishesLocalTransportAndEffort` | New test; uncompiled and unexecuted. |
| 186 | `SurfaceCellChartSideRoutes.PeriodicChartPublishesCellInteriorVertexRoutes` | New test; uncompiled and unexecuted. |
| 187 | `SurfaceCellChartSideRoutes.PeriodicChartRejectsCrossedEmbeddedBarrier` | New test; uncompiled and unexecuted. |
| 188 | `SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration.LegacyMatchingPathUsesSameTypedAlgebra` | Existing test; new selection to check the no-atlas refusal. No TB265 output prediction. |

The [184 actual TB265 records](turn-payloads/periodic-local-side-routes/periodic_local_side_route_inherited_results.json) have 116,264 bytes and SHA256 `b2256d7f5e33e5cc30989feb3c2346ccb4b69c0f7cfe0b903824ebc70f69d1a8`. Their ordered normalized digest is `c0c038c6c462eba98fe52358313b8d607d996cda8f6f1b44cb7df8c8a7de48cd`. The [local-route harness](tools/periodic_local_side_route_artifact_harness.sh) preserves all 182 actual PASS outputs. Rows 176 and 177 must change from RED to PASS and match explicit predicted PASS templates. The actual RED logs remain retained. No output is predicted for rows 185–188. The same timing normalization applies. The expected result is 188 PASS, with 182 unchanged outputs and two repairs; this result is not yet measured. The complete result must contain 570 non-self manifest entries.

Next: `M6-CP3-CB-307-P13-PERIODIC-LOCAL-SIDE-ROUTES`, then `M6-CP3-TB-EXEC-266` and `M6-CP3-TB-REV-266`. The new patch and three new tests are uncompiled and unexecuted. No registered selector bytes, membership, stable counters or checkpoint status change. Membership remains 1,215; production accepted=false.

## Why every one of these files is retained

The prefix chain is the project's core safety invariant: every turn re-proves that accepted selector **365** is an
exact prefix of the current gate. **That check has force only because 365's bytes are stored independently of the
current gate file.** Collapsing the chain into one file plus line counts would make the check compare a file
against itself, so it could never fail — deleting the witness while keeping the assertion.

Each file is also hash-pinned in an immutable Test + Benchmark report and a GitHub Actions artifact, and
`tools/review_check.py boundary` re-verifies every hash against HEAD each turn. Consolidation, renaming, or
deletion of any selector file requires explicit user authorization; `M3_CP4c_Frozen_Definitions.md` Parts IV and V
additionally prohibit changing the bytes of 357, 358, 361, 365 and 367.

## Naming — read this before deriving a count from a filename

Selector files **357 through 384** are each named by their identity count. **This no longer holds.**
`Architecture_M3_CP4c3_Required_Green_Selector_385.txt` is named 385 and contains **388** identities, because
`M3-CP4c-3-CB22` appended four witnesses under a plan whose wording predicted one file number. Its bytes are
frozen, hash-verified and correct and it must **not** be renamed.

**Never derive an identity count from a selector filename. Use the `identities` column below.**
Future selector files are named by their resulting identity count.

## The chain

| Selector | Identities | LF SHA-256 | Prefix parent | Appended | Role |
|---|---:|---|---|---:|---|
| **357** | 357 | `b896d0db7f26aeb0f3513418405efdeccbcf84fb6dc971500c6ddac9e364dc70` | - | - | superseded |
| **358** | 358 | `6eda3aad83de81fc55d5cd446f80704d604a842f10995789b483291bb64fbe62` | **none** | - | withdrawn |
| **361** | 361 | `61918d9fbd7bf757437886f0e86776b60665c58e4d7283b81d42caca03c0288b` | **none** | - | superseded |
| **365** | 365 | `6b5b6555d39c250c24cbf3faeafdeca93b4b11379118a29583253e6cfc14b8a1` | 361 | 4 | **ACCEPTED AUTHORITY** |
| **367** | 367 | `ef9d082f56f5c8de83124cf2e6257d098408cc597d9147b967cf9c84da4916bf` | 365 | 2 | superseded |
| **370** | 370 | `9160ea619afb9e10cbad30012d0bd354c263a2b749e690c271f653db3bf83525` | 367 | 3 | superseded |
| **373** | 373 | `b47c269851fad1384b5dc9baaf674b3d4ad80ec6c2b40f7f8eda2055c6f44834` | 370 | 3 | superseded |
| **373** | 373 | `6d00cafa939a0e89c4816a6b0e8fec83232c0e7a94a468ae547b1667171e7d8b` | **none** | - | superseded |
| **374** | 374 | `d496ce96b3776269cda8086a0a2173ce9a1f9967d81b2a80866266155c503c4f` | **none** | - | superseded |
| **375** | 375 | `aa7b22bb265f321fad6f85128e572e0251dc5f60d68856ca7ec4323006a8f3a0` | 374 | 1 | superseded |
| **376** | 376 | `6ab2d9fad0327e00bb2f782741afffe8a0ae08c08df8adbdf9accc6234bfa5e8` | 375 | 1 | superseded |
| **377** | 377 | `7255ac86e525e245c0c24231b70c9494349a4c1cc1dfcfeee9817cc6426cbec1` | 376 | 1 | superseded |
| **378** | 378 | `86259d919b387ba4a610b42c4dd1a190ae340f693437b5a769cd50ca396440b8` | 377 | 1 | superseded |
| **379** | 379 | `ef51298f32dd095b469e97e3a86daf2727282bdd283c1e6b777a5705842594b7` | 378 | 1 | superseded |
| **380** | 380 | `512c9ecea76b20ed85f6d74cbbdd9c415504ffc69d37a595d68b2de78bc409c4` | **none** | - | superseded |
| **380** | 380 | `1a95d32852507441c10c0c81154a595ebc367fe4137143ec9290d85d852a0e4e` | **none** | - | superseded |
| **381** | 381 | `af667aae37dc6c2342c8f084b4c7ff97719798d76bce5cbb34163afecdd38d90` | 380 | 1 | superseded |
| **382** | 382 | `f30d5d5625682d928a4878e0139e6b04c9e9082f58e8a545c49c8a350d665a1a` | 381 | 1 | superseded |
| **382** | 382 | `1d59b1f709e51854f8ceaee1a161687ff882a128dabdc79882712c97a15ca84f` | **none** | - | superseded |
| **383** | 383 | `a7fe57cc47c5035414a82f02f044a911f9c430f90d11f1bd3ef1bca76f3a4b2c` | **none** | - | superseded |
| **384** | 384 | `c9425b9309415d43d49e5791cc43fd5e5e3bf3ae50d02c329c65d3e632a05564` | 383 | 1 | superseded |
| **385** | 388 | `164a8b25118a4d00fc9261e4645795ad396130b6d6ea4dd8784158b76e1d0fca` | 384 | 4 | superseded |
| **391** | 391 | `f60638a5890e133d7eb3cfcee2783c000192f310a41ef5ec1b4ec3b0cf6086c0` | 385 | 3 | superseded |
| **393** | 393 | `ee8cc03360c30b7ef662c3972b852d8b6f17dddbf5abac29a632e02227644c4d` | 391 | 2 | superseded |
| **394** | 394 | `6c27b3a0fc7259c5817bc9bbf41d5e2a23b7dd20f41fb75db8789abeb2cfba68` | **none** | - | superseded |
| **397** | 397 | `d67e5fb72196313c54fbc21be0b446ab0fba3974c47c02e18c33dfe9b4853ee5` | **none** | - | superseded |
| **401** | 401 | `0d0857a97158dfd0763b536718c24ba257417866aad3d8e51d6f0093be5a5869` | 397 | 4 | superseded |
| **403** | 403 | `60ff6daa0e1dc71fe9c856ee9559d665628b756ed634f70ffce5881ec2514007` | 401 | 2 | superseded |
| **403** | 403 | `e8f4fe72cfbbd458289779125c7ff65d7344370df6a6fc98749b4ed9007de802` | **none** | - | superseded |
| **403** | 403 | `c3f509afc823cd73761bdebea0d072d497acf5587a013cb52b795f273af70cb7` | **none** | - | superseded |
| **405** | 405 | `615370b65e590dadb59d7a233c6ce74b7dc8cb46a1f40fd3ea5a44257583aae7` | **none** | - | superseded |
| **406** | 406 | `efd8f9c764316c87c12ce6400d9a0160a682ca185dec1340fa04b7130df80ac0` | 405 | 1 | superseded |
| **407** | 407 | `9e5b7c62901b694399b215bc02a5ade09f3466795b20181c42a039a32f9718ae` | 406 | 1 | superseded |
| **408** | 408 | `c689c0cd8a51f9a8bd8c9ed3a2e8b603728d5a0359ee2732f776a422744b0484` | **none** | - | superseded |
| **408** | 408 | `2a742ba92dba744425fccaf81d5cc7a57885cbff37c779d525218fcd70500af6` | **none** | - | superseded |
| **409** | 409 | `eea6d8c2bbc8e9247deb4bfbbe6763042c76002d1894dd62e35f80262403b53e` | 408 | 1 | superseded |
| **422** | 422 | `bbd496f3396bd656d13c728ddaad806276e00b901675255e0b67241beec4f7cc` | **none** | - | superseded |
| **423** | 423 | `4e67e4dc6528a71e8399cd55dce6af4c6143e2502102e421b62a8eb712d89343` | 422 | 1 | superseded |
| **424** | 424 | `f202a1720c0a5288471d04836402b8432eb6f4f788da68a12e70dacb875466ca` | 423 | 1 | superseded accepted prefix |
| **425** | 425 | `e0e0f394faae536ac257ec5409653a34755a8afe0ca437562eb44c9895790e0b` | 424 | 1 | superseded accepted prefix |
| **426** | 426 | `41f4d559211375c11c8d1f8c9ccde2581db75819d9409366e8f2695b008b5114` | 425 | 1 | superseded accepted prefix |
| **427** | 427 | `f9c88380135a14d20492e215758cce35cab78ffe167b09fe5267d5ba2beae86f` | 426 | 1 | **ACCEPTED HISTORICAL PREFIX OF SELECTOR430** |
| **430** | 430 | `1c4128500cb2f70f3bf00b85aadc44363ab89fdab906bf4aa7b140a4955a9db6` | 427 | 3 | **ACCEPTED HISTORICAL PREFIX OF SELECTOR448** |
| **448** | 448 | `70ff08601bf244fcb4883e5d0601d5e7a3a44f52a8e855544a065c6ca5c75789` | 430 | 18 | **ACCEPTED HISTORICAL PREFIX OF SELECTOR449** |
| **449** | 449 | `d4a0d1b731cfd99e832f3c983e5741ab18cb27a314f380184c5ff84bd88d6414` | 448 | 1 | **ACCEPTED CURRENT AUTHORITY** |

`Prefix parent` **none** marks a file that is *not* an extension of the previous one — a superseded or withdrawn
branch carrying unique bytes. Those are not redundant with anything and cannot be reconstructed from the chain.

## Per-file notes and appended identities

### 357 — superseded

`Architecture_M3_CP4c2_Required_Green_Selector_357.txt` — 357 identities, first committed 8cf1ab312 2026-08-28.

CP4c-2 gate before the 358 branch. **Off-chain** - not a prefix of 358.

Chain root in this family.

### 358 — withdrawn

`Architecture_M3_CP4c2_Required_Green_Selector_358.txt` — 358 identities, first committed 8cf1ab312 2026-08-28.

**Off-chain** - not a prefix of 361. Retained as historical authority by DEFN-R2 AG0.

**Off-chain:** not an extension of selector 357. Holds unique bytes.

### 361 — superseded

`Architecture_M3_CP4c2_Required_Green_Selector_361.txt` — 361 identities, first committed 900da3938 2026-08-29.

First file of the current prefix chain.

**Off-chain:** not an extension of selector 358. Holds unique bytes.

### 365 — ACCEPTED AUTHORITY

`Architecture_M3_CP4c2_Required_Green_Selector_365.txt` — 365 identities, first committed 4f0f3ca74 2026-08-30.

The load-bearing boundary. Every acceptance claim cites this hash.

Appended 4 identities to selector 361:

- `GlobalTopologyPlan.RotationSystemAndFaceWalkAgreeOnTorusProducedWitness`
- `SurfaceCutGraph.TraceCrossedSourceEdgeIsAdmissibleAndSubdividesBothArcs`
- `SurfaceCutGraph.CutCrossingNodeRotationIsDerivedAtDegreeFour`
- `SurfaceCutGraph.CutSetSaturationProvesCellularityWhenSearchIsExhausted`

### 367 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_367.txt` — 367 identities, first committed 4a4d5f8d0 2026-08-30.

Appended 2 identities to selector 365:

- `GlobalTopologyPlan.MechanicalFeatureWitnessDerivesRegionsThroughProductionEntryPath`
- `GlobalTopologyPlan.RotationSystemAndFaceWalkAgreeOnProducedWitnesses`

### 370 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_370.txt` — 370 identities, first committed 4250f1bf8 2026-08-31.

Appended 3 identities to selector 367:

- `GlobalTopologyPlan.PrescribedSphereWitnessDerivesRegionsThroughProductionEntryPath`
- `SurfaceCutGraph.OrdinaryProposalSelectsTraceCrossedEdgeWithoutSaturation`
- `SurfaceCutGraph.EmptyNetworkOnClosedSurfaceIsRejectedWithTypedError`

### 373 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_373.txt` — 373 identities, first committed 4250f1bf8 2026-08-31.

Appended 3 identities to selector 370:

- `FieldTransportAtlas.NonSeparatingBarrierEdgeIsAbsentFromLocalCycleBasis`
- `FieldTransportAtlas.CutTransportDomainSatisfiesTheEulerCutIdentity`
- `FieldTransportAtlas.PrescribedSingularityOnABarrierArcRemainsBoundToACycle`

### 373 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_373.txt` — 373 identities, first committed 4250f1bf8 2026-08-31.

Appended 3 identities to selector 370:

- `FieldTransportAtlas.NonSeparatingBarrierEdgeIsAbsentFromLocalCycleBasis`
- `FieldTransportAtlas.CutTransportDomainSatisfiesTheEulerCutIdentity`
- `FieldTransportAtlas.PrescribedSingularityOnABarrierArcRemainsBoundToACycle`

### 374 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_374.txt` — 374 identities, first committed e5d6ed76c 2026-09-01.

Appended 1 identity to selector 373:

- `ResolvedBranchCorrection.FoldedConeArrivalRayElectsOneOwnerAndFalsifiesCandidateLocalElection`

### 375 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_375.txt` — 375 identities, first committed 37e18cc58 2026-09-01.

Appended 1 identity to selector 374:

- `ResolvedBranchCorrection.FaceInteriorRadialArrivalsAdmitBothClosedWedgeBoundaries`

### 376 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_376.txt` — 376 identities, first committed d8eb6332e 2026-09-01.

Appended 1 identity to selector 375:

- `ResolvedBranchCorrection.NetworkTerminalOwnershipConditionsSurviveProductionFailureProjection`

### 377 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_377.txt` — 377 identities, first committed a3b6f1a41 2026-09-02.

Appended 1 identity to selector 376:

- `ResolvedBranchCorrection.BarrierAbsorbedMechanicalTerminationUsesNetworkNodeWithoutPort`

### 378 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_378.txt` — 378 identities, first committed 71ece3ca1 2026-09-02.

Appended 1 identity to selector 377:

- `GlobalTopologyPlan.RotationRayOrderCollisionDiagnosticsSurviveProductionFailureProjection`

### 379 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_379.txt` — 379 identities, first committed ab0501de3 2026-09-02.

Appended 1 identity to selector 378:

- `GlobalTopologyPlan.VertexLocusSecondaryRankUsesExactWithinWedgeGeometry`

### 380 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_380.txt` — 380 identities, first committed a2efc8d10 2026-09-02.

Appended 1 identity to selector 379:

- `GlobalTopologyPlan.VertexExitSecondaryParameterUsesExactCornerSupportAndTypedFailure`

### 380 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_380.txt` — 380 identities, first committed a2efc8d10 2026-09-02.

Appended 1 identity to selector 379:

- `GlobalTopologyPlan.VertexExitSecondaryParameterUsesExactCornerSupportAndTypedFailure`

### 381 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_381.txt` — 381 identities, first committed 5dcaa8be0 2026-09-02.

Appended 1 identity to selector 380:

- `GlobalTopologyPlan.EdgeLocusSecondaryRankFailuresAreTypedAndProductionVisible`

### 382 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_382.txt` — 382 identities, first committed a01016ca5 2026-09-03.

Appended 1 identity to selector 381:

- `GlobalTopologyPlan.EdgeLocusSecondaryRankUsesSegmentFarEndSupportAndContactRelativeOrdering`

### 382 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_382.txt` — 382 identities, first committed a01016ca5 2026-09-03.

Appended 1 identity to selector 381:

- `GlobalTopologyPlan.EdgeLocusSecondaryRankUsesSegmentFarEndSupportAndContactRelativeOrdering`

### 383 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_383.txt` — 383 identities, first committed 57635e873 2026-09-03.

Appended 1 identity to selector 382:

- `GlobalTopologyPlan.TraceCutFaceFragmentMismatchDiagnosticsSurviveProductionFailureProjection`

### 384 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_384.txt` — 384 identities, first committed b76d878f4 2026-09-03.

Appended 1 identity to selector 383:

- `GlobalTopologyPlan.FragmentOwnerDeficitPublishesCorrectionEvidenceThroughProductionPath`

### 385 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_385.txt` — 388 identities, first committed 9f6f3794a 2026-09-03.

Name is 385; identity count is **388**. See the naming section above.

Appended 4 identities to selector 384:

- `GlobalTopologyPlan.UncutFaceComponentSeedFailurePublishesProductionDecisionEvidence`
- `GlobalTopologyPlan.UncutFaceComponentSeedFailureProjectsDecisionAndBoundaryEvidence`
- `GlobalTopologyPlan.FragmentOwnerEvidenceProjectsUncutComponentSeedCensus`
- `GlobalTopologyPlan.UnrelatedFailureProjectionIsByteIdenticalWithoutUncutSeedDiagnostics`

### 391 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_391.txt` — 391 identities, first committed by M3-CP4c-3-CB23.

Appended 3 identities to selector 385 (whose frozen file contains 388 identities):

- `GlobalTopologyPlan.EmbeddedGraphEulerCensusPublishesThroughMechanicalProductionFailure`
- `GlobalTopologyPlan.UncutFaceComponentBoundaryOrbitAttributionPublishesThroughMechanicalProductionFailure`
- `GlobalTopologyPlan.EmbeddedGraphEulerCensusCarriesAcrossTorusAndPrescribedSphereProductionPaths`

### 393 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_393.txt` — 393 identities, first committed by M3-CP4c-3-CB24.

CB24 appends two diagnostic-only projection witnesses to frozen selector 391; CB25 supersedes the vacuous diagnostic contract without changing these bytes.

Appended 2 identities to selector 391:

- `GlobalTopologyPlan.UncutFaceComponentBoundaryEvidenceRetainsDistinctSeedAndReasonRows`
- `GlobalTopologyPlan.MechanicalProjectionEvidencePublishesMinorityRowsAndFaithfulnessResidual`

### 394 — superseded

`Architecture_M4_CP3_Required_Green_Selector_394.txt` — 394 identities, first committed -.

**Off-chain:** not an extension of selector 393. Holds unique bytes.

### 397 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_397.txt` — 397 identities, first committed by M3-CP4c-3-CB25.

CB25 appends four diagnostic-only certificate-source and falsifiability witnesses to frozen selector 393. CB27 retains all 397 bytes unchanged.

Appended 4 identities to selector 393:

- `GlobalTopologyPlan.CertificateFaceProjectionDerivesOwnerFromCertifiedFaceWalkSide`
- `GlobalTopologyPlan.CertificateSideLookupDoesNotAliasOppositeSideOrSeed`
- `GlobalTopologyPlan.CertificatePairMeasurementCanReportNonZeroDifferingCount`
- `GlobalTopologyPlan.UnrelatedTopologyErrorLocusRemainsByteIdenticalAfterCertificateDiagnostics`

### 401 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_401.txt` — 401 identities, first committed by M3-CP4c-3-CB27.

CB27 appends four owner-map, consistency-falsifiability, and fail-closed fixture-path witnesses to frozen selector 397.

Appended 4 identities to selector 397:

- `SurfaceCutGraph.CellularityCertificatePublishesTotalSourceFaceOwnershipOnProductionFixtures`
- `SurfaceCutGraph.CellularityCertificateRejectsOwnerOutsideItsCertifiedFaces`
- `GlobalTopologyPlan.CertifiedSourceFaceOwnerConsistencyCanRejectConflictingComponentOwners`
- `TestFixturePaths.MissingPackageFailsClosedInsteadOfReturningMissingPath`

**Executed at `M3-CP4c-3-TB24-EXEC`:** 389 PASS / 12 RED, accepted 1–365 = 365/365. Of the four appended
identities, 399/400/401 PASS and 398 REDs. `M3-CP4c-3-TB24-REV` classified 398 as **the honest gate** — it states
the open problem and stays gating. Ordinal **385**'s assertions will be replaced in place by CB28; its name and
ordinal do not change, so the first 401 lines stay byte-identical.

### 403 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_403.txt` — 403 identities, first authored by M3-CP4c-3-CB28.

CB28 appends two measurement/falsifiability witnesses to frozen selector 401. Selector 401 is its exact
401-line prefix and selector 397 remains the frozen prefix of that. Two gating identities are appended:

- `SurfaceCutGraph.CertifiedOwnerConflictCensusPublishesOnOwnershipFailure`
- `SurfaceCutGraph.CertifiedOwnerConflictCensusNamesANonBarrierEdgeSeparatingCertifiedFaces`

The first asserts **publication**, never a particular value; the second is the independent falsifiability witness
that splits *can* from *does*, as 399/400 did for their rules.

**Executed at `M3-CP4c-3-TB25-R1`:** 393 PASS / 10 RED, accepted 1–365 = 365/365. Both appended identities **PASS**,
and ordinals **384 and 385 recovered** from TB24's RED. `M3-CP4c-3-TB25-REV` recorded that ordinal 402's
`rowCount=0` is **structurally unable to be anything else** on the region under investigation — the census reads
only established owners, and every face of component 0 is `Unavailable`. Ordinals 402/403 stay gating and are not
withdrawn, but **neither may be cited as evidence about component 0**.

### 403 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_403.txt` — 403 identities, first authored by M3-CP4c-3-CB28.

CB28 appends two measurement/falsifiability witnesses to frozen selector 401. Selector 401 is its exact
401-line prefix and selector 397 remains the frozen prefix of that. Two gating identities are appended:

- `SurfaceCutGraph.CertifiedOwnerConflictCensusPublishesOnOwnershipFailure`
- `SurfaceCutGraph.CertifiedOwnerConflictCensusNamesANonBarrierEdgeSeparatingCertifiedFaces`

The first asserts **publication**, never a particular value; the second is the independent falsifiability witness
that splits *can* from *does*, as 399/400 did for their rules.

**Executed at `M3-CP4c-3-TB25-R1`:** 393 PASS / 10 RED, accepted 1–365 = 365/365. Both appended identities **PASS**,
and ordinals **384 and 385 recovered** from TB24's RED. `M3-CP4c-3-TB25-REV` recorded that ordinal 402's
`rowCount=0` is **structurally unable to be anything else** on the region under investigation — the census reads
only established owners, and every face of component 0 is `Unavailable`. Ordinals 402/403 stay gating and are not
withdrawn, but **neither may be cited as evidence about component 0**.

### 403 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_403.txt` — 403 identities, first authored by M3-CP4c-3-CB28.

CB28 appends two measurement/falsifiability witnesses to frozen selector 401. Selector 401 is its exact
401-line prefix and selector 397 remains the frozen prefix of that. Two gating identities are appended:

- `SurfaceCutGraph.CertifiedOwnerConflictCensusPublishesOnOwnershipFailure`
- `SurfaceCutGraph.CertifiedOwnerConflictCensusNamesANonBarrierEdgeSeparatingCertifiedFaces`

The first asserts **publication**, never a particular value; the second is the independent falsifiability witness
that splits *can* from *does*, as 399/400 did for their rules.

**Executed at `M3-CP4c-3-TB25-R1`:** 393 PASS / 10 RED, accepted 1–365 = 365/365. Both appended identities **PASS**,
and ordinals **384 and 385 recovered** from TB24's RED. `M3-CP4c-3-TB25-REV` recorded that ordinal 402's
`rowCount=0` is **structurally unable to be anything else** on the region under investigation — the census reads
only established owners, and every face of component 0 is `Unavailable`. Ordinals 402/403 stay gating and are not
withdrawn, but **neither may be cited as evidence about component 0**.

### 405 — SUPERSEDED BY 406

`Architecture_M3_CP4c3_Required_Green_Selector_405.txt` — **405 identities**, authored by M3-CP4c-3-CB30, LF SHA-256 `615370b65e590dadb59d7a233c6ce74b7dc8cb46a1f40fd3ea5a44257583aae7`. Selector 403 is its exact 403-line prefix, selector 401 its exact 401-line prefix, and selector 397 remains byte-frozen. Two gating identities are appended:

- `SurfaceCutGraph.UncutComponentArcIncidenceCensusPublishesOnOwnershipFailure`
- `SurfaceCutGraph.VertexTransitCensusNamesAFaceSeparationNoSourceEdgeBarrierCanCarry`

The first asserts **publication and completeness** of the three CJ6 censuses with **no established owner
required** — the defect that made ordinal 402 vacuous must not recur. The second is the independent falsifiability
witness on a constructed vertex-transit fixture. Ordinal **390**'s assertions were replaced in place by CJ8; its name and ordinal do not change, so the first 403 lines stay byte-identical. CB30 compile authority is source `e045bf7147afc02bd90eff4822e4b609edbaba66`, package `9957324848`.

**Executed at `M3-CP4c-3-TB26-R1`:** 397 PASS / 8 RED, accepted 1–365 = 365/365. Both appended identities **PASS**,
and ordinals **389 and 390 recovered** from TB25-R1's RED. `M3-CP4c-3-TB26-INDEPENDENT-REVIEW` recorded that
ordinal **404's PASS proves publication but not readability**: it asserts the in-memory census is complete while
the runtime serializes only aggregate counts, so the per-arc dart-orbit pair that decides the frozen discriminator
is not auditable from the immutable log. **Ordinal 404 must not be cited as evidence that the separating-arc horn
is selected.** CK8 strengthens it in place; the identity is not withdrawn.

### 406 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_406.txt` — **406 identities**, authored by
`M3-CP4c-3-CB31`, LF SHA-256
`efd8f9c764316c87c12ce6400d9a0160a682ca185dec1340fa04b7130df80ac0`. Selector 405 is its exact
405-line prefix, with 403/401/397/365 the frozen prefixes of that. One gating identity is appended:

- `GlobalTopologyPlan.UncutComponentCensusNamesThePartitionItDescribesAndWhetherItMatchesTheFailingComponent`

It asserts that both partition identities and both face-set digests are published and that the failure locus states
**whether they match** — **publication of the correspondence, never equality**, because inequality is a live
possibility and a gate must not demand a hypothesis be true (`LESSONS.md` 123). Ordinals **404** and **393** have
their assertions replaced in place by CK8; their names and ordinals do not change, so the first 405 lines stay
byte-identical.

**Compiled at `M3-CP4c-3-CB31`:** semantic source
`eaa0ea54355fe6877cb94024fdd3eac5f6bad9cc`; run/job
`33940038189 / 101235542774`; result/log artifacts `9961564041 / 9961564295` with SHA-256
`ca1b69de319fba92e0c6accc580e698f2430505eb811e821c03d44e6629263cf` /
`f05d03dfe8457fe93c49a086915f1a69069ceb50726a02f0463887a734b4d73a`. Release/static `PRE_TEST`
compiled all eight approved targets with GMP/GMPXX linked; preflight and build exit codes are zero and
`runtimeExecution=false`. This is compile authority only, not semantic acceptance. Exact successor:
`M3-CP4c-3-TB27`, artifact-only execution of selector 406.

**Executed at `M3-CP4c-3-TB27-R1`:** formal run/job `33946094875 / 101252363079` on immutable package
`9961564041` produced **399 PASS / 7 RED**, accepted **1–365 = 365/365**. RED
`[366,367,368,369,370,374,398]`; ordinal393 recovered to PASS and ordinals404/406 PASS. Result/log artifacts
`9963419649 / 9963419830`; ledger SHA-256
`8da2002701437c5d0c4a57d613e24195f4f690d1ae4494da1234d58bb9a24da5`. Ordinal406 publishes
`matchesFailingComponent=false` between the plan `EmptyFragmentOrbits` failure partition and certifier
`NotTraceCut` census partition. Selector bytes are unchanged.

**Adjudicated at `M3-CP4c-3-TB27-INDEPENDENT-REVIEW`:** ordinals 404 and 406 are the first diagnostic gates in this
checkpoint whose PASS is **also readable** — 404 publishes all four interior-arc rows with both dart orbits (arc 14
`(0,1)` and arc 22 `(0,3)` separating), and 406 proves the census and the failure are different partition objects.
**Ordinal 404 still may not be cited as evidence about the failing plan component**, because it describes the
certifier's. Ordinal **393**'s repaired coverage contract is runtime-proved. CL6 strengthens 404 in place; no
identity is withdrawn.

### 407 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_407.txt` — **407 identities**, authored by
`M3-CP4c-3-CB32`, LF SHA-256
`9e5b7c62901b694399b215bc02a5ade09f3466795b20181c42a039a32f9718ae`. Selector 406 is its exact 406-line
prefix in the CB32 packaged source (LF SHA-256
`efd8f9c764316c87c12ce6400d9a0160a682ca185dec1340fa04b7130df80ac0`), with the earlier frozen prefix chain
retained. One gating identity is appended:

- `SurfaceCutGraph.InteriorArcCensusNamesCrossedFacesAndTheirComponentsInBothPartitions`

CB32 also strengthens ordinal **404** in place so the failing/certifier arc-locus publication is complete and bound
to crossed source faces, component ids in both partitions, and typed trace-cut miss reasons. Its name and ordinal do
not change, preserving the selector406 prefix. The appended identity remains a publication/completeness gate; it
does not require the eventual correction branch to take a hypothesized value.

**Compiled at `M3-CP4c-3-CB32`:** semantic evidence source
`098ac7d93ea203222dd0ac50cdb68667744f0fd4`; run/job `33987769718 / 101364411259`; result/log artifacts
`9975737868 / 9975738137` with SHA-256
`16190a2da150d1e170dbbaa8df8d51437aabdb77e6a54aeab547e0dc0c4d84ec` /
`ba2a7c97532f328bb50742c2de31dfd106d130b4ec4533e434250bceb9ec36ae`. Release/static Code + Build compiled all
eight approved targets with GMP/GMPXX linked; preflight/full build succeeded and `runtimeExecution=false`. This is
compile authority only, not semantic acceptance.

**Execution status.** `M3-CP4c-3-TB28-R1` failed before runtime on a `SHA256SUMS.txt` layout assumption.
`M3-CP4c-3-TB28-R2` reported `407 PASS / 0 RED` and was **REJECTED as orchestration-invalid** at
`M3-CP4c-3-TB28-INDEPENDENT-REVIEW`: selector 407 contains ordinals 366/367/398, all RED at TB27-R1, and CB32's
source diff is diagnostic-only, so **no behaviour change can account for the status change**. The report also
omitted the ledger, identity map, RED ordinals, accepted-prefix count, censuses and resource evidence this
selector's frozen plan requires, and recorded one runtime binary hash where the package holds five test
executables. **Selector 407 has therefore never been validly executed**, and its `407 PASS` figure may not be
quoted as a gate result or an accepted-prefix result. `LESSONS.md` 129, 130.

**Validly executed at `M3-CP4c-3-TB28-R3`** — run/job `33995961030 / 101386467115` on the same immutable package
`9975737868`, harness `b3191b314afa22f72e6f720519cfa2f8ad090dce3de5617612ad64c195489fbf`, ledger
`fa0626b8a28c0f2758e68e2be712fff024197e445be46e46c9491395cc0609ac`: **400 PASS / 7 RED**, accepted
**1–365 = 365/365**, RED `[366,367,368,369,370,374,398]`, **every row `selected=1`**. Ordinals 404, 406 and the
appended 407 PASS. Against TB27-R1's 399 PASS / 7 RED on selector 406, **the delta is exactly the appended
identity** — the control that settled the TB28-R2 false green. Promoted to runtime authority at
`M3-CP4c-3-TB28-R3-REV`.

**Exact successor:** `M3-CP4c-3-CB34`, which applies the frozen **separating-arc barrier rule** and may require an
appended witness at selector **408**, with 407 as an exact prefix, asserting the rule's **effect on the census** and
never a predicted owner value. Ordinals 397–407 keep their contracts and none may be weakened to obtain a green.

### 408 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_408.txt` — **408 identities**, authored by `M3-CP4c-3-CB34`, LF SHA-256 `2a742ba92dba744425fccaf81d5cc7a57885cbff37c779d525218fcd70500af6`.

CB34 appends one separating-arc barrier-rule census-effect witness to frozen selector 407.

Appended 1 identity to selector 407:

- `SurfaceCutGraph.SeparatingArcBarrierRuleExcludesCrossedFacesFromUncutCensus`

**Compiled at `M3-CP4c-3-CB34`:** semantic evidence source
`25ab3d55697598bde436d1ac811d71e6cf911f2e`; run/job `34001505322 / 101401105075`; result/log artifacts
`9979639398 / 9979639588` with SHA-256
`c7e35682b9d38b8e8b7916e6030cc2bd3fd4172d0dfc49be83d09a4b0a45ecf2` /
`de006914c3874c7d607d4deb34e39f17c08b847d708e96c99a9957d455d40f3c`. All eight approved targets compiled
with GMP/GMPXX linked and `runtimeExecution=false`; root package `SHA256SUMS` is 28/28 PASS. This is compile
authority only. Selector 408 is not semantically accepted until TB29.

**Executed at `M3-CP4c-3-TB29`** — run/job `34002726062 / 101404386206`, ledger
`3199d7117dbed28dd23dd22cefb543ff43f449a5a2aa859075f543a8f6195f51`: **399 PASS / 9 RED**, accepted
**1–365 = 365/365**, RED `[366,367,368,369,370,374,390,398,404]`, **every row `selected=1`**. Promoted to runtime
authority at `M3-CP4c-3-TB29-REV`.

Ordinal **408 PASSes on its first execution** and proves all three properties of the separating-arc barrier rule:
no separating arc remains interior to any uncut component; every separating-arc crossed face leaves the uncut
census; and **every equal-orbit terminal-slit face is preserved** — the rule does not over-cut. This is the first
identity in the checkpoint to assert the *effect* of a product correction and pass on it.

Ordinals **390** and **404** changed PASS → RED and are **test authority, not product**: 404 requires that no face
has established ownership — an out-of-contract assertion introduced at CB31 that passed vacuously while ownership
was failing — and 390 matches the plan and certifier partitions **by component index**. Both have their assertions
replaced in place at **CO6 / CB35**; names, ordinals and selector bytes do not change, so selector 408 stays
byte-identical and no new selector is authored.

**Re-executed at `M3-CP4c-3-TB30`** — run/job `34008104497 / 101418934144` on immutable CB35 package
`9980764888`, ledger `974fed9db1958ee7eb07df77097544199deeb61d663b1d366a37b54d64feeab0`: **401 PASS / 7 RED**,
accepted **1–365 = 365/365**, RED `[366,367,368,369,370,374,398]`, every row `selected=1`. **Ordinals 390 and 404
returned to PASS** with **no selector byte changed** — CB35 replaced their assertions in place — and the
credibility controls 366/367/398 stayed RED as required. Promoted to runtime authority at `M3-CP4c-3-TB30-REV`.

Two dispositions this selector must carry forward:

- **Ordinal 398 is not an ownership gate.** It fails on the **prescribed sphere**
  (`NotProductionReady/CellularityNotEstablished`), ordinal 368's surface. Certified source-face ownership is
  **total** — 300 established / 0 unavailable / 0 conflicting. **398 must not be re-scoped to exclude the sphere**,
  and its colour must not be read as an ownership signal.
- **Ordinals 366 and 367 are the whole remaining ownership frontier**, awaiting the same frozen guard at
  `GlobalTopologyPlan.cpp:830`.

**Re-executed at `M3-CP4c-3-TB31`** — run/job `34011402843 / 101427791582` on immutable CB36 package `9982174864`,
ledger `6632f428243788c98c816571f47ef0cf98df25a57274b2df75612674d563250b`: **397 PASS / 11 RED**, accepted
**1–365 = 365/365**, RED `[366,367,368,369,370,374,390,393,398,406,407]`, every row `selected=1`. **CB36 authored no
selector change**, so selector 408 has now carried three runtimes unchanged.

What this execution recorded:

- **The seed-uniqueness frontier is CLOSED.** Component 0 moved from 191 faces / seedCount 3 / `Multiple` /
  `[0,1,3]` to **189 / 1 / `Unique` / `[0]`**; certified ownership remains **300 / 0 / 0**.
- **Ordinals 404 and 408 stayed PASS** through both product corrections. They are the two identities written to
  assert **publication and completeness** rather than an outcome, and that is why they survived the frontier
  moving.
- **Ordinals 390, 393, 406 and 407 went PASS → RED as pinned witnesses** — each expected
  `UncutFaceComponentOrbitSeedNotUnique` and received `TraceArcDoesNotSeparateItsSides`. Their assertions are
  repaired **in place** by `M3-CP4c-3-DEFN-R4`; names, ordinals and selector bytes do not change.

**Selector 408 has now carried five runtimes unchanged** — TB29, TB30, TB31, TB32 and TB33 — across four product
corrections. At `M3-CP4c-3-TB33` it recorded **401 PASS / 7 RED**, accepted **1–365 = 365/365**, RED
`[366,367,368,369,370,374,398]`, every row `selected=1`, on immutable CB38 package `9994997588`.

Two facts this selector must carry forward:

- **Ordinals 404 and 408 have never gone RED across four consecutive forward steps.** They are the two identities
  written to assert **publication and completeness** rather than an outcome, and that is why they survived every
  frontier move. Treat them as the template.
- **Ordinals 390, 393, 406 and 407 returned to PASS** once each was given a **justified cleared-stage** outcome —
  the stage failed and published, or the stage was cleared and the later failure published its labelled evidence.
  Their assertions were replaced in place; no selector byte changed.

**CB39 result:** selector **409** appends 408 as an exact 408-line prefix and one gating identity,
`GlobalTopologyPlan.RegionBoundaryWithTwoDisjointLoopsIsStillRejected` — a constructed negative proving that two
node-disjoint boundary loops are still rejected with reason `ArcChainBroken` after the `current == start` disjunct
is removed. It asserts a constructed rejection, never a value on the production fixture. Ordinals 397–408 keep
their contracts.

### 408 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_408.txt` — **408 identities**, authored by `M3-CP4c-3-CB34`, LF SHA-256 `2a742ba92dba744425fccaf81d5cc7a57885cbff37c779d525218fcd70500af6`.

CB34 appends one separating-arc barrier-rule census-effect witness to frozen selector 407.

Appended 1 identity to selector 407:

- `SurfaceCutGraph.SeparatingArcBarrierRuleExcludesCrossedFacesFromUncutCensus`

**Compiled at `M3-CP4c-3-CB34`:** semantic evidence source
`25ab3d55697598bde436d1ac811d71e6cf911f2e`; run/job `34001505322 / 101401105075`; result/log artifacts
`9979639398 / 9979639588` with SHA-256
`c7e35682b9d38b8e8b7916e6030cc2bd3fd4172d0dfc49be83d09a4b0a45ecf2` /
`de006914c3874c7d607d4deb34e39f17c08b847d708e96c99a9957d455d40f3c`. All eight approved targets compiled
with GMP/GMPXX linked and `runtimeExecution=false`; root package `SHA256SUMS` is 28/28 PASS. This is compile
authority only. Selector 408 is not semantically accepted until TB29.

**Executed at `M3-CP4c-3-TB29`** — run/job `34002726062 / 101404386206`, ledger
`3199d7117dbed28dd23dd22cefb543ff43f449a5a2aa859075f543a8f6195f51`: **399 PASS / 9 RED**, accepted
**1–365 = 365/365**, RED `[366,367,368,369,370,374,390,398,404]`, **every row `selected=1`**. Promoted to runtime
authority at `M3-CP4c-3-TB29-REV`.

Ordinal **408 PASSes on its first execution** and proves all three properties of the separating-arc barrier rule:
no separating arc remains interior to any uncut component; every separating-arc crossed face leaves the uncut
census; and **every equal-orbit terminal-slit face is preserved** — the rule does not over-cut. This is the first
identity in the checkpoint to assert the *effect* of a product correction and pass on it.

Ordinals **390** and **404** changed PASS → RED and are **test authority, not product**: 404 requires that no face
has established ownership — an out-of-contract assertion introduced at CB31 that passed vacuously while ownership
was failing — and 390 matches the plan and certifier partitions **by component index**. Both have their assertions
replaced in place at **CO6 / CB35**; names, ordinals and selector bytes do not change, so selector 408 stays
byte-identical and no new selector is authored.

**Re-executed at `M3-CP4c-3-TB30`** — run/job `34008104497 / 101418934144` on immutable CB35 package
`9980764888`, ledger `974fed9db1958ee7eb07df77097544199deeb61d663b1d366a37b54d64feeab0`: **401 PASS / 7 RED**,
accepted **1–365 = 365/365**, RED `[366,367,368,369,370,374,398]`, every row `selected=1`. **Ordinals 390 and 404
returned to PASS** with **no selector byte changed** — CB35 replaced their assertions in place — and the
credibility controls 366/367/398 stayed RED as required. Promoted to runtime authority at `M3-CP4c-3-TB30-REV`.

Two dispositions this selector must carry forward:

- **Ordinal 398 is not an ownership gate.** It fails on the **prescribed sphere**
  (`NotProductionReady/CellularityNotEstablished`), ordinal 368's surface. Certified source-face ownership is
  **total** — 300 established / 0 unavailable / 0 conflicting. **398 must not be re-scoped to exclude the sphere**,
  and its colour must not be read as an ownership signal.
- **Ordinals 366 and 367 are the whole remaining ownership frontier**, awaiting the same frozen guard at
  `GlobalTopologyPlan.cpp:830`.

**Re-executed at `M3-CP4c-3-TB31`** — run/job `34011402843 / 101427791582` on immutable CB36 package `9982174864`,
ledger `6632f428243788c98c816571f47ef0cf98df25a57274b2df75612674d563250b`: **397 PASS / 11 RED**, accepted
**1–365 = 365/365**, RED `[366,367,368,369,370,374,390,393,398,406,407]`, every row `selected=1`. **CB36 authored no
selector change**, so selector 408 has now carried three runtimes unchanged.

What this execution recorded:

- **The seed-uniqueness frontier is CLOSED.** Component 0 moved from 191 faces / seedCount 3 / `Multiple` /
  `[0,1,3]` to **189 / 1 / `Unique` / `[0]`**; certified ownership remains **300 / 0 / 0**.
- **Ordinals 404 and 408 stayed PASS** through both product corrections. They are the two identities written to
  assert **publication and completeness** rather than an outcome, and that is why they survived the frontier
  moving.
- **Ordinals 390, 393, 406 and 407 went PASS → RED as pinned witnesses** — each expected
  `UncutFaceComponentOrbitSeedNotUnique` and received `TraceArcDoesNotSeparateItsSides`. Their assertions are
  repaired **in place** by `M3-CP4c-3-DEFN-R4`; names, ordinals and selector bytes do not change.

**Selector 408 has now carried five runtimes unchanged** — TB29, TB30, TB31, TB32 and TB33 — across four product
corrections. At `M3-CP4c-3-TB33` it recorded **401 PASS / 7 RED**, accepted **1–365 = 365/365**, RED
`[366,367,368,369,370,374,398]`, every row `selected=1`, on immutable CB38 package `9994997588`.

Two facts this selector must carry forward:

- **Ordinals 404 and 408 have never gone RED across four consecutive forward steps.** They are the two identities
  written to assert **publication and completeness** rather than an outcome, and that is why they survived every
  frontier move. Treat them as the template.
- **Ordinals 390, 393, 406 and 407 returned to PASS** once each was given a **justified cleared-stage** outcome —
  the stage failed and published, or the stage was cleared and the later failure published its labelled evidence.
  Their assertions were replaced in place; no selector byte changed.

**CB39 result:** selector **409** appends 408 as an exact 408-line prefix and one gating identity,
`GlobalTopologyPlan.RegionBoundaryWithTwoDisjointLoopsIsStillRejected` — a constructed negative proving that two
node-disjoint boundary loops are still rejected with reason `ArcChainBroken` after the `current == start` disjunct
is removed. It asserts a constructed rejection, never a value on the production fixture. Ordinals 397–408 keep
their contracts.

### 409 — superseded

`Architecture_M3_CP4c3_Required_Green_Selector_409.txt` — **409 identities**, authored by `M3-CP4c-3-CB39`, LF
SHA-256 `eea6d8c2bbc8e9247deb4bfbbe6763042c76002d1894dd62e35f80262403b53e`. Selector 408 is its exact 408-line
prefix, LF SHA-256 `2a742ba92dba744425fccaf81d5cc7a57885cbff37c779d525218fcd70500af6`.

CB39 appends one constructed disjoint-loop boundary-walk falsifier to frozen selector 408:

- `GlobalTopologyPlan.RegionBoundaryWithTwoDisjointLoopsIsStillRejected`

**Compiled at `M3-CP4c-3-CB39`:** semantic evidence source
`7711b9c2c20d284823911aa4ca067bd33244f4e6`; run/job `34061111130 / 101561719362`; result/log artifacts
`9997560649 / 9997560940` with SHA-256
`9a71fe17b789c94f70580116b822b3949dabecda7bf1d736afef10a1e6a9c3d2` /
`6f11586812cf77cd601f0a2339b573d915d57cb2b1bfbda0cfecfa87066ed645`. All eight approved targets compiled
with GMP/GMPXX linked; root package `SHA256SUMS` is 28/28 PASS; command boundary records `runtimeExecution=false`.
This is compile authority only. Selector 409 is not semantically accepted until TB34. Package count is **99**.

**Executed at `M3-CP4c-3-TB34`** — run `34066225065`, **400 PASS / 9 RED**, RED
`[312,366,367,368,369,370,374,398,409]`, **accepted 1–365 = 364/365**. Two results this selector must carry
forward:

- **Ordinal 312 — `GlobalTopologyPlan.RejectsRegionWithMultipleBoundaryWalks` — regressed inside the accepted
  prefix.** It is the accepted witness for `RegionBoundaryNotSingleWalk`, and the code appears **exactly twice** in
  the test corpus: at 312 and at 409. **Before any future measure removes or weakens a rejection, grep for its
  error code and name every accepted identity that asserts it.** This selector's accepted prefix is restored by
  fixing the product at `M3-CP4c-3-CB40`, **never** by editing ordinal 312.
- **Ordinal 409 never reached its oracle** — `disjointRegions.has_value()` is false. Two **node-disjoint** boundary
  loops appear to be unconstructible through the production entry path, so the identity is **re-aimed in place** at
  the reachable negative — two loops meeting at a shared node, rejected with reason `ClosedBeforeEnd`. Its name,
  ordinal and the first 408 selector lines do not change.

**CB40 discharged that successor.** TB35 recorded ordinal **312 PASS** with the accepted prefix restored to
**365/365**, and ordinal **409 PASS** on its re-aimed shared-start oracle. Ordinals 390/393/404/406/407/408 stayed
green.

**CB41 discharged that successor and TB36 proved it at runtime.** CB41's static audit recorded ordinal 312's and
ordinal 409's test blocks as **byte-identical before and after** (`94724bef…`, `ea574dab…`) and selector409
unchanged at `eea6d8c2…`; TB36 then held both **PASS** while 366/367 advanced past `ClosedBeforeEnd`. The derived
provenance relation resolves their mutated copies (`tests/FieldAlignedCurveNetworkTests.cpp:3247–3253`,
`:3276–3279`) to `Unguaranteed`, so **Part IX-A §A.1 is confirmed**: a construction-time flag would have survived
the copy and re-broken accepted ordinal 312.

**CB42 discharged that successor and TB37 proved it.** CB42's grep found **no test-source assertion** of
`RegionEulerCharacteristicNotOne`, and ordinals 312/409 and selector409 stayed byte-identical
(`94724bef…`, `ea574dab…`, `eea6d8c2…`). TB37 then hashed `ledger.tsv` and `identity-map.tsv` **identical to
TB36's** while the failure-detail digest table changed — the artifact proof that a diagnostics-only turn changed
no behaviour.

**DEFN-R6 discharged that successor**, appending **Part X** without authoring a selector or touching source.

**CB43 discharged the Code + Build successor without authoring a selector.** Source `2fcde465b1de2e42a348d224f5165ce8b87e4fbe` compiles green as package103 artifact `10034608071`. Selector409 stays `eea6d8c2bbc8e9247deb4bfbbe6763042c76002d1894dd62e35f80262403b53e`, selector408 prefix `2a742ba92dba744425fccaf81d5cc7a57885cbff37c779d525218fcd70500af6`, and `tests/FieldAlignedCurveNetworkTests.cpp` stays `913752b8e869b310e2bcb4d0b81a06c4231acdf0470db4427952958de7b3583b`. CB43 adds full source-submesh Euler authority and proof diagnostics without editing 312, 409, any accepted identity, or region construction.

**TB38-EXEC discharged that successor, and its result refuted the definition CB43 implemented.** Selector409
stayed byte-frozen at `eea6d8c2…` and ordinals **312/409 stayed PASS**, but **accepted 356/357/362 and protected
390/393/406/407 regressed**, taking the accepted prefix to **362/365**. The cause is `DEFN-R6.4`, not the
implementation. **TB38 is not promoted; `M3-CP4c-3-TB37` remains this selector's accepted authority at 365/365.**
DEFN-R6.7's per-region proof also discharged over an **empty table**, because the certificate emission sits behind
`DIRECTIONAL_CP4AB_FRAGMENT_DIAGNOSTICS=1`.

**CB44 discharged that Code + Build successor without authoring a selector.** Semantic source
`8756cfe983bf7e05209f560d59a522a6b5b0674a` compiles green as package104 artifact `10036808934`. Selector409
remains `eea6d8c2bbc8e9247deb4bfbbe6763042c76002d1894dd62e35f80262403b53e`, selector408 prefix remains
`2a742ba92dba744425fccaf81d5cc7a57885cbff37c779d525218fcd70500af6`, and test source remains
`913752b8e869b310e2bcb4d0b81a06c4231acdf0470db4427952958de7b3583b`. CB44 restores only the reduced criterion,
ungates the certificate rows, and adds publication-only traced/split measurements.

**TB39-EXEC discharged that successor without changing selector bytes.** Run `34177823202` on immutable package104
records **402 PASS / 7 RED**, accepted **365/365**, RED `[366,367,368,369,370,374,398]`; 312/409 and
390/393/404/406/407/408 PASS, zero selection mismatch/timeout. Ledger SHA `058c54603bfe4663578d174531932fa9c9716e905f48a1b2feb1b26656171366`
is identical to TB37. The non-vacuous certificate table contains 513 complete rows and all frozen arithmetic
relations pass. Selector409 remains byte-frozen.

**TB39-REV promotion:** independent review promotes this TB39 execution to the **current valid semantic runtime
authority**. Selector409 bytes remain frozen; accepted authority is **365/365**, with current full selector colour
vector **402 PASS / 7 RED** and RED `[366,367,368,369,370,374,398]`. Stable accounting remains 46 / 14 / 32.
The review makes no selector membership change.

**DEFN-R7 / CB45 / TB40 / CB46 / TB41 have since run on this same byte-frozen selector409.** CB45 implemented the
Part XI actual-embedded face binding; TB40 confirmed the binding but lost accepted 311/314/356/357 because four
oracles compared the production orbit ordinal against an independent enumeration's index; CB46 replaced that with a
**content anchor** (`canonical_cycle_anchor`); and **TB41 recovered all four**, with `arc 0` appearing in both
orientations so the census is non-uniform. **`M3-CP4c-3-TB41` is the promoted authority at 398 PASS / 11 RED,
accepted 365/365, package106.** Ordinals 312/315/409 stayed PASS throughout.

**CB47 discharged that successor and TB42 answered it.** Selector409 stayed byte-frozen at `eea6d8c2…`; TB42's
ledger hash is **identical to TB41's** while the failure-detail digest changed, so CB47 was diagnostics-only as
required and the oracle was not re-hidden. **`M3-CP4c-3-TB42` is the promoted authority at 398 PASS / 11 RED,
accepted 365/365, package107.**

**The frontier census is measured and closed to further measurement.** The uncut-component partition holds **226
unlabelled faces in 9 components**; the failing region holds **10** source faces of which **0** are in the
partition. **A domain mismatch, not an empty set** — three of the four affected identities name that census
explicitly, and their `UncutComponent` early return was a **domain guard written as a stage check**.

**Exact successor:** `M3-CP4c-3-DEFN-R8` — a **static definition turn** appending **Part XII**, which authors no
selector and touches no source. It states the census's domain, decides what a `RegionCertification` failure must
publish instead, requires a **domain predicate rather than a stage string**, and restates ordinals
**390/393/406/407** so each still **fails** when its own census is broken within its own domain. **Widening the
early return to make them pass is prohibited**, and the implementing turn it freezes, `M3-CP4c-3-CB48`, must
publish per identity **which branch it took** so "passed" and "did not run" stay distinguishable. **Selector 409
stays byte-frozen and accepted prefix 365/365 is a stop condition.**

### 422 — superseded

`Architecture_M4_CP_COND_CB4_Required_Green_Selector_422.txt` — 422 identities, first committed -.

**Off-chain:** not an extension of selector 409. Holds unique bytes.

### 423 — superseded

`Architecture_M4_CP_COND_CB5_Required_Green_Selector_423.txt` — 423 identities, first committed -.

Appended 1 identity to selector 422:

- `InputConditionerCPCondCB5.BoundaryTruncatedSeparatrixRawPreconditionIsIndependentAndPreserved`

### 424 — ACCEPTED HISTORICAL PREFIX OF CURRENT SELECTOR426

`Architecture_M4_CP_SCALE_CB6_Required_Green_Selector_424.txt` — **424 identities**, LF SHA-256 `f202a1720c0a5288471d04836402b8432eb6f4f788da68a12e70dacb875466ca`. Its first423 LF rows are byte-identical to accepted selector423 SHA-256 `4e67e4dc6528a71e8399cd55dce6af4c6143e2502102e421b62a8eb712d89343`.

Appended 1 identity to selector 423:

- `M4CPScaleS2.VertexStarCertifiedFilterMatchesIndependentExactOracle`

**Accepted at `M4-CP-SCALE-TB5-REV`; now the exact first424 prefix of current selector426 through selector425.** Package `10407605295` / source `0d8e4aa3472fae26c22d49bc0d81acc5e98378d3` first established selector424 **424/424**. TB6 Review later promoted package `10418328122` / source `153047c3f92e9b9b784e11eaee1ede2de5628470` under the same byte-identical selector424. `M4-CP-SCALE-TB4-REV-OBS-01` remains discharged; selector424 remains frozen historical accepted prefix authority.

**S3 publication and cumulative acceptance complete.** TB7 Review proves the exact selector424-prefix publication, fresh selector425 **425/425** cumulative runtime and independent Review, accepts S3 cumulative credit, and discharges `M4-CP-SCALE-TB6-REV-OBS-01`.

### 425 — ACCEPTED HISTORICAL PREFIX OF CURRENT SELECTOR426

`Architecture_M4_CP_SCALE_CB8_Required_Green_Selector_425.txt` — **425 identities**, LF SHA-256 `e0e0f394faae536ac257ec5409653a34755a8afe0ca437562eb44c9895790e0b`. Its first424 LF rows are byte-identical to accepted selector424 SHA-256 `f202a1720c0a5288471d04836402b8432eb6f4f788da68a12e70dacb875466ca`.

Appended 1 producer-owned identity to selector424:

- `M4CPScaleS3.ExactTraversalStateRepeatPublishesLimitCycleTermination`

CB8 static ownership is **30 authority-kernel / 279 producer / 75 completion / 41 validation**. Compile/package run/job `35042417046 / 104624909472` first published the selector on source `01b1124af094044e32d6887ff0615881333d12ce`, artifact `10425344367`, and TB7 Review accepted it **425/425**. TB9 later executes the byte-identical selector from corrected-prerequisite package `10455353524` / source `bebb14e32a0ac53dd420acf46bfa34410cf759a1`: run/job `35121594986 / 104880514495` records a separate S4-prerequisite focus **1/1 PASS** followed by selector425 **425/425 PASS**, exact owner census **30/279/75/41** and immutable postflight. `M4-CP-SCALE-TB9-REV` independently re-derives the prerequisite, selector/prefix/owners/all 425 raw outcomes and **PROMOTES package `10455353524` as the then-current M4 runtime authority under unchanged selector425**. S3 cumulative credit remains accepted; `M4-CP-SCALE-DEFN-OBS-03` is discharged as prerequisite-only evidence. At that historical point selector426 was not yet authorized; the later S4 product/publication chain is recorded in the selector426 note below.

### 426 — ACCEPTED HISTORICAL PREFIX OF SELECTOR427

`Architecture_M4_CP_SCALE_CB12_Required_Green_Selector_426.txt` — **426 identities**, LF SHA-256 `41f4d559211375c11c8d1f8c9ccde2581db75819d9409366e8f2695b008b5114`. Its first425 LF rows are byte-identical to accepted selector425 SHA-256 `e0e0f394faae536ac257ec5409653a34755a8afe0ca437562eb44c9895790e0b`.

Appended 1 producer-owned identity to selector425:

- `M4CPScaleS4.IncrementalTopologyRejectorNeverDisagreesWithFinalDiscCertificate`

CB12 static ownership is **30 authority-kernel / 280 producer / 75 completion / 41 validation**. TB11 run/job `35173390136 / 105049726721` then executes selector426 **426/426 PASS** in 426 fresh exact-filter processes with the same owner census, fresh row426 **1/1 PASS**, zero anomalies and exact immutable postflight. `M4-CP-SCALE-TB11-REV` first accepted this selector and promoted package `10473134357`. R10 Review later independently re-hashes selector426/prefix425, re-counts the same **30/280/75/41** ownership and promotes package `10560828304` / source `e86206759a6a0f68afbf83d8f6abf9efbe7bd5ff` under the unchanged selector after **434/434** artifact-only GREEN evidence. Selector426 remains accepted cumulative M4 authority and the exact historical prefix of selector427; S4 cumulative credit remains accepted. `M4-CP-SCALE-TB12-R10-REV-OBS-01` authorized selector427 only as this exact 426-row prefix plus the reviewed S5 row.

### 427 — ACCEPTED HISTORICAL PREFIX OF SELECTOR430

`Architecture_M4_CP_SCALE_CB24_Required_Green_Selector_427.txt` — **427 identities**, LF SHA-256 `f9c88380135a14d20492e215758cce35cab78ffe167b09fe5267d5ba2beae86f`. Its first426 LF rows are byte-identical to accepted selector426 SHA-256 `41f4d559211375c11c8d1f8c9ccde2581db75819d9409366e8f2695b008b5114`.

Appended 1 producer-owned identity to selector426:

- `M4CPScaleS5.GenusTwoProducedWitnessReachesA3WithVerifiedTopology`

CB24 static ownership is **30 authority-kernel / 281 producer / 75 completion / 41 validation**. `M4-CP-SCALE-TB13-EXEC` run/job `35393657851 / 105757517161` executes selector427 **427/427 PASS** in exact file order with exact immutable postflight. `M4-CP-SCALE-TB13-REV` independently re-hashes the selector/prefix, re-parses every one-selected PASS row, verifies the package/result manifests and pre/post censuses, and promotes package `10565723112` / source `6fe075f7d9397a561fe50b79517b4f714fb9eeef`. S5 therefore has cumulative required-green credit and selector427 is accepted current M4 authority.

### 430 — ACCEPTED HISTORICAL PREFIX OF SELECTOR448

`Architecture_M4_CP4_CB8_Required_Green_Selector_430.txt` — **430 identities**, LF SHA-256 `1c4128500cb2f70f3bf00b85aadc44363ab89fdab906bf4aa7b140a4955a9db6`. Its first427 LF rows are byte-identical to accepted selector427 SHA-256 `f9c88380135a14d20492e215758cce35cab78ffe167b09fe5267d5ba2beae86f`.

Appended exactly the three `M4-CP4-TB2-R2-REV` reviewed-green identities, in frozen order:

- `M4CP4.ProductionBaselineWorkReceiptIsBoundedAndIndependentlyValidated`
- `M4CP4.ProducedSameRegionMultiplicityTwoSurvivesA2bToBaselineBinder`
- `M4CP4.ZeroTransportFieldPreconditionDistinguishesFlatSuccessFromNonFlatRejection`

CB8 static ownership is **31 authority-kernel / 283 producer / 75 completion / 41 validation**. Mandatory GMP compile/package run/job `35468097574 / 105964043163` succeeds from exact publication source `aa6cab176f4f7297c1f9ab20a7a49bf6a00a7431`; artifact `10591801825` has provider ZIP SHA-256 `20d9b07bae631e68f3292ee37ccb80c4724bae6eec0c50cd2274c36443183da6`, package manifest **26/26**, source archive SHA-256 `4d057381ba3f1caed55579f7a9b662753632637eb0aff7b1432326d8e557021a`, all four owner executables mode `0755`, clean source receipts, GMPXX+GMP linkage and `runtimeExecution=false`.

TB3 run/job `35470130614 / 105969470184` then executes the exact selector430 as **430/430 PASS** fresh exact-filter processes with zero RED/SKIP/crash/selection mismatch/unexecuted and exact owner census **31/283/75/41**. Result/log artifacts are `10592987234 / 10592817804`; mandatory package/source/execution-view postflight is byte+mode exact and every forbidden build/repair/mutation/benchmark counter is zero. `M4-CP4-TB3-REV` independently re-hashes package/selector/prefix, re-parses all 430 process rows/raw hashes, checks the three appended rows for non-vacuity, and **promotes package `10591801825` / source `aa6cab176f4f7297c1f9ab20a7a49bf6a00a7431` under selector430 as accepted current M4 closure authority**. Selector427 remains its exact accepted historical prefix.

`M5-CP1-TB1-R3-REV` later promotes package `10600353027` / source `8a86710dd33d7b6cb9a077aef738577e4075b5f7` as the **current accepted runtime package under the same byte-frozen selector430** after focused 9/9 + selector430 430/430 artifact-only runtime and independent Review. Selector membership, ordering, hash and owner census are unchanged; this is package/CP1 promotion, not a selector append.

`M5-CP2-TB1-REV` subsequently promotes package `10601978228` / source `0798547dedd8be05f9cd7a096b07e6bd94755316` as the **current accepted runtime package under the same byte-frozen selector430** after focused 7/7 + selector430 430/430 artifact-only runtime and independent Review. Selector membership, ordering, LF hash `1c412850...9db6`, first427 prefix and owner census **31/283/75/41** are unchanged. M5 §13 now freezes the later CP3 publication sequence; no selector append occurs in CP2.

`M5-CP3-TB1-R16-REV` subsequently promotes package `10763242885` / source `a8b33cb7145d5a99d47eaf5f70bb12f1c71238d1` as the **current accepted runtime package under the same byte-frozen selector430**. The basis is the complete fresh R16 pre-publication gate (run/job `35889831381 / 107279255523`): 18 nonselector identities 18/18 + selector430 430/430, 921/921 result evidence, and independent Review. Selector membership, ordering, LF hash `1c412850...9db6`, first427 prefix and owner census **31/283/75/41** are unchanged. The same Review **precommits** selector448 (SHA-256 `70ff08601bf244fcb4883e5d0601d5e7a3a44f52a8e855544a065c6ca5c75789`, selector430 as exact first430 prefix, owners **32/300/75/41**; `Architecture_M5_Frozen_Definitions.md` §17). At the R16 Review point it was **not yet a published selector file** and therefore had no table row; CB20 later published those exact bytes and `M5-CP3-TB2-REV` accepted them. *(Added by the R16-REV reviewing-agent addendum; the delegated closeout marked this manifest n/a and missed the package promotion.)*

### 448 — ACCEPTED HISTORICAL PREFIX OF SELECTOR449

`Architecture_M5_CP3_CB20_Required_Green_Selector_448.txt` — **448 identities**, LF SHA-256 `70ff08601bf244fcb4883e5d0601d5e7a3a44f52a8e855544a065c6ca5c75789`. Its first430 LF rows are byte-identical to accepted selector430 SHA-256 `1c4128500cb2f70f3bf00b85aadc44363ab89fdab906bf4aa7b140a4955a9db6`.

`M5-CP3-CB20` publishes exactly the 18 identities precommitted by `M5-CP3-TB1-R16-REV`, in frozen order. Static ownership across the four standard owner executables is **32 authority-kernel / 300 producer / 75 completion / 41 validation**. The exact 448-row routing receipt is `Architecture_M5_CP3_CB20_Selector_448_Static_Routing_Receipt.tsv`, SHA-256 `c91a5e2f3d84d7d38b7c7c58afd157448cb225ebdbbfac3da2ef6259e811dd7c`. `M5-CP3-TB2-EXEC` run/job `35913334490 / 107358491487` executes this exact published selector as **448/448 PASS** fresh exact-filter processes with zero skips, benchmark 0, exact owner census **32/300/75/41**, complete 917/917 result evidence and immutable postflight. `M5-CP3-TB2-REV` independently re-hashes selector448/prefix430/routing authority and all 448 ledger/raw-log receipts, then **accepts selector448 and promotes CB20 package/source `10771899191 / cef1c6ee26ca6fb6791f0e80a66f9b0dc441e0f1` as the current accepted M5 runtime authority**. Selector430 remains the exact accepted historical first430 prefix.

### 449 — ACCEPTED CURRENT AUTHORITY

`Architecture_M5_CP4_CB2_Required_Green_Selector_449.txt` — **449 identities**, LF SHA-256 `d4a0d1b731cfd99e832f3c983e5741ab18cb27a314f380184c5ff84bd88d6414`. Its first448 LF rows are byte-identical to accepted selector448 SHA-256 `70ff08601bf244fcb4883e5d0601d5e7a3a44f52a8e855544a065c6ca5c75789`.

`M5-CP4-CB2` publishes exactly the one identity precommitted by `M5-CP4-TB1-REV`: `M5CP4.ProducedTorusPeriodicRelationOwnsMultiIsolationRegion`. Static ownership is **32 authority-kernel / 301 producer / 75 completion / 41 validation**. The exact 449-row routing receipt is `Architecture_M5_CP4_CB2_Selector_449_Static_Routing_Receipt.tsv`, SHA-256 `9c88a5ed3de0419c313aa0a36c0e2cf63e7edcdc17c06d9b74311f371c6c5707`. CB2 compile run/job `36013904054 / 107681435506` packages all eight durable-default targets from exact source `e284fea7c101eb86650d1c87c92d0fefa66050e7` with GMP/GMPXX and `runtimeExecution=false`; result artifact `10814505512` verifies 28/28 payload-manifest entries. TB2 run/job `36017291483 / 107693066103` then executes this exact published selector as **449/449 PASS** fresh exact-filter processes with exact-one selection, zero skips, benchmark 0 and immutable postflight. `M5-CP4-TB2-REV` independently re-hashes the selector/routing/prefix/package and all 449 ledger/raw receipts, accepts conjunct8, **promotes selector449 and CB2 package/source `10814505512 / e284fea7c101eb86650d1c87c92d0fefa66050e7` as final accepted M5 authority, and closes M5**. Selector448 remains the exact accepted historical first448 prefix.

`M6-CP1-TB5-REV` later reuses these **unchanged selector449 bytes** as the cumulative M6 CP1 recovery surface and promotes CB5/TB5 package/source `10879581622 / 82b86a285292379cfd92cdc4e10d74181b38f1e8` as the **current reviewed runtime package under selector449** after focused 7/7 + selector449 449/449 = 456/456 fresh artifact-only runtime. Selector membership, ordering, LF hash, first448 prefix and owner census remain unchanged; this is a package/runtime-authority promotion, not a selector append or CP1 closure.

`M6-CP1-TB8-A6-REV` later promoted `11265967968 / 8e0818b1e2f8d12b86c64d8774a3572c5ed5266c` under these unchanged selector449 bytes after focused12 + selector449 = 461/461. `M6-CP1-TB9-A7-R1-REV` now supersedes that runtime authority by promoting `11292072930 / 584f80fe27fe3fbe482f3b6db035651a3083257c` after independently verified focused20 + selector449 = **469/469**. Focused20 SHA-256 is `15d04a2a09eeb678923b0bfcf70bf9c07b79e7ff343ec468316f6510b16827d2`, with focused12 as its exact first12 prefix. Selector449 bytes, routing, membership, ordering and owner census are unchanged; this is again a package/runtime-authority promotion, not a selector append.


## Separate lineage — M1

`M1_Full_Required_Green_Selector.txt` — **234** identities, LF SHA-256 `dd8ba17ccf67fd3d184ae87272b97028e1debf70b00eab262c3a2aae812de687`. This is the M1 milestone's full
selector and is **not** part of the CP4c prefix chain above. It is retained under `M1_Closure_Record.md`.

## Accepted M6 cumulative runtime baseline — not a selector promotion

TB-REV-181 accepts TB181 package `14966635283`, result `14967943314`, source `b9d79c4d9e951cab787d3bfdc3b8f20aaf7195c3`, full gate **1003/1003**, 81 deferred. [Frozen accepted manifest](gates/Architecture_M6_TB179_P13_Retraced_Trace_Selection_Full_Gate_Case_Manifest.tsv) SHA-256 `2928fd3181eb06e635c0b88527550cddc7ff602b95b757ebd8d569e699e2f724`; header + historical 993 rows `82581dd14064efe3729923cfd94333ef70113b0bb84e6bb8eabfb2ec61cce436`; header + CP2 491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`. [Review](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb_rev_181_region_corner_ownership_independent_review_20261124md). TB180 historical authority remains preserved. [TB182 plan manifest](gates/Architecture_M6_TB182_P13_Region_Corner_Singularity_Reach_Full_Gate_Case_Manifest.tsv) SHA-256 `d778afbe65e181391116a67ada06f4482e9786917ca58dd2a17f7b7459d8ca5f`, 1004 cases, is **executed and independently accepted, 1004/1004** (TB182 package `14976770449`, result `14979452472`, source `ea7dc19db6a953354b065dabc6b67baff8163b57`). Membership 1085 = 1004 gated + 81 deferred. [TB-REV-182 review](Architecture_M6_CP3_TB_REV_182_Region_Corner_Singularity_Reach_Independent_Review_20261125.md). TB181 remains historical comparison authority. No selector byte changed; CP3 selector497 and product acceptance remain unpromoted.

TB-REV-183 accepts TB183 package `14984948549`, result `14986349003`, source `58baa583770dba7c4c2f88537ba4c7c317f47573`, **1005/1005**. [Frozen manifest](gates/Architecture_M6_TB183_P13_Display_Stop_Locus_Contract_Full_Gate_Case_Manifest.tsv) SHA-256 `94f02d6bd2d599f02bbc7dc7cd317e490cdb00e18827596acac2cfdd827460be`, exact TB182 prefix `d778afbe65e181391116a67ada06f4482e9786917ca58dd2a17f7b7459d8ca5f` plus row1005. Membership 1086 = 1005 gated + 81 deferred. [Independent review](Architecture_M6_CP3_TB_REV_183_Display_Stop_Locus_Contract_Independent_Review_20261125.md). No selector byte changed; CP3 selector497 remains unpromoted.

TB-REV-184 accepts TB184 package `14990462714`, result `14992995631`, source `754369dfb9e98d209e79802d8b13855f42a77f26`, **1005/1005** with the same exact 1005-case manifest SHA-256 `94f02d6bd2d599f02bbc7dc7cd317e490cdb00e18827596acac2cfdd827460be`; membership 1086, 81 deferred. [Independent review](Architecture_M6_CP3_TB_REV_184_Slide_Entry_Pre_Staging_Independent_Review_20261125.md). [Prospective TB185 manifest](gates/Architecture_M6_TB185_P13_Slide_Entry_Activation_Reach_Full_Gate_Case_Manifest.tsv) SHA-256 `a9b8083269ebd0786f0584d66c1f89f43362d884840ab95b95c3d0fa59ca0587` appends row1006 only, prospective at TB-REV-184. No frozen selector bytes changed; CP3 selector497 unpromoted.

TB-REV-185 accepts TB185V package `15064166049`, result `15066180913`, source `eee220e7e37f409eb5150f436e80e51a534c037a`, **1006/1006** preactivation. [Frozen manifest](gates/Architecture_M6_TB185_P13_Slide_Entry_Activation_Reach_Full_Gate_Case_Manifest.tsv) SHA-256 `a9b8083269ebd0786f0584d66c1f89f43362d884840ab95b95c3d0fa59ca0587`; exact TB184 1005-case prefix `94f02d6bd2d599f02bbc7dc7cd317e490cdb00e18827596acac2cfdd827460be`. Membership 1087 = 1006 gated + 81 deferred. [Independent review](Architecture_M6_CP3_TB_REV_185_Slide_Entry_Activation_Reach_Independent_Review_20261125.md). No frozen selector bytes changed; no CP3 selector497 or production promotion.

TB-REV-187Q accepts TB187Q package `15087219160`, result `15130286146`, source `9d69f8e568cad9253f8e0ac0efd1d61bc073840b`, **1006/1006** preactivation behaviour preservation. Frozen manifest SHA-256 `a9b8083269ebd0786f0584d66c1f89f43362d884840ab95b95c3d0fa59ca0587` equals the full accepted TB185V prefix byte for byte. Membership 1087 = 1006 gated + 81 deferred; 738 exact + 268 N1 + 0 material. [Independent review](Architecture_M6_CP3_TB_REV_187Q_QF1_Behaviour_Preservation_Independent_Review_20261126.md). No selector bytes changed; CP3 selector497 remains unpromoted.

TB-REV-218 accepts candidate `15771907236`, result `15780961441`, source `b10fe88c57e2150891de76095f28ecdcd85bb759`, **1125/1125** frozen test gate only. [Frozen manifest](gates/Architecture_M6_CP3_CB259_TB218_Four_Sided_Disc_Embedding_Shape_Census_Full_Gate_Case_Manifest.tsv) SHA-256 `cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3`; exact 1123-row prefix `60504caa9e9e7f13ca0133f05db61cd2f6b1e81a8affa975d0e504ed34de32d4`; membership 1206, 81 deferred. [Review](Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md). No selector byte changed; CP3 selector497 unpromoted.

## Regenerating this manifest

Every column is derived. `tools/selector_probe.py` computes counts, LF hashes, prefix relations and appended
identities; hashes here are over **LF-normalized** bytes, which is what the published hashes use — a Windows
checkout stores CRLF, so a raw file hash will not match.

Regenerate after any turn that appends a selector, and never edit a selector file to make it agree with this one.

TB-REV-188 accepts TB188 package `15162357312`, result `15163822727`, source `0409304d6f9f423685ccddc26b19baf4e41ea61e`, **1006/1006** on the activated test gate. Frozen manifest SHA-256 `a9b8083269ebd0786f0584d66c1f89f43362d884840ab95b95c3d0fa59ca0587` matches accepted TB187Q exactly; membership 1087 = 1006 gated + 81 deferred. The separate V5 census is not accepted; no deferred identity, CP3 selector497, D0, H4 or global production promotion. [Independent review](Architecture_M6_CP3_TB_REV_188_Completion_Receipt_Activated_Full_Gate_Independent_Review_20261127.md). No selector bytes changed.

TB-REV-189 accepts TB189 package `15170182914`, source `39253c63c308a2699669095bdb12e4ece72d502a`, result `15171482516`, 1006/1006. Frozen manifest `a9b8083269ebd0786f0584d66c1f89f43362d884840ab95b95c3d0fa59ca0587`, CP2 prefix `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; membership 1087 unchanged. No selector bytes changed, no V5 or production promotion. [Review](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb191-folded-tbrev189).

DEFN-P13-A4-DISC-DOMAIN-CONSTRUCTION (2026-11-27): TB-EXEC-191 uses the 1008-row gate case manifest `ca16b66da3cb52e77a3540c79f9357e3e9e59b211bae872f87d58f60c4434081` (`gates/Architecture_M6_CP3_CB214_TB191_Region_Boundary_Schedule_Full_Gate_Case_Manifest.tsv`). Its header plus rows 1–1006 are byte-identical to `a9b8083269ebd0786f0584d66c1f89f43362d884840ab95b95c3d0fa59ca0587`. It appends two GUARD rows, `GlobalConformityBaseline.RegionBoundarySchedulesBindEveryWalkOccurrenceToItsSpan` and `…RejectAnotherPlanOrAForeignSupport`. No selector file changed; CP2 491 is unchanged. [TB-REV-191](Architecture_M6_CP3_TB_REV_191_Region_Boundary_Schedule_Independent_Review_20261127.md) independently accepts this 1008-row test gate. The CP2 prefix hash remains `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; 998 GUARD + 10 POSITIVE, 81 deferred, no selector bytes changed or production promotion.

DEFN-P13-A2A-SINGULARITY-ARRIVAL-PORT-OWNERSHIP (2026-11-27): TB-EXEC-192 used the 1010-row gate case manifest `c9f6325eee41ebead3d516d3bfcbef3141c9dee8c7051cef1e08ad146f60e9f5` (`gates/Architecture_M6_CP3_CB215_CB216_TB192_Singularity_Arrival_Full_Gate_Case_Manifest.tsv`). Its header plus rows 1–1008 are byte-identical to `ca16b66d…4081`. It appends two GUARD rows:
- `FieldTransportAtlas.MechanicalSingularityRaysLieOnRadialEdgesAndNameTheirPortSlot`;
- `FieldAlignedCurveNetwork.MechanicalRetraceArrivalsRealizeTheRemovedPortsSeparatrix`.

DEFN-P13-A2A-PARTIAL-COTRACE-REMOVAL (2026-11-27): TB-EXEC-193 uses the 1013-row gate case manifest `b910f2a96626660f46042c34360a8062c7546f35fb1980432d038ba8f41d2fc2` (`gates/Architecture_M6_CP3_CB217_CB218_TB193_CoTrace_Deletion_Full_Gate_Case_Manifest.tsv`). Its header plus rows 1–1010 are byte-identical to `c9f6325e…e9f5`. It appends three GUARD rows:
- `FieldAlignedCurveNetwork.CandidateArrivalClassificationRequiresExactlyOnePortSlot`;
- `FieldAlignedCurveNetwork.PrescribedSphereClaimedCoTraceDeletionKeepsOneTracePerSeparatrix`;
- `FieldAlignedCurveNetwork.PrescribedSphereClaimedCoTraceDeletionRejectsInadmissibleClaims`.

TB-REV-193 (2026-11-28): accepted for the test gate only; no selector or gate bytes changed.

CB-220 / TB-EXEC-195 (2026-11-28): the 1015-row gate manifest `gates/Architecture_M6_CP3_CB220_TB195_Region_Corner_Sides_Full_Gate_Case_Manifest.tsv` (SHA-256 `34a4e86406f043739c56eec6bc104615bee05fc08960be2dc6ae4a303b43b821`) appends two GUARD rows (1014, 1015) to the 1013-row manifest.

CB-221 / TB-EXEC-196 (2026-11-28): the 1019-row gate manifest `gates/Architecture_M6_CP3_CB221_TB196_Four_Sided_Disc_Full_Gate_Case_Manifest.tsv` (SHA-256 `6c8be9c29548a346d97bcd2fb82f1b30cdc6c72f18e4da1806c02865cb29833b`) appends four GUARD rows (1016–1019) to the 1015-row manifest.

CB-222 / TB-EXEC-197 (2026-11-28): the 1023-row gate manifest `gates/Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Full_Gate_Case_Manifest.tsv` (SHA-256 `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`) appends four GUARD rows (1020–1023) to the 1019-row manifest.

CB-223 / CB-224 / TB-EXEC-198 (2026-11-28): the 1030-row gate manifest `gates/Architecture_M6_CP3_CB223_CB224_TB198_Region_Fill_Domain_Full_Gate_Case_Manifest.tsv` (SHA-256 `af860db7ef04a17ce93a3d523f2b1488c104a2f698bcf3ca04d0d0317852d4f2`) appends seven GUARD rows (1024–1030) to the 1023-row manifest.

CB-225 / CB-226 / TB-EXEC-199 (2026-11-28): the 1041-row gate manifest `gates/Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Full_Gate_Case_Manifest.tsv` (SHA-256 `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`) appends eleven GUARD rows (1031–1041) to the 1030-row manifest.

CB-228 / CB-229 / TB-EXEC-200 (2026-11-29): the 1051-row gate manifest `gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Full_Gate_Case_Manifest.tsv` (SHA-256 `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`) appends ten GUARD rows (1042–1051) to the 1041-row manifest.

CB-230 / CB-231 / TB-EXEC-201 (2026-11-29): the 1061-row gate manifest `gates/Architecture_M6_CP3_CB230_CB231_TB201_Seam_Reciprocity_Full_Gate_Case_Manifest.tsv` (SHA-256 `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`) appends ten GUARD rows (1052–1061) to the 1051-row manifest.

TB-EXEC-199R (2026-11-29, CB-227): reuses the 1041-row TSV `gates/Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Full_Gate_Case_Manifest.tsv` (SHA-256 `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`) unchanged; no selector or gate bytes change.

No selector file changed; CP2 491 is unchanged.

[TB-REV-192](Architecture_M6_CP3_TB_REV_192_Singularity_Arrival_Independent_Review_20261127.md) independently accepts the 1010-row test gate only; 1000 GUARD + 10 POSITIVE, 81 deferred, membership 1091. CP2 491 and TB191 prefix 1008 are byte-identical. No selector bytes changed; no production or checkpoint promotion.

TB-REV-194 (2026-11-28): [TB-REV-194](Architecture_M6_CP3_TB_REV_194_CoTrace_Deletion_Switch_Independent_Review_20261128.md) accepts the pinned 1013-row test gate on candidate `15252943713`, source `26eef1ce54b7b311cbf1cedf597ee0c106be52c2`, result `15255025606`. Same manifest `b910f2a96626660f46042c34360a8062c7546f35fb1980432d038ba8f41d2fc2`, CP2 prefix `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; 1003 GUARD + 10 POSITIVE, 81 deferred, 1094 members. Two incorrect diagnostic predictions adjudicated, D7 exact numeric evidence carried. No frozen selector or case manifest bytes changed; no production or checkpoint promotion.

TB-REV-195 (2026-11-28): [TB-REV-195](Architecture_M6_CP3_TB_REV_195_Region_Corner_Sides_Independent_Review_20261128.md) accepts the pinned 1015-row test gate only on candidate `15257943465`, source `e55f01b9ac86e2dc0159771a45521cb6f35049be`, result `15259492817`. Manifest `34a4e86406f043739c56eec6bc104615bee05fc08960be2dc6ae4a303b43b821`; header plus first 1013 rows exactly `b910f2a96626660f46042c34360a8062c7546f35fb1980432d038ba8f41d2fc2`; 1005 GUARD + 10 POSITIVE, 81 deferred, membership 1096. No frozen selector or case manifest bytes changed; CP2 491/491 unchanged; no production or checkpoint promotion.

TB-REV-196 (2026-11-28): [TB-REV-196](Architecture_M6_CP3_TB_REV_196_Four_Sided_Disc_Independent_Review_20261128.md) independently accepts the pinned 1019-row test gate on candidate `15263941488`, source `eb55a07a728037b3942dbe20871c37233e0364d2`, result `15265246492`. Manifest `6c8be9c29548a346d97bcd2fb82f1b30cdc6c72f18e4da1806c02865cb29833b`; prefix 1015 `34a4e86406f043739c56eec6bc104615bee05fc08960be2dc6ae4a303b43b821`; 1009 GUARD + 10 POSITIVE, 81 deferred, membership 1100. All inherited rows equal (797 exact, 218 N1). No frozen selector or gate bytes changed; CP2 491/491 unchanged. No production or checkpoint promotion.

TB-REV-197 (2026-11-28): [TB-REV-197](Architecture_M6_CP3_TB_REV_197_Four_Sided_Disc_Planar_Embedding_Independent_Review_20261128.md) independently accepts the pinned 1023-row test gate on candidate `15271934635`, source `44b6367b1a293ae367e5369798dcb002a184dda2`, result `15273792349`. Manifest `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`, prefix 1019 `6c8be9c29548a346d97bcd2fb82f1b30cdc6c72f18e4da1806c02865cb29833b`; 1013 GUARD + 10 POSITIVE, 81 deferred, membership 1104. All inherited rows equal (762 exact, 257 N1). Isolated planar embedding accepted within UC4 on a certified oriented disc. No frozen selector or gate bytes changed; CP2 491/491 unchanged. No production or checkpoint promotion.

TB-REV-198 (2026-11-28): [TB-REV-198](Architecture_M6_CP3_TB_REV_198_Region_Fill_Domain_Independent_Review_20261128.md) independently accepts the pinned 1030-row gate on candidate `15280787125`, source `69cadbe1779d94fd44d1f8a93c019ce9033416ec`, result `15281799637`. Manifest `af860db7ef04a17ce93a3d523f2b1488c104a2f698bcf3ca04d0d0317852d4f2`; prefix 1023 `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`; 1020 GUARD + 10 POSITIVE, 81 deferred, 1111 members. Inherited 791 exact, 232 N1. KK1–KK3 limit proof; no frozen selector or gate byte changed. CP2 491/491 unchanged. No production/checkpoint promotion.

TB-REV-199 (2026-11-29): [review](Architecture_M6_CP3_TB_REV_199_Region_Fill_Triangulation_Independent_Review_20261129.md) independently verifies exact 1030-row prefix and full 1041-row manifest, 1040 PASS/1 RED; row1033 non-stable test-authority error. No acceptance of the 1041-row gate. TB198 1030/1030 and CP2 491 unchanged; no frozen selector or case manifest bytes changed.

TB-REV-199R (2026-11-29): [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md) independently accepts pinned 1041/1041 on candidate `15293702950`, source `884d644f29e2f1529b7e4f8b971835921f941b1f`, result `15295435625`. Manifest `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`; exact 1030 prefix `af860db7ef04a17ce93a3d523f2b1488c104a2f698bcf3ca04d0d0317852d4f2`; 1031 GUARD + 10 POSITIVE, 81 deferred, 1122 members. No frozen selector or case manifest bytes changed. CP2 491/491 unchanged; no checkpoint or production promotion.

TB-REV-200 (2026-11-29): [TB-REV-200](Architecture_M6_CP3_TB_REV_200_Region_Composition_Independent_Review_20261129.md) independently accepts pinned 1051/1051, candidate `15299291615`, source `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d`, result `15300512488`. Manifest `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`; exact prefix `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`; 1041 GUARD + 10 POSITIVE, 81 deferred, 1132 members. No frozen bytes changed; CP2 491 unchanged; no production promotion.

TB-REV-201 (2026-11-29): [review](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md) accepts pinned 1061/1061, candidate `15307923494`, source `2077cd85bd56161ce8609513bdc88aaf5ee89a00`, result `15309579314`. Manifest `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`; 1051 prefix `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`; 1051 GUARD + 10 POSITIVE, 81 deferred, 1142 members. No frozen bytes changed or checkpoint promotion.
CB-232 / CB-233 / TB-EXEC-202 (2026-11-29): the 1072-row gate manifest `gates/Architecture_M6_CP3_CB232_CB233_TB202_Sphere_Assembly_Full_Gate_Case_Manifest.tsv` (SHA-256 `22e4078aa5f2b11007c5daaa982ca556493c53270201a639f79af869e3d785c4`) appends eleven GUARD rows (1062–1072) to the 1061-row manifest, prefix `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`. Defined by the [A4 sphere assembly DEFN](Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md); original execution invalid (duplicate identities, zero tests). Original gate retained, no semantic credit.
CB-234 / CB-235 / CB-236 / TB-EXEC-203 (2026-11-29): the 1082-row gate manifest `gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Full_Gate_Case_Manifest.tsv` (SHA-256 `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`) appends ten GUARD rows (1073–1082) to the 1072-row manifest, prefix `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7`. Defined by the [production readiness DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); 1082/1082 executed PASS; [TB-REV-203](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md) withholds expanded credit because row1080 does not reach the multiplication guard (SS1). Last accepted corrected TB202R 1072/1072; no selector byte changed.
CB-238 / CB-239 / TB-EXEC-204 (2026-11-30): the 1084-row gate manifest `gates/Architecture_M6_CP3_CB238_CB239_TB204_Sphere_Quality_Census_Full_Gate_Case_Manifest.tsv` (SHA-256 `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`) appends rows 1083–1084 to the 1082-row manifest; its header plus rows 1–1082 equal `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`. Defined by the [sphere quality census DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Quality_Census_20261130.md); executed and independently accepted by TB-REV-204 below.
CB-240 / CB-241 / TB-EXEC-205 (2026-11-30): the 1086-row gate manifest `gates/Architecture_M6_CP3_CB240_CB241_TB205_Sphere_Quality_Diagnosis_Full_Gate_Case_Manifest.tsv` (SHA-256 `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`) appends rows 1085–1086 to the 1084-row manifest; its first 1085 lines equal `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`. Defined by the [sphere quality diagnosis DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Quality_Diagnosis_20261130.md); executed and independently accepted by TB-REV-205 below.
CB-242 / TB-EXEC-206 (2026-11-30): the 1089-row gate manifest `gates/Architecture_M6_CP3_CB242_TB206_Staged_Fill_Resource_Admission_Full_Gate_Case_Manifest.tsv` (SHA-256 `d4c9f764c5b58bff8e01713a7b7a6eaa35c332f84f4c69739b847afe4803ae4d`) appends rows 1087–1089 to the 1086-row manifest; its first 1087 lines equal `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`. Membership 1170 with the 81-row deferred ledger. Defined by the [staged resource admission DEFN](Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md); executed and independently accepted by TB-REV-206 below.
CB-243 / CB-244 / TB-EXEC-207 (2026-11-30): the 1091-row gate manifest `gates/Architecture_M6_CP3_CB243_CB244_TB207_Fill_Capacity_Component_Order_Full_Gate_Case_Manifest.tsv` (SHA-256 `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`) appends rows 1090–1091 to the 1089-row manifest; its first 1089 rows are byte-identical to `d4c9f764c5b58bff8e01713a7b7a6eaa35c332f84f4c69739b847afe4803ae4d`. Membership 1172 with the 81-row deferred ledger. Defined by the [admission capacity DEFN](Architecture_M6_CP3_DEFN_P13_Admission_Capacity_Component_Order_20261130.md); not yet executed, and no gate credit before TB-REV-207.
CB-245 / CB-246 / CB-247 / TB-EXEC-208 (2026-12-01): the 1093-row gate manifest `gates/Architecture_M6_CP3_CB245_CB246_CB247_TB208_Component_Output_Equality_Full_Gate_Case_Manifest.tsv` (SHA-256 `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`) appends rows 1092–1093 to the 1091-row manifest; its first 1091 rows are byte-identical to `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`. Membership 1174 with the 81-row deferred ledger. Defined by the [component output equality DEFN](Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md); historical frozen plan; execution and independent RED disposition are recorded below. No gate credit. Correction: the line 723 statement about the certificate emission is false before CB-245 (see the DEFN record).

TB-REV-202 (2026-11-29): [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md) accepts pinned 1072/1072 only, corrected gate `gates/Architecture_M6_CP3_CB233R_TB202R_Sphere_Assembly_Full_Gate_Case_Manifest.tsv` SHA-256 `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7`; exact 1061 prefix `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`, 1062 GUARD + 10 POSITIVE, 81 deferred, 1153 members. Candidate 15320109925, source `a5f9312bd34449958a3bc7002683d94eca65e8bd`, executor `38599f5938a1469f68dfb6952c2daafb530d844d`, result 15325175434. No frozen selector byte changed, CP2 491/491 unchanged; no production or checkpoint promotion.

TB-REV-203R (2026-11-30): [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md) accepts the unchanged 1082-row gate `gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Full_Gate_Case_Manifest.tsv` SHA-256 `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`; accepted 1072-row prefix `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7`. Result 15352096042, source `a1317bb3b4158286937ef64e847a819cb9b27122`, 1081 unchanged rows equal to TB203 (566 exact, 513 N1, 2 N3), five exact receipts, row1080 non-vacuous PASS. Membership 1163, deferred81 unchanged. CP2 491/491. Isolated test gate only, no promotion.

TB-REV-204 (2026-11-30; accepted test gate only): [TB-REV-204](Architecture_M6_CP3_TB_REV_204_Sphere_Quality_Census_Independent_Review_20261130.md) independently accepts all 1084 rows for the frozen test gate only, exact gate SHA-256 `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`, 1082-row prefix `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`; candidate 15360482361, result 15364252863. 1165 members, 81 deferred. No frozen selector byte changed; CP2 491/491 unchanged. No production or checkpoint promotion.

TB-REV-205 (2026-11-30; accepted test gate only): [TB-REV-205](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md), 1086/1086, candidate 15379154439 / source `420cb6ce3fdf437eb283d64fbf6b84c4fb4f074e`, result 15386196133, manifest `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`, prefix `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`, 1167 members (81 deferred). CP2 491/491; no frozen selector byte changed, no checkpoint or production promotion.

TB-REV-206 (2026-11-30; accepted test gate only): [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md), 1089/1089, candidate 15403395363, source `d06f547500a6f2885681a3ef6c8278fb8d22cc6a`, result 15409955915; exact gate `d4c9f764c5b58bff8e01713a7b7a6eaa35c332f84f4c69739b847afe4803ae4d`, 1086-row prefix `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`; 1170 membership, 81 deferred. No selector byte changed; CP2 491/491, no product/checkpoint promotion.

TB-REV-207 (2026-12-01 UTC; accepted test gate only): [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md), 1091/1091, candidate `15439687740`, source `9883777f6a61e6457c7aa5cb0777442207d3f269`, result `15443438599`; exact gate `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`, 1089-row prefix `d4c9f764c5b58bff8e01713a7b7a6eaa35c332f84f4c69739b847afe4803ae4d`; 1172 members (81 deferred). No frozen selector bytes changed, no checkpoint promotion. UU3 remains open.

TB-REV-208 (2026-12-01 UTC; not accepted): [TB-REV-208](Architecture_M6_CP3_TB_REV_208_Component_Output_Equality_Independent_Review_20261201.md). Exact 1093-row gate SHA-256 `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`, byte-identical 1091-row prefix `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`, 1174 members (81 deferred). All tests PASS; CE4 strict equality FAIL. No selector mutation or promotion. TB-REV-207 remains accepted.

TB-REV-208R (2026-12-01 UTC; accepted immutable replay reference only): [TB-REV-208R](Architecture_M6_CP3_TB_REV_208R_Immutable_Replay_Independent_Review_20261201.md). Gate `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`; 1091-row prefix `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`; candidate 15460192167, original reference result 15462494323, replay result 15471809702, membership 1174 (81 deferred). 1093/1093 PASS, 760 exact + 333 N1-only, ten receipts equal. No retrospective CE4 credit, no selector bytes changed, no checkpoint promotion.

TB-REV-209 (2026-12-01 UTC; not accepted): [TB-REV-209](Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md). Candidate 15492822742, result 15501335286. Exact 1098-row gate `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`; byte-identical 1093-row prefix `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`; membership 1179 = 1098 gated + 81 deferred. STOP retained; no accepted selector change.

TB-REV-209R (2026-12-01 UTC; WC2 test gate only): [TB-REV-209R](Architecture_M6_CP3_TB_REV_209R_Summed_Admission_Witness_Correction_Independent_Review_20261201.md). Candidate `15507548501`, result `15512851985`, reference `15501335286` (historical STOP). Same 1098-row TSV `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`, 1093-row prefix `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`, 1091-row prefix `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`. Membership 1179 = 1098 gated + 81 deferred; 645 exact, 453 N1-only, zero additional N1/N2 or unequal. No byte-frozen selector mutation or CP3 promotion; CP2 491/491 remains accepted.

TB-REV-210 (2026-12-01 UTC; frozen test gate only): [TB-REV-210](Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md). Candidate `15537711600`, result `15541791880`, reference `15512851985`; exact TSV `09a116ae7701d84432c7a120380eb50adf8087b01851a841659b47b1d956ff76`; 1098-row prefix `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`. Membership 1183 = 1102 gated + 81 deferred. 645 exact, 457 N1-only, zero additional N1/N2 or unequal. No selector bytes changed; CP2 491/491 remains accepted; no CP3 promotion.

TB-REV-211 (2026-12-02 UTC; frozen test gate only): [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md). Candidate `15567105363`, result `15570169891`, reference `15541791880`; exact TSV `3a823d6e3369dbe900ac6996f91848788eca27a9610d5be020fd1ba70e8b0344`; unchanged 1102-row prefix `09a116ae7701d84432c7a120380eb50adf8087b01851a841659b47b1d956ff76`. Membership 1186 = 1105 gated + 81 deferred. 593 exact, 512 N1-only, zero additional N1/N2 or unequal. No selector bytes changed; CP2 491/491 remains accepted; no CP3 promotion.

TB-REV-212 (2026-12-02 UTC; frozen test gate only): [review](Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md). Candidate `15584802334`, result `15588641665`, reference `15570169891`; exact TSV `355b031c0c61f04466d670f0da84eca0481d2c3663853984218569b11519e132`; unchanged 1105-row prefix `3a823d6e3369dbe900ac6996f91848788eca27a9610d5be020fd1ba70e8b0344`. Membership 1190 = 1109 gated + 81 deferred. 593 exact, 516 N1-only, zero additional N1/N2 or unequal logs. No selector bytes changed.

TB-REV-213 (2026-12-03 UTC; **not accepted**): [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md). Candidate `15646342211`, result `15653730204`, reference `15588641665`; exact TSV `7c0c94b7c5bf594a9ede99c9be783470db2eb3201cda2fc4ce7e4a9fe7b1f96b`; unchanged 1109-row prefix `355b031c0c61f04466d670f0da84eca0481d2c3663853984218569b11519e132`. 1111 gated + 81 deferred = 1192. 1110 PASS, row 1110 RED; 641 inherited logs exact, 468 N1-only; no inherited mismatch. TB212 remains accepted; no selector bytes changed.

TB-REV-214 (2026-12-03 UTC; frozen test gate only): [TB-REV-214](Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md). Candidate `15682165220`, result `15686780617`, comparator `15653730204` (historical RED), accepted prefix reference `15588641665`. Exact TSV `606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22`; byte-identical 1109-row accepted prefix `355b031c0c61f04466d670f0da84eca0481d2c3663853984218569b11519e132`; 1111-row historical prefix `7c0c94b7c5bf594a9ede99c9be783470db2eb3201cda2fc4ce7e4a9fe7b1f96b`. Membership 1195 = 1114 gated + 81 deferred. 1105 unchanged inherited logs equal, five named-field rows and four expected logs pass. No frozen selector or TSV byte mutation, no checkpoint or production promotion.

TB-REV-215 (2026-12-03 UTC; frozen test gate only): [TB-REV-215](Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md). Candidate `15695477419`, result `15700898951`, reference `15686780617`; exact TSV `af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6`; byte-identical 1114-row prefix `606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22`. Membership 1199 = 1118 gated + 81 deferred; 783 raw exact, 331 N1/N2, four new expected comparisons; zero unequal. CP2 491/491 unchanged; no selector or TSV bytes changed.

TB-REV-216 (2026-12-03 UTC; frozen test gate only): [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md). Candidate `15711345525`, result `15724976759`, comparator `15700898951`; exact TSV `62016608a4fb98423337aa7fd863d4b4ee41e7737ceb2a0955d51b88ebc3d10f`; byte-identical 1118-row prefix `af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6`; membership 1200 = 1119 gated + 81 deferred. 793 raw exact, 325 timing-only, row 1119 receipt accepted as measurement; production rejected. CP2 491/491 unchanged; no selector/TSV bytes changed.

TB-REV-217 (2026-12-03 UTC; frozen test gate and pinned attribution only): [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md). Candidate `15749298811`, result `15758614626`, comparator `15724976759`; exact TSV `60504caa9e9e7f13ca0133f05db61cd2f6b1e81a8affa975d0e504ed34de32d4`; byte-identical 1119-row prefix `62016608a4fb98423337aa7fd863d4b4ee41e7737ceb2a0955d51b88ebc3d10f`; membership 1204 = 1123 gated + 81 deferred; 797 exact + 322 N1/N2, zero unequal; 25 derivations match, production `accepted=false`. No frozen selector/TSV mutation or checkpoint promotion. CP2 491/491 unchanged.

TB-REV-220 (2026-12-04 UTC; frozen test gate only): [TB-REV-220](Architecture_M6_CP3_TB_REV_220_Four_Sided_Disc_Balanced_Embedding_Independent_Review_20261204.md). Candidate `15806165605`, result `15811638805`, comparator `15780961441`. Exact TSV `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB218 `cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3`; identical header + 1124 rows `92ce3a178bb61960ba4e74425517d68dd97e56952ae200b29919e731e769c45a`, frozen rename row1125 and two new rows. 1208 members, 81 deferred; 1111 required inherited logs match. CP2 491/491 unchanged; no frozen selector or TSV mutation.

TB-REV-221 (2026-12-04 UTC): [TB-REV-221](Architecture_M6_CP3_TB_REV_221_Region_Pair_Intersection_Independent_Review_20261204.md). Full TSV `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`, 1134 rows, 1215 members (81 deferred); prefix `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` exactly TB220. Candidate `15827491883`, result `15834833236`. Semantic D7/C1 evidence accepted, not a clean literal gate: row 1134 silence prediction false. Last strict accepted gate TB220 1127/1127. TB221 is prospective comparison reference; no change to selector bytes.


TB-REV-231 (2026-12-06 UTC): [review](Architecture_M6_CP3_TB_REV_231_Authority_Set_Preparation_Independent_Review_20261206.md) accepts 6/6 pinned slice only; exact TSV `11cc26821fb76b6d78aac3efcf470312c72d76a6607a754d1a2590ba61a60cb1` extends TB230 slice byte-for-byte. TB220 strict 1127/1127 and CP2 491/491 unchanged; TB221 prospective only. Membership 1215; projected 1245, no registration. No selector file changed or promotion.

TB-REV-244 (2026-12-08): [scoped review](Architecture_M6_CP3_TB_REV_244_Certified_Lineage_Hash_Gate_Independent_Review_20261208.md) accepts 72/72 slice cases (62 exact TB243 prefix, ten new); TSV SHA-256 `0a8fadec4153193a04c357418cccc847e77992598187b931f51db63e6557c56b`. Package 16166438648, result 16172236637, no registered selector or full-gate change. Membership 1215; projected compiled API 1297 unregistered. CP2 491/491, TB220 1127/1127, TB221 prospective.


### 2026-12-10 — BF-1 independently accepted, unregistered focused slice

[122-row prospective manifest](gates/Architecture_M6_CP3_CB293_TB252_A5_A4_Cell_Owner_Binding_Exact_Manifest.md); [selector](gates/Architecture_M6_CP3_CB293_TB252_A5_A4_Cell_Owner_Binding_Slice_Case_Manifest.tsv); full SHA256 e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e. Exact 25,827-byte TB251 prefix117/117 SHA256 3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c. [Definition review](Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_Adversarial_Review_20261210.md) approves the unchanged prospective design only; no new execution, registration or full-gate acceptance; membership1215 unchanged.

[TB-REV-252](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-252-r1-folded-tb-rev-252-2026-12-10-utc) independently accepts the exact 122/122 immutable slice, all 117 actual TB251 normalized matches, five new PASS, 369/355/25 checksums, exact A4 owner/domain and source-authority scope. CB293 package 16354590799, TB252 run 48448343840/result 16354933901. No selector byte change, registration, activation or full gate. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; TB213 RED. BF-2a separate next definition.

### 2026-12-10 — BF-2a prospective 127-case slice, unregistered

[DEFN](Architecture_M6_CP3_DEFN_P13_A5_Wedge_Uniqueness_20261210.md); [exact manifest](gates/Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Exact_Manifest.md); [prospective selector](gates/Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Slice_Case_Manifest.tsv). 127 rows (66 API/10 completion/51 producer), 27614 bytes, SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`, Git blob `bf17808fc596c0299ce6fb7659a3819b89842fdf`. Exact first26656B/header+122 rows equal accepted TB252 SHA256 `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`; actual TAB/LF format. All122 actual inherited raw/normalized hashes are frozen in the [index](gates/Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Inherited_Log_Hashes.json), SHA256 `9e93615190dcdd58862538953ef4b6a635072fb7d672b2d310ced57e1ad67085`; five new rows unpredicted. CB294 next, then TB253 and independent REV253. No compile/runtime in DEFN, accepted-selector mutation, registration or full gate. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; production accepted=false.
