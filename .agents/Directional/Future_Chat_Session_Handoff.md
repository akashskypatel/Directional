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
| Currency | 2026-12-03 UTC. [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md): 1119/1119 accepted for the frozen test gate and pinned census only; candidate `15711345525`, source `a834782e668e6a75ad8dd33903707d13b5854392`, result `15724976759`; 1118 inherited logs equal (793 exact, 325 timing-only), membership 1200 (81 deferred). CH3 route B: ten calibrated quality limits fail, all measured validity conjuncts pass; production `accepted=false`. Owner pre-gate/Certified-vs-D1 decision pending; validity slices continue, 65D held. BG1 and census cost 329.60 s carried. Historical TB213 RED, TB209 STOP and CE4 RED retained. CP2 491/491; stable 67/17/50, debt1/deferred81; no CP3/497/D0/H4/V5 or production promotion. |
| Branch / source | PR #8 draft/open, `agent/surface_cell_quad/p5-recover-bridge-healing`. CB-258 source `08259ecbbf531cda087ef6d9827363d18ca7a6f1` (compile PASS; immutable candidate `15749298811`; [build record](Architecture_M6_CP3_CB258_P13_Sphere_Chain_Quality_Attribution_Code_Build_Record_20261203.md)). |
| Current TB evidence | [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md): 1119/1119 accepted for the frozen test gate and pinned census only; candidate `15711345525`, source `a834782e668e6a75ad8dd33903707d13b5854392`, result `15724976759`; 1118 inherited logs equal (793 exact, 325 timing-only), membership 1200 (81 deferred). CH3 route B: ten calibrated quality limits fail, all measured validity conjuncts pass; production `accepted=false`. Owner pre-gate/Certified-vs-D1 decision pending; validity slices continue, 65D held. BG1 and census cost 329.60 s carried. Historical TB213 RED, TB209 STOP and CE4 RED retained. CP2 491/491; stable 67/17/50, debt1/deferred81; no CP3/497/D0/H4/V5 or production promotion. Comparator TB215 `15700898951`; TB214 `15686780617`; TB213 `15653730204`; TB212 `15588641665`. |
| Regression / debt | TB199-KK2 discharged for pinned fixtures. O50 open; O53 four-sided domain gap; HH1 carried. UU3 discharged for frozen replay only; YY4/YY5 carried, YY5 after 65D. AB2–AB3 accepted on chain logical-record model; HH2 production-wide open. B1 held; B2 unmeasured; J6 not exercised. OO4 pinned pre-optimizer sphere defects removed; general OO4/RR3 certificate and quality open. |
| Executor | TB217 pinned candidate source `08259ecbbf531cda087ef6d9827363d18ca7a6f1`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` unchanged. TB216 executor `a834782e668e6a75ad8dd33903707d13b5854392`. |
| Terminal execution request | TB216 `m6-cp3-tb216-sphere-chain-production-gate-census`, run 47102687342, job 144240539593, result `15724976759`, event `42390b6b5c03f55362504abc48fd80bef9848b09`. 1119/1119 PASS; 1118 inherited equal (793 exact, 325 N1/N2); receipt 64/64, `accepted=false`, no STOP. Review accepted the frozen census only; route B. |
| First unresolved question | TB-EXEC-217 quality attribution receipts and derivation checks; TB-REV-217 owns H-map/H-auth/H-local attribution and the route-B owner packet. Region-pair validity slice follows; owner decision pending before 65D. See [exact manifest](gates/Architecture_M6_CP3_CB258_TB217_Sphere_Chain_Quality_Attribution_Exact_Manifest.md). |

## Mandatory next turn

```text
NEXT_TURN: M6-CP3-TB-EXEC-217
Owner: implementation; artifact-only test and benchmark execution; no rebuild or repair.
Authority: Architecture_M6_CP3_CB258_P13_Sphere_Chain_Quality_Attribution_Code_Build_Record_20261203.md; gates/Architecture_M6_CP3_CB258_TB217_Sphere_Chain_Quality_Attribution_Exact_Manifest.md (sha256 c0219281c6b6f051e3a2d322223331772f42ccd3d1c4519f8333d43889cbeb7d); Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Quality_Attribution_20261203.md; Architecture_M6_CP3_TB_REV_216_Adversarial_Review_20261203.md (QR1-QR6).
Do: use immutable candidate 15749298811, source 08259ecbbf531cda087ef6d9827363d18ca7a6f1, ZIP 52421c7f53577a92228dee7ad313f978eb4752d64d067f98e89fc392963a0df6; verify package and frozen TSV 60504caa9e9e7f13ca0133f05db61cd2f6b1e81a8affa975d0e504ed34de32d4 (1123 rows, membership 1204; 81 deferred); comparator TB216 result 15724976759 under N1/N2 only. All 1119 inherited rows incl. 1119 must be byte-equal under N1/N2; rows 1120-1123 PASS with complete receipts, values recorded not judged; region=all aggregates of 1121-1123 must reproduce row 1119 bit for bit when nan=0 and row 1120 input lines must equal 1119's, else derivation STOP; premise failure is STOP; elapsed >600 s per row, exit 124 or job ends without verdict is a cost STOP, no rerun. Record >450 s estimate misses for Review.
Then: TB-REV-217 (attributes H-map/H-auth/H-local, assembles owner packet per QR5) -> owner route-B decision (options i/ii/iii; blocks 65D and any quality-stage DEFN, not validity slices) -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-259 -> TB-EXEC-218 -> TB-REV-218 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-260 -> TB-EXEC-219 -> TB-REV-219 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; reuse census constraint choices or re-run census) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: rebuild, relink, configure, adapt tests/fixtures/TSV/harness, change validators/optimizer/pipeline/thresholds/map, judge quality values, decide route-B option or tier, promote CP3/497/D0/H4/V5.
```

## Turn Sequence

1. `M6-CP3-DEFN-P13-SPHERE-CHAIN-QUALITY-ATTRIBUTION` — frozen 2026-12-03 (definition, CB-258 diff, TB217 TSV and manifest; subsequently applied by CB-258).
2. `M6-CP3-CB-258-P13-SPHERE-CHAIN-QUALITY-ATTRIBUTION` — COMPLETE, compile-only candidate `15749298811`. `M6-CP3-TB-EXEC-217` — **NEXT**; then `M6-CP3-TB-REV-217` (attributes H-map / H-auth / H-local and assembles the owner packet per QR5).
3. Owner route-B decision (options i / ii / iii). Blocks 65D and any quality-stage DEFN, not validity slices.
4. `M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION` → CB-259 → TB-EXEC-218 → TB-REV-218.
5. `M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-260 → TB-EXEC-219 → TB-REV-219.
6. `M6-CP3-DEFN-P13-QUAD-LINEAGE` (R5d).
7. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; reuse census constraint choices or re-run census).
8. Hard-feature scope DEFN.
9. Isolation-seam sheet authority.
10. `M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER` slices (hard pre-flip gate).
11. Owner Certified-vs-D1, then the 65D flip DEFN.
12. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## Context Load Plan - DURABLE, DO NOT DELETE

`cb258_build`: [CB-258 compile record](Architecture_M6_CP3_CB258_P13_Sphere_Chain_Quality_Attribution_Code_Build_Record_20261203.md) (candidate `15749298811`, no runtime).

`cb257_build`: [CB-257 compile record](Architecture_M6_CP3_CB257_P13_Sphere_Chain_Production_Gate_Census_Code_Build_Record_20261203.md) (candidate `15711345525`, no runtime).

`attribution_defn`: [sphere-chain quality attribution DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Quality_Attribution_20261203.md) (CB-258 test-only diff 586ea5fe, TB217 TSV 60504caa, manifest c0219281; receipt-only, frozen).

`attribution_next`: [TB-REV-216 adversarial review](Architecture_M6_CP3_TB_REV_216_Adversarial_Review_20261203.md) (QR1–QR6; route B pending attribution).

`census_defn`: [sphere-chain production-gate census DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Production_Gate_Census_20261203.md) (CB-257 diff, TB-EXEC-216 manifest; receipt-only).

`review_next`: [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md) (current acceptance, route B); [TB216 execution](Architecture_M6_CP3_TB216_Sphere_Chain_Production_Gate_Census_Execution_Report_20261203.md) (64-field receipt); [TB-REV-215 adversarial review](Architecture_M6_CP3_TB_REV_215_Adversarial_Review_20261203.md) (CH1–CH5).

`load_next`: [TB-REV-215](Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md); [TB215 execution](Architecture_M6_CP3_TB215_Region_Lift_Certificate_Execution_Report_20261203.md); [CB-256 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-216-folded-cb256); [TB215 manifest](gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Exact_Manifest.md); [TB-REV-214](Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md); [TB214 execution](Architecture_M6_CP3_TB214_Positive_Weight_Square_Map_Execution_Report_20261203.md); [CB-255 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-215-folded-cb255); [TB214 manifest](gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md); [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md); [TB213 execution report](Architecture_M6_CP3_TB213_Sphere_Chain_Final_Validation_Execution_Report_20261202.md); [sphere validation DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Final_Validation_20261202.md); [CB-254 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-214-folded-cb254); [TB-EXEC-213 exact manifest](gates/Architecture_M6_CP3_CB254_TB213_Sphere_Chain_Final_Validation_Exact_Manifest.md); [TB-REV-212](Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md); [TB212 execution report](Architecture_M6_CP3_TB212_Chain_Mesh_Source_Provenance_Execution_Report_20261202.md); [CB-253 build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-213-folded-cb253); [TB-EXEC-212 exact manifest](gates/Architecture_M6_CP3_CB253_TB212_Chain_Mesh_Source_Provenance_Exact_Manifest.md); [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md); Earlier records (CB-252 and older) remain in the consolidated D3 history, CHANGELOG and regression tracker. [DESIGN.md](DESIGN.md) §2.1, §3 A5–A8, §7, §8; [LESSONS.md](LESSONS.md).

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
