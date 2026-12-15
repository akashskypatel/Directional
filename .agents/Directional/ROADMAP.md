# Directional — Surface-Cell Development Roadmap

>This rewrite was expressly requested on 2026-10-16.

**Updated:** 2026-12-15 Pacific · **Track:** experimental direct surface-cell quadrangulation (Pipeline B) · **Target:** certified, production-ready output.

This roadmap answers **what is done, what comes next, and what each milestone delivers**. It is not a turn log, task queue, test ledger, definition spec or handoff. The product and acceptance contract is [DESIGN.md](DESIGN.md) (especially §§2 and 14); status, detailed plans, unresolved findings, and exact next-turn authorization live in [ORIENTATION.md](ORIENTATION.md), [Future_Chat_Session_Handoff.md](Future_Chat_Session_Handoff.md), [TODO.md](../../TODO.md), and [Regression_Root_Cause_Tracker.md](Regression_Root_Cause_Tracker.md).

## At a glance

**Completed:** M0–M5 · **Now:** M6 / CP3. [TB-REV-246](Architecture_M6_CP3_TB_REV_246_Chain_Hard_Feature_Decline_Independent_Review_20261208.md): HF-1 scoped 81/81 accepted; ISO-1 [review](Architecture_M6_CP3_TB_REV_247_Chain_Isolation_Sheet_Reachability_Independent_Review_20261208.md) 82/82 accepted on torus refusal scope only; HF-2/CA-6b and ISO-2 open. No checkpoint move. Historical: [TB-REV-245](Architecture_M6_CP3_TB_REV_245_Patch_Cycle_Hash_Validity_Independent_Review_20261208.md): 79/79 patch/stitch hash cases independently accepted; HF-1 subsequently accepted; HF-2/CA-6b open. No checkpoint move. Historical: [TB-REV-244](Architecture_M6_CP3_TB_REV_244_Certified_Lineage_Hash_Gate_Independent_Review_20261208.md): 72/72 S3b-1 cases accepted; default-path hash definition next, integrated caller open. No checkpoint move. [TB-REV-238](Architecture_M6_CP3_TB_REV_238_Quad_Lineage_Gate_Invariants_Independent_Review_20261207.md): 53/53 scoped gate-invariant cases independently accepted. Historical gate-invariant slice only. [TB-REV-237](Architecture_M6_CP3_TB_REV_237_Quad_Lineage_Schema_Independent_Review_20261207.md): 18/18 pinned tests independently accepted (14 inherited normalized logs, four dual-template matches). S1 only: enum 6 and final region member; R4 tagged and R25 length-framed conditional digests. No chain writer, sourcePatch change, integrated caller or production acceptance. Historical schema slice only. [TB-REV-236](Architecture_M6_CP3_TB_REV_236_Chain_Vertex_Lineage_Producer_Independent_Review_20261207.md): 14/14 pinned tests independently accepted; 13 inherited normalized logs and one same-suite template match. The pinned sphere chain produces 5976 vertex-lineage and provenance records against the frozen reference; 5974 quads have no quad lineage. The gate refuses `MissingOutputQuadLineage`; paired predicate false on real provenance. No integrated pipeline caller or acceptance. Historical vertex-lineage review; no checkpoint move. [TB-REV-235](Architecture_M6_CP3_TB_REV_235_Chain_Lineage_Gate_Witness_Independent_Review_20261206.md): 13/13 pinned tests independently accepted; 11 inherited normalized logs and two cross-suite templates match. At TB235 source the product chain mesh had no vertex or quad lineage; the test-only vertex writer exposed the quad-lineage failure; synthetic quad records pass the gate. This is a gate witness, not a production producer or pipeline run. Historical gate witness; vertex producer since accepted on pinned scope.  [TB-REV-234](Architecture_M6_CP3_TB_REV_234_Shared_Chart_Graph_Owner_Independent_Review_20261206.md): 11/11 pinned tests independently accepted; eight inherited normalized logs and three new templates match. CA-4 slice A: 5976 valid and equal identities with one bound graph (192 face rows, 288 distinct edges) instead of 5976 builds; both call routes refuse the nonincident chart. Wrong binding is ignored: 5976 valid and equal identities; 5977 builds including the unused graph (1147584 face rows, 1721376 distinct edges). Count-only, no timing claim or production wiring. Aggregate hoist deferred until a product caller exists; [TB-REV-233](Architecture_M6_CP3_TB_REV_233_Validator_Chart_Authority_Once_Per_Call_Independent_Review_20261206.md): 8/8 pinned tests accepted; seven inherited normalized logs and one new template match. CA-6c accepted for the one strict validator call on 5974 sphere quads: one preparation pass, 5976 records. TB220 row 1110 unchanged; its normalized log matches after test identity substitution. No timing claim. Build count, AABB hit count H, production V, mid-pass refusal, CA-4 aggregate wiring, CA-6b and relation-owner refusal remain open. [TB-REV-231](Architecture_M6_CP3_TB_REV_231_Authority_Set_Preparation_Independent_Review_20261206.md) accepts the six pinned preparation tests only; CA-6 replay accepted, production V and H, relation-owner refusal and shared owner equivalence since accepted on pinned scope. [TB-REV-232](Architecture_M6_CP3_TB_REV_232_Chart_Authority_Tally_Scope_Independent_Review_20261206.md): 7/7 pinned tests accepted; 6/6 inherited logs and 1/1 template match. CA-5 slice A accepted for scoped counting under same-thread, last-in-first-out lifetime contract. Build/pass guards are outside record loops; no timing claim. Mid-pass refusal tally remains static-only; CA-6c pinned count subsequently accepted; CA-4 aggregate wiring, CA-6b, relation-owner refusal, H and production V remain open. Membership 1215; projected compiled API 1261, no registration. Resource slices are historical; overflow runtime witness, production sizes and owner precision remain open.  [TB-REV-221](Architecture_M6_CP3_TB_REV_221_Region_Pair_Intersection_Independent_Review_20261204.md) accepts D7/C1 pinned evidence; 1134/1134 assertions pass but frozen silence prediction false; TB220 remains last strict accepted gate (1127/1127); four production quality failures remain, owner route-B decision pending. No checkpoint move. CP2 491/491; stable 67/17/50, debt 1/deferred 81; O51 pinned witness accepted, D7 numeric oracle carried (not a precondition), O50 open, B1 held, B2 unmeasured. No V5 or CP3/497/D0/H4 promotion. V5 Cylinder PASS (288 quads, strict=0), Vase RED, BunnyRandom timeout. The legacy-fallback completion stays held (DESIGN §5.2); the per-disc A4 route (65A–65D) remains open. No checkpoint transition. Previous CP3 review evidence and historical verdicts remain in [CHANGELOG](../../CHANGELOG.md), the [M6 consolidated index](M6_Consolidated_Record.md), and the [regression tracker](Regression_Root_Cause_Tracker.md).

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

**Current verification completeness (TB-REV-265):** [Review](../../CHANGELOG.md#2026-12-15-pacific--tb-rev-265-periodic-side-carriers-accepted-on-tested-scope) accepts periodic carrier binding and gauge conversion only on the CB306/TB265 scope. All 184 cases ran: 182 PASS and two unchanged route RED; all 182 earlier results match. TB-EXEC-265 and TB-REV-265 are complete. [TB-REV-264](../../CHANGELOG.md#2026-12-14-pacific--tb-rev-264-periodic-corner-branches-accepted-on-tested-scope) retains its tested corner and common-frame A4/A5 scope. Earlier scoped acceptances remain valid. Periodic BI-1, BH-1b, multiple-event order, reversal, clipping, geometry, cut/fan refusal, general admission and identity publication remain open. No checkpoint or stable counter changed; production accepted=false.

**Next bounded change:** The completed [periodic local-route definition](Architecture_M6_Frozen_Definitions.md#periodic-local-side-routes) assigns A4 route publication to `M6-CP3-CB-307-P13-PERIODIC-LOCAL-SIDE-ROUTES`, followed by `M6-CP3-TB-EXEC-266` and `M6-CP3-TB-REV-266`. A1 supplies transport; A5 consumes the A4 routes. The [prospective 188-row slice](Required_Green_Selector_Manifest.md#current-focused-slice) preserves the complete 184-row prefix. It requires all 182 prior PASS outputs to remain unchanged and both route RED results to become PASS. Three new tests and one existing legacy test are added to the selection. The new patch and three new tests are uncompiled and unexecuted. This work does not close M6-CP3.

**Historical CP3 boundary (2026-11-03):** superseded by later CP3 records; the detail is folded into the [M6 consolidated record](M6_Consolidated_Record.md).

None of this is CP3 acceptance. Previously TB52 853/0 was an independently reviewed candidate gate ([RA-177](M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete)), with 939 packaged tests enumerated (853 GATED / 86 DEFERRED); TB51 831/0 is the prior reviewed candidate. selector497 (497/497) and the G4-B002 exit row passes inside it ([RA-174](M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete)). **RP-01 is closed** ([RA-179](M6_Consolidated_Record_Vol_C_CP3_Gate_Turns.md#architecture_m6_cp3_tb53_rev_local_gate_platform_attribution_rp01_closure_20261030md); local macOS TB53 836/19, with every red attributed to O15 or O2, and 854/855 FMA-free; a Linux confirmation is carried). CP3 exit also needs: zero deferred rows; the design-acceptance matrix at 6/6 (Cylinder, Vase and Bunny are open in P13); every packaged test governed (P8, O14); O7 resolved. Exact A3 atlas topology decisions were discharged under RA-181; **O15c exact continuation-width monitoring** remains a separate P13 probe obligation, not a reopened O15 topology defect.

**Outstanding M6 exit dependency:** The single remaining produced-witness debt, **`G4-B002` closed-complex candidate extraction**, must be proved on real pipeline-produced authority at CP3. `RP-01` is closed (RA-179); O15 is discharged (RA-181); the O2 entry gate has landed (RA-183). Milestone M6 remains open until its specified direct-production and invariant evidence is independently accepted. Detailed fault classification belongs in the regression tracker, not here.

## Next — M7: disposition and graded degradation

**Scope clarification (TB-REV-247-R1):** M6 may repair source binding and publish identities from already verified products. Legacy source-grid recovery does not thereby become DESIGN §5.3's immutable-plan-conforming degraded A4 producer. That construction and verifier-assigned degradation remain M7-owned; no checkpoint moved. [Review](Architecture_M6_CP3_TB_REV_247_R1_Adversarial_Review_20261208.md).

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
