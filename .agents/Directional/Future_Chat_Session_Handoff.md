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
| Currency | 2026-12-01 UTC. [Component output equality DEFN](Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md) freezes CB-245 (`d7d6e7ff…aa97`, gates the fragment-diagnostics write, XX1), CB-246 (`e40a2a27…1b0c`, serial-vs-parallel equality) and CB-247 (`5f46aa7f…3c13`, slack ≤10×); TB208 gate 1093 rows, membership 1174. Compile-only; runtime-free. Owner Certified-vs-D1 PENDING. CP2 491/491; stable 67/17/50, debt1/deferred81. No production, V5/CP3/497/D0/H4 promotion. |
| Branch / source | CB-247 source `4a7fb228f9dad35fb8664744a540c802a561a9c0`, candidate `15460192167` ZIP `1d5eb089dc8311c9f53e03a0027997451e9a54fbd24751b8c383c67dd7254234`; run `46592821170`, job `142454753075`, 28/28 checks, GMP/GMPXX, no runtime. [CB-247 record](Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Code_Build_Record_20261201.md). CB-246 source `46765753d6d60564474dd596b8bb35a8f4936d2d`, candidate `15458663073` ZIP `d58e329c17a1120616f80f8df200d2ae72b4bdade185d75ca6f71ab4e235c11f`; run `46589719304`, job `142444491199`, 28/28 checks, GMP/GMPXX, no runtime. [CB-246 record](Architecture_M6_CP3_CB246_P13_Complete_Component_Output_Equality_Code_Build_Record_20261201.md). PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-245 source `eed5f559947bc631a89c36b5c8b336c7ba546770`, candidate `15449199463` ZIP `f9c0eb158949bd0108f0c277dbd6588db94d4d2f8a1195a31bf5501e0453adef`; run `46570227271`, job `142379435135`, 28/28 checks, GMP/GMPXX, no runtime. [CB-245 record](Architecture_M6_CP3_CB245_P13_Fragment_Diagnostics_Gate_Code_Build_Record_20261201.md). |
| Current TB evidence | [TB207 execution](Architecture_M6_CP3_TB207_Fill_Capacity_Component_Order_Execution_Report_20261201.md): result 15443438599, ZIP `1362ef7648d7ea2b41f3979fb6bfc7214f2e40b4d1d351a612707b66e41132c0`, 2190/2190 checks; 1091/1091 PASS; 1086 inherited equal (623 exact, 459 N1, four N3), nine exact receipts, membership 1172. AC1 stage ratios ≤6.63024× on pinned sphere, typed refusal and summed default-budget witnesses PASS; AC3 serial/parallel equality PASS for specified fields. Independent review accepts frozen gate 1091/1091 only; UU3 full output equality open. No production credit. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O51 pinned; O52 quality; O50 open; O53 four-sided domain gap; HH1 carried. PP1/RR2/RR1, NN3a/NN4a and SS1 hold their pinned dispositions on prior scopes. HH2 production aggregate admission open (AC2/SA3; preflight scratch also requires accounting). GG3 latent chained-span refusal and boundary-phase budget carried. B1 held; B2 unmeasured; J6 not exercised. OO3 accepted for the pinned sphere; OO4/RR3 open (two quad hits, six pair hits, one opposed normal; regions 1 and 7). UU3: row 1091 PASS for specified fields; matched rejection permitted and full lineage/stages omitted. Full produced-output equality remains open. TB207 N3 diagnostic order drift at 164/172/176/179. Inherited case-wall +20.76%, uncontrolled runners, non-stable; cause unknown. |
| Executor | TB207 source `9883777f6a61e6457c7aa5cb0777442207d3f269`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. |
| Terminal execution request | TB207 `m6-cp3-tb207-exec`, run 46551817415, job 142317058557, result 15443438599. Success; event `f369a5ba4eb4af7a746c36face3e0945a5224eba`. |
| First unresolved question | `M6-CP3-TB-EXEC-208` (artifact-only, CB-245/246/247 compile PASS), then TB-REV-208 (closes UU3 if green). Owner Certified-vs-D1 PENDING. 65D carries AC2; WW2 (φ) carried. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-207 (1091/1091, test gate) → TB-REV-207 adversarial (XX1–XX3) → component output equality DEFN (CE1–CE4; CB-245/246/247 and TB208 gate frozen) → Review blocker resolved (ORIENTATION §4/§8 moved verbatim to the reference; 18,233 B) → CB-245 (compile PASS, documentation audit 0 errors / 0 warnings) → CB-246 (compile PASS) → CB-247 (compile PASS). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [component output equality DEFN](Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md); [ORIENTATION reference](Orientation_Reference_Fixtures_And_Defect_Patterns.md) (§4/§8 bodies, SHA-256 identity recorded in the commit).

Owner Certified-vs-D1 decision PENDING before 65D.

```text
NEXT_TURN: M6-CP3-TB-EXEC-208
Owner: implementation agent, Test + Benchmark only. CB-245/246/247 compile gates passed. Candidate artifact 15460192167, source 4a7fb228f9dad35fb8664744a540c802a561a9c0, ZIP SHA-256 1d5eb089dc8311c9f53e03a0027997451e9a54fbd24751b8c383c67dd7254234. No rebuild.
Authority: Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md CE4 and gates/Architecture_M6_CP3_CB245_CB246_CB247_TB208_Component_Output_Equality_Exact_Manifest.md.
Do: execute the frozen 1093-row TSV (SHA-256 c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470; membership 1174) with the pinned harness and TB207 comparator result 15443438599. Require 1093/1093 PASS. Rows 1–1091 N1/N2 equal after removing only complete region_support_projection records from the TB207 baseline; candidate N3 tolerance zero, any M3_CP4AB_FRAGMENT_DIAG text = STOP. Receipts 1045/1050/1056/1067/1072/1083–1087 byte-identical; rows 1092–1093 PASS, raw output verbatim. Row 1087 RED: capacity bound regression; row 1092 RED: incomplete gate; row 1093 RED: product finding; route failures to independent review, do not adapt.
Then: TB-REV-208 (closes UU3 if green) -> owner Certified-vs-D1 (any time) -> DEFN 65D (SA3/AC2 summed admissions, option-off, 27-row timing, flip after UU3) -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: rebuild, repair, modify product/test/fixture/selector/harness/workflow, change diagnostics, raise the budget, decide the tier, wire admission into product, change phi weights/solver, change dispatch/veto, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken the validator or any test, promote CP3/497/D0/H4/V5, or claim gate credit before TB-REV-208.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE | CB-245 | Compile PASS. Documentation audit 0 errors / 0 warnings. |
| 2 COMPLETE | CB-246 | Serial-vs-parallel equality test compiled (XX2); no runtime. |
| 2a COMPLETE | CB-247 | Row 1087 slack assertions compiled (XX3); no runtime. |
| 3 NEXT | `M6-CP3-TB-EXEC-208` → TB-REV-208 | 1093 rows; rows 1–1091 = TB207 after stripping only complete region_support_projection records; candidate N3 tolerance zero; closes UU3 if green. |
| 4 | Owner Certified-vs-D1 decision (any time) | Certified: DEFN for φ positive weights + WW2. D1: misses and WW2 named in 65D. |
| 5 | DEFN 65D | SA3/AC2 summed admissions; option-off first, 27-row timing, flip after UU3 is closed. |
| 6 | O53/HH1 → GG3 → Vase → O50 → O41 and the switch | — |

Record: [component output equality DEFN](Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md).

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [CB-247 build](Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Code_Build_Record_20261201.md); [CB-246 build](Architecture_M6_CP3_CB246_P13_Complete_Component_Output_Equality_Code_Build_Record_20261201.md); [CB-245 build](Architecture_M6_CP3_CB245_P13_Fragment_Diagnostics_Gate_Code_Build_Record_20261201.md); [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md); [TB207 execution](Architecture_M6_CP3_TB207_Fill_Capacity_Component_Order_Execution_Report_20261201.md); [CB-244 build](Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Code_Build_Record_20261201.md); [CB-243 build](Architecture_M6_CP3_CB243_P13_Staged_Fill_Capacity_Code_Build_Record_20261201.md); [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md); [TB206 execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md); [CB-242 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-207-folded-cb242); [TB206 exact manifest](gates/Architecture_M6_CP3_CB242_TB206_Staged_Fill_Resource_Admission_Exact_Manifest.md); [TB-REV-205](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md); [TB205 execution](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md); [CB-241 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-206-folded-cb241); [CB-240 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-205-folded-cb240); [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md); [TB-REV-203 corrective authority](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md); [TB203 execution](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md); [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md); [TB202R execution](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md); [TB-REV-201 adv.](Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md); [TB-REV-201](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md); [A4 sphere assembly DEFN](Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md); [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md). Earlier exact evidence is indexed by the current review, current execution report, [CHANGELOG](../../CHANGELOG.md), and [regression tracker](Regression_Root_Cause_Tracker.md).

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
