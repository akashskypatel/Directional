# Directional implementation plan

**Target:** Current revised [DESIGN.md](../DESIGN.md) and [ARCHITECTURE.md](../ARCHITECTURE.md)  
**Source:** Directional production readiness epic backlog.md (source material only)  
**Repository snapshot:** Commit `3a1e0f4e4` on `agent/surface_cell_quad/p5-recover-bridge-healing`  
**Related files:** [Implementation evidence](Implementation-evidence.md) · [Geometry epics](Geometry-epics.md)

## Purpose

This plan groups the required work into phases and epics. Each task names its dependency, test evidence, and acceptance result. The revised design documents define the target. The downloaded backlog supplies candidate work only.

The implementation evidence file records current source facts and older records. A source symbol proves that code exists. It does not prove that a run accepts a mesh. A test-only call does not prove that production output uses that code. Treat earlier runtime results as historical until a new baseline replaces them.

## Start here

| Read this | Open this page |
| --- | --- |
| Product contract and phase gates | [Product contract](#product-contract) |
| Geometry scope and story map | [Geometry index](Geometry-epics.md) |
| Current source and history evidence | [Implementation evidence](Implementation-evidence.md) |
| Phase 1: Foundation | [Phase page](phases/phase-1-foundation/README.md) |
| Phase 2: Quality and contract | [Phase page](phases/phase-2-quality-contract/README.md) |
| Phase 3: Construction | [Phase page](phases/phase-3-construction/README.md) |
| Phase 4: Robustness and scale | [Phase page](phases/phase-4-robustness-scale/README.md) |
| Phase 5: Integration | [Phase page](phases/phase-5-integration/README.md) |
| Phase 6: Release | [Phase page](phases/phase-6-release/README.md) |

## Status

This table is updated as cards change state. Cards not listed here are not started. DEFERRED cards are later refinements. They do not gate a phase (see [Phase 7](phases/phase-7-exactness-refinement/README.md)).

| Card | Title | State | Commits |
| --- | --- | --- | --- |
| E01-T01 | Require GMP at configure time | ACCEPTED | 78248a6f7, 797c505b0 |
| E01-T02 | Read one version value | ACCEPTED | 1c36b8699 |
| E01-T03 | Add Linux pull-request CI | ACCEPTED | Through efbddb6c1; GMP check selection fixed in ec8e04e1b |
| E01-T04 | Add macOS and Windows pull-request CI | ACCEPTED | 359a591a8, 1074aee61, 13296947e, 745120eac, 2247ef8a3, ec8e04e1b, 2226b567c, 7bdc0e4f2, e82f9f1ee, 368235690, c57d74d09 |
| E01-T05 | Enable strict project warnings | ACCEPTED | 2e1f8fc2d, 0afcde802, 4edd7122f, 5ae84fcda, 0bc066ac8 |
| E01-T06 | Add sanitizer jobs | ACCEPTED | 7b2b0c843, bf3ed04a2, 01be1f575, 16ab45289, d1d21d1bf |
| E01-T07 | Add input fuzz targets | ACCEPTED | e1b682465, 5003399ad, 8322652cf, e028c8d9d |
| E01-T08 | Match CTest labels to the test plan | ACCEPTED | 6d15c9a73, 576baa128, a306a3951 |
| E01-T12 | Cut setup and build time on every platform | IN PROGRESS; macOS accepted; Windows job still disabled, its acceptance open | |
| E01-T14 | Run smoke selections in foundation CI jobs | ACCEPTED | 6a79e5131, acbb5909d, f2f28675a, 9686353c2, 3c264670d, 961ec07d9, 91e65fc7d |
| E01-T15 | Run new and directly changed tests ahead of the budget cut | ACCEPTED | b3dcac0df, a5f1d7395, dbf6a490e |
| E01-T16 | Refresh measured test durations from CI reports | ACCEPTED | 8e4bdc2b3, 9ee90e88a, 6f86d646f |
| E02-T01 | Set the floating-point contraction policy | ACCEPTED | 49a9a9486, d640dbc8c, 8a9a9e538, 97a278f53 |
| E02-T02 | Define total tie-break rules | ACCEPTED | 2cbbae48f |
| E02-T03 | Compare stage digests across platforms | ACCEPTED | 4be3ee649, f04f2f1bc, 1b4944250, ddb46baf3 |
| E02-T04 | Resolve the legacy segment-arrangement case | ACCEPTED | 12a676e84, 82d02a124 |
| E02-T05 | Make relief classification independent of FMA | ACCEPTED | a5b082954, dcba7eca4 |
| E02-T06 | Resolve source support from exact coordinates | ACCEPTED | fa47e4f45, 672aa0e55, 20e07e7a7, 9a6f8be2e |
| E02-T07 | Refuse conflicting point witnesses | ACCEPTED | f5ed53e42, 2f45f33c0, ae95328cf, 99e556f23, 8892c95dd, ef8eb324d |
| E02-T08 | Preserve full turn angles | ACCEPTED | f06700634, b67634d73, d11c5d68b |
| E02-T09 | Assign every topology tolerance an owner | ACCEPTED | 3e400cd67, 55d86f315, a1cdd624e |
| E02-T10 | Carry exact trace exits | IN PROGRESS | b434cf08d, 13c8deb87, 27ad207c9, 95982e34e, e2fab7001, 9c01ea628, 7f5d0b66a, 28cf9c899 |
| E02-T11 | Generate a strict mesh-only field without factorization | ACCEPTED | e7361d945, ed76c7b4c, 9270601da, 0dfdd8bd8, 3ac481043, d4708471b, f848098ef, ed9b44a70, 78a0ba96b, ed1ee1ce9, af62133c8, 500c76a51 |
| E02-T12 | Keep floating solves as checked proposals in strict tracing | IN PROGRESS |  |
| E02-T13 | Check lattice arithmetic before each operation | ACCEPTED | 8e6c5fa7e, e45cc27cc, fb9937f6f |
| E02-T14 | Audit strict numeric decision sites | NOT STARTED |  |
| E02-T15 | Decode source coordinates exactly | ACCEPTED | c19533f05, e95797b52 |
| E02-T16 | Import and check prescribed fields | ACCEPTED | 4b9fbd5b6, e8e1efdf1, fbfee8a77, 983802174, bbf55c2ab |
| E02-T17 | Order exact trace events without snapping | ACCEPTED | a6a0c20a9, ce75322e1, 460d7cf6f, 7f8653dd8, 644fe5eab, fbdc5586b, 966e5c80a, 7e05bb3c0, 98e75b83d, 3582e99fd, da5cc9796 |
| E02-T18 | Order pipeline B arrangement comparators with declared bounds | IN PROGRESS |  |
| E02-T19 | Make pipeline B selections and cyclic starts canonical | DEFERRED | Moved to E14-T01 |
| E02-T20 | Derive canonical source keys from exact coordinates | DEFERRED | Slices S1-S3 merged; rest moved to E14-T01 |
| E02-T21 | Canonicalize output numbering or carry a transported identity map | DEFERRED | Moved to E14-T02 |
| E02-T22 | Verify address and hash containers are never ordered | NOT STARTED |  |
| E02-T23 | Stop legacy arrangement crashes under row permutation | ACCEPTED | 20f3ffcc1, 97129b659, 928a7af3f |
| E02-T24 | Subdivide triangle sides under coincident pencil lines | ACCEPTED | 7205070b8, 261476dc5 |
| E02-T25 | Decide trace branches and continuations with declared bounds | IN PROGRESS |  |
| E02-T26 | Make rail-follow, support, and recovery decisions with declared bounds | NOT STARTED |  |
| E02-T27 | Make arrangement and phase-front predicates use declared bounds | NOT STARTED |  |
| E02-T28 | Make the accept path exact and timing-free | ACCEPTED | 57506a45e, 8051647d7, 1a533b28c |
| E02-T29 | Decide feature sharpness, relief ties, and flow-rep affinity with declared bounds | IN PROGRESS |  |
| E02-T30 | Check source position and ownership, with bounded lineage-free checks | IN PROGRESS |  |
| E02-T31 | Decide walk predicates with declared bounds and keep identity keys exact | NOT STARTED |  |
| E13-T01 | Route library diagnostics through one sink | ACCEPTED | d7a7c7c97, f09fd7993, 323990f3d |
| E13-T02 | Move request state into explicit options | ACCEPTED | b4dd81554, 9f6ab9d96, 609d36036 |
| E14-T01 | Make semantic selections and source order row-free | DEFERRED | |
| E14-T02 | Canonicalize output numbering or carry an identity map | DEFERRED | |
| E14-T03 | Check full-route permutation invariance | DEFERRED | |
| E14-T04 | Compare products and digests bit for bit across platforms | DEFERRED | |
| E14-T05 | Replace a tolerance site on a named defect | DEFERRED | |
| E14-T06 | Replace the bounded orientation of a lineage-less quad | DEFERRED | |
| E14-T07 | Compute quality measures in exact arithmetic | DEFERRED | |

### Fixture status

A fixture counts as producing only when the auto-generated field also gives a quad mesh. At commit c8e2420cf:

| Fixture | Status | Visual approval |
| --- | --- | --- |
| plane | Producing with both fields | Approved |
| cylinder | Producing with both fields | Approved |
| close_sheets | Producing with both fields | Approved |
| multi_face_seam | Producing with both fields | Approved |
| thin_bent_tube | Producing with both fields | Not yet approved |
| sphere_prescribed | Producing with both fields | Not yet approved |
| torus | Refused with the auto-generated field | Not applicable |
| genus_two | Refused with the auto-generated field | Not applicable |
| mechanical_feature | Refused with the auto-generated field | Not applicable |
| bunny_1k_random | Refused with the auto-generated field | Not applicable |
| vase | Refused with the auto-generated field | Not applicable |

## Product contract

A strict run returns one complete, verified D0 mesh or a typed failure with no mesh. An extended run may return D1, D2, or D3 only when the caller permits that tier. A D4 result contains diagnostics and no usable mesh. The independent verifier assigns the tier.

| Tier | Meaning | Strict caller |
| --- | --- | --- |
| D0 Certified | Complete output passes topology, hard constraints, lineage, embedding, and approved quality gates. | Accept |
| D1 QualityRelaxed | Complete output passes hard checks and names each missed soft quality gate. | Refuse |
| D2 LocallyDegraded | Complete output has a certificate for each permitted local substitute. | Refuse |
| D3 Partial | Output covers a verified subset after explicit region removal. | Refuse |
| D4 DiagnosticOnly | No allowed product passed independent verification. | Refuse |

Apply the target rules in docs/DESIGN.md:

- Preserve the admitted input. Do not weld, perturb, or remove it without an explicit conversion contract. Preserve its source coordinates and components.
- Keep source points, paths, identity, topology, field, size, lineage, and verification evidence bound to the output.
- Use exact values for decisions that affect topology, identity, order, or acceptance.
- Bounded-precision values, with a declared error bound, may shape proposals and soft quality measures. They never decide topology, identity, order, or acceptance alone. See the Exactness policy in DESIGN.md.
- Keep hard constraints outside quality waivers. Report unsupported inputs and infeasible hard requirements with witnesses.
- Let only NotApplicable advance strict producer dispatch. Produced must pass verification. Rejected ends strict dispatch.
- Permit one bounded regional substitute only in the extended disposition layer. Keep the schedule unchanged and recheck every hard gate.
- For D3, omit whole named regions only. Record each owner and relation for an omitted region. Mark exposed sides as new subset boundaries. Recheck the induced retained domain. Never waive a hard failure.
- Treat global work-budget exhaustion as D4. D3 can cover only a separately permitted regional omission that passes retained-domain checks.
- Recheck the final geometry after any optimizer or materializer changes it.
- Refuse before work, memory, or number-width limits run out. A timeout does not prove infeasibility.

## Phase map

Tasks may proceed in parallel when their dependencies pass. A later phase cannot close until its entry checks pass. Geometry-epics.md keeps geometry context and story mappings for E02 and E05–E07. This page keeps the phase map, epic summaries, and crosswalk. Canonical task cards live in phase subdocuments.

| Phase | Epics | Entry | Test set | Exit |
| --- | --- | --- | --- | --- |
| 1. Build and exactness | E01, E02. Start E13-T01 and E13-T02 after E01-T03. | Use the revised documents and the evidence report at the named commit. | CMake with GMP present, absent, and disabled. Linux, macOS, and Windows build jobs. Foundation smoke runs on every push: build, smoke selection, and sanitizer smoke on each platform. The full gate and heavy tests are deferred. Small exact-arithmetic, field, branch-relabel, thread-count, and repeat-run fixtures. Row-permutation and cross-platform identity fixtures are deferred to Phase 7. | CI checks the required build and test roles. Exactness tests pass on their declared fixtures. Current remesh failures remain recorded. No product-corpus case must pass in this phase. Deferred checks do not block this phase. |
| 2. Quality and result contract | E03-T01–T07, E03-T09, and E04-T01–T09. Start early E11 and E12 tasks after E01. Run E03-T08–T12 and E04-T10 after valid data and policy exist. | Phase 1 passes. The corpus and test roles have owners. | Hand-calculated quality fixtures. Independent field-label, overlay, topology, and embedding fixtures. Raw runs that preserve refusals and missing measures. Controlled verifier mutations. | Early reports mark thresholds uncalibrated when valid data is not available. E04 types and hard checks are ready. D0 stays blocked until every required limit has an approved source. A strict refusal publishes no mesh.
| 3. Trace and local mesh construction | E05, E06, local E07. Continue E03 calibration and E04 tier work when candidates provide valid data. Schedule E13 file splits between related changes. | Phase 2 hard-check tests pass. | Plane, MultiFaceSeam, CloseSheets, and Cylinder trace tests. Reversed and clipped paths. Matching and mismatched periodic actions. Isolated region-chain fixtures. | Hard-valid candidates pass trace, topology, and lineage checks. Use their measures to calibrate thresholds. Keep any unsupported limit uncalibrated and keep D0 blocked. Keep E07 production dispatch and D2 inactive until E09-T03 and E09-T04 pass.
| 4. General input, budget, and production dispatch | E08, E09, finish E03-T08–T12, E04-T11/T12, then E04-T10. Finish E07 production activation. | Phase 3 passes. Owners approve tiers and resource limits. Every quality gate for D0 has valid data or an approved external basis. | Six strict cases on Linux, macOS, and Windows: Plane, MultiFaceSeam, CloseSheets, Cylinder, BunnyRandom, and Vase. Torus, sphere chain, genus-2, noisy scans, and large meshes. Keep defective inputs and mismatches in a separate negative-control suite. | Each strict case returns D0 in three clean runs on every supported platform. A refusal, D1–D4 result, timeout, fallback, skip, or missing run fails. Other cases reach their approved tier. E07 dispatch and D2 use checked shared budgets.
| 5. Applications and backend switch | E10, E11. E11 can start after E01 and E04. | Phase 4 passes for the six strict cases. The C++ install consumer and application option tests pass. | CLI commands and JSON round trips. GUI success, refusal, cancellation, and export. Python option and certificate tests. Forbidden-call traps on every public route, including failure and fallback paths. Installed C++ consumer and wheel tests. Backend comparison report. | SurfaceCells becomes the default only after forbidden-call checks, app bindings, evidence serialization, and package checks pass. Each app shows the same outcome. Geometry-only exports disclose lost evidence. LegacyInteger stays available for the approved migration period.
| 6. Release | E12 and remaining E13 work. | Phase 5 passes. The release owner accepts API, license, and platform decisions. | Tagged release workflow. External C++ consumer. Wheel install and remesh on each supported platform. Clean-checkout tutorials. | A tagged release installs for external users. Packages include required notices. Guides and tutorials work from a clean checkout. |
| 7. Exactness refinement (deferred) | E14. Starts after Phase 6. It does not gate any earlier phase or the release. | Phase 6 passes. Each card names its trigger. | Permutation oracles on full routes. Cross-platform digest comparison. Measured-budget tests for any bounded carrier that a trigger activates. | Each card records its result or its trigger status. The release does not depend on this phase. |


## Phase pages

| Phase | Page |
| --- | --- |
| 1. Foundation | [Phase page](phases/phase-1-foundation/README.md) |
| 2. Quality and contract | [Phase page](phases/phase-2-quality-contract/README.md) |
| 3. Construction | [Phase page](phases/phase-3-construction/README.md) |
| 4. Robustness and scale | [Phase page](phases/phase-4-robustness-scale/README.md) |
| 5. Integration | [Phase page](phases/phase-5-integration/README.md) |
| 6. Release | [Phase page](phases/phase-6-release/README.md) |
| 7. Exactness refinement (deferred) | [Phase page](phases/phase-7-exactness-refinement/README.md) |

## Epic card locations

| Epic | Canonical task-card pages |
| --- | --- |
| E01 | [1.1 Build and CI](phases/phase-1-foundation/subphases/01-build-ci.md) |
| E02 | [1.2 Exact numerics](phases/phase-1-foundation/subphases/02-exact-numerics.md) |
| E03 | [2.1 Quality evidence](phases/phase-2-quality-contract/subphases/01-quality-evidence.md), [3.4 Calibration and budget prerequisites](phases/phase-3-construction/subphases/04-calibration-budget-prerequisites.md), [4.1 Production dispatch and D3](phases/phase-4-robustness-scale/subphases/01-production-dispatch-and-d3.md) |
| E04 | [2.2 Disposition and hard checks](phases/phase-2-quality-contract/subphases/02-disposition-verifier.md), [4.1 Production dispatch and D3](phases/phase-4-robustness-scale/subphases/01-production-dispatch-and-d3.md) |
| E05 | [3.1 Routes and traces](phases/phase-3-construction/subphases/01-routes-traces.md) |
| E06 | [3.2 Identity and lineage](phases/phase-3-construction/subphases/02-identity-lineage.md) |
| E07 | [3.3 Local region construction](phases/phase-3-construction/subphases/03-local-region-construction.md), [4.1 Production dispatch and D3](phases/phase-4-robustness-scale/subphases/01-production-dispatch-and-d3.md), [5.1 Recheck optional geometry improvements](phases/phase-5-integration/subphases/01-optional-geometry-improvements.md) |
| E08 | [4.2 General input](phases/phase-4-robustness-scale/subphases/02-general-input.md), [4.4 Strict D0 corpus gate](phases/phase-4-robustness-scale/subphases/04-strict-d0-corpus.md) |
| E09 | [3.4 Calibration and budget prerequisites](phases/phase-3-construction/subphases/04-calibration-budget-prerequisites.md), [4.3 Scale and resources](phases/phase-4-robustness-scale/subphases/03-scale-and-resources.md) |
| E10 | [5.4 Backend switch](phases/phase-5-integration/subphases/04-backend-switch.md) |
| E11 | [5.2 Applications and export](phases/phase-5-integration/subphases/02-applications-and-export.md) |
| E12 | [5.3 Package prerequisites for the switch](phases/phase-5-integration/subphases/03-package-switch-prerequisites.md), [6.1 API, package, and release](phases/phase-6-release/subphases/01-api-package-release.md) |
| E13 | [1.1 Build and CI](phases/phase-1-foundation/subphases/01-build-ci.md), [3.5 Maintainability file splits](phases/phase-3-construction/subphases/05-maintainability-file-splits.md), [6.2 Maintainability closeout](phases/phase-6-release/subphases/02-maintainability-closeout.md) |
| E14 | [7.1 Exactness refinement](phases/phase-7-exactness-refinement/subphases/01-exactness-refinement.md) |

### Dependency map

- E01 enables E02, E03, and early E11/E12 work.
- Within E01: E01-T03 enables E01-T04, E01-T06, E01-T07, E01-T08, and E01-T11. E01-T04 enables E01-T12 and E01-T14. E01-T14 enables E01-T15. E01-T15 enables E01-T16. E01-T08 enables E01-T09 and E13-T07. E01-T09 enables E01-T10 and E01-T13.
- Order of work: E01-T14, E01-T15, E01-T16, then E01-T06, E01-T07, E01-T08, E13-T01, E13-T02, and E02. The full-gate cards (E01-T09, E01-T10, E01-T11, E01-T13) come before the deferral trigger. E01-T14 restores the macOS job as a smoke run. E01-T04 keeps the Windows job disabled until E01-T12 makes its reduced smoke build fit the budget.
- E03 defines measures and oracle checks before E04 uses them. E04 types and hard checks can proceed before threshold calibration. D0 stays blocked until required limits have valid data and approval.
- E02 enables E05. E05 enables E06.
- E02-T19, E02-T20 (rest), and E02-T21 are deferred to E14. E02-T19 depends on E02-T20, and both are deferred, so no active card waits on them. E02-T18 keeps its validity sites, and its status stays IN PROGRESS until site 24 is inspected. Its vertex-row acceptance waits on E14-T01.
- E02-T09 classifies every tolerance. E02-T28 (the exact accept path) comes first among E02-T25 through E02-T29: it certifies the P sites, and each other card re-checks its sites against it before replacing any X. E02-T28 depends only on E02-T15. E02-T10 precedes E02-T25 through E02-T29.
- E04 and E06 enable local E07 construction.
- E03 raw data enables E09-T01 through E09-T04. Those tasks define the budget interface and admission checks.
- E07 production dispatch and D2 depend on E09-T03 and E09-T04.
- E07 local construction enables later E09 profiling and location work.
- E03, E05, E06, E07, and E09 enable E08.
- E02-T14, E03, E04, E08-T08–T09, and E09 enable the E10 switch. E10-T07/T08 prove the core and public-route boundaries before E10-T05 changes the default.
- E01 and E04 enable E11 work. Before E10-T05 changes the default, E10-T01–T04, E11-T01–T10, E12-T03, and E12-T05 must pass.
- E10 and E11 enable the E12 release. E13 depends on E01. File splits also depend on E05 and E06 changes.

E13 is a cross-phase workstream. Do not split tracing or pipeline files during active correctness changes to those files. E11 and E12 can prepare early, but their release gates depend on the full product contract.

## Release gates

A release owner must record one result for each gate. Missing evidence means the gate stays open.

1. **Build gate:** Required targets build with GMP on Linux, macOS, and Windows. CI reports zero project warnings. Required sanitizer jobs report no defect.
2. **Exactness gate:** Each strict route follows its declared exact input and field policy. Validity decisions are exact, or the accept path refuses them. Tests cover branch relabels, thread counts, retained intermediate data, and repeat runs on one platform. Row-permutation invariance and cross-platform bit identity are deferred to Phase 7 and do not gate release. Each platform must give the same publish or refuse verdict.
3. **Product gate:** The independent verifier recomputes source coverage, topology, embedding, field labels, hard rails, quality, and lineage. It rejects each injected fault. For D3, it checks the induced retained domain and every omission record. Strict refusal produces no mesh.
4. **Corpus gate:** Each fixture has a license, hash, and approved expected tier. Each case completes within its approved resource limits on every supported platform. No skip, timeout, stale report, or helper-only result passes this gate. A fixture counts as producing only when the auto-generated field gives a valid quad mesh. Output from an uploaded field alone is partial support.
5. **Application gate:** CLI, GUI, and Python tests check success, refusal, tier, location, cancellation, and output files. A caller can read the same disposition through each supported interface. JSON evidence round-trips without loss. OBJ and OFF exports disclose that they do not store the full certificate.
6. **Switch gate:** The comparison report covers both backends. No strict gate closes through degradation. App bindings and the installed C++ consumer pass before the default changes.
7. **Package gate:** An external project finds and links the installed C++ package. Packages include the project license and applicable third-party notices. Each Python wheel installs and remeshes a fixture.


## Epic summaries

Each task card appears in one phase subdocument. This page keeps epic context and the source-story map.


### E01 — Build and CI foundation

**User value:** Developers receive fast, repeatable feedback on each change. Exact arithmetic cannot silently switch to a fallback.

**Goal:** Make each change build and run its required tests on three platforms within a fixed time budget. Require GMP for exact arithmetic.

**Depends on:** None. E02 and E03 start after the build foundation passes.

**Epic exit:** CI checks Linux, macOS, and Windows. GMP cannot be disabled. Warnings, foundation smoke runs on each platform, sanitizer smoke runs, and saved-crash replays run on every push. The full gate, heavy tests, full-suite sanitizer runs, scheduled fuzzing, and corpus runs are deferred. One file supplies the version. Product corpus cases can still refuse at this stage.

### E03 — Quality definition and measurement

**User value:** Users can see which properties a mesh meets and can compare results across runs.

**Goal:** Define quality measures, build independent checks, approve their limits, and publish repeatable reports.

**Depends on:** E01. E04 uses the approved gates from this epic.

**Epic exit:** The early baseline records current successes and refusals without claiming D0–D4. Owners approve thresholds. The independent checks cover measures, overlays, topology, and embedding. The integrated report assigns tiers after E04 and production dispatch exist.

### E04 — Fail-closed output contract

**User value:** A caller can tell whether a mesh is complete, usable, degraded, partial, or refused.

**Goal:** Give each run one verifier-assigned outcome. Publish only a product that passes its declared tier.

**Depends on:** E01 and E03-T01, E03-T03–T06. E03-T08–T09 gate D0 and D1 assignment, but they do not block result types or hard checks. E07 supplies the degraded regional producer.

**Epic exit:** Every result follows D0–D4. A strict caller receives only D0 or a typed failure with no mesh. If the team has not calibrated a required limit, the verifier cannot assign D0. Tests reject tampered products.

### E08 — General-input robustness

**User value:** Users receive a verified result or a precise refusal for boundaries, handles, features, multiple sheets, and defective input.

**Goal:** Handle the declared surface domain and reject unsupported or defective input with useful evidence.

**Depends on:** E03-T08–T12, E05, E06, and E07-T11. E09 sets runtime and memory limits.

**Epic exit:** Six strict cases return D0 on every supported platform. Other cases reach their approved tier. Negative controls remain separate and return a typed refusal with no mesh.

### E09 — Performance and scale

**User value:** Users receive a predictable refusal before the program exceeds its approved time, memory, or number limits.

**Goal:** Bound work, memory, and exact-number growth for a complete request.

**Depends on:** E03-T01–T07 and local E07 construction. E09-T03 and E09-T04 must pass before E07 production dispatch or D2 can run.

**Epic exit:** Every stage charges one request budget. The corpus meets approved time and memory limits on the reference machine.

### E10 — Default-backend switch

**User value:** New callers receive the target backend after the team proves it meets the product contract.

**Goal:** Make SurfaceCells the default only after it meets the contract and scale gates.

**Depends on:** E02-T14, E03, E04, E08-T08–T09, and E09. The default change also waits for application and package checks.

**Epic exit:** SurfaceCells is the default. No SurfaceCells route enters the legacy whole-surface tracer. A migration guide and comparison report exist.

### E11 — Applications

**User value:** CLI, GUI, and Python users can select the backend and read the same verified outcome.

**Goal:** Let users select SurfaceCells and read the same result through the CLI, GUI, and Python API.

**Depends on:** E01 for early work. E04 for result types. The final app gate depends on E10.

**Epic exit:** Each application exposes the required options and disposition. Each application runs automated tests in CI. Checked evidence serialization round-trips. OBJ and OFF exports disclose lost certificate data.

### E12 — API, package, and release

**User value:** External teams can install Directional, check its public API, and reproduce a release.

**Goal:** Publish a versioned and licensed package that an external project can build and use.

**Depends on:** E01 for early package work. The tagged release depends on E10 and E11.

**Epic exit:** An external C++ consumer builds against the installed package. Release packages include licenses, guides, and tested tutorials.

### E13 — Maintainability

**User value:** Developers can trace a decision to one stage, one owner, and one test.

**Goal:** Make core code easier to inspect and keep implementation notes aligned with the target contract.

**Depends on:** E01 for CI. File splits depend on E05 and E06 changes to the same sources.

**Epic exit:** Core files have clear stage ownership. Library diagnostics use one sink. Hidden process state does not change a run. Architecture notes report verified behavior.

### E14 — Exactness refinement (deferred)

**User value:** Users get stronger reproducibility checks when the team has time for them.

**Goal:** Carry out the exactness work that the release does not need. Each card starts only when its trigger holds.

**Depends on:** Phase 6 release. Each card names its own inputs.

**Epic exit:** Each card records its result or its trigger status. No release gate depends on this epic.

## Source backlog crosswalk

This table maps source stories to canonical task IDs. Epic context remains here. Task cards live in the linked phase files. E11-T09 and E11-T10 add evidence export tasks from the revised design. The Geometry index holds the E02 and E05–E07 crosswalk.

| Source story | New task | Source story | New task |
| --- | --- | --- | --- |
| E01-S01 | E01-T03 | E01-S02 | E01-T04 |
| E01-S03 | E01-T01 | E01-S04 | E01-T05 |
| E01-S05 | E01-T06 | E01-S06 | E01-T07 |
| E01-S07 | E01-T08 | E01-S08 | E01-T02 |
| E03-S01 | E03-T01 | E03-S02 | E03-T08 |
| E03-S03 | E03-T09 | E03-S04 | E03-T03–T06 |
| E03-S05 | E03-T10 | E03-S06 | E03-T02 |
| E03-S07 | E03-T07, E03-T12 | E03-S08 | E03-T11 |
| E04-S01 | E04-T01 | E04-S02 | E04-T02 |
| E04-S03 | E04-T03 | E04-S04 | E04-T04 |
| E04-S05 | E04-T05 | E04-S06 | E04-T06 |
| E04-S07 | E04-T07–T12 | E08-S01 | E08-T04 |
| E08-S02 | E08-T04 | E08-S03 | E08-T05 |
| E08-S04 | E08-T05 | E08-S05 | E08-T06 |
| E08-S06 | E08-T06 | E08-S07 | E08-T07 |
| E08-S08 | E08-T01, E08-T09 | E09-S01 | E09-T01 |
| E09-S02 | E09-T02 | E09-S03 | E09-T03 |
| E09-S04 | E09-T04 | E09-S05 | E09-T05 |
| E09-S06 | E09-T06 | E09-S07 | E09-T07 |
| E09-S08 | E09-T08 | E10-S01 | E10-T01 |
| E10-S02 | E10-T02 | E10-S03 | E10-T03 |
| E10-S04 | E10-T04 | E10-S05 | E10-T05 |
| E10-S06 | E10-T06 | E11-S01 | E11-T01 |
| E11-S02 | E11-T02 | E11-S03 | E11-T03 |
| E11-S04 | E11-T04 | E11-S05 | E11-T05 |
| E11-S06 | E11-T06 | E11-S07 | E11-T07 |
| E11-S08 | E11-T08 | E12-S01 | E12-T01 |
| E12-S02 | E12-T02 | E12-S03 | E12-T03 |
| E12-S04 | E12-T04 | E12-S05 | E12-T06 |
| E12-S06 | E12-T05 | E12-S07 | E12-T07 |
| E12-S08 | E12-T08 | E13-S01 | E13-T03 |
| E13-S02 | E13-T04 | E13-S03 | E13-T01 |
| E13-S04 | E13-T05 | E13-S05 | E13-T02 |
| E13-S06 | E13-T06 |  |  |
| E02-S01–S09 | See Geometry epics | E05-S01–S08 | See Geometry epics |
| E06-S01–S08 | See Geometry epics | E07-S01–S10 | See Geometry epics |

## Assumptions and open decisions

- The revised design and architecture documents are the target. Earlier implementation notes cannot override them.
- The evidence report controls source and history claims. The graph index dates from 2026-09-23. It supports discovery only until source coverage refreshes.
- Product owners must approve quality limits, expected corpus tiers, resource limits, supported platforms, and license choices before those values become gates.
- Assign a target tier to each corpus case before acceptance. The six named strict cases must return D0. Other cases can return a typed refusal when the design permits it. The source backlog's blanket D0 goal does not override the design's hard constraints and unsupported-domain rules.
- The exact API for the verifier, producer outcomes, certificates, and JSON report remains an implementation choice. Each API must preserve the target rules.
- The source backlog's tutorial-data claim is incorrect as worded. The repository has a data directory. Check each tutorial's actual input and license before release.
- The current test count and older line references need direct evidence. Do not use the backlog's unverified count as a release measure.
- Deferred checks (the full gate, the heavy tier, full-suite sanitizer runs, the `corpus-nightly` role, scheduled fuzzing, and the scheduled census workflow) start when Pipeline B produces outputs, and the full gate applies at the same point. The trigger is met when the independent verifier assigns a product to at least one committed matrix case. The start mechanism for deferred runs is chosen when the trigger is met. See [DESIGN.md](../DESIGN.md) (Pipeline B target contract, line 3) and [the testing strategy](../../tests/TESTING_STRATEGY.md) (§1 and §4).
- File splits and cleanup remain secondary to behavior. They must preserve the product report and must not change a passing mesh without a reviewed design change.
- The plan uses the source backlog's case list and adds any case required by the revised design's representative matrix.
- Exactness follows the Exactness policy in DESIGN.md. Exact decisions protect validity. Bounded values need a declared error bound. Deferred checks are diagnostics until Phase 7. Owners set each work and time budget from measurements. The plan does not set those numbers.
- Trace exits are exact rationals. The 2^52 snap is rejected because it merged two sphere exits and changed the trace topology. A bounded exit grid is rejected because its collision rule depends on publication order; it is reconsidered only on a measured trigger (E14-T05). The 2^30 work limit still applies. E02-T10 is not ACCEPTED while its four regression tests fail.
- E02-T30 keeps the bounded floating orientation check for a quad whose corner has no source lineage, under a declared margin. It adds no refusal. The convexity refusal that commit 67c092220 added for the same case is a code follow-up. The count of quads decided by a bounded lineage-free check is reported per strict case.

## Glossary

| Term | Meaning in this plan |
| --- | --- |
| Hard constraint | A requirement that no quality tier can waive. |
| Quality gate | A measured limit that an owner approves for a named profile. |
| Independent verifier | Code that checks the output from source data and policy. It does not trust producer certificates as proof. |
| Producer | One construction method that returns NotApplicable, Produced, or Rejected. |
| Disposition | The tier and evidence that describe the final run. |
| Source support | A typed key that names a source vertex, edge, or face. Exact coordinates identify the point on that support. |
| Lineage | The record that binds output points and faces to source regions and cells. |
| Corpus | The named input meshes, with source, license, hash, and expected tier. |
| Strict run | A request that accepts D0 only and publishes no mesh after refusal. |
| Extended run | A request that can accept D1, D2, or D3 when the caller permits that tier. |
| Work budget | The request-wide limits for operations, memory, exact-number width, and output size. |
| Exactness class | Exact, Bounded, or Deferred. Each rule belongs to one class. See the Exactness policy in DESIGN.md. |
| Declared bound | A named, scale-relative error limit on a bounded value. The product records it. |
| Accept path | The exact checks (E02-T28) that verify an output before publication. |



