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
| Currency | 2026-12-03 UTC. REGION-LIFT-VALIDITY DEFN complete; CB-255 frozen (not applied, not compiled). TB-REV-213 adjudicated the TB-EXEC-213 STOP ([adversarial review](Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md)): the RED is OO4 at the pre-optimizer strict gate. TB-REV-212 accepts the isolated 1109-row gate; DR4 and AC2 accepted on isolated scope. Owner Certified-vs-D1 PENDING. CP2 491/491; stable 67/17/50, debt1/deferred81. No promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-254 source `633beb8078729bb04913b86a9c4c01f08e6d77c5` (compile PASS; unpromoted candidate `15646342211`; [build record](Architecture_M6_CP3_CB254_P13_Sphere_Chain_Final_Validation_Code_Build_Record_20261202.md)). |
| Current TB evidence | [TB213 execution report](Architecture_M6_CP3_TB213_Sphere_Chain_Final_Validation_Execution_Report_20261202.md): 1110/1111 PASS, row 1110 RED past all premises; 1109/1109 inherited logs equal (641 exact, 468 N1-only), row 1111 N1-only PASS, row 1110 unequal; membership 1192 (81 deferred). Frozen positive hypothesis falsified (`SelfIntersectingFace` at faces 2367, 6338, 2397; `FlippedFace` at face 6338), no accepted-green loss or product defect established. Result `15653730204`, candidate `15646342211`, reference `15588641665`. Prior TB-REV-212 accepted on its 1109-row scope. TB209 STOP, historical CE4 RED and UU3 frozen replay ruling retained. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O50 open; O53 four-sided domain gap; HH1 carried. UU3 discharged for the frozen replay scope only. YY4/YY5 carried; YY5 after 65D. AB2–AB3 accepted on the chain logical-record model; production-wide HH2 remains open. B1 held; B2 unmeasured; J6 not exercised. OO4/RR3 open. |
| Executor | TB213 executor `633beb8078729bb04913b86a9c4c01f08e6d77c5`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. |
| Terminal execution request | TB213 `m6-cp3-tb213-sphere-chain-final-validation`, run 46960275736, job 143746423738, result `15653730204`, event `640bf7c5ea38cc8fe48578fa23d4f901d697a907`. Execution STOP; independent review adjudicates the failure; no gate acceptance. |
| First unresolved question | `M6-CP3-CB-255-P13-POSITIVE-WEIGHT-SQUARE-MAP` (NEXT): apply the frozen exact diff (sha256 `d74a9b0f…`) compile-only, STOP on any mismatch; then TB-EXEC-214 (row 1110 RED→PASS; 1112 falsifies the weight hypothesis). OO4 is on the critical path. |

## Mandatory next turn

- **COMPLETE:** [`M6-CP3-DEFN-P13-REGION-LIFT-VALIDITY`](Architecture_M6_CP3_DEFN_P13_Region_Lift_Validity_20261203.md): weight design L1, inherited census L2, rulings R1/R2; CB-255 and TB-EXEC-214 frozen; runtime-free.

- **ADJUDICATED:** [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md) terminal STOP; 1109 inherited rows preserved; see the [adversarial review](Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md) (OO4).

Owner Certified-vs-D1 decision PENDING; required before the 65D flip.

```text
NEXT_TURN: M6-CP3-CB-255-P13-POSITIVE-WEIGHT-SQUARE-MAP
Owner: implementation; compile-only; apply exact diff only.
Authority: Architecture_M6_CP3_DEFN_P13_Region_Lift_Validity_20261203.md; Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md (AF1–AF5); gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md (sha256 605525381a45a5c2e42babe5b2d6c56b538d2521383bdd5f7b4e82e825259f23).
Do: verify Architecture_M6_CP3_CB255_P13_Positive_Weight_Square_Map_Exact.diff sha256 d74a9b0f836f896b66e66a760f74187fa5e4e3b7bb84f2bc45083cd790f07420 (49,896 B, +570/-158, 4 paths); git apply --check then apply on base blobs RegionSquareMap.h a01b9097, RegionSquareMap.cpp f44c76bc, RegionQuadMeshChain.cpp d88fd151, tests/SurfaceCellTracingDisplayTests.cpp d5b97288; confirm post blobs 286b718d, 2e1ccb74, 8ee69460, fc7b7b22; compile all gate binaries with CI flags; commit exactly the diff. STOP on hash/apply/blob mismatch or compile error; do not edit the diff.
Then: TB-EXEC-214 (TSV 606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22, 1114 rows, membership 1195; comparator TB213 result 15653730204 under N1/N2 only; per-row expectations per manifest: 1110 RED->PASS, 1085 byte-equal under N1, named-field changes only in 1045/1050/1072/1083/1086; premise failure or square-map refusal on the sphere is STOP; 1112/1083/1110-geometry RED falsifies the weight hypothesis, not the product; 1042/1051/1085/1113/1114 RED or any unregistered difference is a derivation error; elapsed >600 s per row is a cost STOP, no rerun) -> TB-REV-214 -> DEFN-P13-REGION-LIFT-CERTIFICATE -> CB-256 -> TB-EXEC-215 -> TB-REV-215 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: run tests or the gate in the CB turn, edit diffs/tests/TSV, change validators/optimizer/pipeline, add the lifted-quad certificate, add a caller or option field, decide the tier, promote CP3/497/D0/H4/V5.
```

## Turn Sequence

1. DEFN-P13-REGION-LIFT-VALIDITY COMPLETE (CB-255 frozen; not applied, not compiled).
2. CB-255 NEXT (compile-only, exact diff only), then TB-EXEC-214, then TB-REV-214.
3. DEFN-P13-REGION-LIFT-CERTIFICATE (fail-closed lifted-quad certificate, typed Rejected), then CB-256, TB-EXEC-215, TB-REV-215.
4. DEFN-P13-QUAD-LINEAGE (R5d).
5. DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a–e).
6. Hard-feature scope DEFN.
7. Isolation-seam sheet authority.
8. DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate).
9. Owner Certified-vs-D1.
10. 65D flip DEFN.
11. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md); [TB213 execution report](Architecture_M6_CP3_TB213_Sphere_Chain_Final_Validation_Execution_Report_20261202.md); [sphere validation DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Final_Validation_20261202.md); [CB-254 build](Architecture_M6_CP3_CB254_P13_Sphere_Chain_Final_Validation_Code_Build_Record_20261202.md); [TB-EXEC-213 exact manifest](gates/Architecture_M6_CP3_CB254_TB213_Sphere_Chain_Final_Validation_Exact_Manifest.md); [TB-REV-212](Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md); [TB212 execution report](Architecture_M6_CP3_TB212_Chain_Mesh_Source_Provenance_Execution_Report_20261202.md); [CB-253 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-213-folded-cb253); [TB-EXEC-212 exact manifest](gates/Architecture_M6_CP3_CB253_TB212_Chain_Mesh_Source_Provenance_Exact_Manifest.md); [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md); [TB211 execution report](Architecture_M6_CP3_TB211_Dispatch_Outcome_Classifier_Execution_Report_20261202.md); [CB-252 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-212-folded-cb252); [TB-EXEC-211 manifest](gates/Architecture_M6_CP3_CB252_TB211_Dispatch_Outcome_Classifier_Exact_Manifest.md); [TB-REV-210](Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md); [TB-EXEC-210 exact manifest](gates/Architecture_M6_CP3_CB251_TB210_Seam_Mesh_Demand_Admission_Exact_Manifest.md); [TB-REV-209R](Architecture_M6_CP3_TB_REV_209R_Summed_Admission_Witness_Correction_Independent_Review_20261201.md); [slice authority](Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_Blocker_Resolution_20261201.md); [TB209R execution](Architecture_M6_CP3_TB209R_Summed_Admission_Witness_Correction_Execution_Report_20261201.md); [CB-250 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-210-folded-cb250); [TB-REV-209](Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md); [TB209 execution](Architecture_M6_CP3_TB209_Summed_Resource_Admission_Execution_Report_20261201.md); [CB-249 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-209r-folded-cb249); [CB-248 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-209r-folded-cb248); [TB-REV-208R](Architecture_M6_CP3_TB_REV_208R_Immutable_Replay_Independent_Review_20261201.md); [TB208R execution](Architecture_M6_CP3_TB208R_Immutable_Replay_Execution_Report_20261201.md); [TB-REV-208 adversarial review](Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md); [TB-REV-208](Architecture_M6_CP3_TB_REV_208_Component_Output_Equality_Independent_Review_20261201.md); [TB208 execution](Architecture_M6_CP3_TB208_Component_Output_Equality_Execution_Report_20261201.md); [CB-247 build](Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Code_Build_Record_20261201.md); [CB-246 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb246); [CB-245 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb245); [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md); [TB207 execution](Architecture_M6_CP3_TB207_Fill_Capacity_Component_Order_Execution_Report_20261201.md); [CB-244 build](Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Code_Build_Record_20261201.md); [CB-243 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb243); [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md); [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md); [CB-242 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-207-folded-cb242); [TB-REV-205](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md); [TB205 execution](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md); [CB-241 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-206-folded-cb241); [CB-240 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-205-folded-cb240); [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md). Earlier exact evidence is indexed by the current review, current execution report, [CHANGELOG](../../CHANGELOG.md), and [regression tracker](Regression_Root_Cause_Tracker.md).

0. [ORIENTATION.md](ORIENTATION.md) — project context, read first.
1. [ROADMAP.md](ROADMAP.md) — milestone position only.
2. This handoff. Earlier CB/TB/RA records and diffs: [folded index](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17). [RA-245/246](Architecture_M6_CP3_TB126_P13_Edge_Terminal_Correction_Independent_Review_20261117.md), [TB127 Review/RA-247](Architecture_M6_CP3_TB127_P13_Guard_And_Rotation_Locus_Independent_Review_20261117.md) and [RA-244](Architecture_M6_CP3_DEFN_P13_Edge_Terminal_Equivalence_Decision_Review_20261117.md) retain earlier evidence obligations.
3. [Architecture_M6_Frozen_Definitions.md](Architecture_M6_Frozen_Definitions.md), [DESIGN.md](DESIGN.md), [tracker](Regression_Root_Cause_Tracker.md) and [TODO](../../TODO.md).
4. [Historical record index](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17) resolves superseded filenames; old turn ladders and navigation preimages are history only, not instructions. CB84 Linux Vase diagnostic timing attempt, CB121A 16-row fan-resolver plan and CB102 withdrawn. Reviews runtime-free; no deprecated scratch-build authorization. D6 pending, chain switch off.

**Review tooling:** `tools/review_check.py authority <sha>` and `tools/review_check.py boundary`, `tools/selector_probe.py` and `tools/fixture_probe.py`; see [tools/README.md](tools/README.md). Consult original normative definitions and [LESSONS.md](LESSONS.md) before any later evidence or semantic decision.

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

At authorized closeout, **replace** current authority, next action, conditional successor and context **in place**. Keep the durable purpose/policy/load/lesson sections. Archive completed changes in `CHANGELOG.md`, evidence in reports/tracker, tasks in `TODO.md`. Never append a second `CURRENT` section, a transcript or old turn ladder. The mandatory end checklist and `Durable_Handoff_Policy.md` govern `STATUS` closeout.
