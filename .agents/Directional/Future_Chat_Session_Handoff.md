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
| Currency | 2026-12-01 UTC. [TB-REV-210](Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md): 1102/1102 independently accepted for the frozen test gate only; 645 exact, 457 N1-only, zero additional N1/N2 or unequal logs; membership 1183 (81 deferred). AB2–AB3 accepted for the existing staged chain logical-record model, with corrected static derivation. TB209 STOP and historical CE4 RED retained. UU3 discharged on the frozen replay scope only. CP2 491/491; stable 67/17/50, debt1/deferred81. No CP3/497/D0/H4/V5 or production promotion. Owner Certified-vs-D1 PENDING before the flip. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. [CB-251 build](Architecture_M6_CP3_CB251_P13_Seam_Mesh_Demand_Admission_Code_Build_Record_20261201.md): source `2bf74c9139ccca589064e4a23d0cab408d951800`, candidate `15537711600`, compile PASS, no runtime. CB-250 source `881336779d93912cf021201ecdec2913dcc5f2ce`, candidate `15507548501`, compile PASS; [build record](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-210-folded-cb250). CB-249 source `550f4b533fed55f6440ab89c538f627e14d115f6`, candidate `15492822742`, compile PASS; [build record](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-209r-folded-cb249). CB-248 candidate `15490553524`; [build record](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-209r-folded-cb248). |
| Current TB evidence | [TB210 execution report](Architecture_M6_CP3_TB210_Seam_Mesh_Demand_Admission_Execution_Report_20261201.md): 1102/1102 PASS; all logs equal (645 exact, 457 N1-only). Result `15541791880`, candidate `15537711600`, reference `15512851985`. Independent review accepted on the frozen gate only. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O50 open; O53 four-sided domain gap; HH1 carried. UU3 discharged for the frozen replay scope only. YY4/YY5 carried; YY5 after 65D. AB2–AB3 accepted on the chain logical-record model; production-wide HH2 remains open. B1 held; B2 unmeasured; J6 not exercised. OO4/RR3 open. |
| Executor | TB210 executor `2bf74c9139ccca589064e4a23d0cab408d951800`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. |
| Terminal execution request | TB210 `m6-cp3-tb210-seam-mesh-demand-admission`, run 46742003861, job 142982037762, result `15541791880`, event `7852fc19866ac015e33f927d380466ae7981f5ca`. Execution PASS; independent review accepted on the frozen gate only. |
| First unresolved question | `M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER`: separate option and caller definitions per AB4. |

## Mandatory next turn

- **ADVERSARIAL:** `M6-CP3-TB-REV-209R` — [adversarial review](Architecture_M6_CP3_TB_REV_209R_Adversarial_Review_20261201.md); WC2 concurred; AB2 inserts the seam/mesh admission before the caller.

- **COMPLETE:** `M6-CP3-TB-REV-210` — [TB-REV-210](Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md); no production credit.

- **COMPLETE:** `M6-CP3-TB-EXEC-210` — execution PASS; independent review accepted on the frozen gate only. See the current TB evidence above.

- **COMPLETE:** [CB-251](Architecture_M6_CP3_CB251_P13_Seam_Mesh_Demand_Admission_Code_Build_Record_20261201.md); compile-only PASS.

- **COMPLETE:** `M6-CP3-DEFN-P13-SEAM-MESH-DEMAND-ADMISSION` (AB2 seam/mesh admission; CB-251 diff and TB-EXEC-210 manifest frozen; [DEFN record](Architecture_M6_CP3_DEFN_P13_Seam_Mesh_Demand_Admission_20261201.md); [manifest](gates/Architecture_M6_CP3_CB251_TB210_Seam_Mesh_Demand_Admission_Exact_Manifest.md)).

- **COMPLETE:** `M6-CP3-TB-REV-209R` (WC2 accepted for the test gate only); `M6-CP3-TB-EXEC-209R` (1098 rows, equal to TB209 under N1 only); `M6-CP3-CB-250` and `M6-CP3-DEFN-P13-SUMMED-ADMISSION-WITNESS-CORRECTION` (test-only correction; [DEFN record](Architecture_M6_CP3_DEFN_P13_Summed_Admission_Witness_Correction_20261201.md)).

Owner Certified-vs-D1 decision PENDING; required before the 65D flip.

```text
NEXT_TURN: M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER
Owner: definition only; runtime-free.
Authority: Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md; Architecture_M6_CP3_DEFN_P13_Seam_Mesh_Demand_Admission_20261201.md; Architecture_M6_CP3_TB_REV_209R_Adversarial_Review_20261201.md (AB4); Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_Blocker_Resolution_20261201.md.
Do: Freeze at least two separate CBs: (1) default-off option and typed decline taxonomy, no caller; prove whether options participate in digests or receipts; (2) component-path caller. Specify option-on replacement versus parallel record and propagate typed declines, including budget refusal, to disposition. Preserve exact option-off equality on every frozen row and require a non-vacuous option-on product-path witness. Preserve the corrected static bound premises and the existing four-stage budget. Carry the inaccurate five-rational source comment for correction in an authorized CB.
STOP: missing or untyped decline; silent fallback; option-off difference; no product reach; missing resource authority or failure of the corrected bound premises. No caller implementation, compile, runtime or tier decision in this DEFN.
Then: its CBs/TB/REV → owner Certified-vs-D1 → 65D flip DEFN (27-row timing, O50 retirement, Amendment-19 flags, tier quality acceptance) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Do not: change budget, dispatch, veto, phi, A3 counts, breakpoints, corner ownership, tests or validator; decide the tier; promote CP3/497/D0/H4/V5.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE | `M6-CP3-DEFN-P13-SEAM-MESH-DEMAND-ADMISSION` | Runtime-free DEFN; CB-251 diff and TB-EXEC-210 manifest frozen. |
| 2 COMPLETE | `M6-CP3-CB-251-P13-SEAM-MESH-DEMAND-ADMISSION` | Exact diff; compile PASS only. |
| 3 COMPLETE | `M6-CP3-TB-EXEC-210`; `M6-CP3-TB-REV-210` | Frozen test gate and scoped AB2–AB3 acceptance. |
| 4 NEXT | `M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER` | At least two CBs (option and declines; caller), then their TB and REV. |
| 5 | Owner Certified-vs-D1, then the 65D flip DEFN | 27-row timing, O50 retirement, Amendment-19 flags, tier quality acceptance. |
| 6 | YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch | — |

Not allowed in any of these: changing A3 counts or breakpoints or corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, deciding the tier without the owner, changing dispatch, the veto or φ, raising the budget, promoting CP3/497/D0/H4/V5.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB-REV-210](Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md); [TB210 execution report](Architecture_M6_CP3_TB210_Seam_Mesh_Demand_Admission_Execution_Report_20261201.md); [CB-251 build](Architecture_M6_CP3_CB251_P13_Seam_Mesh_Demand_Admission_Code_Build_Record_20261201.md); [TB-EXEC-210 exact manifest](gates/Architecture_M6_CP3_CB251_TB210_Seam_Mesh_Demand_Admission_Exact_Manifest.md); [TB-REV-209R](Architecture_M6_CP3_TB_REV_209R_Summed_Admission_Witness_Correction_Independent_Review_20261201.md); [slice authority](Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_Blocker_Resolution_20261201.md); [TB209R execution](Architecture_M6_CP3_TB209R_Summed_Admission_Witness_Correction_Execution_Report_20261201.md); [CB-250 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-210-folded-cb250); [TB-REV-209](Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md); [TB209 execution](Architecture_M6_CP3_TB209_Summed_Resource_Admission_Execution_Report_20261201.md); [CB-249 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-209r-folded-cb249); [CB-248 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-209r-folded-cb248); [TB-REV-208R](Architecture_M6_CP3_TB_REV_208R_Immutable_Replay_Independent_Review_20261201.md); [TB208R execution](Architecture_M6_CP3_TB208R_Immutable_Replay_Execution_Report_20261201.md); [TB-REV-208 adversarial review](Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md); [TB-REV-208](Architecture_M6_CP3_TB_REV_208_Component_Output_Equality_Independent_Review_20261201.md); [TB208 execution](Architecture_M6_CP3_TB208_Component_Output_Equality_Execution_Report_20261201.md); [CB-247 build](Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Code_Build_Record_20261201.md); [CB-246 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb246); [CB-245 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb245); [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md); [TB207 execution](Architecture_M6_CP3_TB207_Fill_Capacity_Component_Order_Execution_Report_20261201.md); [CB-244 build](Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Code_Build_Record_20261201.md); [CB-243 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb243); [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md); [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md); [CB-242 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-207-folded-cb242); [TB206 exact manifest](gates/Architecture_M6_CP3_CB242_TB206_Staged_Fill_Resource_Admission_Exact_Manifest.md); [TB-REV-205](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md); [TB205 execution](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md); [CB-241 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-206-folded-cb241); [CB-240 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-205-folded-cb240); [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md); [TB-REV-203 corrective authority](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md); [TB203 execution](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md); [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md); [TB202R execution](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md); [TB-REV-201 adv.](Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md); [TB-REV-201](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md); [A4 sphere assembly DEFN](Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md); [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md). Earlier exact evidence is indexed by the current review, current execution report, [CHANGELOG](../../CHANGELOG.md), and [regression tracker](Regression_Root_Cause_Tracker.md).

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
