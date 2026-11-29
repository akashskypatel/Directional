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
| Currency | 2026-11-29 UTC. [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md): 1041/1041 accepted for the pinned test gate; membership 1122 (81 deferred). TB199-KK2 discharged as a non-stable fixture-specific test-authority defect. All 1030 inherited rows match TB198; all 1040 unchanged rows match TB199 under N1–N3; row1033 PASS, row1040 receipt identical. CP2 491/491; stable 67/17/50, debt1/deferred81. No production, V5 or CP3/497/D0/H4 promotion. Next is sphere-only region composition definition. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-227 candidate `15293702950`, source `884d644f29e2f1529b7e4f8b971835921f941b1f`, compile run `46221004574`, ZIP `e6cc10c88ed43f6476653d177c0ad999d1a92a4af85cf3673eabc32b8b2227f1`, 28/28 package checks; [CB-227 record](Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Code_Build_Record_20261129.md). Prior CB-226 candidate `15288028887`, source `2e84ecedd6e23612be1da9af726fbae459522881`; [record](Architecture_M6_CP3_CB226_P13_Region_Fill_Triangulation_Code_Build_Record_20261129.md). |
| Current TB evidence | [TB199R report](Architecture_M6_CP3_TB199R_Breakpoint_Fraction_Witness_Execution_Report_20261129.md): 1041/1041 PASS; membership 1122 (81 deferred). All 1030 inherited rows match TB198 (778 exact, 252 N1); ten unchanged new rows match TB199 (one exact, nine N1); row1033 PASS with unchanged diagnostic body; row1040 eight-region receipt identical. Run `46222669019`, result `15295435625`, ZIP `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba`, 2090/2090 checks. TB199-KK2 discharged; [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md) independently accepts the pinned 1041-row gate; CP2 491/491; stable 67/17/50, debt1/deferred81. No production, V5 or CP3/497/D0/H4 promotion. |
| Regression / debt | TB199-KK2 discharged, non-stable: the old per-fixture face witness was invalid on genus_two; exact carrier-specific assertions pass. No measured coordinate mismatch. O51 trace ownership accepted for pinned witness; D7 exact numeric derivation carried, not a corners precondition. O52 quality item, O50 open, row971 defect discharged for pinned contract. DD5 combinatorial and isolated unit-square embedding slices accepted; isolated fill-domain and triangulation witnesses accepted; source-region composition, ED4 certified-disc premise for production and production region wiring remain open. O53 (non-stable): four-sided domain gap; 256 tuples fillable beyond UC4, 244 impossible, 2200 undecided; HH1/HH2 carried to step 6. HH1 per-input construction-domain oracle and HH2 checked arithmetic/resource limit carried before production; HH2 before any unbounded caller. B1 fallback cell164 held (DESIGN §5.2); B2 off-gate cause unproved. Stable 67/17/50, debt1/deferred81; J6 not exercised. |
| Executor | CB-227 candidate executor `884d644f29e2f1529b7e4f8b971835921f941b1f`; TB199 executor `2e84ecedd6e23612be1da9af726fbae459522881`; TB198 executor `69cadbe1779d94fd44d1f8a93c019ce9033416ec`; unchanged harness SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; TB197 executor `44b6367b1a293ae367e5369798dcb002a184dda2`; TB196 executor `eb55a07a728037b3942dbe20871c37233e0364d2`; TB195 executor `e55f01b9ac86e2dc0159771a45521cb6f35049be`. |
| Terminal execution request | TB199R `m6-cp3-tb199r-exec`, run `46222669019`; CB-227 compile `m6-cp3-cb227-compile`, run `46221004574`; TB199 `m6-cp3-tb199-exec`, run `46211813133`; CB-226 compile `m6-cp3-cb226-compile`, run `46208547955`; CB-225 compile `m6-cp3-cb225-compile`, run `46206645434`; TB198 `m6-cp3-tb198-exec`, run `46192416191`; CB-224 compile `m6-cp3-cb224-compile`, run `46188426309`; CB-223 compile `m6-cp3-cb223-compile`, run `46184463500`; CB-222 compile `m6-cp3-cb222-compile`, run `46167842465`; TB196 `m6-cp3-tb196-exec`, run `46148326661`; TB197 `m6-cp3-tb197-exec`, run `46169698911`. |
| First unresolved question | `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION`: define sphere-only source-region composition with LL4 square boundary positions, exact uniform rational solve within JJ4/MM3 work budget, exact point location and orientation checks. O53/HH1/HH2 carried; Vase ungated end-to-end. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-199 (independent; TB-EXEC-199 at 1040/1041) → TB-REV-199 adv. (MM1–MM4; CB-227 frozen as an exact test-only diff) → CB-227 (compile only). TB-EXEC-199R execution PASS → TB-REV-199R independent gate accepted (formal closeout governed by STATUS). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [CB-227 record](Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Code_Build_Record_20261129.md); [TB-REV-199 adversarial](Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md); [CB-227 manifest](gates/Architecture_M6_CP3_CB227_TB199R_Breakpoint_Fraction_Witness_Exact_Manifest.md).

```text
NEXT_TURN: M6-CP3-DEFN-P13-A4-REGION-COMPOSITION
Owner: Definition/review only; no implementation or runtime. Freeze the exact sphere-only region composition contract and its later CB/TB/REV boundaries. LL4: boundary square corners, j/n_k breakpoints, evenly spaced other boundary vertices within each interval. JJ4/MM3: exact uniform rational solve per region under an explicit work budget. Exact point location must give face-barycentric support for every quad vertex; check orientation of each image triangle and quad. Falsifiers: missing or non-homeomorphic square boundary, dividing edge mapped into boundary, singular or over-budget solve, missing/ambiguous point location (except certified shared support equivalence), nonpositive orientation, or failure on any of the eight pinned sphere regions. Stop on a falsifier. Genus_two is refused upstream; no wider claim (MM4).
Authority: Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md; Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md MM3–MM4; Architecture_M6_CP3_TB_REV_198_Adversarial_Review_20261128.md LL4; Architecture_M6_CP3_TB_REV_197_Adversarial_Review_20261128.md JJ4; DESIGN.md.
Then: separately authorized CB → TB → REV of the composition contract; DEFN 65B → DEFN four-sided domain completion (O53/HH1/HH2) → DEFN sphere region construction → rail/cut corners → Vase → 65D → O41/switch.
Do not: rebuild, edit product/test/fixture/selector/harness/workflow, wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE | CB-227 | Exact row-1033 test correction compiled only. |
| 2 COMPLETE | TB-REV-199R | Pinned 1041-row gate independently accepted; TB199-KK2 discharged. Formal closeout governed by STATUS. |
| 3 NEXT | `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION` → CB → TB → REV | Sphere only (MM4). Boundary positions (LL4); exact uniform solve under a budget (JJ4, MM3); point location of quad vertices; exact orientation check. |
| 4 | DEFN 65B → CB → TB → REV | Reciprocal trace intervals (II5). |
| 5 | DEFN four-sided domain completion → CB → TB → REV | O53, HH1, HH2. |
| 6 | DEFN sphere region construction | First production caller (`RegionCellComplex`). |
| 7 | Rail/cut corners (GG3) → Vase → 65D (O50) → O41 and the switch | — |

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
