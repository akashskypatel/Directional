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
| Currency | 2026-11-29 UTC. CB-228 region square map and CB-229 quad vertex support compile verified. TB-EXEC-200 1051/1051 PASS, isolated sphere only. Independent review pending. [Composition DEFN](Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md) RC1–RC4, [TB-REV-199R adv.](Architecture_M6_CP3_TB_REV_199R_Adversarial_Review_20261129.md) NN1–NN5. CP2 491/491; stable 67/17/50, debt1/deferred81. No V5 or CP3/497/D0/H4 promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. Composition DEFN base `b051adda1`; CB-228 source `f1ae3e65102ea6fe295efb86cf9facd70a6face0`, compile verified; CB-229 source `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d`, compile verified. |
| Current TB evidence | [TB200 execution report](https://github.com/akashskypatel/Directional/blob/348569cebb326ea7631b4dbd3b631799f5e44599/.agents/Directional/Architecture_M6_CP3_TB200_Region_Composition_Execution_Report_20261129.md): run `46235398631`, result `15300512488`, ZIP `4482cd5a254c804128d5cd4de591fc11569e4570027344dd732bccecc2ae481b`, 2110/2110 checks; 1051/1051 PASS, 1041 inherited match (778 exact, 263 N1), membership 1132 (81 deferred). All ten new guards PASS; eight-region receipts 1045/1050 recorded verbatim. Independent review pending. Last accepted gate TB-REV-199R 1041/1041; CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. No production or V5/CP3/497/D0/H4 promotion. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures (non-stable). O51 trace ownership accepted for the pinned witness; O52 quality item; O50 open; O53 (non-stable): four-sided domain gap (2200 of 2700 undecided); HH1/HH2 carried to domain completion; source composition and production region wiring open. B1 fallback cell164 held (DESIGN §5.2); B2 unmeasured. Stable 67/17/50, debt1/deferred81; J6 not exercised. |
| Executor | Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` (unchanged). CB-229 compile candidate source `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d`; artifact `15299291615`, ZIP `a956dd43149559677fb6bbb93a3cdbad6345ce8ece9bc1680fcdfe78058c9d2e`. |
| Terminal execution request | TB200 `m6-cp3-tb200-exec`, run `46235398631`, success. CB-229 compile `m6-cp3-cb229-compile`, run `46233725609`. |
| First unresolved question | `M6-CP3-TB-REV-200`: independently adjudicate isolated sphere region composition. Execution passed; acceptance and production wiring remain open. O53/HH1/HH2 carried; Vase ungated end-to-end. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-199R (+adv. NN1–NN5) → A4 region composition DEFN (RC1–RC4) → CB-228 → CB-229 (compile only) → TB-EXEC-200 (execution PASS; root STATUS governs formal closeout). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [TB200 execution report](https://github.com/akashskypatel/Directional/blob/348569cebb326ea7631b4dbd3b631799f5e44599/.agents/Directional/Architecture_M6_CP3_TB200_Region_Composition_Execution_Report_20261129.md); [CB-229 record](Architecture_M6_CP3_CB229_P13_Quad_Vertex_Support_Code_Build_Record_20261129.md); [CB-228 record](Architecture_M6_CP3_CB228_P13_Region_Square_Map_Code_Build_Record_20261129.md); [composition DEFN](Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md); [CB-228/229 manifest](gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md).

```text
NEXT_TURN: M6-CP3-TB-REV-200
Owner: Independent review only, runtime-free. Re-verify immutable TB200 result 15300512488 (ZIP 4482cd5a254c804128d5cd4de591fc11569e4570027344dd732bccecc2ae481b), run 46235398631, source and executor 6b87473dcffcfb769f8148621dcf9a1cca0e4d8d, candidate 15299291615, and comparator TB199R 15295435625. No rebuild or execution.
Authority: Architecture_M6_CP3_TB200_Region_Composition_Execution_Report_20261129.md; gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md; composition DEFN RC1-RC4; TB-REV-199R adv. NN1-NN5.
Gate: 1051/1051 PASS; 1041 inherited match (778 exact, 263 N1), membership 1132; receipts 1045/1050. Independently review exact boundary conformity, strict image orientation, shared-image point identity, repeat equality, reason-specific negative controls and work bounds. Receipt regions 1/7 print minTwiceArea=0.000000 at six decimal places; distinguish the exact positivity assertion from rounded diagnostic output. Stop on manifest falsifiers or unproved premises. No gate credit until review accepts.
Then (only if accepted): DEFN 65B -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE (compile only) | CB-228 `M6-CP3-CB-228-P13-REGION-SQUARE-MAP` | Compile only; region square map φ with NN1 certificate (RC1). |
| 2 COMPLETE (compile only) | CB-229 `M6-CP3-CB-229-P13-QUAD-VERTEX-SUPPORT` | Compile only; quad vertex support with NN2/NN3 checks (RC2). |
| 3 EXEC COMPLETE / REV NEXT | TB-EXEC-200 → TB-REV-200 | 1051/1051 PASS; all 1041 inherited match; receipts 1045/1050 recorded. Independent review pending. |
| 4 | DEFN 65B → CB → TB → REV | Reciprocal trace intervals (II5). |
| 5 | DEFN four-sided domain completion → CB → TB → REV | O53, HH1, HH2. |
| 6 | DEFN sphere region construction | First production caller: `RegionCellComplex` from CB-229. |
| 7 | Rail/cut corners → Vase → 65D (O50) → O41 and the switch | — |

Not allowed in any step: changing A3 counts or breakpoints or corner ownership, deleting slivers, B1 or fallback repair, changing dispatch or the veto, promoting CP3/497/D0/H4/V5.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB200 execution report](https://github.com/akashskypatel/Directional/blob/348569cebb326ea7631b4dbd3b631799f5e44599/.agents/Directional/Architecture_M6_CP3_TB200_Region_Composition_Execution_Report_20261129.md); [CB-229 record](Architecture_M6_CP3_CB229_P13_Quad_Vertex_Support_Code_Build_Record_20261129.md); [CB-228 record](Architecture_M6_CP3_CB228_P13_Region_Square_Map_Code_Build_Record_20261129.md); [composition DEFN](Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md); [CB-228/229 manifest](gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md); [TB-REV-199R adv.](Architecture_M6_CP3_TB_REV_199R_Adversarial_Review_20261129.md); [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md); [TB199R report](Architecture_M6_CP3_TB199R_Breakpoint_Fraction_Witness_Execution_Report_20261129.md); [CB-227 manifest](gates/Architecture_M6_CP3_CB227_TB199R_Breakpoint_Fraction_Witness_Exact_Manifest.md); [TB-REV-199 adv.](Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md); [CB-225/226 manifest](gates/Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Exact_Manifest.md); [DESIGN.md](DESIGN.md) §4.9, §5, §7; [LESSONS.md](LESSONS.md).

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
