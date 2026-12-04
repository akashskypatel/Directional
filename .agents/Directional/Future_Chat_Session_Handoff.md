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
| Currency | 2026-12-04. [TB-REV-222](Architecture_M6_CP3_TB_REV_222_Region_Map_Scaling_Census_Independent_Review_20261204.md): 13/13 slice PASS; adversarial AR-A..AR-G recorded; D6 non-discriminating, successor narrowed to a size-aware work charge. TB220 1127/1127 strict; membership 1215 (→1221 at next full gate). Production `accepted=false`; no promotion. |
| First unresolved question | Next: `M6-CP3-DEFN-P13-REGION-MAP-BIT-COST-ADMISSION`. Owner, parallel: route B; bounded-precision map positions (DESIGN amendment). |

## Mandatory next turn

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-MAP-BIT-COST-ADMISSION
Owner: definition author; runtime-free; documents only.
Authority: DESIGN §10.2; TB-REV-222 record (adversarial AR-A..AR-F); census DEFN D2b/D6; TB222 result 15855043626 receipts.
Do: within the current DESIGN (exact mean-value solve, positions unchanged), define one size-aware charge for map_region_to_unit_square's elimination, back-substitution and certificate, so kRegionSquareMapWorkLimit (value unchanged) bounds real arithmetic cost; derive it from operand sizes the code can read, not from D6 projections. Freeze one exact product+test .diff (sha256, pre/post blobs) and slice TSV with: the six census rows' exact charges re-pinned as a declared charge redefinition, not a weakening; a refusal witness that today's count admits and the new charge refuses; the sphere chain's margin to the limit; a predicted log for every inherited row (positions and digests unchanged). State numbering dependence (AR-E).
STOP: any position or output change; a sphere region refused; DESIGN/policy edit needed; a projection used as measured cost.
Do not: touch RegionQuadSupport, storage admission, separation, optimizer, validators, thresholds, A8 or TR5; decide bounded-precision positions (owner).
Then: M6-CP3-CB-264 (compile) -> M6-CP3-TB-EXEC-223-MAP-BIT-COST-SLICE -> M6-CP3-TB-REV-223 -> DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION (same model, RegionQuadSupport) -> its CB/TB/REV -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner, in parallel: route B; bounded-precision map positions.
```

## Turn Sequence

1. `M6-CP3-DEFN-P13-REGION-MAP-BIT-COST-ADMISSION` — **NEXT** (narrowed by the TB-REV-222 adversarial review; replaces the withdrawn `M6-CP3-DEFN-P13-REGION-MAP-EXACT-SOLVE`).
2. `M6-CP3-CB-264` (compile).
3. `M6-CP3-TB-EXEC-223-MAP-BIT-COST-SLICE`.
4. `M6-CP3-TB-REV-223`.
5. Then the NEXT_TURN `Then:` chain.

## Context Load Plan - DURABLE, DO NOT DELETE

`tb222_execution`: [TB222 execution](Architecture_M6_CP3_TB222_Region_Map_Scaling_Census_Slice_Execution_Report_20261204.md) — 13/13 PASS; all seven inherited logs equal (five exact, two N1/N2), all six receipts byte-identical to D4; postflight PASS, result `15855043626`, no STOP. D6 EXACT-SOLVE; slice only.

`cb263_build`: [CB-263 compile record](Architecture_M6_CP3_CB263_P13_Region_Map_Scaling_Census_Code_Build_Record_20261204.md) — candidate `15854196850`, source `53b30bb01cb940d6c41dbc55f176f34c0c76c536`; no runtime.

`tb221_full`: [TB-REV-221](Architecture_M6_CP3_TB_REV_221_Region_Pair_Intersection_Independent_Review_20261204.md) — independent review; [execution](Architecture_M6_CP3_TB221_Region_Pair_Intersection_Full_Gate_Execution_Report_20261204.md). Result `15834833236`; exact discrepancy retained; use prospective full-log correction at the next gate, not retrospective acceptance.

`tb221_slice`: [execution](Architecture_M6_CP3_TB221_Region_Quad_Separation_Certificate_Slice_Execution_Report_20261204.md) — 10/10 PASS; all five inherited logs equal (3 exact, 2 N1/N2); postflight PASS; no cost STOP; result `15826741363`; no full gate or promotion.

`cb262b_build`: [CB-262B compile record](Architecture_M6_CP3_CB262B_P13_Region_Quad_Separation_Chain_Code_Build_Record_20261204.md) — candidate `15827491883`; no runtime.

`cb262_build`: [CB-262 compile record](Architecture_M6_CP3_CB262_P13_Region_Pair_Intersection_Code_Build_Record_20261204.md) — candidate `15823763055`; no runtime.

`tb220_review`: [TB-REV-220](Architecture_M6_CP3_TB_REV_220_Four_Sided_Disc_Balanced_Embedding_Independent_Review_20261204.md) — exact review, D5 and QR5 residual owner packet.

`tb218_review`: [TB-REV-218](Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md), frozen gate and D6 routing.

- **TB-REV-218 adversarial (2026-12-03):** [record](Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md). Acceptance holds. Bulk defect = 900-quad triangle-u-v block (hub3 near-collinear spoke ends); field attribution is a hypothesis; admission duplicates the spoke choice; split into CB-260 slice/TB-EXEC-219-DISC-SLICE/CB-261/TB-EXEC-220/TB-REV-220.

- **DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING (2026-12-04):** [definition](Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md). Shared spoke choice (g5=1; balanced x=D−B−1, y=C−A−1 when in range, else today's extremes) for construction and admission; hub5 at the spoke-end diagonals; sphere discs 985 quads (F 5974); predicted square min angle 35.90°; falsifier: row 1121 interior field p50 ≤15.0°. Two slices: CB-260 (product + disc tests) → TB-EXEC-219-DISC-SLICE → CB-261 (display rows) → TB-EXEC-220 → TB-REV-220.

`tb220_execution`: [TB220 execution](Architecture_M6_CP3_TB220_Four_Sided_Disc_Balanced_Embedding_Execution_Report_20261204.md) — exact evidence; see current authority above.

`tb218_execution`: [TB218 execution](Architecture_M6_CP3_TB218_Four_Sided_Disc_Embedding_Shape_Census_Execution_Report_20261203.md): 1125/1125 PASS, 1123 inherited logs equal (790 exact, 333 N1/N2), membership 1206 (81 deferred), receipts 258/86 lines, two aggregate and 20 worst-quad derivations equal, no STOP. Result `15780961441`; independent review accepted (P1 14/14, P2 20/20, P3 6/6).

`tb219_execution`: [TB219 disc slice](Architecture_M6_CP3_TB219_Four_Sided_Disc_Balanced_Parameters_Disc_Slice_Execution_Report_20261204.md): 22/22 PASS; 20 inherited logs equal (2 exact, 18 N1/N2); postflight PASS; result `15801957169`; row 10 11.26 s of 329.54 s. No full gate or promotion.

`cb261_build`: [CB-261 compile record](Architecture_M6_CP3_CB261_P13_Sphere_Chain_Balanced_Row_Registration_Code_Build_Record_20261204.md) (candidate `15806165605`, no runtime).

`cb260_build`: [CB-260 compile record](Architecture_M6_CP3_CB260_P13_Four_Sided_Disc_Balanced_Parameters_Code_Build_Record_20261204.md) (candidate `15792117956`, no runtime).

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

Replace authority in place.
