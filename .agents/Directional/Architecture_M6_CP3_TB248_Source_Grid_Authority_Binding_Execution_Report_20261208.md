# M6-CP3-TB-EXEC-248 — supplied source-grid authority binding execution

## State — IN_PROGRESS; result verification pending

The authorized artifact-only runtime request has been dispatched as [run `48194652003`](https://github.com/akashskypatel/Directional/actions/runs/48194652003). The observed workflow status is `in_progress` at `2026-12-09T00:18:28Z`. This report records dispatch authority and the same-turn resume boundary. It records **no TB248 PASS count, completed-slice verdict, inherited-log match result, BD-1 discharge or acceptance**. Runtime may be queued, running or awaiting evidence verification; workflow status alone is not an execution result.

The user instructed that a long CI session should be left running and the chat turn ended. Resume this existing run; do not submit a duplicate execution request. Independent `M6-CP3-TB-REV-248` remains conditional on terminal evidence verification. No tracker event or stable-count change is asserted from dispatch alone.

## Exact immutable and dispatch authority

| Authority | Pinned value |
|---|---|
| Compiled semantic source | `06bc06147d36d254230d49d46f10453193b48210` |
| CB289 package artifact | `16231586273` / `m6-cp3-cb-289-result-48189020354` |
| Package ZIP SHA-256 | `c810ecc909ee5602b550d13469a060df6b60a7eda58ca84c0335224fa76cd617` |
| Packaged source archive SHA-256 | `76fb02c2bd28dba63bde132f34ad062194717c8fe105b356f5cef00f06c4279e` |
| Frozen implementation diff SHA-256 | `556915db98f548e211b6b9ba85b90d7cfb683f958354b9807ab0473faeff2aef` |
| Frozen 86-row case manifest SHA-256 | `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521` |
| Complete inherited TB247 prefix | First 18,788 bytes; header plus 82 rows; SHA-256 `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0` |
| TB247 reference result artifact | `16214789945`; ZIP SHA-256 `31dcb49469d846241e114db1eff58b0cf5e4d7f537eeba5ae99a98b98463cb1f` |
| Runtime executor commit | `754f11e5ee5f250009106bbb124b7cfca1849cd7` |
| Runtime harness path | `.agents/Directional/tools/source_grid_authority_binding_artifact_harness.sh` |
| Runtime harness SHA-256 | `a0b828834615fddc4c002a69a99ea6da2764e4c54bc65d6b2a5845c836e62cb8` |
| Runtime harness Git blob | `b44115adf913b13189387ca4a6170f4289e771cd` |
| Runtime request event commit | `59c49604fd1c498a1359da1263f06eac91e8d70b` |
| Runtime request SHA-256 | `06d74c9aafb6c2ab48b13a7870bbd0fe21d385d440fcad73cd2d4b6dd5dc7cc2` |
| Runtime run | [`48194652003`](https://github.com/akashskypatel/Directional/actions/runs/48194652003) |
| Runtime workload job | [`147931413495`](https://github.com/akashskypatel/Directional/actions/runs/48194652003/job/147931413495) |
| Observed workflow status and timestamp | `in_progress` at `2026-12-09T00:18:28Z` |
| Expected result artifact | `m6-cp3-tb-exec-248-result-48194652003`; artifact ID and digests unverified/pending. |
| Expected harness-log artifact | `m6-cp3-tb-exec-248-log-48194652003`; artifact ID and digests unverified/pending. |
| Expected wrapper-log artifact | `agent-test-benchmark-reusable-log-48194652003`; artifact ID and digests unverified/pending. |
| Runtime mailbox | `workflow-mailbox:.workflow-mailbox/m6-cp3-tb-exec-248-runtime/latest.json`; published artifact IDs and digests unverified/pending. |

The [CB289 build report](Architecture_M6_CP3_CB289_P13_Source_Grid_Authority_Binding_Build_Report_20261208.md) owns the verified compile-only evidence: 25/25 package checksums, exact semantic-source tree, clean source status, executable modes and GMP linkage. Its compiled targets are `directional_compiled_api_tests`, `directional_surface_cell_completion_tests` and `directional_surface_cell_producer_tests`. Those prior build checks do not replace this runtime run's preflight and postflight evidence, which remains unverified here. The orchestration commits do not replace the compiled source identity.

Frozen source postimages remain:

| File | Git blob |
|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `e95fe04455f4a8979d71dadd76d6481bb6ce4e55` |
| `include/directional/pipeline/RemeshPipeline.h` | `ae207321e45ffb32ed346c0fac3a29bc690285fb` |
| `tests/SourceGridRecoveryAuthorityTests.cpp` | `258d3f1eddf6cf4bbdcf548cf94f94087cbcfd62` |

Definition and selector authority: [frozen definition](Architecture_M6_CP3_DEFN_P13_Source_Grid_Authority_Binding_20261208.md), [exact manifest](gates/Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Exact_Manifest.md), and [86-row TSV](gates/Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Slice_Case_Manifest.tsv). No inherited selector is rewritten and no new selector is registered.

## Intended execution and interpretation

Execute the complete frozen slice: **66 compiled API, ten completion and ten producer tests**, each manifest row in a fresh process using its declared owning binary. Each exact filter must select and execute its one intended test. Preserve all raw logs, exit results and resource records. Rows1-82 must match the TB247 raw logs after the existing timing-only normalization; row82 is now inherited, so the required comparison count is **82**, not 81. Rows83-86 have compiled assertions and no predeclared byte-log hashes.

All four appended rows use `directional_surface_cell_producer_tests`:

| Row / exact filter | Intended evidence; not a runtime result |
|---|---|
| 83: `MilestoneGP26.SourceGridRecoveryRejectsForeignRowBoundAuthority` | Real committed-plane matched-authority success and nonempty quads; same-count foreign-row authority refuses with `SourceGridRecoverySourceAuthorityMismatch`, exactly one additional binding check, zero candidate/matched counts and no vertices, positions, provenance, vertex lineage, quads or quad lineage. |
| 84: `MilestoneGP26.RecoveryPreservesComponentAndSheetProvenance` | Matching-authority recovery succeeds with nonempty vertex provenance retaining component 7 and sheet 11. This is scalar-label preservation, not sheet/seam certification. |
| 85: `MilestoneGP26.SourceCellRecoveryFailsClosedForIncompleteField` | Existing incomplete-field input retains `InvalidSourceGridInput` and no quads. It uses matching authority; it does not dynamically test simultaneous foreign authority and malformed input. The exact source separately places malformed-input refusal before binding validation. |
| 86: `MilestoneGP26.UniqueFieldAlignedRecoveryAcceptsEveryPrescribedFieldFixture` | All eight existing eligible fixtures satisfy two-call success, deterministic quads, asserted output/lineage conditions and SourceGridRecovery backend. This is compatibility evidence, not complete AX-2 or degraded-producer certification. |

The inherited row82 normalized digest is `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`. Its established receipt is preserved as comparison authority:

```text
ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable
```

That receipt concerns a scoped early torus refusal. It does not establish later Mesh-stage reachability, isolation-seam consumption or sheet discrimination. No mutation run or additional witness outside the frozen 86-row slice is authorized here.

## Execution boundary and evidence still required

Preflight must bind the exact package/source, internal hashes, source fixture/selector authority and executable modes. Use mode-preserving unzip/tar; no permission repair. No configure, build, relink, package alteration, fixture or selector edit, new discovery, product repair, registration, activation or promotion. The complete 86-row slice runs uninterrupted; runtime assertion RED or inherited-log mismatch must be recorded without shortening the slice.

A preflight identity/hash/mode failure prevents execution. Zero selection or failed postflight immutable-package verification invalidates execution. Preserve the failure evidence without repairing or resubmitting the package. A runtime RED, changed refusal or inherited-log mismatch is retained and routed to Review without advancing acceptance.

On resume, retrieve the existing run's published wrapper and result artifacts. Verify terminal status, exact source/executor/harness/request identities, artifact ZIP and internal hashes, immutable preflight/postflight inventories, all 86 ledger identities and raw logs, every selected-test count and exit, all 82 inherited normalized comparisons, and the four appended assertion outcomes. Record actual counts only from that evidence; a successful CI wrapper alone is insufficient. Classify every observed RED/candidate in `Regression_Root_Cause_Tracker.md` with supported cause or an explicitly limited hypothesis, falsifier and owner. Stable accounting changes require their own criteria. Timing and memory observations alone do not establish causal performance changes.

## Retained acceptance and turn sequence

Membership 1215; CP2 491/491 accepted; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt 1/deferred 81; TB213 RED retained; production accepted=false; route B open. AX-2 identity/hash authority, source-grid eligibility and degraded-producer architecture, HF-2/CA-6b, ISO-2 and the prior obligations remain open. This focused slice does not replace the strict 1127-row gate, register tests, authorize a disposition claim or promote production/checkpoint acceptance.

CB-289 is complete (exact implementation and compile only). **TB-EXEC-248 remains IN_PROGRESS; resume the existing run.** TB-REV-248 independently adjudicates BD-1 only after evidence verification. Then retain separate PhaseFront vertex-publication definition and CB/TB/REV; separate PhaseFront quad-cycle definition and CB/TB/REV; source-grid eligibility definition; separately frozen HF-2, real reachable-input census, and split ISO-2 producer/consumer/verifier turns. Later scopes are conditional and are not assigned as a batch.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-TB-EXEC-248 — RESUME
Owner: Implementation agent; continue the same artifact-only Test + Benchmark turn.
Current run: 48194652003; request event 59c49604fd1c498a1359da1263f06eac91e8d70b; executor 754f11e5ee5f250009106bbb124b7cfca1849cd7; observed status in_progress at 2026-12-09T00:18:28Z. Execution/result verification remains pending.
Authority: Architecture_M6_CP3_TB248_Source_Grid_Authority_Binding_Execution_Report_20261208.md; Architecture_M6_CP3_CB289_P13_Source_Grid_Authority_Binding_Build_Report_20261208.md; DEFN-P13-SOURCE-GRID-AUTHORITY-BINDING and the frozen CB289/TB248 exact manifest.
Package: artifact 16231586273; compiled source 06bc06147d36d254230d49d46f10453193b48210; ZIP SHA-256 c810ecc909ee5602b550d13469a060df6b60a7eda58ca84c0335224fa76cd617.
Do: retrieve and verify this existing run's terminal result, wrapper and raw evidence. Do not dispatch a duplicate execution. Verify the complete frozen 86-row slice (SHA-256 2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521), each row in a fresh process in its declared owning binary; retain and compare all 82 inherited TB247 logs after timing-only normalization. Rows83-86 retain their compiled assertions, with no invented predicted log hashes.
Boundary: no configure, rebuild, relink, repair, permission repair, new discovery, package/fixture/selector edits, registration, activation or promotion. Extract with mode-preserving unzip/tar. Runtime RED does not authorize shortening the complete 86-row slice.
Evidence: publish verified preflight/postflight immutable-package hashes, per-row raw logs and result ledger. Classify every observed RED/candidate in Regression_Root_Cause_Tracker.md with supported cause, falsifier and owner; change stable accounting only if its criteria are met.
Invalid execution: preflight source/package/hash or executable-mode mismatch prevents execution; zero selection or failed postflight immutable-hash verification invalidates it. Preserve evidence without repairing the package.
On runtime RED, changed refusal or inherited-log mismatch: retain complete available slice evidence and route Review without repair or advancing acceptance. Do not infer a result from workflow status alone.
Long CI: end the chat turn while the existing CI session runs, as the user requested; resume this same turn when its evidence is available.
Then, conditional on terminal evidence verification: M6-CP3-TB-REV-248 independently adjudicates BD-1 only. PhaseFront publication, source-grid eligibility, AX-2, HF-2/ISO-2 and M7 degradation remain separately scoped and conditional.
```
