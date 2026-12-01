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
| Currency | 2026-12-01 UTC. [TB-REV-208](Architecture_M6_CP3_TB_REV_208_Component_Output_Equality_Independent_Review_20261201.md) classifies TB208 CE4 RED (rows 645/669/686/1006; 1093/1093 tests PASS; no gate credit; UU3 open). [TB-REV-208 adversarial review](Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md) proposes a deterministic flush-point shift after CB-245 (YY1). [TB208R execution](Architecture_M6_CP3_TB208R_Immutable_Replay_Execution_Report_20261201.md) completed 1093/1093 PASS, all 1093 raw logs equal under N1/N2 (760 exact, 333 N1 only); independent adjudication pending. Owner Certified-vs-D1 PENDING. CP2 491/491; stable 67/17/50, debt1/deferred81. No promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. TB208 candidate `15460192167` (ZIP `1d5eb089dc8311c9f53e03a0027997451e9a54fbd24751b8c383c67dd7254234`). Earlier CB source and candidate identities are in their records and CHANGELOG. |
| Current TB evidence | [TB208R execution](Architecture_M6_CP3_TB208R_Immutable_Replay_Execution_Report_20261201.md): result 15471809702, run 46617182017, 2194/2194 checks; 1093/1093 PASS; all raw logs equal to TB208 (760 exact, 333 N1, zero unequal), ten equal receipts, exact membership and non-log-hash ledger, zero fragment tokens. [TB208 execution](Architecture_M6_CP3_TB208_Component_Output_Equality_Execution_Report_20261201.md): result 15462494323, run 46595867886, 2194/2194 checks; 1093/1093 PASS; CE4 strict comparison FAIL (586 exact, 501 N1, four unequal: 645/669/686/1006); zero candidate fragment tokens, ten exact receipts; 1092/1093 and 1087 PASS. No gate credit; UU3 open. Membership 1174. Last independently accepted [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md) 1091/1091 only. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O51 pinned; O52 quality; O50 open; O53 four-sided domain gap; HH1 carried. PP1/RR2/RR1, NN3a/NN4a and SS1 hold their pinned dispositions on prior scopes. HH2 production aggregate admission open (AC2/SA3; preflight scratch also requires accounting). GG3 latent chained-span refusal and boundary-phase budget carried. B1 held; B2 unmeasured; J6 not exercised. OO3 accepted for the pinned sphere; OO4/RR3 open (two quad hits, six pair hits, one opposed normal; regions 1 and 7). UU3: row 1091 PASS for specified fields; matched rejection permitted and full lineage/stages omitted. Full produced-output equality remains open. TB207 N3 diagnostic order drift at 164/172/176/179; TB208 has zero fragment records but four strict merged-log differences at 645/669/686/1006; independent reconstruction matches recorded values and ordered remainder; CE4 remains RED. TB208 inherited case-wall −33.05%, uncontrolled runners, cause unknown. TB208R reproduces all four prior CE4 RED rows under N1 only; YY1 supported, adjudication and UU3 closure pending TB-REV-208R. No new stable event. |
| Executor | TB208 executor `c5cffa3857648975bedd6d76746af925cab593a0`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. |
| Terminal execution request | TB208R `m6-cp3-tb208r-immutable-replay`, run 46617182017, job 142537472752, result 15471809702. Workflow and strict replay comparison PASS; event `f52b9eedf58fc20022cb500e4569f4f1daf1f870`. TB208 historical CE4 comparison failed. |
| First unresolved question | `M6-CP3-TB-REV-208R`: independently adjudicate the equal immutable replay, YY1 and UU3; owner Certified-vs-D1 PENDING; 65D, O53/HH1, GG3 and Vase follow. |

## Mandatory next turn

- **COMPLETE:** … → TB-EXEC-208 (1093/1093 PASS; CE4 RED) → TB-REV-208 (independent; CE4 classification) → [TB-REV-208 adversarial review](Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md) (YY1–YY5) → [TB208R execution](Architecture_M6_CP3_TB208R_Immutable_Replay_Execution_Report_20261201.md) (strict replay PASS; review pending). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [TB-REV-208 adversarial review](Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md): YY1 predicts a deterministic flush-point shift after CB-245; the equal replay supports it. Independent TB-REV-208R adjudication is next. Per-stream capture and library-diagnostics gating are carried.

Owner Certified-vs-D1 decision PENDING before 65D.

```text
NEXT_TURN: M6-CP3-TB-REV-208R
Owner: independent TB review only; runtime-free, no rebuild or source/test/selector/harness/workflow change.
Authority: Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md YY1–YY5 and frozen replay rules; Architecture_M6_CP3_TB208R_Immutable_Replay_Execution_Report_20261201.md; prior TB208 execution and independent review.
Do: independently reopen result 15471809702 (run 46617182017) and TB208 result 15462494323, exact candidate 15460192167, frozen gate TSV c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470. Verify source/package identity, 1093/1093 PASS, membership/selector and ten receipt hashes, ledger fields and per-row raw hashes, zero M3_CP4AB_FRAGMENT_DIAG tokens, all merged raw logs equal under N1/N2 only. Re-derive YY1 from evidence; verify rows 1092/1093 and remaining UU3 obligations before acceptance. No retrospective CE4 credit.
Then: if independently accepted, YY1 deterministic on the measured replay, TB208 becomes the merged-log reference and UU3 closes on rows 1092/1093 plus replay; if unequal, DEFN-P13-STREAM-OUTPUT-EVIDENCE per TB-REV-208. Owner Certified-vs-D1 decision (any time) -> DEFN 65D (SA3/AC2 summed admissions, option-off, 27-row timing, flip after UU3; per-stream capture YY4 adopted at first harness change) -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch; YY5 library-diagnostics gating DEFN carried after 65D.
Do not: rebuild, change product/test/harness/comparator or historical gates, add normalizations, grant TB208 CE4 credit retrospectively, decide the tier, wire admission, change phi weights/solver, change dispatch/veto, A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken validator/tests, promote CP3/497/D0/H4/V5.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE (execution) | `M6-CP3-TB-EXEC-208R-IMMUTABLE-REPLAY` | Identical TB208 package; 1093/1093 PASS; all merged raw logs equal under N1/N2 only. Independent acceptance pending. |
| 2 NEXT | `M6-CP3-TB-REV-208R` | Independently adjudicate YY1/UU3. Equal: TB208 becomes merged-log reference, UU3 closes if accepted. Unequal: `DEFN-P13-STREAM-OUTPUT-EVIDENCE`. |
| 3 | Owner Certified-vs-D1 decision (any time) | — |
| 4 | DEFN 65D | SA3/AC2 summed admissions; option-off, 27-row timing, flip after UU3; per-stream capture (YY4) at the first harness change. |
| 5 | O53/HH1 → GG3 → Vase → O50 → O41 and the switch | YY5 library-diagnostics DEFN after 65D. |

Not allowed in any of these: rebuilding, changing product, test, harness or comparator code, adding normalizations, changing A3 counts or breakpoints or corner ownership, deleting slivers, repairing B1 or the fallback, weakening the validator, deciding the tier without the owner, raising the budget, or promoting CP3/497/D0/H4/V5.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB208R execution](Architecture_M6_CP3_TB208R_Immutable_Replay_Execution_Report_20261201.md); [TB-REV-208 adversarial review](Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md); [TB-REV-208](Architecture_M6_CP3_TB_REV_208_Component_Output_Equality_Independent_Review_20261201.md); [TB208 execution](Architecture_M6_CP3_TB208_Component_Output_Equality_Execution_Report_20261201.md); [CB-247 build](Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Code_Build_Record_20261201.md); [CB-246 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb246); [CB-245 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb245); [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md); [TB207 execution](Architecture_M6_CP3_TB207_Fill_Capacity_Component_Order_Execution_Report_20261201.md); [CB-244 build](Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Code_Build_Record_20261201.md); [CB-243 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb243); [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md); [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md); [CB-242 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-207-folded-cb242); [TB206 exact manifest](gates/Architecture_M6_CP3_CB242_TB206_Staged_Fill_Resource_Admission_Exact_Manifest.md); [TB-REV-205](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md); [TB205 execution](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md); [CB-241 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-206-folded-cb241); [CB-240 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-205-folded-cb240); [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md); [TB-REV-203 corrective authority](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md); [TB203 execution](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md); [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md); [TB202R execution](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md); [TB-REV-201 adv.](Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md); [TB-REV-201](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md); [A4 sphere assembly DEFN](Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md); [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md). Earlier exact evidence is indexed by the current review, current execution report, [CHANGELOG](../../CHANGELOG.md), and [regression tracker](Regression_Root_Cause_Tracker.md).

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
