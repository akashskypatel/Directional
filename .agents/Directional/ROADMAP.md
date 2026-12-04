# Directional — Surface-Cell Development Roadmap

>This rewrite was expressly requested on 2026-10-16.

**Updated:** 2026-12-04 · **Track:** experimental direct surface-cell quadrangulation (Pipeline B) · **Target:** certified, production-ready output.

This roadmap answers **what is done, what comes next, and what each milestone delivers**. It is not a turn log, task queue, test ledger, definition spec or handoff. The product and acceptance contract is [DESIGN.md](DESIGN.md) (especially §§2 and 14); status, detailed plans, unresolved findings, and exact next-turn authorization live in [ORIENTATION.md](ORIENTATION.md), [Future_Chat_Session_Handoff.md](Future_Chat_Session_Handoff.md), [TODO.md](../../TODO.md), and [Regression_Root_Cause_Tracker.md](Regression_Root_Cause_Tracker.md).

## At a glance

**Completed:** M0–M5 · **Now:** M6 / CP3. [TB-REV-220](Architecture_M6_CP3_TB_REV_220_Four_Sided_Disc_Balanced_Embedding_Independent_Review_20261204.md) accepts 1127/1127 pinned gate; four production quality failures remain, owner route-B decision pending. No checkpoint move. [TB-REV-218](Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md) accepts 1125/1125 pinned census; P1/P2/P3 hold, balanced embedding definition subsequently executed; production RED, CH3 B retained. No checkpoint move. [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md) accepts 1123/1123 pinned attribution only; production quality RED, QR5 owner decision pending, validity slices next. No checkpoint move. [TB-REV-199R](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md) accepts pinned 1041/1041; TB199-KK2 discharged. [TB-REV-200](Architecture_M6_CP3_TB_REV_200_Region_Composition_Independent_Review_20261129.md) accepts pinned 1051/1051 (sphere only). [TB-REV-201](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md) accepts pinned 1061/1061; prior comparator; [TB-REV-202](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md) accepts pinned 1072/1072 and OO3 sphere topology only; [TB-REV-203R](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md) accepts 1082/1082, isolated SS1; then [TB-REV-204](Architecture_M6_CP3_TB_REV_204_Sphere_Quality_Census_Independent_Review_20261130.md), accepts 1084/1084 (test gate only). [TB-REV-205](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md) accepts 1086/1086; QD1 rejects compression-tail, QD2 removes measured sphere hits in test-side map. [TB-REV-206](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md) accepts 1089/1089 for the frozen test gate only; SA1/SA2 pinned, SA3/UU1/HH2 and UU3 remain open. [TB-REV-207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md) accepts 1091/1091, pinned AC1; AC2/UU3 open. [TB-REV-208](Architecture_M6_CP3_TB_REV_208_Component_Output_Equality_Independent_Review_20261201.md) retains CE4 RED despite 1093/1093 test PASS; no checkpoint transition. [TB-REV-208R](Architecture_M6_CP3_TB_REV_208R_Immutable_Replay_Independent_Review_20261201.md) accepts the 1093/1093 immutable replay as prospective merged-log reference; UU3 closed on frozen scope, historical CE4 RED retained. [TB-REV-209R](Architecture_M6_CP3_TB_REV_209R_Summed_Admission_Witness_Correction_Independent_Review_20261201.md) accepts the corrected 1098/1098 WC2 gate only; TB209 STOP retained. [TB-REV-210](Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md) accepts 1102/1102 for the frozen gate and scoped AB2–AB3; [TB-REV-211](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md) accepts 1105/1105 and the isolated DR4 classifier; [TB-REV-212](Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md) accepts 1109/1109 and isolated chain-mesh provenance; [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md): 1110/1111, historical STOP, no gate acceptance; [TB-REV-214](Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md) accepts 1114/1114 on the pinned test gate only; [TB-REV-215](Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md) accepts 1118/1118 and per-quad certificate slice 1 only; [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md) accepts 1119/1119 census gate only; route B, pair intersection next, then map scaling, quad lineage/caller/degraded producer; owner pre-gate/quality-tier decision pending, 65D held. Historical TB199 RED and CB-222–227 records: CHANGELOG; [TB-REV-197](Architecture_M6_CP3_TB_REV_197_Four_Sided_Disc_Planar_Embedding_Independent_Review_20261128.md) accepts 1023/1023 and the isolated exact unit-square embedding within UC4; O53 open. [TB-REV-195 adv.](Architecture_M6_CP3_TB_REV_195_Adversarial_Review_20261128.md) splits DD5 into combinatorial construction, embedding and sphere wiring; [TB-REV-196](Architecture_M6_CP3_TB_REV_196_Four_Sided_Disc_Independent_Review_20261128.md) accepts 1019/1019 and the isolated UC4 combinatorial construction; no embedding or production wiring. [TB-REV-195](Architecture_M6_CP3_TB_REV_195_Region_Corner_Sides_Independent_Review_20261128.md): 1015/1015 test gate independently accepted; 1012 unchanged inherited comparisons, exact ten-line row858 insertion, 1096 members, two nonvacuous guards. CR1–CR4 accepted for the pinned test witness only; 8 sphere discs, 32 gap-1 corners and sides, 6 unequal opposite-side discs (0,1,3,5,6,7), 2 equal-side slivers (2,4; O52 quality), genus permitted unsupported-arc-kind. Corner derivation not wired; no general or production claim. CB-223/224 compile complete; [TB198 report](https://github.com/akashskypatel/Directional/blob/55b7b92725f925b418ea067c3007ee0f0e4d2112/.agents/Directional/Architecture_M6_CP3_TB198_Region_Fill_Domain_Execution_Report_20261128.md) 1030/1030 execution PASS, [TB-REV-198](Architecture_M6_CP3_TB_REV_198_Region_Fill_Domain_Independent_Review_20261128.md) independently accepts pinned gate; fill triangulation definition and CB-225/226 complete (KK1–KK3); correction gate accepted; sphere wiring and rail/cut corners separate. HH1/HH2 carried before production. CP2 491/491; stable 67/17/50, debt1/deferred81; O51 pinned witness accepted, D7 numeric oracle carried (not a precondition), O50 open, B1 held, B2 unmeasured. No V5 or CP3/497/D0/H4 promotion. V5 Cylinder PASS (288 quads, strict=0), Vase RED, BunnyRandom timeout. The legacy-fallback completion stays held (DESIGN §5.2); the per-disc A4 route (65A–65D) remains open. No checkpoint transition.

| Milestone | Outcome | Status | Accepted milestone evidence |
|---|---|---|---|
| **M0 — Evidence baseline** | Preserve regression fixtures, reference behavior, and independent comparison artifacts. | **Complete** | Historical T1/M0 prerequisite |
| **M1 — Single semantic authority** | Typed source/chart/transport/region identities; no competing semantic owners. | **Closed** | [Closure](M1_Closure_Record.md) · **234/234** |
| **M2 — Closed stage products** | Immutable single-writer products and exhaustive typed outcomes across stages. | **Closed** | [Closure](M2_Closure_Record.md) · **275/275** |
| **M3 — Field-aligned curve network** | Typed, branch-consistent tracing and certified network-derived topology regions. | **Closed** | [Closure](M3_Closure_Record.md) · accepted prefix **365/365** |
| **M4 — Global conformity** | Exact shared-rail scheduling, certificate/typed infeasibility, producer cutover, conditioning, and scale proofs. | **Closed** | [Closure](M4_Closure_Record.md) · **430/430** |
| **M5 — Chart and quotient certificates** | Canonical periodic-relation identity, selected paths, typed failure handling, and produced quotient evidence. | **Closed** | [Closure](M5_Closure_Record.md) · **449/449** |
| **M6 — Occurrence, embedding, verification** | Separate occurrence/quotient/embedding products; independent verification and direct-production re-proof. | **In progress** | CP1 **479/479**, CP2 **491/491**; CP3 **not accepted** |
| **M7 — Graded disposition** | Verifier-assigned D0–D4 outcomes and explicitly certified, bounded degradation. | **Planned** | Definition and acceptance gates not yet frozen |
| **M8 — Production hardening** | Module isolation, resources, diagnostics, reproducible builds, and representative certified acceptance. | **Planned** | Production-readiness exit not yet met |

**Status interpretation:** “Closed” means the frozen acceptance criteria passed, **not** that the product is production-ready. Gate counts are accepted evidence, not a measure of feature completeness. For M3, the later selector409 audit recorded **405 PASS / 4 RED**; those separately owned REDs did not change its frozen 365-row required-green acceptance.

## Completed checkpoints

Each completed milestone's [closure record](M3_Closure_Record.md) retains detailed evidence, preserved frozen definitions, amendments, and historical checkpoint records. This table records achievements only; it does not revive historical successor instructions.

| Milestone | Checkpoints delivered |
|---|---|
| **M1** | R-A/R-B/R-C: transport, chart/support and product authority; Units 2–3: typed owners, numeric projections and complete contract cutover. |
| **M2** | CP0: ownership census; CP1–CP2: closed feasibility/completion products; CP3–CP4: eliminate cross-stage semantic context reads/writes. |
| **M3** | CP1: A1 field transport; CP2/CP2b: network product and canonical branch/port authority; CP3a/CP3b: tracing and typed events; CP4ab: topology plan and disc certificates; CP4c-0/0b/1/2/3: exact continuation, termination, observability, closed-surface cut graphs and mechanical witness. |
| **M4** | CP1: shared positive schedule; CP2: certificates and typed infeasibility; CP3: production A3 consumption and pairing correction; CP-COND: conditioned-source authority; CP-SCALE: boundedness/scale evidence; CP4: cumulative M4 exit. |
| **M5** | CP1: canonical relation IDs and recorded paths; CP2: five typed failure classes; CP3: produced periodic/nonzero-Z4 re-proofs; CP4: same-region multi-isolation/quotient producer witness and cumulative M5 exit. |

## Now — M6: occurrence, embedding, independent verification

**Goal:** independently verifiable, source-attached pure-quad products with distinct occurrence identity, exact-once quotient-relation consumption, and no position-based welding or verifier-side repair. [Architecture and criteria](DESIGN.md#14-implementation-transition).

| Checkpoint | Deliverable / acceptance focus | Status |
|---|---|---|
| **M6-DEFN** | Freeze A5/A6/A7 products, verifier boundary, and ownership of later direct-production witnesses. | **Complete**; [frozen definitions](Architecture_M6_Frozen_Definitions.md) |
| **M6-CP1** | Product separation: occurrence, quotient, source-attached embedding, and thin adapter without semantic welding. | **Closed, mechanism-only** · [closure](M6_CP1_Closure_Record.md) |
| **M6-CP2** | Independent `SurfaceProductVerifier`: recompute permitted invariants; reject malformed authority without repair. | **Closed** · [closure](M6_CP2_Closure_Record.md) |
| **M6-CP3** | End-to-end direct-production and invariant re-proof, including the remaining closed-complex candidate-extraction witness and discriminating tamper. | **Active / blocked on evidence; not accepted** |

**Historical CP3 boundary (2026-11-03):** superseded by later CP3 records; the detail is folded into the [M6 consolidated record](M6_Consolidated_Record.md).

None of this is CP3 acceptance. Previously TB52 853/0 was an independently reviewed candidate gate ([RA-177](M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete)), with 939 packaged tests enumerated (853 GATED / 86 DEFERRED); TB51 831/0 is the prior reviewed candidate. selector497 (497/497) and the G4-B002 exit row passes inside it ([RA-174](M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete)). **RP-01 is closed** ([RA-179](M6_Consolidated_Record_Vol_C_CP3_Gate_Turns.md#architecture_m6_cp3_tb53_rev_local_gate_platform_attribution_rp01_closure_20261030md); local macOS TB53 836/19, with every red attributed to O15 or O2, and 854/855 FMA-free; a Linux confirmation is carried). CP3 exit also needs: zero deferred rows; the design-acceptance matrix at 6/6 (Cylinder, Vase and Bunny are open in P13); every packaged test governed (P8, O14); O7 resolved. Exact A3 atlas topology decisions were discharged under RA-181; **O15c exact continuation-width monitoring** remains a separate P13 probe obligation, not a reopened O15 topology defect.

**Outstanding M6 exit dependency:** The single remaining produced-witness debt, **`G4-B002` closed-complex candidate extraction**, must be proved on real pipeline-produced authority at CP3. `RP-01` is closed (RA-179); O15 is discharged (RA-181); the O2 entry gate has landed (RA-183). Milestone M6 remains open until its specified direct-production and invariant evidence is independently accepted. Detailed fault classification belongs in the regression tracker, not here.

## Next — M7: disposition and graded degradation

**Goal:** Turn verified results into truthful output dispositions without disguising failed strict construction as success. This work **depends on M6** because only the independent verifier can assign an output tier. [Normative contract](DESIGN.md#22-output-disposition-ladder).

| Checkpoint | Planned outcome |
|---|---|
| **M7-DEFN** | Freeze `OutputDisposition`, `DegradationCertificate`, the D0–D4 ladder and verifier layer 7 as a single contract. |
| **M7-CP1** | Verifier-only tier assignment; typed proof of each tier and monotone non-increasing disposition. |
| **M7-CP2** | One bounded, non-recursive degraded-region producer; pure quads conform to the original plan and never mutate upstream products. |
| **M7-CP3** | Complete negative/degradation/omission oracles, quotient-accounting and permutation invariance; re-prove the deferred M1 criterion-5 structural fixtures at **D0 Certified**. A degraded output never closes a strict gate. |

**Exit:** All D0–D4 results are truthful and verifiable; unrecorded/fabricated degradation fails typed; strict paths remain strict. Checkpoint gates and timing are **not yet frozen**.

## Later — M8: module boundaries and production hardening

**Goal:** Convert the accepted semantic backend into a reproducible, bounded, maintainable production implementation.

| Checkpoint | Planned outcome |
|---|---|
| **M8-CP1** | Enforce intended module/API boundaries and prevent forbidden producer–verifier and construction–disposition dependencies. |
| **M8-CP2** | Harden diagnostics, work/memory/bit-width accounting, representative scale/conditioning and exact-authority evidence, packaging, and CI—without changing accepted semantics. |
| **M8-CP3** | **Production-readiness gate:** full representative witness set satisfies all ten [Certified conditions](DESIGN.md#21-certified-acceptance), deterministic and resource-bounded operation, no strict gate closed through degradation, and no open architecture debt in the regression tracker. |

**Exit:** A verified production-level Pipeline B backend. **No release date or milestone acceptance has been committed.**

## Beyond the committed roadmap

**Pipeline A** (decomposed coordinate integration) is a documented **optional, unscheduled alternative**, not a prerequisite for M8. It may be considered only after Pipeline B produces production-level certified results on the full committed representative matrix; see [DESIGN.md §16](DESIGN.md#16-pipeline-a--optional-future-path).

## Keeping this document useful

- **Keep:** milestone purpose, order/dependencies, checkpoint outcomes, completion status, and concise acceptance signals.
- **Update:** status only after an independently accepted checkpoint decision or a substantive change in roadmap direction. Keep the current M6 row and blocker note short.
- **Do not append:** per-turn status headers, implementation commands, raw logs, package IDs, diagnostic tables, regression narratives, acceptance ledger histories, or copies of frozen definitions.
- **Reference instead:** `DESIGN.md` for normative product contracts; milestone closure records for verified history; `ORIENTATION.md` / `Future_Chat_Session_Handoff.md` for live execution routing; `TODO.md` and the regression tracker for actionable details.

The sequence is **M6 CP3 → M7 DEFN/CP1–CP3 → M8 CP1–CP3**. Only M8-CP3 can establish production readiness; earlier milestone closure does not imply it.
