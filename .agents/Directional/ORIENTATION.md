**Current currency — TB-REV-204 (2026-11-30 UTC; closeout pending):** [TB-REV-204](Architecture_M6_CP3_TB_REV_204_Sphere_Quality_Census_Independent_Review_20261130.md): 1084/1084 independently verified for the frozen test gate only; 1082 prior rows equal (625 exact, 455 N1, 2 N3; rows 172/174); five receipt groups byte-identical; membership 1165 (81 deferred). CP2 491/491; stable 67/17/50, debt1/deferred81. No production, tier, or V5/CP3/497/D0/H4 promotion. QC1/UU2: pinned validator-scope census reports two quad hits, six non-adjacent pair hits, one opposed source normal; 11 distinct faces in regions 1 and 7. QC2: pinned in-process and face-row permutation witness passes; cross-process N3 order drift remains an open UU3 obligation before the 65D flip. UU1/HH2 staged admission remains open.

# Directional — Project Orientation

> This rewrite was expressly requested on 2026-10-16.

## 1. What the project is

Directional is a C++ directional-field library with a Python interface ([README](../../README.md)). This branch develops a **direct surface-cell quadrangulation backend**: given a source triangle mesh, tangent cross field, source features and target size, produce a deterministic, source-attached, manifold **pure-quad mesh** with independently verifiable guarantees.

The chosen architecture is **Pipeline B**: field-aligned combinatorial tracing **without global coordinate integration**. Its central ideas are:

- **Single-writer authority:** one producer owns each semantic fact; downstream stages consume immutable, typed products and never repair earlier results.
- **Exact source and topology:** field transport, incidence, region ownership and quotient identity are certified—not inferred from position, container order, a hash or an epsilon.
- **Global-before-local conformity:** choose shared-rail counts/breakpoints once, before independently constructing regional quads.
- **Typed outcomes and real evidence:** fail with an owning reason; prove the intended stage was reached using independent oracles, positive cases, mutations and invariance tests.
- **Verified disposition:** `D0 Certified` through `D4 DiagnosticOnly` describe the *eventual* independently assigned guarantees. M7 has not yet implemented the full ladder.

The objective is **production-ready Pipeline B at M8-CP3**, not merely passing internal contract tests. An optional coordinate-integration **Pipeline A** is documented but unscheduled.

## 2. Pipeline at a glance

| Stage | Owns |
|---|---|
| **Conditioning → A0** | Certified raw→conditioned correspondence; `SourceAuthoritySnapshot` with exact source support, barriers, components, sheets and typed identities. |
| **A1** | `FieldTransportAtlas`: field frames, transport, singularities and holonomy. |
| **A2a → A2a′ → A2b** | `FieldAlignedCurveNetwork` traces; `SurfaceCutGraph` cellularity; `GlobalTopologyPlan` regions with disc proofs. |
| **A3 → A4** | One `GlobalConformityPlan` for shared rails; conforming `RegionCellComplex` products per region. |
| **A5 → A6 → A7** | Explicit corner/side occurrences; only certified quotient merges; source-attached vertex geometry. |
| **A8 → A9** | Independent verification; eventual M7 verifier-assigned disposition; derived diagnostics and export. |

Each arrow denotes a checked, immutable producer-to-consumer boundary. Details and stop conditions belong to [DESIGN.md](DESIGN.md#5-normative-pipeline--pipeline-b), not this map.

## 3. Where we are

**Last formally accepted gate:** [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md). 1082/1082 independently accepted for the frozen test gate only; 1081 unchanged rows equal (566 exact, 513 N1, 2 N3), all five receipts identical, membership 1163 (81 deferred). SS1 discharged for the isolated size-only multiplication witness; HH2 production aggregate admission remains open. CP2 491/491; stable 67/17/50, debt1/deferred81. No production or checkpoint promotion. OO3 V7272/E14540/F7270, χ2, valences 3:14/4:7252/5:6 accepted for the prescribed sphere only. OO4: three intersection issue records and one non-positive source-normal dot product; no geometric validity or tier claim.

**Historical currency (2026-11-23 UTC; TB-REV-169 COMPLETE, CB-189 NEXT):** Frozen TB169 **993/993 PASS**, CP2 **491/491**, membership **1,074** (993 gated + 81 deferred), no other normalized raw difference relative to TB168. [Independent review](Architecture_M6_CP3_TB_REV_169_Region_Visit_Reader_Independent_Review_20261123.md) accepts the exact four-face count correction, not a staged plan or production mesh. CB-189's amended exact patch follows in its own compile-only turn. No CP3/497/D0/H4 promotion; stable **66/17/49**, debt **1**, deferred **81**.


**Historical M6-CP3 evidence (2026-11-20):** [TB148 independent Review](Architecture_M6_CP3_TB148_P13_Sphere_Entry_On_Sliding_Wall_Full_Gate_Independent_Review_20261120.md) re-derived 963/963 PASS, accepted 491/491, prior 962/962 MATCH. Four distinct source-edge interior sliding-wall contacts have no shared graph event. Row686 remains V18/E30/F18, χ6 vs source2, and rows669/698 still exhaust. Earlier TB147 census is 1/3 (Cylinder PASS; BunnyRandom/Vase RED), not rerun by TB148. Stable 66/17/49, debt1, deferred81; CP3/selector497/D0/row858 remain unpromoted.

**M0–M5 are complete/closed; M6 is active at CP3.** Closure means the checkpoint's frozen criteria passed, **not** that representative output is production-ready.

| Milestone | Achievement / status |
|---|---|
| **M0–M2 — complete** | Preserved baseline; M1 typed single-authority cutover (**234/234**); M2 closed stage products (**275/275**). |
| **M3 — closed** | Field-aligned tracing, typed network events, cellular cut graph and disc-region authority; required-green **365/365**. |
| **M4 — closed** | Exact global rail schedules, production cutover, conditioning and scale contracts; **430/430**. |
| **M5 — closed** | Canonical periodic/quotient identities, certificates and direct producer evidence; **449/449**. |
| **M6-CP1 — closed** | Occurrence, quotient and embedding separation; **479/479** (mechanism-only). |
| **M6-CP2 — closed** | Independent `SurfaceProductVerifier`; accepted cumulative **491/491**. |
| **M6-CP3 — active; multi-cut plan remains open** | CP2 491/491 accepted; [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md) accepts pinned 1082/1082; OO3 sphere topology only. Prior gate acceptances (TB192 through TB201) and isolated UC4, region-domain, composition and reciprocity evidence remain indexed in [CHANGELOG](../../CHANGELOG.md) and the [selector manifest](Required_Green_Selector_Manifest.md). A4 per-disc route remains unwired. Historical sphere production rejects a repeated original boundary node; V5 BunnyRandom timed out; no checkpoint promotion. |
| **M7–M8 — planned** | Verifier-assigned disposition/degradation, then production hardening. |

Stable accounting now includes the TB170 accepted-green recurrence: **67 events / 17 categories / 50 recurrences** with **one** produced-witness debt. Accepted M6 CP2 is **491/491**; CP3's 497 identities are frozen, not accepted. See the [handoff](Future_Chat_Session_Handoff.md), [RA-124 Review](M6_Consolidated_Record_Vol_C_CP3_Gate_Turns.md#architecture_m6_cp3_defn_iso_a_seam_node_representative_census_review_decision_20261021md "moved: Architecture_M6_CP3_DEFN_ISO_A_Seam_Node_Representative_Census_Review_Decision_20261021.md") and [regression tracker](Regression_Root_Cause_Tracker.md).

## 4. Fixtures and witnesses

[TB-REV-204](Architecture_M6_CP3_TB_REV_204_Sphere_Quality_Census_Independent_Review_20261130.md): QC1/UU2: pinned validator-scope census reports two quad hits, six non-adjacent pair hits, one opposed source normal; 11 distinct faces in regions 1 and 7. QC2: pinned in-process and face-row permutation witness passes; cross-process N3 order drift remains an open UU3 obligation before the 65D flip. UU1/HH2 staged admission remains open. The pinned sphere topology remains unchanged; geometric certification is not established.

[TB-REV-203](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md): 1082/1082 executed PASS; 1072 inherited equal and five receipts unchanged. SS1: row1080 refuses at checked boundary addition before the required multiplication guard; HR3/HH2 not discharged. Last accepted 1072/1072, CP2 491/491; stable 67/17/50, debt1/deferred81. No promotion. Corrective successor CB-237 and TB203R now completed; [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md) accepts the corrected gate.

**TB-REV-202:** 1072/1072 accepted for the pinned sphere test gate; 1061 inherited equal (647 exact, 410 N1, 4 N3); 1153 members (81 deferred). OO3 V7272/E14540/F7270, χ2, valences 3:14/4:7252/5:6 accepted for the prescribed sphere only. OO4: three intersection issue records and one non-positive source-normal dot product, no geometric validity or tier claim. CP2 491/491; stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md).

**TB-REV-201:** 18 reciprocal seams, 480 seam points, zero chained span arcs. Pinned sphere only; PP1 before production. [Review](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md).

**TB-REV-200:** eight certified sphere maps, 116 free vertices, 7270 quads, 7740 per-region vertices, 924 boundary vertices and 912 shared-image points. Exact positive triangle orientation; 0.000000 in regions 1/7 is display rounding. Genus refused upstream. [TB-REV-200](Architecture_M6_CP3_TB_REV_200_Region_Composition_Independent_Review_20261129.md). No production output.

**TB-REV-199R:** sphere has positive face and interior non-midpoint ordinal reach; genus_two has zero face and positive edge reach. Every scheduled ordinal resolves and passes exact carrier-specific checks (row1033); numerical per-fixture counts are not printed. Row1040: 8 built regions, 1336 triangles, 116 free interior vertices, 26 splits, zero same-side dividing edges. Negative controls retained. [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md).

**TB-REV-198:** sphere 8/294 regions/fragments, genus_two 14/244; zero-area/collinear 0; sphere slide-touching 20, genus 0. [Review](Architecture_M6_CP3_TB_REV_198_Region_Fill_Domain_Independent_Review_20261128.md).

**TB-REV-195 corner / TB-REV-196 construction / TB-REV-197 embedding witnesses:** Eight certified sphere discs; four corners per disc, all gap 1. The isolated UC4 family fills and embeds all three side-count classes in every symmetry. DD5 isolated source-region fill, triangulation and pinned sphere composition witnesses accepted; production remains open. Slivers 2/4 are equal-side quality items; genus unsupported-arc-kind is allowed. No production output. [TB-REV-197](Architecture_M6_CP3_TB_REV_197_Four_Sided_Disc_Planar_Embedding_Independent_Review_20261128.md); [TB-REV-196](Architecture_M6_CP3_TB_REV_196_Four_Sided_Disc_Independent_Review_20261128.md); [TB-REV-195](Architecture_M6_CP3_TB_REV_195_Region_Corner_Sides_Independent_Review_20261128.md).

**TB-REV-194 trace-removal witness:** 24→14 traces, V/E/F18/30/14→12/18/8, all ten arrival ports claimed without duplicate traces, 18 opposite equal-count arc pairs, all eight boundary totals even. Four wrong additive counts and the projection scope prediction adjudicated; 35 measured, exact D7 numeric re-derivation carried. Slivers 2/4 remain O52; no certified sphere. [TB-REV-194](Architecture_M6_CP3_TB_REV_194_CoTrace_Deletion_Switch_Independent_Review_20261128.md)

**TB-REV-192 arrival witness:** All ten sphere arrivals on radial edges match distinct already-traced ports, from 24 two-ray classes. The 78,276-byte inherited row858 prefix is exact; 12 predicted lines are added. Genus_two has no arrivals; mechanical ray publication and four exact D13 retraces pass. No partial co-trace removal or production reader. [TB-REV-192](Architecture_M6_CP3_TB_REV_192_Singularity_Arrival_Independent_Review_20261127.md).

**TB-REV-191 schedule witness:** 14 sphere regions, 60 occurrences, 30 paired arcs with equal positive spans and opposite directions. All region boundary counts even. Regions 5 and 10 each have three walk nodes and boundary count 72. Genus_two aggregate 14/184/92; no other arcs. The helper is not activated in production; A4D5 is unresolved. [Review](Architecture_M6_CP3_TB_REV_191_Region_Boundary_Schedule_Independent_Review_20261127.md).

**TB183/TB186T/TB188/TB189 display witness:** Preactivation row858 cut-graph stop at face `(0,1,2)`; row1005 independently proves rotated corner-keyed lookup. Activated row858 reaches completion/NotProductionReady without a reported geometric locus; the unconditional location premise was invalid. TB188 preserves the 69,196-byte prefix and reports `BoundaryParityRepair:InvalidReplacementBoundary:repeated-boundary-node;AlternativeRepairBudgetExhausted;attempted=106;budget=106`. The parity dual excludes same-cell twins, and split nodes are fresh, so the repeated node is an original input node. TB189 identifies cell164, non-disk bridge excursion, repeated node35 and 24 singularity-support bridge pairs. NotApplicable is confirmed; the A4 region-level decline predicate remains unmeasured. Row971 verifies 10 slide identities, 14 clipped occurrences and 18 exact ray receipts. [Review](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb191-folded-tbrev189). V5 Cylinder passes (288 quads, strict=0); Vase remains RED; BunnyRandom exceeds 600 s, both required contact receipts present but no terminal result.

**TB182 independent staged witness:** Row979 built 14-region plan (V18/E30/F14, Euler 2, 192/192 established owners); P1 supported, row1004 corner-granular guard PASS. No production activation or later pipeline stop measured. [TB-REV-182 review](Architecture_M6_CP3_TB_REV_182_Region_Corner_Singularity_Reach_Independent_Review_20261125.md).

**TB181 independent witness (unchanged from TB180):** The four reciprocal pairs (0/3, 2/8, 4/11, 7/9) remain selected: eight traces, twelve ports owned once, row652 two region certificates, graph/source Euler 2. Row786 now validates both partition labels and rejects six corruptions at their specified invariants. Both terminal faces are certifier-only TerminalSlits, not plan-subject members. All seven controls pass. J6 contact termination remains unexercised; isolated row1002 proof retained. [Review](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-181-folded-records--2026-11-24-utc).

**TB173 independent oracle review:** source-edge positive-length overlap helper has meaningful positive and negative cases (2/2 new cases PASS) but no production A2a call; seven mechanical RED persist. The four lens digons remain co-traced zero-area orbits. This is a historical statement; D13=A was resolved from DESIGN before TB174. [Review](Architecture_M6_CP3_TB_REV_173_Shared_Edge_Oracle_Independent_Review_20261123.md).


**TB172 independent/adversarial visit-region receipt:** All four disputed lens orbits have reversed matching opening-piece source-edge labels and opposite-face swaps. Visits can contain a trailing second piece that is not printed. No full-path match, exact edge interval or region area is proved; five nonallowed source-line shifts remain. [review](Architecture_M6_CP3_TB_REV_172_Along_Edge_Visit_Region_Receipt_Independent_Review_20261123.md).

**Historical TB171 independent gate witness:** New along-edge guard row994 PASS, but seven mechanical controls still RED and row652 stops at `RegionElectedCutComponentEmpty` after a draft has no source-face owner. Row979 staged-only; [review](Architecture_M6_CP3_TB_REV_171_Along_Edge_Face_Piece_Independent_Review_20261123.md).

**Historical TB170 independently reviewed mechanical regression and sphere-stage witness (controls recovered by TB180):** Seven former PASS controls failed from the new source-face partition path, first mechanical face `(1,4,139)`; internal `FaceCutPartitionReason` remains hidden. Row979 has later staged `RegionContainsInteriorSingularity` at vertex 8, not a plan. No accepted production output; [TB-REV-170](Architecture_M6_CP3_TB_REV_170_Corner_Visit_Reader_Independent_Review_20261123.md).

**TB169 region-reader witness (independently reviewed):** Four row-979 face receipts show 4 chords, 5 expected fragments, 5 owner orbits, zero deficit, with all other 993 records equal to TB168 under N1–N3. Staged `SourceFaceCarriesMultipleTraceCuts` remains. [TB-REV-169](Architecture_M6_CP3_TB_REV_169_Region_Visit_Reader_Independent_Review_20261123.md).

**TB168 adapter witness:** Four isolated `ArcFaceVisits` tests PASS under 993-row gate; existing 989 TB167 raw logs match N1–N3. The helper remains unwired and does not establish sphere output. [Independent review](Architecture_M6_CP3_TB_REV_168_Independent_Review_20261123.md).

**TB166 singularity-port witness (independent TB-REV-166):** Row979 contains 24 departing port records on eight singular nodes. Every `outgoing` carrier is opposite the source vertex, so `SurfaceCellTracing` creates no radial `edgePortCarrier` for any of them; each also prints `slide=-`. The ten incoming singular arrivals all report `terminalSingularity=1` and have slide carriers distinct from the outgoing first carriers at their nodes. K5's particular edge-supported co-trace is absent in this witness; other crossings or reader errors are not excluded. Face `6-8-9` still has five recorded visits (FE/E/F/F/FE); its staged plan is not yet constructible. [TB-REV-166](Architecture_M6_CP3_TB_REV_166_Staged_Multi_Cut_Face_Receipt_Independent_Review_20261122.md).

**Historical TB143 witnesses:** see [CHANGELOG](../../CHANGELOG.md) and the TB143 record.

**TB148 sphere witness (independently reviewed):** Row963 observes four distinct committed source-edge slide-interior contacts (17:8/0:6, 20:8/1:6, 5:8/21:6, 8:8/22:6), exact parameter and strict open-interval support, all `sharedEvents=0`. Row686 remains V18/E30/F18, χ6 vs sourceχ2. This is not a verified topology repair and the existing face-chord cut-position type cannot encode slide interiors. [TB148 Review](Architecture_M6_CP3_TB148_P13_Sphere_Entry_On_Sliding_Wall_Full_Gate_Independent_Review_20261120.md). TB147 previous two reciprocal end nodes and its three-case census are unchanged; row858 is unpromoted.

**Historical TB146 sphere witness:** 66→0 duplicate crossing diagnostics; two exact pending/pending pairs 4/6 on (0,2), 15/19 on (25,27), same parameter `574181338608147/4503599627370496`, unchanged pre-switch receipts. Four anonymous strict index failures and no final trace census. Row648 still verifies no plan. Row858 now passes its face-locus display assertion; exact face and code are not printed there. Rows669/698 show `CutSearchExhaustedBeforeCellularity`, not graph publication. No new Cylinder, BunnyRandom or Vase measurements. [TB146 Review](Architecture_M6_CP3_TB146_P13_Transverse_Entry_Mutual_Stop_Full_Gate_Independent_Review_20261119.md).

**TB163 independent owner witness:** [TB-REV-163 independent review](Architecture_M6_CP3_TB_REV_163_Staged_Uncut_Owner_Census_Receipt_Independent_Review_20261122.md) verifies 2 eight-face uncut components, 16 boundaries with `barrier=0 oppositeTraceCut=1 sideOwner=1`, zero interior arcs, transits and seeds. All 30 arc records present; uniqueness remains unproved. No R-a/H5 selection.

**TB162 independently reviewed owner witness:** Row979 shows 192 source faces, 176 established and 16 unavailable owners; two eight-face uncut components have zero seeds and no conflicts. [Review](Architecture_M6_CP3_TB_REV_162_Staged_Plan_Owner_Evidence_Receipt_Independent_Review_20261122.md). No direct sphere result is accepted.

**TB161 independently reviewed witness:** Row979 has 41 receipts: staged graph V18/E30/F14 χ2, 24 trace ends, 14 slide pieces; plan fails `UncutFaceComponentOrbitSeedNotUnique` on face 2-5-12. This does not prove two owners or a valid production plan; [Review](Architecture_M6_CP3_TB_REV_161_Staged_Slide_Entry_Stop_Downstream_Receipt_Independent_Review_20261122.md).

**TB160 reviewed witness:** Row978 reports four exact Later moving stops, 24 traces, 56 events, eight carrier-end IDs, ten slide segments and `cutGraph=built`. `SurfaceCutGraph::make` success requires `proves_embedded_cellularity` (χ, components, disc faces), so the staged cut graph is certified; source-face cellularity, plan and output are unmeasured. [Independent review](Architecture_M6_CP3_TB_REV_160_Staged_Slide_Entry_Stop_Full_Gate_Independent_Review_20261122.md); [adversarial](Architecture_M6_CP3_TB_REV_160_Adversarial_Review_20261122.md).

**TB159 independently reviewed witness:** The 564 gate slide-entry receipts show strict interior, Later, and stop-record constructibility on four sphere contact pairs. BunnyRandom adds three swapped-role receipts and has six total records against pending walls (three each for `26:1->99:0` and `142:2->87:0`). No producer stop event was published; pending-wall survival and V3b full reach remain unproved. [TB-REV-159](Architecture_M6_CP3_TB159_P13_Slide_Entry_Stop_Predicate_Full_Gate_Independent_Review_20261122.md).

**TB156 reviewed witness:** Row858 original source-face assertion is PASS; row972 confirms ten slide carriers, all classified and none selected, but ends in cut-search exhaustion. Row686 χ6 versus sourceχ2 and four unowned contacts remain unresolved. This does not prove direct sphere production.

**A3 exactness and the API display witness:** A3 branch topology (face gauge, barycentric derivatives, port order) is exact on the stored doubles (RA-180/RA-181); FMA and FMA-free builds agree byte for byte. Row 858 (`apicensus:19`) retains the +½-singularity vertex stop (RA-182) but its distinct sphere cut-graph face assertion is a historical RED at :155 in TB131/TB132 through TB145; TB146 passes that assertion without promotion. Row952 PASS with the corrected exact witness and retained assertions. Exact directions widen A4 trace parameters (O15c; e.g. sphere_prescribed 1,531 of 4,096 bits, fail-closed), and P13 measures them.

The **ten-case representative direct matrix** is defined by [tests/TESTING_STRATEGY.md §4](../../tests/TESTING_STRATEGY.md#4-mandatory-committed-direct-matrix), using [benchmarks/fixtures/milestone-g/](../../benchmarks/fixtures/milestone-g/) and the [fixture matrix manifest](../../benchmarks/fixtures/milestone_g_manifest.json).

| Representative fixture | Intended coverage |
|---|---|
| `plane`, `cylinder` | Basic open/bounded surfaces and boundary topology. |
| `multi_face_seam` | Cross-face seam and field-transport behavior. |
| `close_sheets` | Near-coincident but distinct source sheets. |
| `torus` | Closed, periodic and noncontractible topology. |
| `thin_bent_tube` | Curvature, thinness and approximation stress. |
| `sphere_prescribed` | Prescribed field, singularities and closed-surface tracing. |
| `mechanical_feature` | Hard-feature and trace/rail preservation. |
| `bunny_1k_random` (Bunny) | Representative mesh with generated smooth field. |
| `vase` | Representative mesh with generated smooth field. |

**Other focused witness:** `genus_two` tests higher-genus behavior but is **not an eleventh case** in the mandatory ten-case direct matrix. Synthetic test-local witnesses prove narrow contracts; they cannot substitute for pipeline-produced representative evidence.

Fixture generation, provenance, licenses and checksums are recorded in [generate_milestone_g_fixtures.py](../../benchmarks/fixtures/generate_milestone_g_fixtures.py) and [asset-manifest.json](../../benchmarks/fixtures/milestone-g/asset-manifest.json). The matrix also contains legacy-backend comparisons; **strict direct** testing selects `SurfaceCells`, `SurfaceCellFallbackPolicy::Fail`, with source-grid recovery disabled. **A present fixture or focused green gate does not establish D0 acceptance across the full matrix.**

## 5. Document layout — choose by question

| Need | Read |
|---|---|
| Product/algorithm/contract | [DESIGN.md](DESIGN.md) (normative); [README.md](../../README.md) for build/public API. |
| Achievements and future milestone/checkpoint scope | [ROADMAP.md](ROADMAP.md); [M1](M1_Closure_Record.md), [M2](M2_Closure_Record.md), [M3](M3_Closure_Record.md), [M4](M4_Closure_Record.md), [M5](M5_Closure_Record.md) milestone closure records for accepted evidence and preserved historical definitions. |
| Current work, evidence and authorization | [Future_Chat_Session_Handoff.md](Future_Chat_Session_Handoff.md); [Architecture_M6_Frozen_Definitions.md](Architecture_M6_Frozen_Definitions.md) and current review/turn plan. Root [STATUS](../../STATUS) is only a lifecycle beacon. |
| Folder layout | `RETENTION_POLICY.md` § `.agents/Directional` layout: documents, the current review record and next-turn patches at the top level; current gate inputs (case manifests, census manifest, deferred ledger) in [`gates/`](gates/); selectors in `selectors/`, scripts in `tools/`, fixed-path tool inputs in [`tools/data/`](tools/data/), cited historical evidence data (byte-pinned TSVs) in [`evidence/`](evidence/). |
| Byte-frozen selectors | [`selectors/`](selectors/) holds all 54 selector files (numbered, M1 full, M6 focused, routing receipts). [Required_Green_Selector_Manifest.md](Required_Green_Selector_Manifest.md) indexes them; policy is in `RETENTION_POLICY.md` § Selector files. |
| Tasks, blocked issues, regression classification | Root [TODO.md](../../TODO.md), [Regression_Root_Cause_Tracker.md](Regression_Root_Cause_Tracker.md). |
| Change history and reusable lessons | [CHANGELOG.md](../../CHANGELOG.md), [LESSONS.md](LESSONS.md). |
| A former `Architecture_M6*` record | Folded per-turn files: [M6 folded document index](M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete) (role, verdict, retained home, `git show` recovery). Review, definition and audit records: the [M6 moved-record map](M6_Consolidated_Record.md#m6-moved-record-map-2026-11-09). Each record is kept verbatim in one of five volumes: [A](M6_Consolidated_Record_Vol_A_Definitions_CP1_CP2.md) definitions/CP1/CP2, [B](M6_Consolidated_Record_Vol_B_CP3_R_Series.md) CP3 R-series, [C](M6_Consolidated_Record_Vol_C_CP3_Gate_Turns.md) CP3 gate turns, [D1](M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md) and [D2](M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md) P13. 23 `Architecture_M*` files remain standalone: frozen definitions, current authority, next-turn patches and data files. |
| Tests and execution rules | [TESTING_STRATEGY.md](../../tests/TESTING_STRATEGY.md), [REVIEW_TURN_POLICY.md](REVIEW_TURN_POLICY.md), [GMP_COMPILE_POLICY.md](GMP_COMPILE_POLICY.md), [GitHub_Workflow_Policy.md](GitHub_Workflow_Policy.md) (ChatGPT Web), [RETENTION_POLICY.md](RETENTION_POLICY.md), [CLEAN_UP_POLICY.md](CLEAN_UP_POLICY.md). |

**Repository map:** `include/directional/` contracts/types; `src/geometry/` geometry and topology; `src/pipeline/` producer wiring; `tests/` tests and independent oracles; `benchmarks/fixtures/` datasets; `.agents/Directional/` architecture/policies/status/evidence; `.github/workflows/` remote execution.

## 6. Development and evidence cadence

| Turn | Responsibility and boundary |
|---|---|
| **DEFN / Plan** | Freeze scoped semantics, admissible witnesses, acceptance and owner; **no** compile/runtime. |
| **CB — Code + Build** | Implement authorized changes and compile/package exact source; mandatory **GMP and GMPXX** linkage. Compile success is not runtime acceptance. |
| **TB — Test + Benchmark** | Fresh tests against immutable package with exact selector; **no** rebuild, repair, semantic mutation or invented discovery. Publish PASS **and RED** evidence. |
| **REV — independent Review** | Re-open primary evidence, re-derive decisive facts, test non-vacuity, accept/reject promotion and assign unresolved obligations. Same agent is permitted; independence is of **evidence**, not personnel. |

The separation is deliberate: accepted selector continuity and frozen invariants are not negotiable fixes for a RED; diagnostics are not acceptance; representative production claims require production-path witnesses. See the [review policy](REVIEW_TURN_POLICY.md), [testing strategy](../../tests/TESTING_STRATEGY.md) and [workflow policy](GitHub_Workflow_Policy.md) for actual requirements, repository operation, artifact transport and mailbox behavior.

## 7. Open problems

**Current priority:** finish `M6-CP3-TB-REV-204` closeout. Complete TB-REV-204 durable closeout (boundary audit and repository verification); then owner Certified-vs-D1 decision; optional quality-mechanism DEFN only if required (RR3); then DEFN 65D (UU1/HH2 staged admission and `embeds`, 27-row timing; option-off then flip), O53/HH1, GG3, Vase, O50, O41/switch. No successor work before review closeout.
- [TB-REV-192 adv.](Architecture_M6_CP3_TB_REV_192_Adversarial_Review_20261127.md): removal is plain deletion on the sphere (A0 recommended); CB-217 classifier hardening, CB-218 removal and TB-EXEC-193 are complete. CB-219 compiled the activation; TB-REV-194 accepted the pinned O51 trace-removal witness and corrected the prediction premises.
- Corners and the isolated UC4 construction are accepted on their pinned contracts. DD5 isolated source fill-domain and triangulation accepted; pinned region composition accepted; isolated reciprocal 65B accepted for pinned sphere; PP1 pinned guards accepted; exact span authority and GG3 chained spans remain carried before wiring. O52 slivers 2/4 are quality only. HH1 per-input domain oracle; HH2 checked arithmetic/resource bound before any unbounded or production caller.
- The TB196 1019-row test gate is independently accepted; exact D7 numerical evidence remains open as a nonblocking independent oracle, not a production claim.
- **Successor prerequisite:** owner Certified-vs-D1 decision after TB-REV-204 closeout. No tier or implementation successor authorized here.
- **Unresolved O53 (non-stable, TB-REV-196 adv. II1):** the four-sided domain is incomplete; 2200 of 2700 tuples are undecided, 256 fillable beyond UC4, 244 impossible. Domain completion is step 6; HH1/HH2 carried.
- B1 stays held. The source-region producers and the veto stay until 65D.


Historical CB-191/193/194 priorities and their exact receipts remain in [CHANGELOG](../../CHANGELOG.md) and the [regression tracker](Regression_Root_Cause_Tracker.md).

- **Other open product work:** Vase completion remains RED (P13); A4 must consume the correct A3 plan per A2b disc. O42/O43 remain open; O44/C1 closed. The C4/CB145 branch is parked. D11=A, D12=A, D10 deferred, D6 pending. The production rail schedule remains per-arc (`chainRimSchedules=false`); do not activate the chain switch without its frozen preconditions and independent evidence.
- **Other obligations and parked work:** source topology/fixture limitations (including genus>0), platform portability, witness debt, deferred identities, chain/fan/rim ownership, diagnostics, verification and production-quality gates remain governed by their precise dispositions in [regression tracker](Regression_Root_Cause_Tracker.md), [TODO](../../TODO.md), [DESIGN.md](DESIGN.md) and the retained normative definitions. Do not treat a historical next-turn label as current authorization or infer that a condensed entry is closed.
- **M6-CP3 and later:** achieve the required representative direct matrix and independently verify all acceptance criteria before promotion. The D0 ladder and production hardening remain later milestones. See [ROADMAP.md](ROADMAP.md).

TB-REV-167 S6 (carried to CB-190): terminal-vertex edge-side diagnostics require a direct two-orientation witness. Diagnostic-only; no new stable regression.

## 8. Recurring defect patterns
- **TB-REV-204:** raw diagnostic order can differ across processes although a fixed-input in-process test passes. Keep semantic identity separate from diagnostic emission order; UU3 remains open before the 65D flip. No new stable event.
- **TB-REV-203R:** SS1 discharged at the isolated size-only unit; HH2 production aggregate admission remains open; timing non-stable, cause unknown; OO4/RR3 census measured and independently verified in TB-REV-204; owner Certified-vs-D1 question remains; O53/HH1 and GG3 carried.
- **TB-REV-201:** NN3a frozen refusal discharged, NN4a explicit charged loops accepted; PP1 shows cardinality is not an independent completeness oracle. HH2 remains. See §7.
- **TB-REV-199R adv. (NN1–NN5):** composition is certified in the plane (map φ, CB-228) and by exact vertex conformity (CB-229); no surface-cell orientation check; sphere only; explicit work budgets (NN4). Carried: O53, HH1, HH2, JJ4, II5, GG3, O50, O52.

- **TB-REV-199R:** MM1–MM2 discharged for the pinned witness; MM3 triangulation premise accepted for the eight sphere regions. Actual boundary map and exact solve accepted for the pinned sphere by TB-REV-200. Composition sphere-only (MM4); O53, HH1, HH2, LL4 and JJ4 carried.

- **TB199-KK2:** test reach is fixture-dependent; zero reached carrier ordinals is not a coordinate mismatch. Verify independent carrier coverage before asserting non-vacuity. Corrected witness accepted by TB-REV-199R; no stable event.

- **Unresolved (TB-REV-197 adv.):** HH1 per-input oracle (not discharged by row 1020); O53; the JJ2 side-assignment premise (typed refusal); the JJ5 per-face coverage oracle; the JJ4 per-region budget. All carried to the fill-domain and completion DEFNs.

- **Verifier premise (2026-11-28):** TB-REV-197 requires certified disc topology. HH1 stays open: the runtime embedding test uses the same producer as its oracle. Existing premise lessons apply.

- **Predict the actual producer, not a simplified proxy (2026-11-28).** D7 rounding and global parity are not additive; a plan-region receipt is not fallback output. An unchanged test result does not make an incorrect prediction true. [TB-REV-194](Architecture_M6_CP3_TB_REV_194_CoTrace_Deletion_Switch_Independent_Review_20261128.md) carries the missing exact numeric evidence; existing premise/prediction lessons apply.

- **Measure what the receipt already fixes (2026-11-27).** TB-REV-191 froze a corner measurement whose answer its own 16 lines already gave: a Poincaré–Hopf surplus of 10 arcs at singular nodes. Compute degrees, Euler's formula and the surplus first (LESSONS §4, TB-REV-191 adv.).
- **Plan before producer domain, re-asked (2026-11-27).** RA-213 and RA-214 had already set A4's unit as the A2b disc. TB-REV-188 adv. and TB-REV-189 re-proposed a per-source-region decline receipt anyway; it is now withdrawn. Search the record before freezing a receipt (LESSONS 531).

- TB189: global producer flags are not per-region attempt evidence. Source-topology region identity is not certified plan-region identity. BB3 disk prediction failed; singularity-support exclusion is independently located. Existing production-witness and partition-structure lessons apply.

**TB-REV-188:** an incidence audit that permits bridge/cut-cell and multi-cycle boundaries does not establish the simple boundary that parity subdivision audits after rebuilding. A fresh split node cannot repeat within a cell because same-cell twins are excluded. The original node repeats; do not attribute that to the split count or increase the alternative budget. The existing producer-audit and bounded cost-investigation lessons apply. V5 timeout hides its terminal geometry verdict; no stable event. [Review](Architecture_M6_CP3_TB_REV_188_Completion_Receipt_Activated_Full_Gate_Independent_Review_20261127.md).

**TB-REV-186 A1:** A test must distinguish source slide identity from clipped arc occurrence. Four exact wall contacts split slides; the previous piece-count and vertex-only ray premises no longer describe the contract. Retain exact coverage and both interior ray orientations, not just a larger count. Existing premise-test pattern; no stable event. [Review](Architecture_M6_CP3_TB_REV_186_P13_Activated_Sphere_Full_Gate_Independent_Review_20261126.md).

**TB-REV-186T X2:** An unconditional geometric diagnostic premise became false when the sphere reached a stage-wide completion rejection. A display is not authority to invent source geometry; require the actual source metadata and independent positive/negative controls. This is the existing premise-test pattern, not a new stable event. [Review](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb_rev_186t_activated_sphere_termination_independent_review_20261126md).

**TB-REV-182 A1:** A previously positive diagnostic with a negative production control is itself a premise row when the diagnostic behavior becomes production default. Preserve the explicit negative control; do not silently omit the test from the activation scope. Existing non-vacuity and premise rules apply. [TB-REV-182 review](Architecture_M6_CP3_TB_REV_182_Region_Corner_Singularity_Reach_Independent_Review_20261125.md).

**TB181 review:** one exact region-fragment corner owner must serve both certification and singularity reach. A whole-face membership proxy is not authoritative for a cut fragment. The same-reader correction is frozen; row979 remains unclassified. [Review](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb_rev_181_region_corner_ownership_independent_review_20261124md).

**TB179 review:** Producer selection now passes six mechanical controls. A valid strict superset census need not contain a crossed face in the plan subject; test actual membership separately instead of forcing partition equality. The isolated contact remap guard does not prove a production contact witness. Existing membership and non-vacuity rules apply. [Review](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-180-folded-records--2026-11-24-utc).

**TB176 confirms the unwired-helper evidence pattern:** Row1001 proves the isolated ordered-retrace negative; TB175 and TB176 both repeat the seven production RED. Same existing regression, not a new stable event.

**Historical TB175 repeats the unwired-helper evidence pattern:** isolated retraced-trace selector cases pass but the direct A2a network still retains the same seven mechanical RED. This is not a new stable event. A path with duplicate edge visits requires separate proof before the later production selection.


**TB174 confirmation of TB173 non-vacuity pattern:** new pure shared-edge oracle tests independently discriminate positive overlap from point-only contact but are not called by the A2a producer. Helper success does not validate network construction; the same seven mechanical failures persist. This is the same accepted-green recurrence, not a new stable event.


**TB172 continuation of the same regression:** Four orbit-pairs share opening-piece edge IDs but not yet proved complete visit geometry or exact intervals; a descriptive edge label cannot establish topological co-tracing. Five assertion line-location drift changes are not part of the receipt allowance. [review](Architecture_M6_CP3_TB_REV_172_Along_Edge_Visit_Region_Receipt_Independent_Review_20261123.md).

**Historical TB171 continuation of TB170 regression:** A local along-edge classifier PASS is not a global face-to-region ownership proof. First mechanical `RegionElectedCutComponentEmpty` names an empty draft, not its cause; retain rejected 21 off-row transcripts and 300 lost records as the full gate boundary. Same stable recurrence, no new event. See [review](Architecture_M6_CP3_TB_REV_171_Along_Edge_Face_Piece_Independent_Review_20261123.md).

**TB170 recurrence (closed at the control boundary by [TB-REV-180](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-181-folded-records--2026-11-24-utc)):** A shared exact face-cut reader exposed seven accepted-green mechanical failures. Exact reciprocal retrace selection restored six; the last RED was an invalid test-local cross-partition intersection premise. The corrected membership oracle retains typed reasons and six specific negative checks. Historical counts remain unchanged; no inference of general production success.

TB-REV-167 S7 (carried to CB-190): exact clipped-arc diagnostics must not replay whole original segments. This is diagnostic conformity, not current stage ownership.



TB-REV-167 S5 (withdrawn, not a live STOP): face-interior split nodes do not invalidate the sound k+1 upper bound; the proposed equality/deficit rejection was withdrawn in adversarial P4.

TB-REV-167 follow-up: repair all semantic readers of a clipped arc together. Correcting the corner reader alone leaves `build_regions` to count full segments and give face fragments inconsistent ownership. Its local chord diagnostics also use original segment endpoints, which may not match the published clipped arc. An error field must identify a causal arc, not the first arc stored for that face. A partial source review patch removes those unsupported error-arc fields, but it does not repair the two-reader count contract and has not been compiled. These findings apply existing source-authority and non-vacuity lessons; neither is a measured stable regression.

TB-REV-167 continuation: a reader that assumes every source-piece segment begins in a face rejects a valid edge-only slide piece. Inspect exact per-segment canonical carriers before assigning a face cut; do not infer source binding from topology. This is a candidate review finding, not a new stable regression.

TB-REV-167: synthetic helper PASS results do not exercise the production reader. Require independent source-path and downstream certificate checks before connecting the helper. This is an application of existing non-vacuity and single-writer lessons, not a new stable regression.

TB-REV-166: an opposite-edge face departure must not be confused with an edge-supported singular port. `FieldTransportAtlas` attaches edge ports to radial edges containing the source vertex and `SurfaceCellTracing` sets `edgePortCarrier` only for these attachments. All 24 TB166 departures exclude the source vertex, so the K5 edge-port co-trace does not occur; a later matching radial-edge arrival must still cause A2a STOP. This applies existing source-authority/identity and non-vacuity lessons, not a new generalized rule.

TB163: an owner-map presence flag is not a uniqueness certificate. For every boundary, `sideOwner=1` records a nonempty map, not exactly one admissible orbit. Demand oriented source-entity incidence and explicit owner cardinality before deriving missing face ownership. This is an instance of the existing source-authority / non-vacuity rule; no new generalized lesson.

TB161: an error called `OrbitSeedNotUnique` is not evidence of multiple owners. The same consistency guard rejects absent, unestablished, trace-crossed or multi-orbit face evidence. Embedded graph χ2 and the first reported face key do not identify the failing owner; require exact component evidence before a repair. This is an instance of the existing single-writer and evidence/causality rules, not a new generalized lesson.

The full reusable rules are in [LESSONS.md](LESSONS.md). Key patterns: one semantic owner per fact; exact certified source identity rather than coordinate equality; preserve frozen byte identities; distinguish invalid stimulus from product failure; negative controls must reach the rejecting predicate; no inherited PASS claim implies production acceptance. RA-245 typed-ID extent; RA-102.1 assertion relocation; RA-250 actual GMP conversion and guard producer proof. TB129 repeats RA-250: trace diagnostic replay and shared fixture callers before freezing receipt scope/count; count distinct semantic identities, not log lines. TB131/TB143: compare full diagnostic records and pointer-object presentation only under prospective explicit rules; a joined-record presentation difference cannot be normalized retroactively; do not treat a forensic explanation as a frozen gate pass. TB133 distinguishes transverse edge endpoints from co-directional overlaps. The latter cannot be cured by merging two contact IDs. Establish producer incidence before changing the consumer. TB134: first equal face entry is not necessarily first overlap; include earlier edge-slide pieces and compare source-authoritative arrival bounds. TB135 confirms RA-256: retain the slide start and verify a predicted scaling ratio before defining ownership. TB140-REV: changing the path representation without its piece-sensitive certifiers violates existing ownership and mandatory validation; list all semantic consumers before freezing a switch (existing LESSONS rules). Prior evidence and detailed causes remain in their owning records and the [historical navigation preimage](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#orientationmd). TB159 initially exposed the T5 pending-wall lifetime question; TB-REV-159 U2 closed it by ordered-arrival reasoning plus fail-closed consumer segment checks, and TB160 supplies the staged committed-wall witness. Do not treat the superseded warning as an open stop. TB148: an edge-slide interior cannot be substituted into a face-chord cut position; keep the piece-aware position and producer switch separate. TB147: avoid inferring unique missing graph nodes from Euler excess alone, and do not transfer BunnyRandom different-face contacts to the sphere; canonicalize source chart aliases before counting contacts ([TB147 Review](Architecture_M6_CP3_TB147_P13_Mutual_Carrier_End_Oracle_Full_Gate_Independent_Review_20261120.md)). TB146: a representation change can invalidate an unconditional test premise even when its accepted identity remains frozen. Preserve every unrelated assertion, require a falsifiable independent oracle for the exact new case, and keep a RED until runtime proves it ([TB146 Review](Architecture_M6_CP3_TB146_P13_Transverse_Entry_Mutual_Stop_Full_Gate_Independent_Review_20261119.md)).

## 9. Code entry points

| Subject | Source |
|---|---|
| Pipeline and product wiring | [`src/pipeline/RemeshPipeline.cpp`](../../src/pipeline/RemeshPipeline.cpp) |
| Field tracing, rails, contacts and transport | [`src/geometry/SurfaceCellTracing.cpp`](../../src/geometry/SurfaceCellTracing.cpp) |
| Cut graph and region topology | [`SurfaceCutGraph.cpp`](../../src/geometry/SurfaceCutGraph.cpp), [`GlobalTopologyPlan.cpp`](../../src/geometry/GlobalTopologyPlan.cpp) |
| Geometry/network and pipeline tests | [`FieldAlignedCurveNetworkTests.cpp`](../../tests/FieldAlignedCurveNetworkTests.cpp), [`SurfaceCellsPhase10Tests.cpp`](../../tests/SurfaceCellsPhase10Tests.cpp), [`SurfaceCellPipelinePhase20Tests.cpp`](../../tests/SurfaceCellPipelinePhase20Tests.cpp) |
| Field-aligned network and SurfaceCells diagnostics display (GUI sections 6–7) | [`SourceRegionDisplay.cpp`](../../src/visualization/SourceRegionDisplay.cpp), [`FieldAlignedNetworkPolylines.cpp`](../../src/visualization/FieldAlignedNetworkPolylines.cpp), [`src/gui/Main.cpp`](../../src/gui/Main.cpp) |
| Field streamlines (GUI section 8) | [`FieldStreamlines.cpp`](../../src/visualization/FieldStreamlines.cpp), [`Streamlines.cpp`](../../src/geometry/Streamlines.cpp) |
| Cut graph and disc regions (GUI section 9) | [`CutGraphDisplay.cpp`](../../src/visualization/CutGraphDisplay.cpp) |
| Target size and feature heatmaps (GUI section 10) | [`TargetSizeDisplay.cpp`](../../src/visualization/TargetSizeDisplay.cpp) |
| Review helper conventions | [`.agents/Directional/tools/README.md`](tools/README.md) |

## 10. Outlook and upkeep

**Path forward:** finish M6-CP3 direct-production acceptance → **M7** verifier-owned disposition and strictly labeled degradation → **M8** module boundaries, scale/quality/resource calibration, packaging and production-ready D0 matrix. Future schedules and selector counts remain **unfrozen**; [ROADMAP.md](ROADMAP.md) owns future checkpoint descriptions.

### DURABLE — DO NOT DELETE, AND UPDATE AT EVERY REVIEW TURN

This landing page must remain easy to scan. Per [REVIEW_TURN_POLICY.md §3.1](REVIEW_TURN_POLICY.md#31-orientationmd--update-before-closing-without-exception), every Review updates the **currency line**, **§3** accepted state/selector/accounting, **§4** when witnesses change, **§7** prioritized open problems (remove resolved/stale claims), and **§8** for genuinely new patterns. Review also performs the required consolidation under [CLEAN_UP_POLICY.md](CLEAN_UP_POLICY.md).

**Never append** per-turn headers, repeated status copies, artifact IDs, detailed diagnostics, regression histories, full test ledgers, or frozen definitions. Update summaries **in place**, linking to the correct owner document. Only substantive changes in the project, fixture matrix or document navigation merit more material here.
