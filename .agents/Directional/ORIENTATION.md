**Current currency — TB-REV-236 (2026-12-07 UTC; no promotion):** [review](Architecture_M6_CP3_TB_REV_236_Chain_Vertex_Lineage_Producer_Independent_Review_20261207.md); `M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-PRODUCER` next; see §3 and §7.

**Latest execution:** [TB236 slice](Architecture_M6_CP3_TB236_Chain_Vertex_Lineage_Producer_Slice_Execution_Report_20261207.md), result `16017406458`.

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

[TB-REV-236](Architecture_M6_CP3_TB_REV_236_Chain_Vertex_Lineage_Producer_Independent_Review_20261207.md): 14/14 pinned tests independently accepted; 13 inherited normalized logs and one same-suite template match. The pinned sphere chain produces 5976 vertex-lineage and provenance records against the frozen reference; 5974 quads have no quad lineage. The gate refuses `MissingOutputQuadLineage`; paired predicate false on real provenance. No integrated pipeline caller or acceptance. Membership 1215; projected 1253 (38 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion.

[TB-REV-235](Architecture_M6_CP3_TB_REV_235_Chain_Lineage_Gate_Witness_Independent_Review_20261206.md): 13/13 pinned tests independently accepted; 11 inherited normalized logs and two cross-suite templates match. At TB235 source the product chain mesh had no vertex or quad lineage; the test-only vertex writer exposed the quad-lineage failure; synthetic quad records pass the gate. This is a gate witness, not a production producer or pipeline run. Membership 1215; projected 1252 (37 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion.

[TB-REV-234](Architecture_M6_CP3_TB_REV_234_Shared_Chart_Graph_Owner_Independent_Review_20261206.md): CA-4 slice A accepted on the pinned fixture (11/11; 5976 equal identities, one graph rather than 5976 builds). Aggregate hoist deferred until a product caller exists; no timing claim.

[TB-REV-233](Architecture_M6_CP3_TB_REV_233_Validator_Chart_Authority_Once_Per_Call_Independent_Review_20261206.md): CA-6c accepted for one strict validator call (5974 sphere quads, one pass/5976 records); TB220 row 1110 silence verified. Strict-validator graph count, H, production V, mid-pass refusal, CA-6b and relation-owner refusal remain open.

[TB-REV-232](Architecture_M6_CP3_TB_REV_232_Chart_Authority_Tally_Scope_Independent_Review_20261206.md): CA-5 slice A accepted (7/7); scoped counting requires same-thread, last-in-first-out lifetime. Guard granularity verified; mid-pass refusal remains static-only.

[TB-REV-231](Architecture_M6_CP3_TB_REV_231_Authority_Set_Preparation_Independent_Review_20261206.md): 6/6 pinned slice accepted; prepared authority resolves all 5974 sphere faces with full result equality, 35,700,624 to 5,976 visits. CA-6 replay and static equivalence accepted under unchanged-input lifetime contract. CA-5 slice A and CA-4 slice A since accepted; aggregate wiring, relation-owner refusal, H and production V open.

[TB-REV-230](Architecture_M6_CP3_TB_REV_230_Chart_Authority_Cost_Census_Independent_Review_20261206.md): count census accepted; 5976 graph builds in owner wrapper, shared owner equivalence subsequently accepted on the pinned scope.

[TB-REV-229](Architecture_M6_CP3_TB_REV_229_Chain_Chart_Set_Independent_Review_20261206.md): 2/2 chart-set checks accepted on pinned sphere; DC-1/DC-2 discharged, wiring open.

Prior resource slice: [TB-REV-228](Architecture_M6_CP3_TB_REV_228_Region_Certificate_Charge_Independent_Review_20261205.md) accepts D1–D8 on 35/35 pinned slice 2c; exact/one-short and limit/8 witnesses pass. Production sizes and overflow witness remain open.

Prior support slices: [TB-REV-227](Architecture_M6_CP3_TB_REV_227_Region_Support_Charge_Independent_Review_20261205.md) accepted 32/32; SL1 and pinned support charge accepted. See tracker for historical receipts.

[TB-REV-224](Architecture_M6_CP3_TB_REV_224_Region_Support_Charge_Census_Independent_Review_20261204.md): 23/23 support charge census; D6 branch b.

[TB-REV-223](Architecture_M6_CP3_TB_REV_223_Region_Map_Bit_Cost_Admission_Independent_Review_20261204.md): Pinned map-charge slice accepted.

[TB-REV-222](Architecture_M6_CP3_TB_REV_222_Region_Map_Scaling_Census_Independent_Review_20261204.md): 13/13 pinned map-scaling census; exact-solve branch selected; BG1 and numbering-dependent charge open.

[TB-REV-221](Architecture_M6_CP3_TB_REV_221_Region_Pair_Intersection_Independent_Review_20261204.md): 1134/1134 assertions pass; frozen row 1134 silence false; prospective only, TB220 remains strict gate. D7/C1 pinned scope accepted; production route B open.

[TB-REV-218](Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md) accepts 1125/1125 for the frozen test gate and pinned shape census only; 1123 inherited logs equal (790 exact, 333 N1/N2), 1206 members (81 deferred), 258/86 receipt lines, two aggregate and 20 worst-quad derivations equal. P1 14/14, P2 20/20, P3 6/6: construction route; production `accepted=false`, CH3 B retained. Next `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING` after formal closeout. No checkpoint promotion.

**Previous attribution review:** [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md): 1123/1123 accepted for the frozen test gate and pinned attribution only; candidate `15749298811`, source `08259ecbbf531cda087ef6d9827363d18ca7a6f1`, result `15758614626`; 1119 inherited logs equal (797 exact, 322 N1/N2), 1204 members (81 deferred), 25/25 derivations, 64/64 chart sensitivity fields equal. CH3 route B stands: ten quality limits fail, measured validity passes, production `accepted=false`. H-map supported for field and interior shape; H-auth falsifiers not triggered on this fixture; H-local supports concentrated aspect and distance defects, not all failures. QR5 owner options pending; validity slices continue, 65D and quality-stage definitions held. BG1 and 329.60 s census cost carried. Historical TB213 RED, TB209 STOP, CE4 RED retained. CP2 491/491; stable 67/17/50, debt1/deferred81; no CP3/497/D0/H4/V5 or production promotion. AC2/SA3/UU1/HH2 production obligations remain open.

Historical gate and corner-visit sequence: [TB-REV-169](Architecture_M6_CP3_TB_REV_169_Region_Visit_Reader_Independent_Review_20261123.md).


Historical sliding-wall contact evidence and failure limits: [TB148 independent Review](Architecture_M6_CP3_TB148_P13_Sphere_Entry_On_Sliding_Wall_Full_Gate_Independent_Review_20261120.md).

**M0–M5 are complete/closed; M6 is active at CP3.** Closure means the checkpoint's frozen criteria passed, **not** that representative output is production-ready.

| Milestone | Achievement / status |
|---|---|
| **M0–M2 — complete** | Preserved baseline; M1 typed single-authority cutover (**234/234**); M2 closed stage products (**275/275**). |
| **M3 — closed** | Field-aligned tracing, typed network events, cellular cut graph and disc-region authority; required-green **365/365**. |
| **M4 — closed** | Exact global rail schedules, production cutover, conditioning and scale contracts; **430/430**. |
| **M5 — closed** | Canonical periodic/quotient identities, certificates and direct producer evidence; **449/449**. |
| **M6-CP1 — closed** | Occurrence, quotient and embedding separation; **479/479** (mechanism-only). |
| **M6-CP2 — closed** | Independent `SurfaceProductVerifier`; accepted cumulative **491/491**. |
| **M6-CP3 — active; multi-cut plan remains open** | CP2 491/491 accepted; [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md) accepts pinned 1091/1091; [TB-REV-208R](Architecture_M6_CP3_TB_REV_208R_Immutable_Replay_Independent_Review_20261201.md) accepts 1093/1093 replay reference; [TB-REV-209R](Architecture_M6_CP3_TB_REV_209R_Summed_Admission_Witness_Correction_Independent_Review_20261201.md) accepts 1098/1098 for WC2 only; [TB-REV-210](Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md) accepts 1102/1102 for the frozen test gate only; [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md) accepts 1105/1105 and the isolated classifier; [TB-REV-212](Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md) accepts 1109/1109 and four isolated provenance witnesses; [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md) adjudicates the historical 1110/1111 semantic STOP, not gate acceptance; [TB-REV-214](Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md) accepts 1114/1114 for the pinned test gate only; [TB-REV-215](Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md) accepts 1118/1118 and slice 1 only; [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md) accepts 1119/1119 census gate only (route B); [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md) accepts 1123/1123 frozen attribution only; OO3 sphere topology only. Prior gate acceptances (TB192 through TB201) and isolated UC4, region-domain, composition and reciprocity evidence remain indexed in [CHANGELOG](../../CHANGELOG.md) and the [selector manifest](Required_Green_Selector_Manifest.md). A4 per-disc route remains unwired. Historical sphere production rejects a repeated original boundary node; V5 BunnyRandom timed out; no checkpoint promotion. |
| **M7–M8 — planned** | Verifier-assigned disposition/degradation, then production hardening. |

Stable accounting now includes the TB170 accepted-green recurrence: **67 events / 17 categories / 50 recurrences** with **one** produced-witness debt. Accepted M6 CP2 is **491/491**; CP3's 497 identities are frozen, not accepted. See the [handoff](Future_Chat_Session_Handoff.md), [RA-124 Review](M6_Consolidated_Record_Vol_C_CP3_Gate_Turns.md#architecture_m6_cp3_defn_iso_a_seam_node_representative_census_review_decision_20261021md "moved: Architecture_M6_CP3_DEFN_ISO_A_Seam_Node_Representative_Census_Review_Decision_20261021.md") and [regression tracker](Regression_Root_Cause_Tracker.md).

## 4. Fixtures and witnesses

The fixture matrix, witness records and witness state live in [Orientation_Reference_Fixtures_And_Defect_Patterns.md](Orientation_Reference_Fixtures_And_Defect_Patterns.md#4-fixtures-and-witnesses). Read that section before changing a fixture or witness, and record witness state changes there (REVIEW_TURN_POLICY.md §3.1 item 3 points to it). Fixture history is appended to the reference, never to this landing page.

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

**Current priority:** `M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-PRODUCER`, real chain quad lineage; vertex producer accepted on the pinned sphere reference only (AK-3), no integrated pipeline insertion or wiring; CA-4 aggregate caller hoist deferred until a product caller exists;  shared owner equivalence accepted for the pinned fixture; CA-5 slice A and CA-6c pinned validator count accepted. CA-6 pinned replay accepted; production validator V, H, relation-owner refusal and lifetime constraints carried. Count-only, no timing attribution (CA-1/CA-2). B3 pinned chart-set checks accepted; R5d production wiring remains open at flip. The resource slices are accepted on their pinned scope; keep the independent replay oracle. HH2 aggregate admission, overflow witness, D5b production free-vertex/region/pair sizes and AT-4 pair scale remain open with caller definition. Membership 1215; projected 1253, not registered. Next full gate preserves the prospective row 1134 diagnostics; no TB221 rerun. D7 chain QuadsIntersect, vertex-star winding, general-input D11, R5d lineage, default-off caller, hard-feature and isolation-seam scope, degraded-region producer remain open. A8 owns cross-region pairs. Owner route B/QR5, bounded precision and Certified-vs-D1 remain open in parallel; four residual production quality failures (reverse P95/max, field P95, size P95), CH3 B, no measured validity RED on the pinned sphere. OO4/RR3, YY4/YY5, AC2/SA3/UU1/HH2 and 27-row timing, O53/HH1, GG3, Vase, O50 and O41/switch carried.
- [TB-REV-192 adv.](Architecture_M6_CP3_TB_REV_192_Adversarial_Review_20261127.md): removal is plain deletion on the sphere (A0 recommended); CB-217 classifier hardening, CB-218 removal and TB-EXEC-193 are complete. CB-219 compiled the activation; TB-REV-194 accepted the pinned O51 trace-removal witness and corrected the prediction premises.
- Corners and the isolated UC4 construction are accepted on their pinned contracts. DD5 isolated source fill-domain and triangulation accepted; pinned region composition accepted; isolated reciprocal 65B accepted for pinned sphere; PP1 pinned guards accepted; exact span authority and GG3 chained spans remain carried before wiring. O52 slivers 2/4 are quality only. HH1 per-input domain oracle; HH2 checked arithmetic/resource bound before any unbounded or production caller.
- The TB196 1019-row test gate is independently accepted; exact D7 numerical evidence remains open as a nonblocking independent oracle, not a production claim.
- **Tier-specific successor prerequisite:** owner Certified-vs-D1 decision and a frozen canonical successor ID. No implementation or tier change authorized here.
- **Unresolved O53 (non-stable, TB-REV-196 adv. II1):** the four-sided domain is incomplete; 2200 of 2700 tuples are undecided, 256 fillable beyond UC4, 244 impossible. Domain completion is step 6; HH1/HH2 carried.
- B1 stays held. The source-region producers and the veto stay until 65D.


Historical CB-191/193/194 priorities and their exact receipts remain in [CHANGELOG](../../CHANGELOG.md) and the [regression tracker](Regression_Root_Cause_Tracker.md).

- **Other open product work:** Vase completion remains RED (P13); A4 must consume the correct A3 plan per A2b disc. O42/O43 remain open; O44/C1 closed. The C4/CB145 branch is parked. D11=A, D12=A, D10 deferred, D6 pending. The production rail schedule remains per-arc (`chainRimSchedules=false`); do not activate the chain switch without its frozen preconditions and independent evidence.
- **Other obligations and parked work:** source topology/fixture limitations (including genus>0), platform portability, witness debt, deferred identities, chain/fan/rim ownership, diagnostics, verification and production-quality gates remain governed by their precise dispositions in [regression tracker](Regression_Root_Cause_Tracker.md), [TODO](../../TODO.md), [DESIGN.md](DESIGN.md) and the retained normative definitions. Do not treat a historical next-turn label as current authorization or infer that a condensed entry is closed.
- **M6-CP3 and later:** achieve the required representative direct matrix and independently verify all acceptance criteria before promotion. The D0 ladder and production hardening remain later milestones. See [ROADMAP.md](ROADMAP.md).

TB-REV-167 S6 (carried to CB-190): terminal-vertex edge-side diagnostics require a direct two-orientation witness. Diagnostic-only; no new stable regression.

## 8. Recurring defect patterns

The recurring defect patterns, one dated bullet per pattern instance, live in [Orientation_Reference_Fixtures_And_Defect_Patterns.md](Orientation_Reference_Fixtures_And_Defect_Patterns.md#8-recurring-defect-patterns). Add new pattern instances there, linked to their review record, and not here.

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

**Reference split (2026-12-01):** §4 and §8 bodies live in [Orientation_Reference_Fixtures_And_Defect_Patterns.md](Orientation_Reference_Fixtures_And_Defect_Patterns.md). Keep this file within 24,000 B; append fixture and defect history to that reference, not here.
