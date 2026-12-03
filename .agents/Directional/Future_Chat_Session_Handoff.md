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
| Currency | 2026-12-03 UTC. [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md): 1123/1123 accepted for the frozen test gate and pinned attribution only; candidate `15749298811`, result `15758614626`; 1119 inherited logs equal (797 exact, 322 N1/N2), 25/25 derivations, 64/64 chart fields equal. CH3 route B stands (production `accepted=false`). [TB-REV-217 adversarial](Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md) TR1–TR7: the worst shape extremes repeat at the same local quads in the six unequal-side discs; root-cause candidate is pentagon-triangle spokes g2=g3=g5=1 with centroid hubs; H-map unresolved; QR5 option (i) withdrawn; 65D and quality-stage definitions held. TB213 RED, TB209 STOP, CE4 RED historical. CP2 491/491; stable 67/17/50, debt1/deferred81; no CP3/497/D0/H4/V5 or production promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-258 source `08259ecbbf531cda087ef6d9827363d18ca7a6f1` (compile PASS; [build record](Architecture_M6_CP3_CB258_P13_Sphere_Chain_Quality_Attribution_Code_Build_Record_20261203.md)). |
| Current TB evidence | [TB217 execution](Architecture_M6_CP3_TB217_Sphere_Chain_Quality_Attribution_Execution_Report_20261203.md); [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md) accepts 1123/1123 for frozen measurement only. Comparator TB216 `15724976759`. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O50 open; O53 four-sided gap; HH1 carried. UU3 discharged for frozen replay; YY4/YY5 carried (YY5 after 65D). AB2–AB3 accepted on chain logical-record model; HH2 open. B1 held; B2 unmeasured; J6 unexercised. OO4 pinned defects removed; general OO4/RR3 open. |
| Executor | TB217 pinned candidate source (Branch row); harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. TB216 executor `a834782e668e6a75ad8dd33903707d13b5854392`. |
| Terminal execution request | TB217 `m6-cp3-tb217-sphere-chain-quality-attribution`, run 47158062839, job 144437892340, result `15758614626`, event `5173637aac1b90a1c1e1eb777b0e3bc3a8ce071c`; 1123/1123 PASS, no STOP. |
| First unresolved question | Do the TB217 defect quads lie in square-space slivers of the pentagon-triangle embedding (TR2)? Census next; construction fix before the owner QR5 packet and the pair slice. |

## Mandatory next turn

```text
NEXT_TURN: M6-CP3-DEFN-P13-FOUR-SIDED-DISC-EMBEDDING-SHAPE-CENSUS
Owner: definition only, runtime-free; freeze an exact test-only diff, gate TSV and manifest; no product change.
Authority: Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md (TR1-TR7); TB217 result 15758614626 raw/1121-1123.log; Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md; TB-REV-195/196/197 (DD5, UC4); DESIGN §4.9.
Do: define receipt-only rows that measure the unit-square embedding (embed_four_sided_disc_in_unit_square / the chain's disc stage, product functions only, no re-implementation). Use the side counts of all eight pinned sphere regions (six pentagon-triangle discs and the two grid-class controls). Record per disc: counts, rotation, class, and spoke parameters g1-g5, hg, hu, hv. Record per block: dimensions and square-space edge-length ratio to the uniform 1/count spacing, minimum angle and aspect. Record square-space distributions per disc. For each TB217 worst-list local quad (0, 1, 29-33, 211, 213, 241, 244, 271, 302): its block, its distance in rings from hub3 and hub5, and its square-space minimum angle, aspect and longest edge. Assert as premises that the chain's local quad order and square positions equal the disc-stage output, with 8 regions and 1201/32 quads; otherwise derivation STOP. Preregister: P1, the TB217 aspect and size worst quads lie in one-quad-thick spoke blocks with square-space aspect >= 10; P2, the minimum-angle and warpage worst quads lie within two rings of a hub or in blocks with square-space minimum angle < 30 degrees; P3, the bulk blocks' square-space minimum-angle P5 is < 35 degrees. Routing: if P1 and P2 hold, the next step is the construction-fix DEFN. If the worst quads are well shaped in square space, the defect is in the lift, and a lift-attribution DEFN replaces the fix. P3 decides whether the interior angle and field failure is construction or lift. Values are recorded, not judged.
Then: CB-259 -> TB-EXEC-218 -> TB-REV-218 -> DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING (fix within the certified pentagon-triangle family; keep the theorem domain, A3 counts, boundary positions, the exact strict-convexity certificate and the resource bound; register every changed inherited UC4/chain row; re-measure gate rows 1119-1123) -> CB-260 -> TB-EXEC-219 -> TB-REV-219 (re-attribute the residual; re-assemble the owner QR5 packet only for the residual) -> owner route-B decision if a residual remains -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-261 -> TB-EXEC-220 -> TB-REV-220 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-262 -> TB-EXEC-221 -> TB-REV-221 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; TR5 chart-authority cost) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: build or execute; change product code, validators, optimizer, thresholds, map or tier; edit frozen rows; assert quality outcomes; choose a QR5 option; start 65D or a quality-stage DEFN; put plan IDs in code; promote CP3/497/D0/H4/V5.
```

## Turn Sequence

1. `M6-CP3-CB-258` / `TB-EXEC-217` / `TB-REV-217` — COMPLETE; TB-REV-217 adversarial TR1–TR7 corrects attribution, QR5 withdrawn.
2. **NEXT** `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-EMBEDDING-SHAPE-CENSUS` → CB-259 → TB-EXEC-218 → TB-REV-218.
3. `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING` (or lift-attribution DEFN if P1/P2 fail) → CB-260 → TB-EXEC-219 → TB-REV-219 (residual only).
4. Owner route-B decision, if a residual remains (blocks 65D and quality-stage DEFN, not validity slices).
5. `M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION` → CB-261 → TB-EXEC-220 → TB-REV-220.
6. `M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-262 → TB-EXEC-221 → TB-REV-221.
7. `M6-CP3-DEFN-P13-QUAD-LINEAGE` (R5d).
8. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; TR5 chart-authority cost).
9. Hard-feature scope DEFN.
10. Isolation-seam sheet authority.
11. `M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER` slices (hard pre-flip gate).
12. Owner Certified-vs-D1, then the 65D flip DEFN.
13. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## Context Load Plan - DURABLE, DO NOT DELETE

`cb258_build`: [CB-258 compile record](Architecture_M6_CP3_CB258_P13_Sphere_Chain_Quality_Attribution_Code_Build_Record_20261203.md) (candidate `15749298811`, no runtime).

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

At authorized closeout, **replace** current authority, next action, conditional successor and context **in place**. Keep durable sections. Archive completed changes in `CHANGELOG.md`, evidence in reports/tracker, tasks in `TODO.md`. Never add a second `CURRENT` section or transcript.
