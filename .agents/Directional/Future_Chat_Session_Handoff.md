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
| Currency | 2026-11-29 UTC. [Reciprocal trace intervals DEFN](Architecture_M6_CP3_DEFN_P13_A2b_Reciprocal_Trace_Intervals_20261129.md) (RT1–RT3): CB-230 seam reciprocity certificate compiled (65B re-scoped per OO1, no A2b write); CB-231 quad support hardening (NN3a, NN4a) compiled; TB-EXEC-201 executed 1061/1061 PASS; independent review pending; sphere only. [TB-REV-200 adv.](Architecture_M6_CP3_TB_REV_200_Adversarial_Review_20261129.md) OO1–OO4. CP2 491/491; stable 67/17/50, debt1/deferred81. No V5 or CP3/497/D0/H4 promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. Composition DEFN base `b051adda1`; CB-228 source `f1ae3e65102ea6fe295efb86cf9facd70a6face0`, compile verified; CB-230 source `536910d45cc659396ba0100140827e4771073ecb`, compile verified; CB-231 source `2077cd85bd56161ce8609513bdc88aaf5ee89a00`, compile verified. |
| Current TB evidence | [TB201 execution report](Architecture_M6_CP3_TB201_Seam_Reciprocity_Execution_Report_20261129.md); result `15309579314`, run `46258542601`, 2130/2130 checks, 1061/1061 PASS; 1051 inherited match (783 exact, 267 N1, 1 N3); 1142 members, 81 deferred. Independent review pending. Last accepted: [TB-REV-200](Architecture_M6_CP3_TB_REV_200_Region_Composition_Independent_Review_20261129.md); result `15300512488`, run `46235398631`, source `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d`; 2110/2110 checks. 1051/1051 independently accepted for the pinned sphere test gate only; 1041 inherited match (778 exact, 263 N1), membership 1132 (81 deferred). No production or V5/CP3/497/D0/H4 promotion. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures (non-stable). O51 trace ownership accepted for the pinned witness; O52 quality item; O50 open; O53 (non-stable): four-sided domain gap (2200 of 2700 undecided); HH1/HH2 carried to domain completion; isolated sphere composition accepted; production region wiring open. NN3a: duplicate strict-interior hosts with identical canonical source points are not refused; NN4a: boundary ordinal enumeration and lookup are not fully charged to the work limit. Both are non-stable static findings; corrections compiled in CB-231; frozen runtime guards pass TB201, independent review pending. Resolve with HH1/HH2 before any production caller. B1 fallback cell164 held (DESIGN §5.2); B2 unmeasured. Stable 67/17/50, debt1/deferred81; J6 not exercised. |
| Executor | Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` (unchanged). CB-231 compile candidate source `2077cd85bd56161ce8609513bdc88aaf5ee89a00`; artifact `15307923494`, ZIP `74e7ee45a37b239856265b533c6707535ab99b857de6a522aab925a1234fb913`. |
| Terminal execution request | TB201 `m6-cp3-tb201-exec`, event `f6c55e920fd921f88fdf19db18e132d338ed82d3`, run `46258542601`, success; result `15309579314`, harness log `15309782363`, wrapper log `15309921884`. CB-231 compile run `46256749086`, success. |
| First unresolved question | `M6-CP3-TB-REV-201`: independently verify seam reciprocity and quad-support guards, inherited comparison, receipt 1056 and bounded work. O53/HH1/HH2 carried; OO4 pending; chained seams in GG3; Vase ungated end-to-end. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-200 (+adv. OO1–OO4) → reciprocal trace intervals DEFN (RT1–RT3; CB-230, CB-231 and TB-EXEC-201 frozen; sphere only) → CB-230 → CB-231 (compile only) → TB-EXEC-201 (1061/1061 PASS). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [TB201 execution report](Architecture_M6_CP3_TB201_Seam_Reciprocity_Execution_Report_20261129.md); [CB-231 record](Architecture_M6_CP3_CB231_P13_Quad_Support_Hardening_Code_Build_Record_20261129.md); [CB-230 record](Architecture_M6_CP3_CB230_P13_Seam_Reciprocity_Certificate_Code_Build_Record_20261129.md); [reciprocal trace intervals DEFN](Architecture_M6_CP3_DEFN_P13_A2b_Reciprocal_Trace_Intervals_20261129.md); [CB-230/231 manifest](gates/Architecture_M6_CP3_CB230_CB231_TB201_Seam_Reciprocity_Exact_Manifest.md).

```text
NEXT_TURN: M6-CP3-TB-REV-201
Owner: Independent review only, runtime-free. Reopen and verify exact immutable artifacts and frozen RT1–RT3 and NN3a/NN4a contracts. No build, test, repair or source/fixture/selector/harness/workflow change.
Authority: Architecture_M6_CP3_TB201_Seam_Reciprocity_Execution_Report_20261129.md; gates/Architecture_M6_CP3_CB230_CB231_TB201_Seam_Reciprocity_Exact_Manifest.md; CB-230/231 records; reciprocal trace intervals DEFN; TB-REV-200 and its adversarial review.
  Candidate 15307923494, source 2077cd85bd56161ce8609513bdc88aaf5ee89a00; result 15309579314 (run 46258542601), ZIP 69f603c5a82aeafebfbf7731f9ea1de4aa0483a2380babc630f3a14bc9bf560e. Baseline TB200 15300512488. 1061 required rows, 81 deferred, 1142 members. Re-derive gate, N1–N3 comparison, receipt 1056, seam certificate, tamper reach, strict-interior refusal and work limits. Sphere only. No chained seams measured.
Then (conditional on review): DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction (OO3: V7272 E14540 F7270, val3=14 val5=6, chi=2) -> sphere quality census (OO4) -> rail/cut corners incl. chained seams -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote V5/CP3/497/D0/H4.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE | CB-230 `M6-CP3-CB-230-P13-SEAM-RECIPROCITY-CERTIFICATE` | Compile only; seam reciprocity certificate, no A2b write (RT1). |
| 2 COMPLETE | CB-231 `M6-CP3-CB-231-P13-QUAD-SUPPORT-HARDENING` | Compile only; NN3a and NN4a on RegionQuadSupport (RT2). |
| 3 COMPLETE / NEXT | TB-EXEC-201 → `M6-CP3-TB-REV-201` | 1061/1061 PASS; independent review of inherited logs, receipt 1056 and ten guards. |
| 4 | DEFN four-sided domain completion → CB → TB → REV | O53, HH1, HH2. |
| 5 | DEFN sphere region construction → CB → TB → REV | First production caller; OO3 falsifiers V7272, E14540, F7270, valence 3×14 and 5×6, χ = 2. |
| 6 | Sphere quality census (OO4) | A8 gates, expected tier, optimizer applicability. |
| 7 | Rail/cut corners incl. chained seams (GG3) → Vase → 65D (O50) → O41 and the switch | — |

Not allowed in any step: changing A3 counts or breakpoints or corner ownership, deleting slivers, B1 or fallback repair, changing dispatch or the veto, promoting CP3/497/D0/H4/V5.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB201 execution report](Architecture_M6_CP3_TB201_Seam_Reciprocity_Execution_Report_20261129.md); [CB-231 record](Architecture_M6_CP3_CB231_P13_Quad_Support_Hardening_Code_Build_Record_20261129.md); [CB-230 record](Architecture_M6_CP3_CB230_P13_Seam_Reciprocity_Certificate_Code_Build_Record_20261129.md); [CB-230/231 exact manifest](gates/Architecture_M6_CP3_CB230_CB231_TB201_Seam_Reciprocity_Exact_Manifest.md); [TB-REV-200](Architecture_M6_CP3_TB_REV_200_Region_Composition_Independent_Review_20261129.md); [TB200 execution report](https://github.com/akashskypatel/Directional/blob/348569cebb326ea7631b4dbd3b631799f5e44599/.agents/Directional/Architecture_M6_CP3_TB200_Region_Composition_Execution_Report_20261129.md); [CB-229 record](Architecture_M6_CP3_CB229_P13_Quad_Vertex_Support_Code_Build_Record_20261129.md); [CB-228 record](Architecture_M6_CP3_CB228_P13_Region_Square_Map_Code_Build_Record_20261129.md); [composition DEFN](Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md); [CB-228/229 manifest](gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md); [TB-REV-199R adv.](Architecture_M6_CP3_TB_REV_199R_Adversarial_Review_20261129.md); [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md); [TB199R report](Architecture_M6_CP3_TB199R_Breakpoint_Fraction_Witness_Execution_Report_20261129.md); [CB-227 manifest](gates/Architecture_M6_CP3_CB227_TB199R_Breakpoint_Fraction_Witness_Exact_Manifest.md); [TB-REV-199 adv.](Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md); [CB-225/226 manifest](gates/Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Exact_Manifest.md); [DESIGN.md](DESIGN.md) §4.9, §5, §7; [LESSONS.md](LESSONS.md).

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
