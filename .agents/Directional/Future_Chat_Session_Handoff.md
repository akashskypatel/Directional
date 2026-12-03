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
| Currency | 2026-12-03. [TB-REV-218 adversarial](Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md) (AR1–AR9): 1125/1125 frozen-gate acceptance stands; successor scope corrected. Production `accepted=false` |
| Branch / source | PR #8, `agent/surface_cell_quad/p5-recover-bridge-healing`; CB-259 source `b10fe88c57e2150891de76095f28ecdcd85bb759`. |
| Current TB evidence | [TB218 report](Architecture_M6_CP3_TB218_Four_Sided_Disc_Embedding_Shape_Census_Execution_Report_20261203.md): result `15780961441`, 1125/1125 PASS, no STOP. |
| Regression / debt | Per tracker: O50, O53, HH1, YY4/YY5, HH2, B1, B2, J6 open. |
| Terminal execution request | TB218 run 47204085898, job 144603636695 |
| First unresolved question | M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING, scoped by TB-REV-218 adversarial AR2–AR9: shared spoke-parameter selection (construction + admission), non-degenerate triangle u-v block, two slices. |

## Mandatory next turn

```text
NEXT_TURN: M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING
Owner: definition only; runtime-free (no build, run or probe; -fsyntax-only is not compile evidence).
Authority: Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md (AR1-AR9); Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md; Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md (D6, field wording corrected by AR3); TB218 result 15780961441 (raw/1124.log, raw/1125.log); TR1-TR7.
Do:
(1) Define one shared spoke-parameter selection (x=g1, y=g4, g5) inside the certified pentagon-triangle family. Both the construction (FourSidedDiscQuadrangulation pentagon_triangle) and the resource admission (QuadAssemblyResourceAdmission pentagon_triangle_quads) consume it, so there is no second copy (AR4). Prove the rule picks inside the positivity intervals for every in-domain input, so the theorem domain is unchanged (AR5).
(2) Define the triangle geometry (glued-chord position, hub3 and hub5 placement) so that the 900-quad u-v block is no longer near-degenerate (AR2). Keep the A3 counts, the boundary positions and the exact strict-convexity certificate. Do not promise removal of the S-forced g5/hg bands; make them geometrically narrow instead (AR5).
(3) Give an exact table for all 8 sphere discs: (x,y,g5), hg/hu/hv, block dims, quads per disc and the sphere total.
(4) Freeze two exact diffs. Slice 1: product selection, construction and admission, plus disc and admission unit rows, including an exhaustive small-count in-domain sweep under the exact certificate. Slice 2: every inherited sphere chain and census expectation that depends on the parameter choice, found by exact search (7270 at SurfaceCellTracingDisplayTests.cpp:3795, the 1201/32 premises at :8825/:8866, the rows 1124/1125 layout logic; retire or rewrite the row 1125 TB217 local join as a block-level census, keeping square and lifted metrics side by side), each with an exact derivation (AR6).
(5) Freeze the narrow slice TSV (disc and admission rows only), the full-gate TSV and the manifest.
(6) Pre-register predictions: per-block square minimum angle P5, maximum angle, aspect and the hub-quad angle; the direction of lifted rows 1119-1123, with a numeric bound where derivable; and the H-field-construction falsifier on the row 1121 interior field median (AR3). accepted=false may persist and is recorded, not a STOP (AR9).
Then: CB-260-P13-FOUR-SIDED-DISC-BALANCED-PARAMETERS (slice 1, compile-only) -> TB-EXEC-219-DISC-SLICE (registered disc/admission rows only; STOP on certificate, count or domain mismatch; no review turn on PASS) -> CB-261-P13-SPHERE-CHAIN-BALANCED-ROW-REGISTRATION (slice 2, compile-only) -> TB-EXEC-220 (full gate) -> TB-REV-220 (re-attribute the residual incl. the ~4.7 deg lift P5 cost; rebuild the owner QR5 packet only for the residual) -> owner route-B decision if a residual remains -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-262 -> TB-EXEC-221 -> TB-REV-221 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-263 -> TB-EXEC-222 -> TB-REV-222 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; TR5 chart-authority cost) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: implement or execute; leave the pentagon-triangle family or add irregular vertices; change thresholds, validators, optimizer, tier, map, A3 counts or boundary positions; claim field attribution from square-space data; edit inherited expectations without an exact derivation; choose a QR5 option; start 65D or a quality-stage DEFN; promote CP3/497/D0/H4/V5.
```

## Turn Sequence

1. `M6-CP3-CB-259` / `TB-EXEC-218` / `TB-REV-218` — COMPLETE; adversarial AR1–AR9 (scope corrected, work split into two slices).
2. **NEXT** `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING`.
3. `M6-CP3-CB-260-P13-FOUR-SIDED-DISC-BALANCED-PARAMETERS` → `M6-CP3-TB-EXEC-219-DISC-SLICE`.
4. `M6-CP3-CB-261-P13-SPHERE-CHAIN-BALANCED-ROW-REGISTRATION` → `M6-CP3-TB-EXEC-220` → `M6-CP3-TB-REV-220` (residual only).
5. Owner route-B decision, if a residual remains.
6. `DEFN-P13-REGION-PAIR-INTERSECTION` → CB-262 → TB-EXEC-221 → TB-REV-221.
7. `DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-263 → TB-EXEC-222 → TB-REV-222.
8. `DEFN-P13-QUAD-LINEAGE` (R5d).
9. `DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; TR5).
10. Hard-feature scope DEFN.
11. Isolation-seam sheet authority.
12. `DEFN-P13-DEGRADED-REGION-PRODUCER` slices.
13. Owner Certified-vs-D1, then the 65D flip DEFN.
14. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## Context Load Plan - DURABLE, DO NOT DELETE

`tb218_review`: [TB-REV-218](Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md), frozen gate and D6 routing.

- **TB-REV-218 adversarial (2026-12-03):** [record](Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md). Acceptance holds. Bulk defect = 900-quad triangle-u-v block (hub3 near-collinear spoke ends); field attribution is a hypothesis; admission duplicates the spoke choice; split into CB-260 slice/TB-EXEC-219-DISC-SLICE/CB-261/TB-EXEC-220/TB-REV-220.

`tb218_execution`: [TB218 execution](Architecture_M6_CP3_TB218_Four_Sided_Disc_Embedding_Shape_Census_Execution_Report_20261203.md): 1125/1125 PASS, 1123 inherited logs equal (790 exact, 333 N1/N2), membership 1206 (81 deferred), receipts 258/86 lines, two aggregate and 20 worst-quad derivations equal, no STOP. Result `15780961441`; independent review accepted (P1 14/14, P2 20/20, P3 6/6).

`cb259_build`: [CB-259 compile record](Architecture_M6_CP3_CB259_P13_Four_Sided_Disc_Embedding_Shape_Census_Code_Build_Record_20261203.md) (candidate `15771907236`, no runtime).

`cb258_build`: [CB-258 compile record](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-218-folded-cb258) (candidate `15749298811`, no runtime).

`cb257_build`: [CB-257 compile record](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-217-folded-cb257) (candidate `15711345525`, no runtime).

`tb217_execution`: [TB217 terminal execution](Architecture_M6_CP3_TB217_Sphere_Chain_Quality_Attribution_Execution_Report_20261203.md) (1123/1123 PASS, independently reviewed).

`attribution_defn`: [sphere-chain quality attribution DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Quality_Attribution_20261203.md) (CB-258 test-only diff 586ea5fe, TB217 TSV 60504caa, manifest c0219281; receipt-only, frozen).

`attribution_review`: [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md) (QR5 owner packet, H-map/H-auth/H-local).

`attribution_basis`: [TB-REV-216 adversarial review](Architecture_M6_CP3_TB_REV_216_Adversarial_Review_20261203.md) (QR1–QR6; route B; attribution complete, owner decision pending).

`census_defn`: [sphere-chain production-gate census DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Production_Gate_Census_20261203.md) (CB-257 diff, TB-EXEC-216 manifest; receipt-only).

`review_next`: [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md) (comparator acceptance, route B); [TB216 execution](Architecture_M6_CP3_TB216_Sphere_Chain_Production_Gate_Census_Execution_Report_20261203.md) (64-field receipt); [TB-REV-215 adversarial review](Architecture_M6_CP3_TB_REV_215_Adversarial_Review_20261203.md) (CH1–CH5).

`load_next`: [TB-REV-215](Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md); [TB215 execution](Architecture_M6_CP3_TB215_Region_Lift_Certificate_Execution_Report_20261203.md); [CB-256 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-216-folded-cb256); [TB215 manifest](gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Exact_Manifest.md); [TB-REV-214](Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md); [TB214 execution](Architecture_M6_CP3_TB214_Positive_Weight_Square_Map_Execution_Report_20261203.md); [CB-255 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-215-folded-cb255); [TB214 manifest](gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md); [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md); [TB213 execution report](Architecture_M6_CP3_TB213_Sphere_Chain_Final_Validation_Execution_Report_20261202.md); [sphere validation DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Final_Validation_20261202.md); [CB-254 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-214-folded-cb254); [TB-EXEC-213 exact manifest](gates/Architecture_M6_CP3_CB254_TB213_Sphere_Chain_Final_Validation_Exact_Manifest.md); [TB-REV-212](Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md); [TB212 execution report](Architecture_M6_CP3_TB212_Chain_Mesh_Source_Provenance_Execution_Report_20261202.md); [CB-253 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-213-folded-cb253); [TB-EXEC-212 exact manifest](gates/Architecture_M6_CP3_CB253_TB212_Chain_Mesh_Source_Provenance_Exact_Manifest.md); [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md); Earlier records (CB-252 and older) remain in the consolidated D3 history, CHANGELOG and regression tracker. [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md).

0. [ORIENTATION.md](ORIENTATION.md) — project context, read first.
1. [ROADMAP.md](ROADMAP.md) — milestone position only.
2. This handoff. Earlier CB/TB/RA records and diffs: [folded index](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17). [RA-245/246](Architecture_M6_CP3_TB126_P13_Edge_Terminal_Correction_Independent_Review_20261117.md), [TB127 Review/RA-247](Architecture_M6_CP3_TB127_P13_Guard_And_Rotation_Locus_Independent_Review_20261117.md) and [RA-244](Architecture_M6_CP3_DEFN_P13_Edge_Terminal_Equivalence_Decision_Review_20261117.md) retain earlier evidence obligations.
3. [Architecture_M6_Frozen_Definitions.md](Architecture_M6_Frozen_Definitions.md), [DESIGN.md](DESIGN.md), [tracker](Regression_Root_Cause_Tracker.md) and [TODO](../../TODO.md).
4. [Historical record index](M6_Consolidated_Record.md#tb128-review-folded-execution-record-index-2026-11-17) resolves superseded filenames; old turn ladders and navigation preimages are history only, not instructions. CB84 Linux Vase diagnostic timing attempt, CB121A 16-row fan-resolver plan and CB102 withdrawn. Reviews runtime-free; no deprecated scratch-build authorization. D6 pending, chain switch off.

**Review tooling:** `tools/review_check.py authority <sha>` and `tools/review_check.py boundary`, `tools/selector_probe.py` and `tools/fixture_probe.py`; see [tools/README.md](tools/README.md). Consult original normative definitions and [LESSONS.md](LESSONS.md) before any later evidence or semantic decision.

- Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md — TR1–TR7 construction attribution (read before any disc-embedding DEFN).

- Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md — CB-259/TB218 shape census, P1–P3 routing.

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

Replace authority in place at closeout; archive changes to `CHANGELOG.md`, evidence to records, tasks to `TODO.md`.
