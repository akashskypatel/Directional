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
| Currency | 2026-12-02 UTC. TB-REV-211 accepts the 1105-row frozen gate and isolated DR4 classifier; AC2 comment correction verified. Owner Certified-vs-D1 PENDING. CP2 491/491; stable 67/17/50, debt1/deferred81. No promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-252 source `ef60317247e41edc5a3fe682f5cdfb7571ef2b0f` (compile PASS; candidate `15567105363`; [build record](Architecture_M6_CP3_CB252_P13_Dispatch_Outcome_Classifier_Code_Build_Record_20261202.md)). |
| Current TB evidence | [TB211 execution report](Architecture_M6_CP3_TB211_Dispatch_Outcome_Classifier_Execution_Report_20261202.md): 1105/1105 PASS, 1105 log matches (593 exact, 512 N1), 1186 members. Result `15570169891`, candidate `15567105363`, reference `15541791880`. Independent review: [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md). |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O50 open; O53 four-sided domain gap; HH1 carried. UU3 discharged for the frozen replay scope only. YY4/YY5 carried; YY5 after 65D. AB2–AB3 accepted on the chain logical-record model; production-wide HH2 remains open. B1 held; B2 unmeasured; J6 not exercised. OO4/RR3 open. |
| Executor | TB211 executor `ef60317247e41edc5a3fe682f5cdfb7571ef2b0f`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. |
| Terminal execution request | TB211 `m6-cp3-tb211-dispatch-outcome-classifier`, run 46804100946, job 143197863364, result `15570169891`, event `2a6344d898bf1248db761e6ef8e4e1f478f6a9e9`. Execution and independent review PASS on frozen gate only. |
| First unresolved question | `M6-CP3-DEFN-P13-CHAIN-MESH-PROVENANCE` (AD2): decide the producer-level insertion with citations; freeze only CB-253 (pure conversion) and TB-EXEC-212; then TB-REV-212, the caller DEFN and the degraded-region producer (hard pre-flip gate). |

## Mandatory next turn

- **ADVERSARIAL:** `M6-CP3-TB-REV-211` — [adversarial review](Architecture_M6_CP3_TB_REV_211_Adversarial_Review_20261202.md); gate concurred; AD2 amends DR6: decide producer-level insertion before any provenance mapping.

- **COMPLETE:** CB-252 (`ef6031724`), TB-EXEC-211 (gate) and [DISPATCH-OPTION-OFF-CALLER DEFN](Architecture_M6_CP3_DEFN_P13_Dispatch_Option_Off_Caller_20261201.md); earlier TB-EXEC-210 and TB-REV-210 (no production credit).

Owner Certified-vs-D1 decision PENDING; required before the 65D flip.

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-MESH-PROVENANCE
Owner: definition only; runtime-free.
Authority: Architecture_M6_CP3_TB_REV_211_Adversarial_Review_20261202.md (AD2, amends DR6); Architecture_M6_CP3_DEFN_P13_Dispatch_Option_Off_Caller_Blocker_Resolution_20261201.md (DR1-DR5); Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md; DESIGN.md §5.3, §6.5.
Do: first decide the insertion level with citations: (i) producer level (preferred): exact mapping from RegionQuadChainProducts to the producer product consumed downstream of build_surface_cell_network (traceNetwork.phaseFront, RemeshPipeline.cpp:13113-13121), naming every downstream-read field and how the chain supplies it exactly, incl. hard-feature rails and vertex chart authority (:17598-17611); (ii) final-mesh level only if (i) is impossible: ExactSourcePoint->SurfacePoint provenance, a lineage kind preserving hard-feature rails and chart authority, and re-validation. Freeze only the first CB: a pure conversion function with no caller plus sphere-chain witnesses (non-vacuous, falsifiers named), and the TB-EXEC-212 manifest (rows appended, RR4 asserted, rows 1-1105 raw-equal to TB211 15570169891 under N1/N2 only, new rows' exact output derived). List any further CBs as numbered successors without freezing them. Verify diff applies on HEAD; -fsyntax-only is not compile evidence.
STOP: no level possible without bypassing validation or dropping hard-feature/chart constraints; a downstream field the chain cannot supply exactly; a need for a caller or option field in this CB.
Then: CB-253 -> TB-EXEC-212 -> TB-REV-212 -> [further conversion CBs] -> DEFN-P13-DISPATCH-COMPONENT-CALLER (+CB/TB/REV) -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: build or run binaries, apply diffs to the branch, add a caller or option field, change dispatch/veto/phi/budget/admission/validator, decide the tier, weaken tests, promote CP3/497/D0/H4/V5.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 NEXT | `M6-CP3-DEFN-P13-CHAIN-MESH-PROVENANCE` | Decide the AD2 insertion level (producer preferred); freeze only CB-253 and TB-EXEC-212. |
| 2 | CB-253 → `M6-CP3-TB-EXEC-212` → `M6-CP3-TB-REV-212` | Pure conversion, no caller; further CBs listed as numbered successors. |
| 3 | `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER` (+ CB/TB/REV) | Default-off option; caller at the producer level. |
| 4 | `M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER` slices | Hard gate before the flip. |
| 5 | Owner Certified-vs-D1, then the 65D flip DEFN | Per-disc dispatch, 27-row timing, O50 retirement, Amendment-19 flags, tier quality acceptance. |
| 6 | YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch | — |

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md); [TB211 execution report](Architecture_M6_CP3_TB211_Dispatch_Outcome_Classifier_Execution_Report_20261202.md); [CB-252 build](Architecture_M6_CP3_CB252_P13_Dispatch_Outcome_Classifier_Code_Build_Record_20261202.md); [TB-EXEC-211 manifest](gates/Architecture_M6_CP3_CB252_TB211_Dispatch_Outcome_Classifier_Exact_Manifest.md); [TB-REV-210](Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md); [TB210 execution report](Architecture_M6_CP3_TB210_Seam_Mesh_Demand_Admission_Execution_Report_20261201.md); [CB-251 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-211-folded-cb251); [TB-EXEC-210 exact manifest](gates/Architecture_M6_CP3_CB251_TB210_Seam_Mesh_Demand_Admission_Exact_Manifest.md); [TB-REV-209R](Architecture_M6_CP3_TB_REV_209R_Summed_Admission_Witness_Correction_Independent_Review_20261201.md); [slice authority](Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_Blocker_Resolution_20261201.md); [TB209R execution](Architecture_M6_CP3_TB209R_Summed_Admission_Witness_Correction_Execution_Report_20261201.md); [CB-250 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-210-folded-cb250); [TB-REV-209](Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md); [TB209 execution](Architecture_M6_CP3_TB209_Summed_Resource_Admission_Execution_Report_20261201.md); [CB-249 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-209r-folded-cb249); [CB-248 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-209r-folded-cb248); [TB-REV-208R](Architecture_M6_CP3_TB_REV_208R_Immutable_Replay_Independent_Review_20261201.md); [TB208R execution](Architecture_M6_CP3_TB208R_Immutable_Replay_Execution_Report_20261201.md); [TB-REV-208 adversarial review](Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md); [TB-REV-208](Architecture_M6_CP3_TB_REV_208_Component_Output_Equality_Independent_Review_20261201.md); [TB208 execution](Architecture_M6_CP3_TB208_Component_Output_Equality_Execution_Report_20261201.md); [CB-247 build](Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Code_Build_Record_20261201.md); [CB-246 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb246); [CB-245 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb245); [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md); [TB207 execution](Architecture_M6_CP3_TB207_Fill_Capacity_Component_Order_Execution_Report_20261201.md); [CB-244 build](Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Code_Build_Record_20261201.md); [CB-243 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb243); [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md); [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md); [CB-242 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-207-folded-cb242); [TB206 exact manifest](gates/Architecture_M6_CP3_CB242_TB206_Staged_Fill_Resource_Admission_Exact_Manifest.md); [TB-REV-205](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md); [TB205 execution](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md); [CB-241 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-206-folded-cb241); [CB-240 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-205-folded-cb240); [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md); [TB-REV-203 corrective authority](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md); [TB203 execution](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md); [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md); [TB202R execution](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md); [TB-REV-201 adv.](Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md); [TB-REV-201](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md); [A4 sphere assembly DEFN](Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md); [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md). Earlier exact evidence is indexed by the current review, current execution report, [CHANGELOG](../../CHANGELOG.md), and [regression tracker](Regression_Root_Cause_Tracker.md).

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
