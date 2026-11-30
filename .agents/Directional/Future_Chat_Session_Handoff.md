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
| Currency | 2026-11-30 UTC. [Sphere quality census DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Quality_Census_20261130.md) freezes CB-238 (exhaustive census; QC1, UU2) and CB-239 (region-draft determinism; QC2, UU3) with TB-EXEC-204 (1084 rows; gate `3c9d18ef…43cc`; membership 1165). CB-238 compile verified; [CB-238 build](Architecture_M6_CP3_CB238_P13_Sphere_Quality_Census_Code_Build_Record_20261130.md). CB-239 compile verified; [CB-239 build](Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Code_Build_Record_20261130.md). Compile-only, tests-only; runtime-free; no tier decided. [TB-REV-203R adv.](Architecture_M6_CP3_TB_REV_203R_Adversarial_Review_20261130.md): UU1 carried to 65D. CP2 491/491; stable 67/17/50, debt1/deferred81. No V5 or CP3/497/D0/H4 promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-239 source `86011e0db824c1a9646bfcfa154dff3fde466842`, candidate `15360482361`, run `46385796711`, ZIP `b529693af05c92c1892297f3aae1ba7f463b9e82489d65c8b095b879e83c7259`, compile verified. CB-238 source `3dc9bfd8f5b0a2d877a363ba7ea73147433d7fc1`, candidate `15359625318`, run `46382125463`, ZIP `32ed2db07a9e5b06d4de80d4fd26e293b1ec1a2c926ea478c4af86d91250d619`, compile verified. CB-237 source `a1317bb3b4158286937ef64e847a819cb9b27122`, candidate `15349626815`, run `46358922112`, ZIP `6baab3fc2e56fb78e3c35848d5765d4435ec77736eef757a24eb021109cc7543`, compile verified. CB-236 source `e52f327cff10df2b1d5f58705e6fc556259ab375`, candidate `15335445782`, run `46324069766`, ZIP `d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d`, compile verified. CB-235 source `15c61a277f21d3aa881f3125f887a7536bf7f220`, candidate `15334186732`, run `46321738445`, ZIP `7bfac9fc943e8745698b31f759e605de7cc334333e51279730baf5f43e1e1d0d`, compile verified. CB-234 source `c66c5e0e07a4ef8855a15c18843e18cede6fa3af`, candidate `15332649954`, run `46319228850`, ZIP `72ba9dc59605fc39e6d4b78ecb021d9c80fa7c3d74508f0fb9cd388f93a7ce90`, compile verified. CB-233 source `a5f9312bd34449958a3bc7002683d94eca65e8bd`, compile verified. |
| Current TB evidence | [TB203R execution](Architecture_M6_CP3_TB203R_Resource_Overflow_Witness_Execution_Report_20261130.md): 1082/1082 PASS; 1081 unchanged (566 exact, 513 N1, 2 N3); receipts identical; row 1080 PASS; result `15352096042`, ZIP `908f7815…c085`; membership 1163 (81 deferred). Sphere only. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O51 pinned; O52 quality; O50 open; O53 four-sided domain gap; HH1 carried. PP1/RR2 exactly-once seam/side/origin and orientation refusal guards 1073–1077 PASS; exact span binding remains baseline-validator authority. RR1 row-permutation 1078 PASS; HH2 resource guards 1079–1082 executed PASS; SS1 discharged by TB-REV-203R for the isolated multiplication guard; HH2 production aggregate admission remains open. GG3 latent chained-span refusal and boundary-phase budget control carried; NN3a discharged on its frozen contract; NN4a charged loops and pinned guards accepted. TB203 inherited timing +62.03%; TB203R total wall −41.81% vs TB203, uncontrolled hosted runners, non-stable observation, cause unknown. B1 held; B2 unmeasured; J6 not exercised. OO3 accepted for the pinned sphere; OO4 census pending. |
| Executor | TB203R semantic and executor source `a1317bb3b4158286937ef64e847a819cb9b27122`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. Prior TB202R corrected executor `38599f5938a1469f68dfb6952c2daafb530d844d`; [correction record](Architecture_M6_CP3_CB233R_TB202_Gate_Identity_Correction_Record_20261129.md). CB-233 artifact 15320109925, ZIP `e7e8701cba8416387567437a182c6cedde6c05922aebd549c0ebd8d143a21d8a`. |
| Terminal execution request | TB203R `m6-cp3-tb203r-exec`, event `2889519a3f5ade9065e9aa2da26f8f0f69684187`, request SHA-256 `25b6569fc8eafee0d8312893de577ce5a69c1d51add6f3b677a0f6e26df54b0b`, run 46362200898, job 141659819792, result 15352096042, success. [TB203R execution](Architecture_M6_CP3_TB203R_Resource_Overflow_Witness_Execution_Report_20261130.md). Prior TB203/TB202R and invalid TB202 exact authorities retained in respective execution reports. |
| First unresolved question | `M6-CP3-TB-EXEC-204`: immutable candidate `15360482361`, 1084-row gate; receipts 1083/1084 verbatim. Then TB-REV-204, owner Certified-vs-D1 question. 65D (UU1), O53/HH1, GG3 and Vase follow. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-203R adv. (UU1–UU3) → sphere quality census DEFN (QC1–QC3; CB-238, CB-239 and TB204 gate frozen) → CB-238 and CB-239 compile verified. Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [CB-239 build](Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Code_Build_Record_20261130.md); [CB-238 build](Architecture_M6_CP3_CB238_P13_Sphere_Quality_Census_Code_Build_Record_20261130.md); [sphere quality census DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Quality_Census_20261130.md) (QC1 exhaustive census, UU2; QC2 region-draft determinism, UU3; UU1 carried to 65D); [TB-REV-203R adversarial](Architecture_M6_CP3_TB_REV_203R_Adversarial_Review_20261130.md).

```text
NEXT_TURN: M6-CP3-TB-EXEC-204
Owner: Test + Benchmark only. Use immutable CB-238 + CB-239 candidate `15360482361` (source `86011e0db824c1a9646bfcfa154dff3fde466842`, ZIP `b529693af05c92c1892297f3aae1ba7f463b9e82489d65c8b095b879e83c7259`); do not rebuild. Runtime only after formal CB-239 closeout.
Authority: Architecture_M6_CP3_DEFN_P13_Sphere_Quality_Census_20261130.md QC1–QC3; gates/Architecture_M6_CP3_CB238_CB239_TB204_Sphere_Quality_Census_Exact_Manifest.md.
  1084-row gate SHA-256 3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc; harness 423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c; deferred ledger fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce (81; membership 1165). All rows PASS; rows 1–1082 N1–N3-equal to TB203R result 15352096042 ZIP 908f7815dc7946de4523c3fa31d4362e807afcd15641bbe44b998aa8d979c085. Receipts 1045/1050/1056/1067/1072 byte-identical; all row 1083 SphereQualityHit and SphereQualityCensus lines and row 1084 output including RegionDraftPermutationReceipt lines verbatim. STOP on mismatch; do not adapt.
Then: TB-REV-204 -> owner Certified-vs-D1 question -> (optional quality-mechanism DEFN) -> DEFN 65D (UU1 staged admission + embeds flag, 27-row timing; option-off then flip) -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: rebuild, change product/test/fixture/selector/harness/workflow, weaken the validator, decide the tier, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE (compile) | `M6-CP3-CB-238-P13-SPHERE-QUALITY-CENSUS` | Compile only (`80def0e2…797b`). |
| 2 COMPLETE (compile) | `M6-CP3-CB-239-P13-REGION-DRAFT-DETERMINISM` | Compile only (`f2ba0c6f…8c3`). |
| 3 NEXT | TB-EXEC-204 → TB-REV-204 | 1084-row gate `3c9d18ef…43cc`; rows 1–1082 N1–N3 = TB203R `15352096042`; receipts 1045/1050/1056/1067/1072 byte-identical; receipts from rows 1083/1084 verbatim. |
| 4 | Owner's Certified-vs-D1 question with the exhaustive census | Optional quality-mechanism DEFN under the exact certificate (RR3), only if required. |
| 5 | DEFN 65D per-disc dispatch | UU1 staged admission (fill stage from plan data, then aggregate before downstream allocation) and `embeds`; 27-row timing; option-off, then flip. |
| 6 | O53/HH1 → GG3 → Vase → O50 → O41 and the switch | — |

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, changing dispatch or the veto outside step 5, deciding the tier without the owner, or promoting CP3/497/D0/H4/V5.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [CB-239 build](Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Code_Build_Record_20261130.md); [CB-238 build](Architecture_M6_CP3_CB238_P13_Sphere_Quality_Census_Code_Build_Record_20261130.md); [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md); [TB203R execution](Architecture_M6_CP3_TB203R_Resource_Overflow_Witness_Execution_Report_20261130.md); [CB-237 build](Architecture_M6_CP3_CB237_P13_Resource_Overflow_Witness_Code_Build_Record_20261130.md); [TB-REV-203 corrective authority](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md); [TB203 execution](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md); [hardening DEFN](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md); [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md); [TB-REV-202 adversarial](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md); [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md); [TB202R execution](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md); [TB-REV-201 adv.](Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md); [TB-REV-201](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md); [A4 sphere assembly DEFN](Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md); [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md). Earlier exact evidence is indexed by the current review, current execution report, [CHANGELOG](../../CHANGELOG.md), and [regression tracker](Regression_Root_Cause_Tracker.md).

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
