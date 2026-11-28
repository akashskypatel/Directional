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
| Currency | 2026-11-28 UTC. [TB197 report](Architecture_M6_CP3_TB197_Four_Sided_Disc_Planar_Embedding_Execution_Report_20261128.md): execution PASS; independent review pending. [TB-REV-196](Architecture_M6_CP3_TB_REV_196_Four_Sided_Disc_Independent_Review_20261128.md): 1019/1019 independently accepted for the pinned test gate; UC4 combinatorial construction accepted for its stated domain, not embedding or production. [TB-REV-196 adv.](Architecture_M6_CP3_TB_REV_196_Adversarial_Review_20261128.md) II1–II5: domain gap (2200 undecided; O53), embedding needs a source-side domain, placement owner open (II3), theorem premises and arithmetic (II4), 65B out of sequence (II5). [A4 disc embedding DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md) decides II3/II4 (ED1/ED2) and freezes CB-222 slice 1 (closed form, no solve; 1023-row gate). [CB-222](Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Code_Build_Record_20261128.md) compiled the exact embedding and verifier; TB197 measured the isolated gate. HH1/HH2 carried. Six unequal and two equal-side sphere discs (TB-REV-195 CR1–CR4); corners and construction not wired. UC2 owner override retained; UC3 regular-boundary impossibilities remain. CP2 491/491; stable 67/17/50, debt1/deferred81; O51 pinned witness accepted, D7 numeric oracle carried (not a precondition), O50 open, B1 held, B2 unmeasured. No V5 or CP3/497/D0/H4 promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-222 candidate `15271934635`, source `44b6367b1a293ae367e5369798dcb002a184dda2`, compile run `46167842465`, ZIP `244683d7e161bf83275dc5d26be37c85ae14b953725a8c743e11d3c19e0cfd07`, 28/28 package checks; [record](Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Code_Build_Record_20261128.md). |
| Current TB evidence | [TB197 report](Architecture_M6_CP3_TB197_Four_Sided_Disc_Planar_Embedding_Execution_Report_20261128.md): 1023/1023 PASS, 1019 inherited matches (762 exact, 257 N1, including row858); four new guards PASS, membership 1104. Run `46169698911`, result `15273792349`, ZIP `ec69e6fc861137ddaa460a1e394bcb270587107bc01fb1caa4019fde41f38ee0`, 2054/2054 checks. Independent review pending; last independently accepted gate TB-REV-196 1019/1019. No production wiring or promotion. Comparator [TB196 report](Architecture_M6_CP3_TB196_Four_Sided_Disc_Execution_Report_20261128.md), run `46148326661`, result `15265246492`, ZIP `ed16ec508923a3edd8448a040cc2b48cd5e5eaf7f8fd43ace40c775f23749a14`, 2046/2046 checks, 1019/1019 PASS, membership1100, 797 exact + 218 N1 inherited including row858, four new guards PASS. TB195 comparator `15259492817`, ZIP `f2fb104ac182cc24f1f8d6f68116eeb0fcb6d0e95f166c73d6a322aadd8f2a4b`; TB-REV-196 independently accepts the 1019-row gate; TB195 is the unchanged 1015-row comparator. V5 run `45920872749`, result `15165185584`, missing BunnyRandom resource receipt. |
| Regression / debt | O51 trace ownership accepted for pinned witness; D7 exact numeric derivation carried, not a corners precondition. O52 quality item, O50 open, row971 defect discharged for pinned contract. DD5 combinatorial slice accepted; isolated unit-square embedding execution PASS, independent review and production region wiring open. O53 (non-stable): four-sided domain gap; 256 tuples fillable beyond UC4, 244 impossible, 2200 undecided; HH1/HH2 carried to step 6. HH1 per-input construction-domain oracle and HH2 checked arithmetic/resource limit carried before production; HH2 before any unbounded caller. B1 fallback cell164 held (DESIGN §5.2); B2 off-gate cause unproved. Stable 67/17/50, debt1/deferred81; J6 not exercised. |
| Executor | Unchanged harness SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; TB197 executor `44b6367b1a293ae367e5369798dcb002a184dda2`; TB196 executor `eb55a07a728037b3942dbe20871c37233e0364d2`; TB195 executor `e55f01b9ac86e2dc0159771a45521cb6f35049be`. |
| Terminal execution request | CB-222 compile `m6-cp3-cb222-compile`, run `46167842465`; TB196 `m6-cp3-tb196-exec`, run `46148326661`; TB197 `m6-cp3-tb197-exec`, run `46169698911`. |
| First unresolved question | TB-REV-197 independent gate review; the composition slice may need a local solve (ED2); O53 domain completion at step 6; owner may override UC2. Vase ungated end-to-end. |

## Mandatory next turn

- **COMPLETE:** … → TB-REV-195 (+adv. GG1–GG4) → unequal-side DEFN → CB-221 → TB-EXEC-196 (PASS) → TB-REV-196 (independent, test gate only; +adv. II1–II5; O53 opened) → A4 disc embedding DEFN (ED1–ED6; II3/II4 decided; CB-222 and TB-EXEC-197 frozen). → CB-222 (compile only; no runtime) → TB-EXEC-197 (PASS). Earlier chain: [CHANGELOG](../../CHANGELOG.md).
- **Records:** [TB197 report](Architecture_M6_CP3_TB197_Four_Sided_Disc_Planar_Embedding_Execution_Report_20261128.md); [embedding DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md); [TB-REV-196 adv.](Architecture_M6_CP3_TB_REV_196_Adversarial_Review_20261128.md). [CB-222](Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Code_Build_Record_20261128.md).

```text
NEXT_TURN: M6-CP3-TB-REV-197
Owner: Independent review only. No runtime, compile, relink, repair, source/test/fixture/selector/harness mutation or production activation.
Authority: Architecture_M6_CP3_TB197_Four_Sided_Disc_Planar_Embedding_Execution_Report_20261128.md; gates/Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Exact_Manifest.md; DEFN A4 disc embedding ED1-ED6; CB-222 record.
  Reopen candidate 15271934635, exact source/executor 44b6367b1a293ae367e5369798dcb002a184dda2, TB197 result 15273792349 and TB196 comparator 15265246492. Verify exact archive hashes, 1023 outcomes, 1104 membership, 1019 inherited N1-N3 comparisons and four new guard assertions; re-derive decisive ED1-ED6 claims independently, including injectivity premises and typed refusals. Carry O53/HH1/HH2 and ED1/ED2 region composition obligations. Stop on evidence or contract mismatch; no repair in review.
Then, only if review authorizes: DEFN fill domain (A4D2 part 3) -> DEFN region composition -> DEFN 65B -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4. No gate credit before TB-REV-197.
```

## Turn Sequence

| # | Turn | Scope |
|---|---|---|
| 1 COMPLETE | CB-222 `M6-CP3-CB-222-P13-FOUR-SIDED-DISC-PLANAR-EMBEDDING` | Compile only; exact diff; gate manifest frozen (ED6). |
| 2 NEXT | TB-EXEC-197 (execution PASS) → TB-REV-197 (NEXT) | Gate 1023/1023 PASS; rows 1–1019 N1–N3-equal to TB196; independent acceptance pending. |
| 3 | DEFN fill domain (A4D2 part 3) → CB → TB → REV | Region fragments as exact polygons bound to A3 breakpoints. |
| 4 | DEFN region composition → CB → TB → REV | Per-vertex exact support held in A4 `RegionCellComplex` (ED1, ED2 contract). |
| 5 | DEFN 65B → CB → TB → REV | Reciprocal trace intervals before any produced disc is accepted (II5). |
| 6 | DEFN four-sided domain completion → CB → TB → REV | O53 / II1 classification; HH1 per-tuple oracle; HH2 checked budget. |
| 7 | DEFN sphere region construction | First production caller. |
| 8 | Rail/cut corners (GG3) → Vase row → 65D (O50) → O41 and the switch | — |

Not allowed in any step: changing A3 counts to fit A4, deleting slivers, B1 or fallback repair, changing dispatch or the veto, promoting CP3/497/D0/H4.

## Context Load Plan - DURABLE, DO NOT DELETE

`load_next`: [TB197 report](Architecture_M6_CP3_TB197_Four_Sided_Disc_Planar_Embedding_Execution_Report_20261128.md); [CB-222](Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Code_Build_Record_20261128.md); [CB-222/TB197 manifest](gates/Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Exact_Manifest.md); [TB-REV-196](Architecture_M6_CP3_TB_REV_196_Four_Sided_Disc_Independent_Review_20261128.md); [TB196 report](Architecture_M6_CP3_TB196_Four_Sided_Disc_Execution_Report_20261128.md); [CB-221 manifest](gates/Architecture_M6_CP3_CB221_TB196_Four_Sided_Disc_Exact_Manifest.md); [unequal-side DEFN](Architecture_M6_CP3_DEFN_P13_A4_Unequal_Side_Construction_20261128.md); [TB-REV-195](Architecture_M6_CP3_TB_REV_195_Region_Corner_Sides_Independent_Review_20261128.md); [TB-REV-195 adv.](Architecture_M6_CP3_TB_REV_195_Adversarial_Review_20261128.md); [corners DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Corners_20261128.md); [DESIGN.md](DESIGN.md) §4.9, §5, §7; [LESSONS.md](LESSONS.md).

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
