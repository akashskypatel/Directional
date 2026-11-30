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
| Currency | 2026-11-30 UTC. [CB-242 build](Architecture_M6_CP3_CB242_P13_Staged_Fill_Resource_Admission_Code_Build_Record_20261130.md) passes compile-only (SA1/SA2), no runtime. [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md) PASS 1089/1089, membership 1170; [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md) independently accepted for the test gate only. [Definition](Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md) SA3 carried to 65D. Owner Certified-vs-D1 decision PENDING. CP2 491/491; stable 67/17/50, debt1/deferred81. No production, V5/CP3/497/D0/H4 promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-242 source `d06f547500a6f2885681a3ef6c8278fb8d22cc6a`, candidate `15403395363` ZIP `7db0cd5b375d38ee84daf80d45f7dec85e437df84272385c9384b57d3517a9c4`; run `46469434450`, job `142027340889`, 28/28 checks, GMP/GMPXX, no runtime. |
| Current TB evidence | [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md): result 15409955915, ZIP `b65cea89624419647ccfe64e7fe92d4e853db7ca82acb7d7d5285bbc894f3443`; 1086 inherited equal, nine exact receipt groups, three new PASS, independently accepted by [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md). [TB-REV-205](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md), accepted 1086/1086 test gate only. [TB205 execution](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md): result 15386196133, ZIP `8965f5857712938700203e73cedaf565fcacafad119d1644335f39e245c479fb`; comparator 15364252863. No acceptance promotion beyond test gate. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O51 pinned; O52 quality; O50 open; O53 four-sided domain gap; HH1 carried. PP1/RR2 exactly-once seam/side/origin and orientation refusal guards 1073–1077 PASS; exact span binding remains baseline-validator authority. RR1 row-permutation 1078 PASS; HH2 resource guards 1079–1082 executed PASS; SS1 discharged by TB-REV-203R for the isolated multiplication guard; HH2 production aggregate admission remains open. GG3 latent chained-span refusal and boundary-phase budget control carried; NN3a discharged on its frozen contract; NN4a charged loops and pinned guards accepted. TB203 inherited timing +62.03%; TB203R total wall −41.81% vs TB203, uncontrolled hosted runners, non-stable observation, cause unknown. B1 held; B2 unmeasured; J6 not exercised. OO3 accepted for the pinned sphere; OO4 census recorded: two quad hits, six pair hits, one opposed normal; regions 1 and 7. Census independently verified within validator scope; no tier decision. N3 drift rows 172/174 previously observed; TB206 rows 176/1084. Inherited case-wall +22.96% vs TB205, uncontrolled timing observation. Narrow QC2 accepted, UU3 cross-process proof open. QD1 rejects the compression-tail hypothesis; QD2 test-side positive-weight map removes the measured hits on the pinned sphere. Product quality and owner tier remain open. |
| Executor | TB206 semantic and executor source `d06f547500a6f2885681a3ef6c8278fb8d22cc6a`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. TB205 source `420cb6ce3fdf437eb283d64fbf6b84c4fb4f074e`. |
| Terminal execution request | TB206 `m6-cp3-tb206-exec`, event `9866c4c46ee653110572bb2369d2ff346ad6dea4`, request SHA-256 `6d0fb879feabf9cd8bc90f0b4792c136f65c021bf81d2515d215c855831da015`. Run 46478537871, job 142059519634, result 15409955915. Success. [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md). |
| First unresolved question | Owner Certified-vs-D1 decision PENDING. Next: owner decision; canonical successor UNKNOWN. 65D carries SA3 with UU3 before the flip; O53/HH1, GG3, Vase and O50 follow. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-205 (1086/1086, frozen test gate only) → successor determination → [staged resource admission DEFN](Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md) (SA1–SA3; CB-242 diff, TSV 1089 rows and manifest frozen) → [CB-242 compile](Architecture_M6_CP3_CB242_P13_Staged_Fill_Resource_Admission_Code_Build_Record_20261130.md) → [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md) → [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md) (frozen test gate only). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [staged resource admission DEFN](Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md): fill-stage admission before allocation, aggregate after triangulation, `embeds` resolved by documentation, 65D carries the global-budget sum. [CB-242 build](Architecture_M6_CP3_CB242_P13_Staged_Fill_Resource_Admission_Code_Build_Record_20261130.md).

Owner Certified-vs-D1 decision PENDING; it can be answered at any time before 65D.

```text
NEXT_TURN: UNKNOWN
Owner: project owner. Owner decision required: Certified (D0) before production activation, or permission to evaluate QualityRelaxed (D1) only after independent verification of DESIGN §2.1 items 1–9 and measurement of each item-10 miss. No canonical successor ID is frozen until the owner decides. Certified: freeze a product positive mean-value weight DEFN under the exact certificate; D1: name the 11 measured misses in 65D. Then 65D carries SA3/UU1/HH2 (fill admission before fragments, aggregate before disc, sum both against one global budget, typed refusals); option-off, 27-row timing, independent review, flip after UU3. O53/HH1 → GG3 → Vase → O50 → O41/switch. Do not start successor work.
Authority: Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md; staged resource admission DEFN SA1–SA3; TB-REV-205 QD1–QD3.
Do not: change product/test/fixture/selector/harness/workflow, wire admission, raise budget, decide tier, change φ weights, dispatch/veto, A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken validator, or promote CP3/497/D0/H4/V5.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE (compile only) | `M6-CP3-CB-242-P13-STAGED-RESOURCE-ADMISSION` | [Build](Architecture_M6_CP3_CB242_P13_Staged_Fill_Resource_Admission_Code_Build_Record_20261130.md); admission function and three witnesses, unwired. |
| 2 execution PASS; review accepted | `M6-CP3-TB-EXEC-206` → `M6-CP3-TB-REV-206` | 1089/1089, membership 1170; rows 1–1086 equal TB205; nine receipt groups byte-identical. |
| 3 | Owner Certified-vs-D1 decision (any time) | Certified: DEFN for φ positive weights (product, all regions, exact certificate). D1: the 11 misses are named in 65D. |
| 4 | DEFN 65D per-disc dispatch (carries SA3) | Admit fill before fragments; aggregate before disc; sum against one global budget; typed failures. Option-off, 27-row timing, flip after UU3. |
| 5 | O53/HH1 → GG3 → Vase → O50 → O41 and the switch | — |

Not allowed in any of these: changing A3 counts or breakpoints or corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, deciding the tier without the owner, changing φ weights before the owner decides, raising the admission budget without a DEFN, changing dispatch or the veto outside step 4, or promoting CP3/497/D0/H4/V5.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md); [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md); [CB-242 build](Architecture_M6_CP3_CB242_P13_Staged_Fill_Resource_Admission_Code_Build_Record_20261130.md); [TB206 exact manifest](gates/Architecture_M6_CP3_CB242_TB206_Staged_Fill_Resource_Admission_Exact_Manifest.md); [TB-REV-205](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md); [TB205 execution](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md); [CB-241 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-206-folded-cb241); [CB-240 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-205-folded-cb240); [TB-REV-204](Architecture_M6_CP3_TB_REV_204_Sphere_Quality_Census_Independent_Review_20261130.md); [TB204 execution](Architecture_M6_CP3_TB204_Sphere_Quality_Census_Execution_Report_20261130.md); [CB-239 build](Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Code_Build_Record_20261130.md); [CB-238 build](Architecture_M6_CP3_CB238_P13_Sphere_Quality_Census_Code_Build_Record_20261130.md); [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md); [TB203R execution](Architecture_M6_CP3_TB203R_Resource_Overflow_Witness_Execution_Report_20261130.md); [CB-237 build](Architecture_M6_CP3_CB237_P13_Resource_Overflow_Witness_Code_Build_Record_20261130.md); [TB-REV-203 corrective authority](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md); [TB203 execution](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md); [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md); [TB202R execution](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md); [TB-REV-201 adv.](Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md); [TB-REV-201](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md); [A4 sphere assembly DEFN](Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md); [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md). Earlier exact evidence is indexed by the current review, current execution report, [CHANGELOG](../../CHANGELOG.md), and [regression tracker](Regression_Root_Cause_Tracker.md).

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
