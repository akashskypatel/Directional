# Directional — Current handoff

## Purpose — DURABLE, DO NOT DELETE

This file contains durable operating policy, the exact next action, current immutable authority, standing product state, and resume-critical information required to continue safely. Architecture belongs in `DESIGN.md`; tasks in `TODO.md`; completed history in `CHANGELOG.md`; lessons in `LESSONS.md`; roadmap in `ROADMAP.md`; exact runtime evidence in retained reports/closure records and the regression tracker. Do not add transcripts, chronological tool history, tool/policy/procedural failures, copied old artifact tables, obsolete selections, or procedure owned by policy/skill files. Concision never authorizes deleting durable information.

This section is durable and must be preserved. The displaced chronological handoff remains in Git history, **not** as instructions to replay.

All instructions and sections prefixed `[ChatGPT Web]` are mandatory for `ChatGPT Web` sessions. Non-`ChatGPT Web` agents (`ChatGPT Work`, `Codex`, `Claude`, etc.) can ignore instructions/sections bearing that prefix.

## Policies - Read first at start of every turn - DURABLE, DO NOT DELETE

Policies cannot be deleted or modified without explicit user authorization. The list uses verified existing paths (three old template filenames were outdated).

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
| Currency | 2026-12-07. [TB-EXEC-237](Architecture_M6_CP3_TB237_Quad_Lineage_Schema_Slice_Execution_Report_20261207.md): 18/18 PASS; 14/14 inherited normalized logs match; 4/4 predicted normalized logs match; preflight/postflight PASS. Result `16089542446`. Independent review [TB-REV-237](Architecture_M6_CP3_TB_REV_237_Quad_Lineage_Schema_Independent_Review_20261207.md) accepts S1 only (18/18). [CB-278](Architecture_M6_CP3_CB278_P13_Quad_Lineage_Schema_Code_Build_Record_20261207.md) (S1): compile verified, candidate `16085846467` (CertifiedRegionAssembly = 6; region last; digest-neutral R4 tagged/R25 framed). AM: chain vertex identities and cycle hashes unset (S3). Open: insertion, CA-4b, CA-5a/6a/6b, H, production V; production accepted=false; route B open. |
| First unresolved question | `M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER`: real chain quad lineage, S2 only; S3 still open. Owner items B8/B9/B10 pending (delegated). |

## Mandatory next turn

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER
Owner: runtime-free S2 DEFN; freeze exact writer diff, manifest and test slice; no implementation/build/run.
Authority: Architecture_M6_CP3_TB_REV_237_Quad_Lineage_Schema_Independent_Review_20261207.md (AN-1..4); F3/AM, S1 manifest, AK-3/AL.
Do: derive outputQuad -> (region,q) from support order; sourcePatch=0 before vertex writer; 5974 real records (6x985 + 2x32), CertifiedRegionAssembly and independent per-quad oracle; preserve 5976 reference vertices; transactional refusal. Row 13 pre-writer, row 14 real writer (incl. AM nonfatal EXPECT); preserve all claims and S1 encoding. Predict both mapped flags, paired=false, gate valid=true on pinned sphere only; complete lineage requires S3.
Falsifiers: wrong row, missing/duplicate region/q, sourcePatch/backend misuse, changed vertex reference, lost gate-order/synthetic control, changed unset digest, fabricated identity/hash, partial refusal, lost inherited claim. R4 tag/R25 framing require exact encoding evidence.
STOP: ambiguous field/ownership semantics, unproven refusal, hashing unset identity as authority, weakened checks, insertion line/RemeshPipeline wiring, B8/B9/B10, CA-4b aggregate hoist, full gate, hidden TB213 RED, timing or promotion.
Then: CB/TB/REV -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3: stitch/authoritative identities, cycle hashes) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Turn Sequence

… field-semantics DEFN (F3; AM review) → quad lineage schema DEFN (S1, frozen) → CB-278 (compile verified) → TB-EXEC-237 (execution recorded) → TB-REV-237 (accepted S1) → **NEXT** chain quad lineage writer DEFN (S2) → CB/TB/REV → chain vertex identity producer DEFN (S3) → CB/TB/REV → hard-feature scope → … → O41/switch.

## Context Load Plan - DURABLE, DO NOT DELETE

`tb237_review`: [TB-REV-237](Architecture_M6_CP3_TB_REV_237_Quad_Lineage_Schema_Independent_Review_20261207.md)

`tb237_execution`: [TB-EXEC-237](Architecture_M6_CP3_TB237_Quad_Lineage_Schema_Slice_Execution_Report_20261207.md)

`cb278_build`: [CB-278](Architecture_M6_CP3_CB278_P13_Quad_Lineage_Schema_Code_Build_Record_20261207.md)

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

Earlier compile and slice records: [M6 index](M6_Consolidated_Record.md), [CHANGELOG](../../CHANGELOG.md)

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

- **TB-REV-218 adversarial (2026-12-03):** [rec](Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md)

- **DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING (2026-12-04):** [def](Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md)

`tb220_execution`: [TB220](Architecture_M6_CP3_TB220_Four_Sided_Disc_Balanced_Embedding_Execution_Report_20261204.md)

`tb219_execution`: [TB219](Architecture_M6_CP3_TB219_Four_Sided_Disc_Balanced_Parameters_Disc_Slice_Execution_Report_20261204.md)

`cb261_build`: [CB-261](Architecture_M6_CP3_CB261_P13_Sphere_Chain_Balanced_Row_Registration_Code_Build_Record_20261204.md)

`cb260_build`: [CB-260](Architecture_M6_CP3_CB260_P13_Four_Sided_Disc_Balanced_Parameters_Code_Build_Record_20261204.md)

`cb259_build`: [CB-259](Architecture_M6_CP3_CB259_P13_Four_Sided_Disc_Embedding_Shape_Census_Code_Build_Record_20261203.md)

`attribution_defn`: [attribution DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Quality_Attribution_20261203.md)

`attribution_review`: [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md)

`attribution_basis`: [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Adversarial_Review_20261203.md)

`census_defn`: [census DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Production_Gate_Census_20261203.md)

`review_next`: [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md) (comparator acceptance, route B); [TB216](Architecture_M6_CP3_TB216_Sphere_Chain_Production_Gate_Census_Execution_Report_20261203.md) (64-field receipt); [TB-REV-215](Architecture_M6_CP3_TB_REV_215_Adversarial_Review_20261203.md)

`load_next`: [TB-REV-215](Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md); [TB215](Architecture_M6_CP3_TB215_Region_Lift_Certificate_Execution_Report_20261203.md); [CB-256](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-216-folded-cb256); [TB215](gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Exact_Manifest.md); [TB-REV-214](Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md); [TB214](Architecture_M6_CP3_TB214_Positive_Weight_Square_Map_Execution_Report_20261203.md); [CB-255](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-215-folded-cb255); [TB214](gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md); [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md); [TB213](Architecture_M6_CP3_TB213_Sphere_Chain_Final_Validation_Execution_Report_20261202.md); [sphere DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Final_Validation_20261202.md); [CB-254](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-214-folded-cb254); [TB-EXEC-213](gates/Architecture_M6_CP3_CB254_TB213_Sphere_Chain_Final_Validation_Exact_Manifest.md); [TB-REV-212](Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md); [TB212](Architecture_M6_CP3_TB212_Chain_Mesh_Source_Provenance_Execution_Report_20261202.md); [CB-253](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-213-folded-cb253); [TB-EXEC-212](gates/Architecture_M6_CP3_CB253_TB212_Chain_Mesh_Source_Provenance_Exact_Manifest.md); [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md); Older records: D3 history, CHANGELOG, regression tracker. [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md)

0. [ORIENTATION](ORIENTATION.md)
1. [ROADMAP.md](ROADMAP.md)
2. This handoff. Earlier records: [index](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17). [RA-245](Architecture_M6_CP3_TB126_P13_Edge_Terminal_Correction_Independent_Review_20261117.md), [TB127](Architecture_M6_CP3_TB127_P13_Guard_And_Rotation_Locus_Independent_Review_20261117.md) and [RA-244](Architecture_M6_CP3_DEFN_P13_Edge_Terminal_Equivalence_Decision_Review_20261117.md)
3. [Frozen defs](Architecture_M6_Frozen_Definitions.md), [DESIGN.md](DESIGN.md), [tracker](Regression_Root_Cause_Tracker.md) and [TODO](../../TODO.md)
4. [history](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17)

**Review tooling:** `tools/review_check.py` (authority, boundary), `tools/selector_probe.py`, `tools/fixture_probe.py`; see [README](tools/README.md). Consult normative definitions and [LESSONS.md](LESSONS.md)

- Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md — TR1–TR7 attribution (read before any disc-embedding DEFN).

- Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md — CB-259/TB218 shape census, P1–P3 routing.

## Resume-critical lessons — DURABLE, DO NOT DELETE

The substantive lessons live in `LESSONS.md`; use the relevant section rather than copying incident accounts.

| Section | Read it before |
|---|---|
| 1. Evidence, acceptance, and scope | Interpreting results, claiming acceptance, changing gates/selectors or classifying regressions. |
| 2. Witnesses, tests, and independent oracles | Designing fixtures, tests, invariants or independent checks. |
| 3. Semantic ownership, identity, and dataflow | Modifying semantic IDs, representations or producer-consumer contracts. |
| 4. Geometry, topology, and mathematical obligations | Changing geometric algorithms, topology or exact predicates. |
| 5. Diagnostics, classifiers, and causal investigation | Instrumentation, rejecting predicates or root-cause hypotheses. |
| 6. Contracts, planning, reviews, and durable records | Requirements, plans, reviews, authorization or documentation. |
| 7. Build, artifact, workflow, and tool mechanics | Compilation, packaging, CI, artifacts or repository operations. |

New lessons belong in `LESSONS.md`, not here.

## Maintenance — one live handoff

Replace authority in place.
