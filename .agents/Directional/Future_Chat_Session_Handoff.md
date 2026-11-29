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
| Currency | 2026-11-29 UTC. [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md) accepts the 1041/1041 gate; TB199-KK2 discharged. [TB-REV-199R adv.](Architecture_M6_CP3_TB_REV_199R_Adversarial_Review_20261129.md) NN1–NN5: injectivity certified in the plane (φ), not on surface cells; exact boundary conformity (NN2); canonical point location (NN3); explicit work budgets (NN4); split into CB-228 (map φ) and CB-229 (quad vertex support), sphere only. CP2 491/491; stable 67/17/50, debt1/deferred81. No V5 or CP3/497/D0/H4 promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-227 candidate `15293702950`, source `884d644f29e2f1529b7e4f8b971835921f941b1f`, compile run `46221004574`, ZIP `e6cc10c88ed43f6476653d177c0ad999d1a92a4af85cf3673eabc32b8b2227f1`, 28/28 package checks; [CB-227 record](Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Code_Build_Record_20261129.md). Prior CB-226 candidate `15288028887`, source `2e84ecedd6e23612be1da9af726fbae459522881`; [record](Architecture_M6_CP3_CB226_P13_Region_Fill_Triangulation_Code_Build_Record_20261129.md). |
| Current TB evidence | [TB199R report](Architecture_M6_CP3_TB199R_Breakpoint_Fraction_Witness_Execution_Report_20261129.md): 1041/1041 PASS; membership 1122 (81 deferred). All 1030 inherited rows match TB198 (778 exact, 252 N1); ten unchanged new rows match TB199 (one exact, nine N1); row1033 PASS with unchanged diagnostic body; row1040 eight-region receipt identical. Run `46222669019`, result `15295435625`, ZIP `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba`, 2090/2090 checks. TB199-KK2 discharged; [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md) independently accepts the pinned 1041-row gate; CP2 491/491; stable 67/17/50, debt1/deferred81. No production, V5 or CP3/497/D0/H4 promotion. |
| Regression / debt | TB199-KK2 discharged, non-stable: the old per-fixture face witness was invalid on genus_two; exact carrier-specific assertions pass. No measured coordinate mismatch. O51 trace ownership accepted for pinned witness; D7 exact numeric derivation carried, not a corners precondition. O52 quality item, O50 open, row971 defect discharged for pinned contract. DD5 combinatorial and isolated unit-square embedding slices accepted; isolated fill-domain and triangulation witnesses accepted; source-region composition, ED4 certified-disc premise for production and production region wiring remain open. O53 (non-stable): four-sided domain gap; 256 tuples fillable beyond UC4, 244 impossible, 2200 undecided; HH1/HH2 carried to step 6. HH1 per-input construction-domain oracle and HH2 checked arithmetic/resource limit carried before production; HH2 before any unbounded caller. B1 fallback cell164 held (DESIGN §5.2); B2 off-gate cause unproved. Stable 67/17/50, debt1/deferred81; J6 not exercised. |
| Executor | CB-227 candidate executor `884d644f29e2f1529b7e4f8b971835921f941b1f`; TB199 executor `2e84ecedd6e23612be1da9af726fbae459522881`; TB198 executor `69cadbe1779d94fd44d1f8a93c019ce9033416ec`; unchanged harness SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; TB197 executor `44b6367b1a293ae367e5369798dcb002a184dda2`; TB196 executor `eb55a07a728037b3942dbe20871c37233e0364d2`; TB195 executor `e55f01b9ac86e2dc0159771a45521cb6f35049be`. |
| Terminal execution request | TB199R `m6-cp3-tb199r-exec`, run `46222669019`; CB-227 compile `m6-cp3-cb227-compile`, run `46221004574`; TB199 `m6-cp3-tb199-exec`, run `46211813133`; CB-226 compile `m6-cp3-cb226-compile`, run `46208547955`; CB-225 compile `m6-cp3-cb225-compile`, run `46206645434`; TB198 `m6-cp3-tb198-exec`, run `46192416191`; CB-224 compile `m6-cp3-cb224-compile`, run `46188426309`; CB-223 compile `m6-cp3-cb223-compile`, run `46184463500`; CB-222 compile `m6-cp3-cb222-compile`, run `46167842465`; TB196 `m6-cp3-tb196-exec`, run `46148326661`; TB197 `m6-cp3-tb197-exec`, run `46169698911`. |
| First unresolved question | `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION`: define sphere-only source-region composition with LL4 square boundary positions, exact uniform rational solve within JJ4/MM3 work budget, exact point location and orientation checks. O53/HH1/HH2 carried; Vase ungated end-to-end. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-199 adv. (CB-227 frozen) → TB-EXEC-199R (1041/1041) → TB-REV-199R (independent accepted; +adv. NN1–NN5). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [TB-REV-199R adversarial](Architecture_M6_CP3_TB_REV_199R_Adversarial_Review_20261129.md); [TB-REV-199R independent](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md).

```text
NEXT_TURN: M6-CP3-DEFN-P13-A4-REGION-COMPOSITION (narrowed by TB-REV-199R adv. NN1-NN5)
Owner: Definition only, runtime-free. No build/test/runtime; -fsyntax-only is not compile evidence. Sphere only (genus_two refused upstream, NoCornerSides).
Authority: TB-REV-199R independent review + TB-REV-199R adversarial review NN1-NN5; DEFN A4 disc embedding ED1-ED4 (CB-222); fill-domain FD1-FD4; fill triangulation TR1-TR3; TB-REV-197/198/199 adv. JJ4, LL3/LL4, MM3/MM4; DESIGN §3, §4.9, §5.1, §5.2.
Freeze two compile-only CBs + one shared TB:
  CB-228 region map phi: LL4 boundary square positions (corners -> square corners; breakpoint j of side k -> j/n_k; other boundary vertices evenly spaced strictly inside their breakpoint interval); exact rational uniform-weight solve for free vertices under an explicit work budget; NN1 certificate (every triangle image strictly CCW, boundary strictly ordered and homeomorphic); typed refusals BoundaryNotHomeomorphic, SingularSystem, ImageNotStrictlyPositive, WorkLimitExceeded; receipt per region (free vertices, min image orientation, denominator bits).
  CB-229 quad vertex support: locate every CB-222 quad vertex in phi's image -> canonical face-barycentric ExactSourcePoint (NN3: identical through every incident triangle; typed refusal for missing/ambiguous); NN2 every boundary/corner quad vertex == breakpoint_source_point(span, ordinal) / corner node point exactly; each vertex located once; determinism; work budget; receipt (quads, vertices, on-edge/on-vertex counts).
STOP on: missing authority, an unmet theorem premise, or an owner decision.
Then: CB-228 -> CB-229 -> TB-EXEC-200 -> TB-REV-200 -> DEFN 65B -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 NEXT | `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION` (narrowed, NN1–NN5) | Definition only. Freeze CB-228 (region map φ) and CB-229 (quad vertex support) as exact diffs, plus the TB-EXEC-200 manifest. Sphere only. |
| 2 | CB-228 → CB-229 → TB-EXEC-200 → TB-REV-200 | Compile, gate, review. |
| 3 | DEFN 65B → CB → TB → REV | Reciprocal trace intervals (II5), before any produced disc is accepted. |
| 4 | DEFN four-sided domain completion → CB → TB → REV | O53, HH1, HH2. |
| 5 | DEFN sphere region construction | First production caller: `RegionCellComplex` from CB-229 output. |
| 6 | Rail/cut corners (GG3) → Vase → 65D (O50) → O41 and the switch | — |

Not allowed in any step: changing A3 counts or breakpoints or corner ownership, deleting slivers, B1 or fallback repair, changing dispatch or the veto, promoting CP3/497/D0/H4/V5.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md); [TB199R report](Architecture_M6_CP3_TB199R_Breakpoint_Fraction_Witness_Execution_Report_20261129.md); [CB-227 record](Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Code_Build_Record_20261129.md); [CB-227 exact manifest](gates/Architecture_M6_CP3_CB227_TB199R_Breakpoint_Fraction_Witness_Exact_Manifest.md); [TB-REV-199](Architecture_M6_CP3_TB_REV_199_Region_Fill_Triangulation_Independent_Review_20261129.md); [TB199 report](Architecture_M6_CP3_TB199_Region_Fill_Triangulation_Execution_Report_20261129.md); [CB-226 record](Architecture_M6_CP3_CB226_P13_Region_Fill_Triangulation_Code_Build_Record_20261129.md); [exact gate](gates/Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Exact_Manifest.md); [TB-REV-198](Architecture_M6_CP3_TB_REV_198_Region_Fill_Domain_Independent_Review_20261128.md); [TB198 report](https://github.com/akashskypatel/Directional/blob/55b7b92725f925b418ea067c3007ee0f0e4d2112/.agents/Directional/Architecture_M6_CP3_TB198_Region_Fill_Domain_Execution_Report_20261128.md); [CB-224](Architecture_M6_CP3_CB224_P13_Region_Fill_Fragments_Code_Build_Record_20261128.md); [CB-223](Architecture_M6_CP3_CB223_P13_Breakpoint_Source_Point_Code_Build_Record_20261128.md); [fill-domain DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Fill_Domain_20261128.md); [exact manifest](gates/Architecture_M6_CP3_CB223_CB224_TB198_Region_Fill_Domain_Exact_Manifest.md); [TB-REV-197](Architecture_M6_CP3_TB_REV_197_Four_Sided_Disc_Planar_Embedding_Independent_Review_20261128.md); [A4D2 part 3](Architecture_M6_CP3_DEFN_P13_A4_Disc_Domain_Construction_20261127.md); [embedding DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md); [TB197 report](Architecture_M6_CP3_TB197_Four_Sided_Disc_Planar_Embedding_Execution_Report_20261128.md); [CB-222](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb198-folded-cb222); [CB-222/TB197 manifest](gates/Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Exact_Manifest.md); [TB-REV-196](Architecture_M6_CP3_TB_REV_196_Four_Sided_Disc_Independent_Review_20261128.md); [TB196 report](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb196_four_sided_disc_execution_report_20261128md); [CB-221 manifest](gates/Architecture_M6_CP3_CB221_TB196_Four_Sided_Disc_Exact_Manifest.md); [unequal-side DEFN](Architecture_M6_CP3_DEFN_P13_A4_Unequal_Side_Construction_20261128.md); [TB-REV-195](Architecture_M6_CP3_TB_REV_195_Region_Corner_Sides_Independent_Review_20261128.md); [TB-REV-195 adv.](Architecture_M6_CP3_TB_REV_195_Adversarial_Review_20261128.md); [corners DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Corners_20261128.md); [DESIGN.md](DESIGN.md) §4.9, §5, §7; [LESSONS.md](LESSONS.md).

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
