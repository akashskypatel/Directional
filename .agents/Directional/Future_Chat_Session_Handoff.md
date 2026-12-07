# Directional — Current handoff

## Purpose — DURABLE, DO NOT DELETE

This file holds the durable operating policy, the exact next action, current authority and resume-critical information. Architecture belongs in `DESIGN.md`; tasks in `TODO.md`; completed history in `CHANGELOG.md`; lessons in `LESSONS.md`; roadmap in `ROADMAP.md`; exact runtime evidence in retained reports/closure records and the regression tracker. Do not add transcripts, chronological tool history, tool/policy/procedural failures, copied old artifact tables, obsolete selections, or procedure owned by policy/skill files. Concision never authorizes deleting durable information.

The displaced chronological handoff remains in Git history, **not** as instructions to replay.

Instructions and sections prefixed `[ChatGPT Web]` bind only `ChatGPT Web` sessions; other agents ignore them.

## Policies - Read first at start of every turn - DURABLE, DO NOT DELETE

Policies cannot be deleted or modified without explicit user authorization.

| Policy | File |
|---|---|
| Turn Cadence | `.agents/Directional/Turn_Cadence.md` |
| Agent Policy | `.agents/Directional/AGENT_POLICY.md` |
| Mandatory Start Checklist | `.agents/Directional/Mandatory_Start_Checklist.md` |
| Clean up Policy | `.agents/Directional/CLEAN_UP_POLICY.md` |
| Handoff Policy | `.agents/Directional/Durable_Handoff_Policy.md` |
| GitHub Workflow Policy | `.agents/Directional/GitHub_Workflow_Policy.md` |
| GMP Compile Policy | `.agents/Directional/GMP_COMPILE_POLICY.md` |
| Retention Policy | `.agents/Directional/RETENTION_POLICY.md` |
| Review Turn Policy | `.agents/Directional/REVIEW_TURN_POLICY.md` |
| Tool Use Conservation Policy | `.agents/Directional/TOOL_USE_CONSERVATION_POLICY.md` |
| Patch Application Strategy | `.agents/Directional/Patch_Application_Strategy.md` |
| Mandatory End Checklist | `.agents/Directional/Mandatory_End_Checklist.md` |

Owner delegation (user, 2026-12-07): at any decision point choose the design-conforming, production-quality option, record rationale and rejected options, continue; protected files and test strength unchanged.

## Current immutable authority — replace in place

| Field | Exact value / evidence owner |
|---|---|
| Currency | 2026-12-07. TB-REV-238 accepted (scoped). Open: insertion, CA-4b, CA-5a/6a/6b, H, production V; accepted=false; route B open. |
| First unresolved question | S2 writer DEFN, then S3a and S3b. B8/B9/B10 pending (delegated). |

## Mandatory next turn

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER
Owner: runtime-free S2 DEFN only; freeze writer diff, exact manifest and test slice; no implementation, build or runtime (-fsyntax-only allowed).
Authority: Architecture_M6_CP3_TB_REV_238_Quad_Lineage_Gate_Invariants_Independent_Review_20261207.md (AP-1..AP-4); TB-REV-237 AO-3/AN-4; DESIGN A8 (:235) and :804; frozen S1 and gate-invariants contracts.
Do: define one region int <-> NetworkRegionId mapping; a quad-lineage writer that is a function of (supports, complex[, mesh]) called in the chain Mesh stage (RegionQuadMeshChain.cpp between :232 and :240), sourcePatch=0 set before the vertex writer; 5974 real CertifiedRegionAssembly records (6x985 + 2x32) with outputQuad == row; transactional refusal (no partial lineage). Sphere oracle checks each quad's cyclic corners against supports[].disc.quads and complex.vertices[].origins, never the writer's offset sum; exact-once (region,q); 5976 reference vertices preserved. Synthetic-support runtime witnesses: positive, refusal, swapped region blocks, rotated quad, reused q, unknown region, count mismatch. Retarget rows 13/14 (13 pre-writer; 14 real writer, both mapped flags true, paired=false, gate valid=true, AM nonfatal EXPECT) without weakening. State the changed unpinned completion digest; cycle hashes stay 0 (S3a/S3b own completeness).
Falsifiers: wrong row, missing or duplicate (region,q), swapped blocks, rotated quad, reused q, sourcePatch/backend misuse, changed vertex reference, lost gate-order/synthetic control, fabricated identity/hash, partial refusal, lost inherited claim, changed unset-region digest.
STOP: ambiguous ownership semantics, refusal only static, weakened gate/tests, hashing unset identity as authority, RemeshPipeline wiring, B8/B9/B10, CA-4b aggregate hoist, full gate, hidden TB213 RED, timing or promotion; at any decision point choose the recommended design-conforming option and record it.
Then: CB-280 -> TB-EXEC-239 -> TB-REV-239 -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3a) -> CB/TB/REV -> DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b: CertifiedRegionAssembly cycle hashes recomputed from vertex identities; P1 precedence and region -2 witnesses) -> CB/TB/REV -> DEFN-P13-DEFAULT-PATH-CYCLE-HASH (phase-front/source-grid zero hashes) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

Current turn: TB-REV-238 accepted (53/53); AP-4 splits S3 into S3a/S3b plus a default-path cycle-hash slice; valid=true is not completeness.

## Turn Sequence

… TB-REV-238 AP-4 → **NEXT** S2 writer DEFN → CB-280 → TB-EXEC-239 → TB-REV-239 → S3a → S3b → default-path cycle hash → CB/TB/REV → hard-feature scope → … → 65D → … → O41/switch.

## Context Load Plan - DURABLE, DO NOT DELETE

`tb238_review`: [TB-REV-238](Architecture_M6_CP3_TB_REV_238_Quad_Lineage_Gate_Invariants_Independent_Review_20261207.md)

`tb238_execution`: [TB-EXEC-238](Architecture_M6_CP3_TB238_Quad_Lineage_Gate_Invariants_Execution_Report_20261207.md)

`cb279_build`: [CB-279](Architecture_M6_CP3_CB279_P13_Quad_Lineage_Gate_Invariants_Code_Build_Record_20261207.md)

`tb237_review`: [TB-REV-237](Architecture_M6_CP3_TB_REV_237_Quad_Lineage_Schema_Independent_Review_20261207.md)

`tb237_execution`: [TB-EXEC-237](Architecture_M6_CP3_TB237_Quad_Lineage_Schema_Slice_Execution_Report_20261207.md)

`cb278_build`: [CB-278](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-238-folded-cb278-2026-12-07-utc)

`tb236_review`: [TB-REV-236](Architecture_M6_CP3_TB_REV_236_Chain_Vertex_Lineage_Producer_Independent_Review_20261207.md)

`tb236_execution`: [TB236](Architecture_M6_CP3_TB236_Chain_Vertex_Lineage_Producer_Slice_Execution_Report_20261207.md)

`cb277_build`: [CB-277](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-237-folded-cb277-2026-12-07-utc)

`tb235_review`: [TB-REV-235](Architecture_M6_CP3_TB_REV_235_Chain_Lineage_Gate_Witness_Independent_Review_20261206.md)

`tb235_execution`: [TB235](Architecture_M6_CP3_TB235_Chain_Lineage_Gate_Witness_Slice_Execution_Report_20261206.md)

`cb276_build`: [CB-276](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-236-folded-cb276-2026-12-07-utc)

`tb234_review`: [TB-REV-234](Architecture_M6_CP3_TB_REV_234_Shared_Chart_Graph_Owner_Independent_Review_20261206.md)

`tb234_execution`: [TB234](Architecture_M6_CP3_TB234_Shared_Chart_Graph_Owner_Slice_Execution_Report_20261206.md)

`cb275_build`: [CB-275](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-235-folded-cb275-2026-12-06-utc)

`tb233_review`: [TB-REV-233](Architecture_M6_CP3_TB_REV_233_Validator_Chart_Authority_Once_Per_Call_Independent_Review_20261206.md)

`tb233_execution`: [TB233](Architecture_M6_CP3_TB233_Validator_Chart_Authority_Once_Per_Call_Slice_Execution_Report_20261206.md)

`cb274_build`: [CB-274](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-234-folded-cb274-2026-12-06-utc)

`tb232_review`: [TB-REV-232](Architecture_M6_CP3_TB_REV_232_Chart_Authority_Tally_Scope_Independent_Review_20261206.md)

`tb232_execution`: [TB232](Architecture_M6_CP3_TB232_Chart_Authority_Tally_Scope_Slice_Execution_Report_20261206.md)

`cb273_build`: [CB-273](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-233-folded-cb273-2026-12-06-utc)

`tb231_review`: [TB-REV-231](Architecture_M6_CP3_TB_REV_231_Authority_Set_Preparation_Independent_Review_20261206.md)

`tb231_execution`: [TB231](Architecture_M6_CP3_TB231_Authority_Set_Preparation_Slice_Execution_Report_20261206.md)

`tb230_review`: [TB-REV-230](Architecture_M6_CP3_TB_REV_230_Chart_Authority_Cost_Census_Independent_Review_20261206.md)

`tb230_execution`: [TB230](Architecture_M6_CP3_TB230_Chart_Authority_Cost_Census_Slice_Execution_Report_20261206.md)

`cb272_build`: [CB-272](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-232-folded-cb272-2026-12-06-utc)

`cb271_build`: [CB-271](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-231-folded-cb271-2026-12-06-utc)

`tb229_review`: [TB-REV-229](Architecture_M6_CP3_TB_REV_229_Chain_Chart_Set_Independent_Review_20261206.md)

`tb229_execution`: [TB229](Architecture_M6_CP3_TB229_Chain_Chart_Set_Slice_Execution_Report_20261206.md)

`cb270_build`: [CB-270](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-230-folded-cb270-2026-12-06-utc)

`tb228_review`: [TB-REV-228](Architecture_M6_CP3_TB_REV_228_Region_Certificate_Charge_Independent_Review_20261205.md)

`tb228_execution`: [TB228](Architecture_M6_CP3_TB228_Region_Certificate_Charge_Slice_Continuation_20261205.md)

`cb269_build`: [CB-269](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-229-folded-cb269-2026-12-06-utc)

Earlier records: [M6 index](M6_Consolidated_Record.md), [CHANGELOG](../../CHANGELOG.md)

`tb227_execution`: [TB227](Architecture_M6_CP3_TB227_Region_Support_Charge_Slice_Execution_Report_20261205.md)

`tb226_review`: [TB-REV-226](Architecture_M6_CP3_TB_REV_226_Region_Support_Box_Storage_Independent_Review_20261205.md)

`tb226_execution`: [TB226](Architecture_M6_CP3_TB226_Region_Support_Box_Storage_Slice_Execution_Report_20261205.md)

`tb225_review`: [TB-REV-225](Architecture_M6_CP3_TB_REV_225_Region_Support_Location_Work_Independent_Review_20261205.md)

`tb225_execution`: [TB225](Architecture_M6_CP3_TB225_Region_Support_Location_Work_Slice_Execution_Report_20261205.md)

`tb224_review`: [TB-REV-224](Architecture_M6_CP3_TB_REV_224_Region_Support_Charge_Census_Independent_Review_20261204.md)

`tb221_full`: [TB-REV-221](Architecture_M6_CP3_TB_REV_221_Region_Pair_Intersection_Independent_Review_20261204.md); [exec](Architecture_M6_CP3_TB221_Region_Pair_Intersection_Full_Gate_Execution_Report_20261204.md)

`tb221_slice`: [exec](Architecture_M6_CP3_TB221_Region_Quad_Separation_Certificate_Slice_Execution_Report_20261204.md)

`cb262b_build`: [CB-262B](Architecture_M6_CP3_CB262B_P13_Region_Quad_Separation_Chain_Code_Build_Record_20261204.md)

`cb262_build`: [CB-262](Architecture_M6_CP3_CB262_P13_Region_Pair_Intersection_Code_Build_Record_20261204.md)

`tb220_review`: [TB-REV-220](Architecture_M6_CP3_TB_REV_220_Four_Sided_Disc_Balanced_Embedding_Independent_Review_20261204.md)

`tb218_review`: [TB-REV-218](Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md)

- [rec](Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md)

- [def](Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md)

`tb220_execution`: [TB220](Architecture_M6_CP3_TB220_Four_Sided_Disc_Balanced_Embedding_Execution_Report_20261204.md)

`tb219_execution`: [TB219](Architecture_M6_CP3_TB219_Four_Sided_Disc_Balanced_Parameters_Disc_Slice_Execution_Report_20261204.md)

`cb261_build`: [CB-261](Architecture_M6_CP3_CB261_P13_Sphere_Chain_Balanced_Row_Registration_Code_Build_Record_20261204.md)

`cb260_build`: [CB-260](Architecture_M6_CP3_CB260_P13_Four_Sided_Disc_Balanced_Parameters_Code_Build_Record_20261204.md)

`cb259_build`: [CB-259](Architecture_M6_CP3_CB259_P13_Four_Sided_Disc_Embedding_Shape_Census_Code_Build_Record_20261203.md)

`attribution_defn`: [attribution DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Quality_Attribution_20261203.md)

`attribution_review`: [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md)

`attribution_basis`: [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Adversarial_Review_20261203.md)

`census_defn`: [census DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Production_Gate_Census_20261203.md)

`review_next`: [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md); [TB216](Architecture_M6_CP3_TB216_Sphere_Chain_Production_Gate_Census_Execution_Report_20261203.md); [TB-REV-215](Architecture_M6_CP3_TB_REV_215_Adversarial_Review_20261203.md)

`load_next`: [TB-REV-215](Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md); [TB215](Architecture_M6_CP3_TB215_Region_Lift_Certificate_Execution_Report_20261203.md); [CB-256](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-216-folded-cb256); [TB215](gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Exact_Manifest.md); [TB-REV-214](Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md); [TB214](Architecture_M6_CP3_TB214_Positive_Weight_Square_Map_Execution_Report_20261203.md); [CB-255](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-215-folded-cb255); [TB214](gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md); [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md); [TB213](Architecture_M6_CP3_TB213_Sphere_Chain_Final_Validation_Execution_Report_20261202.md); [sphere DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Final_Validation_20261202.md); [CB-254](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-214-folded-cb254); [TB-EXEC-213](gates/Architecture_M6_CP3_CB254_TB213_Sphere_Chain_Final_Validation_Exact_Manifest.md); [TB-REV-212](Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md); [TB212](Architecture_M6_CP3_TB212_Chain_Mesh_Source_Provenance_Execution_Report_20261202.md); [CB-253](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-213-folded-cb253); [TB-EXEC-212](gates/Architecture_M6_CP3_CB253_TB212_Chain_Mesh_Source_Provenance_Exact_Manifest.md); [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md); [DESIGN.md](DESIGN.md); [LESSONS.md](LESSONS.md)

0. [ORIENTATION](ORIENTATION.md)
1. [ROADMAP.md](ROADMAP.md)
2. This handoff. Earlier records: [index](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17). [RA-245](Architecture_M6_CP3_TB126_P13_Edge_Terminal_Correction_Independent_Review_20261117.md), [TB127](Architecture_M6_CP3_TB127_P13_Guard_And_Rotation_Locus_Independent_Review_20261117.md) and [RA-244](Architecture_M6_CP3_DEFN_P13_Edge_Terminal_Equivalence_Decision_Review_20261117.md)
3. [Frozen defs](Architecture_M6_Frozen_Definitions.md), [DESIGN.md](DESIGN.md), [tracker](Regression_Root_Cause_Tracker.md) and [TODO](../../TODO.md)
4. [history](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17)

**Review tooling:** `tools/review_check.py`, `tools/selector_probe.py`, `tools/fixture_probe.py`; [README](tools/README.md). Consult [LESSONS.md](LESSONS.md)

- Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md

- Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md

## Resume-critical lessons — DURABLE, DO NOT DELETE

Lessons live in `LESSONS.md`; read the relevant section, do not copy incident accounts.

| Section | Read it before |
|---|---|
| 1. Evidence, acceptance, and scope | Results, acceptance, scope, gates, selectors, regressions. |
| 2. Witnesses, tests, and independent oracles | Fixtures, tests, invariants, independent checks. |
| 3. Semantic ownership, identity, and dataflow | Semantic IDs, representations, producer-consumer contracts. |
| 4. Geometry, topology, and mathematical obligations | Geometric algorithms, topology, exact predicates. |
| 5. Diagnostics, classifiers, and causal investigation | Instrumentation, rejecting predicates, root-cause hypotheses. |
| 6. Contracts, planning, reviews, and durable records | Requirements, plans, reviews, authorization, documentation. |
| 7. Build, artifact, workflow, and tool mechanics | Compilation, packaging, CI, artifacts, repository operations. |

New lessons belong in `LESSONS.md`, not here.

## Maintenance — one live handoff

Replace authority in place.
