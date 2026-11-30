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
| Currency | 2026-11-30 UTC. [TB203 execution](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md): 1082/1082 PASS, all inherited cases and specified receipts unchanged. [A4 production readiness hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md) freezes CB-234–236 and TB203. [TB-REV-202 adv.](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md) RR1–RR4; [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md). Independent acceptance pending TB-REV-203. CP2 491/491; stable 67/17/50, debt1/deferred81. No V5 or CP3/497/D0/H4 promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-236 source `e52f327cff10df2b1d5f58705e6fc556259ab375`, candidate `15335445782`, run `46324069766`, ZIP `d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d`, compile verified. CB-235 source `15c61a277f21d3aa881f3125f887a7536bf7f220`, candidate `15334186732`, run `46321738445`, ZIP `7bfac9fc943e8745698b31f759e605de7cc334333e51279730baf5f43e1e1d0d`, compile verified. CB-234 source `c66c5e0e07a4ef8855a15c18843e18cede6fa3af`, candidate `15332649954`, run `46319228850`, ZIP `72ba9dc59605fc39e6d4b78ecb021d9c80fa7c3d74508f0fb9cd388f93a7ce90`, compile verified. CB-233 source `a5f9312bd34449958a3bc7002683d94eca65e8bd`, compile verified. |
| Current TB evidence | [TB203](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md) result 15337362463, run 46325938599, ZIP `374a324c971f3277bb207fba82d4650e7e9d0c4a8ab83d2fdeee0031b319a9e3`, 2172/2172 checks; 1072 inherited equal (583 exact, 485 N1, 4 N3), membership 1163 (81 deferred). Last independent acceptance [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md) 1072/1072, comparator [TB202R](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md) 15325175434, ZIP `ff86176432a180e6661c615e0cca7ad5b68a3ce238a51605fa0ba1f8a3784699`. OO3 V7272/E14540/F7270, χ2, valences 3:14/4:7252/5:6 unchanged. OO4: 3 intersection issue records, 1 non-positive source-normal dot product unchanged; no geometric validity or tier claim. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O51 pinned; O52 quality; O50 open; O53 four-sided domain gap; HH1 carried. PP1/RR2 exactly-once seam/side/origin and orientation refusal guards 1073–1077 PASS; exact span binding remains baseline-validator authority. RR1 row-permutation 1078 PASS; HH2 resource guards 1079–1082 PASS; independent acceptance pending TB-REV-203. GG3 latent chained-span refusal and boundary-phase budget control carried; NN3a discharged on its frozen contract; NN4a charged loops and pinned guards accepted. Inherited timing +62.03%, uncontrolled hosted runners, non-stable observation for review, cause unknown. B1 held; B2 unmeasured; J6 not exercised. OO3 accepted for the pinned sphere; OO4 census pending. |
| Executor | TB203 semantic and executor source `e52f327cff10df2b1d5f58705e6fc556259ab375`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. Prior TB202R corrected executor `38599f5938a1469f68dfb6952c2daafb530d844d`; [correction record](Architecture_M6_CP3_CB233R_TB202_Gate_Identity_Correction_Record_20261129.md). CB-233 artifact 15320109925, ZIP `e7e8701cba8416387567437a182c6cedde6c05922aebd549c0ebd8d143a21d8a`. |
| Terminal execution request | TB203 `m6-cp3-tb203-exec`, event `477eb00de7386e34005573cb1cbe3a7c9871947d`, request SHA-256 `b47c66abadd1ea69e571443fb82a7dc9a1645fd98a9f724e81956905394874a8`, run 46325938599, job 141544741040, result 15337362463, success. [Report](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md). Prior TB202R `m6-cp3-tb202r-exec`, event `e4e769c7b1ac61131dcb808cbbdbf5cc7a16bcaa`, run 46295955345, result 15325175434, success. TB202 invalid attempt retained: run 46288774098, result 15321227795, zero tests; [report](Architecture_M6_CP3_TB202_Sphere_Assembly_Execution_Report_20261129.md). |
| First unresolved question | `M6-CP3-TB-REV-203`: independent runtime-free adjudication of HR1–HR4, RR1–RR4, exact membership, inherited output, five receipts, ten guards and timing observation. Then OO4 census with owner Certified-vs-D1 question; 65D, O53/HH1, GG3 and Vase follow only under authorized review disposition. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-202 adv. (RR1–RR4) → DEFN A4 production readiness hardening (HR1–HR4; gate files prepared, TB-EXEC-203 manifest 1082 rows) → CB-234 → CB-235 → CB-236 (compile-only) → TB-EXEC-203 (1082/1082 PASS). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [TB203 execution](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md); [CB-236 build](Architecture_M6_CP3_CB236_P13_Aggregate_Resource_Admission_Code_Build_Record_20261129.md); [CB-235 build](Architecture_M6_CP3_CB235_P13_Source_Row_Permutation_Determinism_Code_Build_Record_20261129.md); [CB-234 build](Architecture_M6_CP3_CB234_P13_Exactly_Once_Consumption_Code_Build_Record_20261129.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md).

```text
NEXT_TURN: M6-CP3-TB-REV-203
Owner: runtime-free independent review. Re-open CB-236 candidate 15335445782, source e52f327cff10df2b1d5f58705e6fc556259ab375, ZIP d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d; TB203 result 15337362463, ZIP 374a324c971f3277bb207fba82d4650e7e9d0c4a8ab83d2fdeee0031b319a9e3, run 46325938599; TB202R comparator 15325175434, ZIP ff86176432a180e6661c615e0cca7ad5b68a3ce238a51605fa0ba1f8a3784699. Re-derive the findings in Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md; do not execute any Directional binary.
Authority: gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md; CB-236 build record; DEFN HR1–HR4; TB-REV-202 adv. RR1–RR4; DESIGN §2.1 items 5/8/9 and §5.1.
Gate SHA-256 4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455; harness 423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c; deferred ledger fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce (81; membership 1163).
Verify exact 1082 row identities and execution boundary, 1072 inherited N1–N3 comparisons, unchanged rows 1016–1019 and 1042–1072, receipts 1045/1050/1056/1067/1072, and every frozen falsifier. Re-derive witness scope/discrimination: rows 1073–1077 exactly-once and orientation (including omitted-both refusal reason), 1078 exact source-row permutation, 1079–1082 resource admission and mid-assembly budget. Adjudicate the broad +62.03% inherited wall-sum observation without assuming product causality. Keep last accepted gate 1072/1072 until review establishes credit.
Then: conditional sphere quality census (OO4/RR3; owner Certified-vs-D1) -> 65D per-disc dispatch (option-off, then flip) -> four-sided domain completion (O53/HH1) -> GG3 rail/cut corners + chained seams + chained-span consumption -> Vase -> O50 -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken the validator, change dispatch/veto, promote CP3/497/D0/H4/V5 or grant unsupported gate credit.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE | `M6-CP3-CB-235-P13-SOURCE-ROW-PERMUTATION-DETERMINISM` | Tests-only exact diff; eight targets compiled, no runtime. |
| 2 COMPLETE | `M6-CP3-CB-236-P13-AGGREGATE-RESOURCE-ADMISSION` | Exact diff (`7aef2a9e…3934`); eight targets compiled, no runtime. |
| 3 COMPLETE / NEXT | TB-EXEC-203 PASS → TB-REV-203 NEXT | 1082/1082; rows 1016–1019 and 1042–1072 unchanged; row 1078 PASS; all ten guards and five receipts verified, independent acceptance pending. |
| 4 | Sphere quality census (OO4/RR3) | Diagnostic CB; owner's Certified-vs-D1 question. |
| 5 | DEFN 65D per-disc dispatch | Option-off build first, then a separate flip. First production caller. |
| 6 | DEFN four-sided domain completion (O53, HH1) | — |
| 7 | GG3 rail/cut corners, chained seams and chained-span consumption | — |
| 8 | Vase → O50 → O41 and the switch | — |

Not allowed in any step: changing A3 counts or breakpoints or corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, changing dispatch or the veto outside step 5, promoting CP3/497/D0/H4/V5.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB203 execution](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md); [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md); [TB202R execution](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md); [TB-REV-201 adv.](Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md); [TB-REV-201](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md); [A4 sphere assembly DEFN](Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md); [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md). Earlier exact evidence is indexed by the current review, current execution report, [CHANGELOG](../../CHANGELOG.md), and [regression tracker](Regression_Root_Cause_Tracker.md).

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
