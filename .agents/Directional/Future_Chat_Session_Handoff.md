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
| Currency | 2026-11-29 UTC. [CB-234 record](Architecture_M6_CP3_CB234_P13_Exactly_Once_Consumption_Code_Build_Record_20261129.md): exactly-once consumption (RR2/PP1) compiles with GMP/GMPXX. Runtime acceptance pending. [A4 production readiness hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md) freezes CB-235 (determinism; RR1; [compiled](Architecture_M6_CP3_CB235_P13_Source_Row_Permutation_Determinism_Code_Build_Record_20261129.md)), CB-236 (aggregate admission; HH2; [compiled](Architecture_M6_CP3_CB236_P13_Aggregate_Resource_Admission_Code_Build_Record_20261129.md)), and TB-EXEC-203 (1082 rows; gate `4ee8019f…c455`). Authority: [TB-REV-202 adv.](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md) RR1–RR4 and independent review. CP2 491/491; stable 67/17/50, debt1/deferred81. No V5 or CP3/497/D0/H4 promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-236 source `e52f327cff10df2b1d5f58705e6fc556259ab375`, candidate `15335445782`, run `46324069766`, ZIP `d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d`, compile verified. CB-235 source `15c61a277f21d3aa881f3125f887a7536bf7f220`, candidate `15334186732`, run `46321738445`, ZIP `7bfac9fc943e8745698b31f759e605de7cc334333e51279730baf5f43e1e1d0d`, compile verified. CB-234 source `c66c5e0e07a4ef8855a15c18843e18cede6fa3af`, candidate `15332649954`, run `46319228850`, ZIP `72ba9dc59605fc39e6d4b78ecb021d9c80fa7c3d74508f0fb9cd388f93a7ce90`, compile verified. CB-233 source `a5f9312bd34449958a3bc7002683d94eca65e8bd`, compile verified. |
| Current TB evidence | [TB202R](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md), result 15325175434, run 46295955345, 2152/2152 checks; 1061 inherited equal (647 exact, 410 N1, 4 N3); membership 1153 (81 deferred). [TB201 comparator](Architecture_M6_CP3_TB201_Seam_Reciprocity_Execution_Report_20261129.md), result 15309579314, 2130/2130 checks. OO3 measured V7272/E14540/F7270, χ2, valences 3:14/4:7252/5:6. OO4: 3 intersection issue records, 1 non-positive source-normal dot product. No geometric validity or tier claim. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O51 pinned; O52 quality; O50 open; O53 four-sided domain gap; HH1/HH2 carried. PP1: CB-234 compiles an independent expected seam inventory from plan walks, owner checks and side-consumption checks. Exact span binding remains baseline-validator authority. Five refusal witnesses compiled but not executed. The latent chained-span refusal belongs to GG3. Runtime acceptance remains pending. NN3a discharged on its frozen contract; NN4a charged loops and pinned guards accepted, aggregate resource admission (HH2) compiles in CB-236; runtime proof and boundary-phase budget control carried. B1 held; B2 unmeasured; J6 not exercised. OO3 accepted for the pinned sphere; OO4 geometry findings and GG3 pending. The exact-once origin audit and two assembly refusal witnesses compile in CB-234. Their runtime proof remains before production. |
| Executor | Prior TB202R corrected executor `38599f5938a1469f68dfb6952c2daafb530d844d`; [correction record](Architecture_M6_CP3_CB233R_TB202_Gate_Identity_Correction_Record_20261129.md). Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged; CB-233 source `a5f9312bd34449958a3bc7002683d94eca65e8bd`, artifact 15320109925, ZIP `e7e8701cba8416387567437a182c6cedde6c05922aebd549c0ebd8d143a21d8a`. |
| Terminal execution request | TB202R `m6-cp3-tb202r-exec`, event `e4e769c7b1ac61131dcb808cbbdbf5cc7a16bcaa`, run 46295955345, result 15325175434, success; [report](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md). TB202 invalid attempt retained: run 46288774098, result 15321227795, zero tests; [report](Architecture_M6_CP3_TB202_Sphere_Assembly_Execution_Report_20261129.md). |
| First unresolved question | `M6-CP3-TB-EXEC-203`: immutable CB-236 package; 1082-row gate; compare inherited rows to TB202R. No runtime evidence for CB-234–236 yet. Then conditional TB-REV-203; OO4 census with the owner's Certified-vs-D1 question; 65D, O53/HH1, GG3 and Vase follow. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-202 adv. (RR1–RR4) → DEFN A4 production readiness hardening (HR1–HR4; gate files prepared, TB-EXEC-203 manifest 1082 rows) → CB-234 → CB-235 → CB-236 (compile-only). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [CB-236 build](Architecture_M6_CP3_CB236_P13_Aggregate_Resource_Admission_Code_Build_Record_20261129.md); [CB-235 build](Architecture_M6_CP3_CB235_P13_Source_Row_Permutation_Determinism_Code_Build_Record_20261129.md); [CB-234 build](Architecture_M6_CP3_CB234_P13_Exactly_Once_Consumption_Code_Build_Record_20261129.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md).

```text
NEXT_TURN: M6-CP3-TB-EXEC-203
Owner: artifact-only Test + Benchmark. Execute the frozen 1082-row gate against CB-236 candidate 15335445782 (run 46324069766, source e52f327cff10df2b1d5f58705e6fc556259ab375, ZIP d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d). No rebuild, repair, fixture or selector mutation. Verify checksums and package authority first.
Authority: gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md; CB-236 build record; DEFN HR4; TB-REV-202 adv. RR1–RR4.
Gate SHA-256 4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455; harness 423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c; deferred ledger fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce (81; membership 1163).
Compare all rows 1–1072 under N1–N3 to TB202R 15325175434. Rows 1016–1019 and 1042–1072 must remain unchanged; receipts 1045/1050/1056/1067/1072 identical apart from timing. All 1082 rows must PASS. Row 1078 failure is a determinism product defect; do not adapt. Apply every falsifier in the exact manifest.
Then: conditional TB-REV-203 -> sphere quality census (OO4/RR3; owner Certified-vs-D1) -> 65D per-disc dispatch (option-off, then flip) -> four-sided domain completion (O53/HH1) -> GG3 rail/cut corners + chained seams + chained-span consumption -> Vase -> O50 -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken the validator, change dispatch/veto, promote CP3/497/D0/H4/V5 or grant gate credit before review.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE | `M6-CP3-CB-235-P13-SOURCE-ROW-PERMUTATION-DETERMINISM` | Tests-only exact diff; eight targets compiled, no runtime. |
| 2 COMPLETE | `M6-CP3-CB-236-P13-AGGREGATE-RESOURCE-ADMISSION` | Exact diff (`7aef2a9e…3934`); eight targets compiled, no runtime. |
| 3 NEXT | TB-EXEC-203 → TB-REV-203 | 1082-row gate `4ee8019f…c455`; rows 1016–1019 and 1042–1072 unchanged; row 1078 determinism falsifier. |
| 4 | Sphere quality census (OO4/RR3) | Diagnostic CB; owner's Certified-vs-D1 question. |
| 5 | DEFN 65D per-disc dispatch | Option-off build first, then a separate flip. First production caller. |
| 6 | DEFN four-sided domain completion (O53, HH1) | — |
| 7 | GG3 rail/cut corners, chained seams and chained-span consumption | — |
| 8 | Vase → O50 → O41 and the switch | — |

Not allowed in any step: changing A3 counts or breakpoints or corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, changing dispatch or the veto outside step 5, promoting CP3/497/D0/H4/V5.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md); [TB202R execution](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md); [TB-REV-201 adv.](Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md); [TB-REV-201](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md); [A4 sphere assembly DEFN](Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md); [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md). Earlier exact evidence is indexed by the current review, current execution report, [CHANGELOG](../../CHANGELOG.md), and [regression tracker](Regression_Root_Cause_Tracker.md).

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
