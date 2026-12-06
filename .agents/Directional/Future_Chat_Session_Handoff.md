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

## Current immutable authority — replace in place

| Field | Exact value / evidence owner |
|---|---|
| Currency | 2026-12-06. [TB-REV-235](Architecture_M6_CP3_TB_REV_235_Chain_Lineage_Gate_Witness_Independent_Review_20261206.md): 13/13 pinned tests accepted, 11 inherited normalized logs and two templates match; real chain lineage missing; synthetic positive gate control only. [TB235](Architecture_M6_CP3_TB235_Chain_Lineage_Gate_Witness_Slice_Execution_Report_20261206.md), result `16012560252`; [CB-276](Architecture_M6_CP3_CB276_P13_Chain_Lineage_Gate_Witness_Code_Build_Record_20261206.md), candidate `16009983722`. S2 census complete, insertion line undecided. CA-4/5/6 pinned slices accepted; aggregate hoist deferred; CA-5a/6a/6b, relation-owner/mid-pass refusal, H and production V open. Membership 1215/projected 1252; TB220 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. |
| First unresolved question | Definition of real chain vertex and quad lineage producer; insertion line remains with 65D/B7. Owner B8/B9/B10 pending. |

## Mandatory next turn

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-VERTEX-QUAD-LINEAGE-PRODUCER
Owner: runtime-free definition only; see Architecture_M6_CP3_TB_REV_235_Chain_Lineage_Gate_Witness_Independent_Review_20261206.md and the chain mesh provenance and dispatch component caller S2 definitions.
Do: derive the real chain vertex and quad lineage producer from existing certified ownership, source support, region and operation-local identities; define complete, unique, correct row-to-owner correspondence and refusal reasons. Derive pinned positive and negative witnesses from actual producer data, not synthetic records. Freeze one exact bounded CB/TB/REV slice only if the proof and authority are sufficient; otherwise record the unresolved definition.
Falsifiers: missing, duplicate, wrong-row, wrong-owner or invalid source/feature lineage; non-authoritative operation-local identity; partial output on refusal; a synthetic or paired-only result accepted as producer proof; changed existing gate semantics or an unproved inherited selector change.
STOP: no product change or runtime in DEFN; no insertion-line choice or wiring (65D/B7); no aggregate hoist (AG-3/CA-4b deferred until a product caller exists), owner B8/B9/B10 decision, hard-feature scope expansion, weakened checks, timing claim, tier/selector promotion or hidden TB213 RED.
Then: CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Turn Sequence

… TB-REV-234 (accepted; AG-1..AG-5) → S2 DEFN (static census, no CB; AH) → CHAIN-LINEAGE-GATE-WITNESS DEFN (frozen) → CB-276 (compile verified) → TB-EXEC-235 (execution verified) → TB-REV-235 (pinned witness accepted; AI-1..AI-4) → **NEXT** `M6-CP3-DEFN-P13-CHAIN-VERTEX-QUAD-LINEAGE-PRODUCER` → CB/TB/REV → hard-feature scope (incl. CA-6b) → isolation-seam → degraded producers → Certified-vs-D1 → 65D (B1,B4,B6,B7; needs owner B8/B9/B10; CA-4b DEFERRED, re-enter only if aggregate gains a product caller) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## Context Load Plan - DURABLE, DO NOT DELETE

`tb235_review`: [TB-REV-235](Architecture_M6_CP3_TB_REV_235_Chain_Lineage_Gate_Witness_Independent_Review_20261206.md)

`tb235_execution`: [TB235](Architecture_M6_CP3_TB235_Chain_Lineage_Gate_Witness_Slice_Execution_Report_20261206.md)

`cb276_build`: [CB-276](Architecture_M6_CP3_CB276_P13_Chain_Lineage_Gate_Witness_Code_Build_Record_20261206.md)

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

Earlier compile and slice records: [M6 index](M6_Consolidated_Record.md), [CHANGELOG](../../CHANGELOG.md).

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

- **TB-REV-218 adversarial (2026-12-03):** [rec](Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md). Split CB-260 → TB-EXEC-219-DISC-SLICE → CB-261 → TB-EXEC-220 → TB-REV-220.

- **DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING (2026-12-04):** [def](Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md). Predicted min angle 35.90°; falsifier row 1121.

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

0. [ORIENTATION](ORIENTATION.md) — project context, read first.
1. [ROADMAP.md](ROADMAP.md) — milestone position only.
2. This handoff. Earlier records: [index](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17). [RA-245](Architecture_M6_CP3_TB126_P13_Edge_Terminal_Correction_Independent_Review_20261117.md), [TB127](Architecture_M6_CP3_TB127_P13_Guard_And_Rotation_Locus_Independent_Review_20261117.md) and [RA-244](Architecture_M6_CP3_DEFN_P13_Edge_Terminal_Equivalence_Decision_Review_20261117.md) retain earlier evidence obligations.
3. [Frozen defs](Architecture_M6_Frozen_Definitions.md), [DESIGN.md](DESIGN.md), [tracker](Regression_Root_Cause_Tracker.md) and [TODO](../../TODO.md).
4. [history](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17): superseded filenames; old turn ladders are history, not instructions. CB84, CB121A and CB102 withdrawn. Reviews runtime-free; no scratch-build authorization. D6 pending, chain switch off.

**Review tooling:** `tools/review_check.py` (authority, boundary), `tools/selector_probe.py`, `tools/fixture_probe.py`; see [README](tools/README.md). Consult normative definitions and [LESSONS.md](LESSONS.md) before evidence or semantic decisions.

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
