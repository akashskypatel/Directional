# M6-CP3-TB-EXEC-248 — supplied source-grid authority binding execution

## State — COMPLETE, immutable focused slice PASS; independent review pending

[Run 48194652003](https://github.com/akashskypatel/Directional/actions/runs/48194652003), workload job 147931413495, completed successfully 2026-12-09T00:29:59Z. **86 of 86** frozen exact selections executed one test each and passed, with zero exit codes, no skips and no RED. All **82 of 82** inherited TB247 logs match actual prior raw logs after timing-only normalization. All **262 of 262** internal TB248 result checksums and **250 of 250** prior result checksums independently match. Preflight/postflight immutable inventories are identical and include 1,690 source files. The runner reports `valid_execution=true`, `outcome=PASS` and no failure classifications.

**TB-EXEC-248 is COMPLETE for this focused execution only.** Independent TB-REV-248 must adjudicate BD-1 and test/source architecture; no strict-gate, CP2, AX-2/D2 or production acceptance follows from the execution.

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
| Final workflow status and timestamp | `completed/success` at `2026-12-09T00:29:59Z` |
| Verified result artifact | `16232438478`; ZIP SHA-256 `53c08e34adcfb753e96ace72c7d5bc4c43897142ccccbe8befa4bcb818d6aa2d` (751,881 bytes), internal hashes 262/262 |
| Verified harness-log artifact | `16233052663`; ZIP SHA-256 `6a176722ea58e49a395e44939dd6f5ef09d34c0c241214d0257dee46f9f98c1a` (13,892 bytes) |
| Wrapper-log artifact | `16233627335`; reported SHA-256 `385968937c82788fae73d68bc0854e600bcebeaced25dfe3cfb5c1c5dfdbabbc` (not independently re-downloaded) |
| Runtime mailbox | `workflow-mailbox:.workflow-mailbox/m6-cp3-tb-exec-248-runtime/latest.json`; final `result=success`, source and artifact IDs/digests agree |

The [CB289 build report](Architecture_M6_CP3_CB289_P13_Source_Grid_Authority_Binding_Build_Report_20261208.md) owns the verified compile-only evidence: 25/25 package checksums, exact semantic-source tree, clean source status, executable modes and GMP linkage. Its compiled targets are `directional_compiled_api_tests`, `directional_surface_cell_completion_tests` and `directional_surface_cell_producer_tests`. Those prior build checks do not replace this runtime run's preflight and postflight evidence, which remains unverified here. The orchestration commits do not replace the compiled source identity.

Frozen source postimages remain:

| File | Git blob |
|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `e95fe04455f4a8979d71dadd76d6481bb6ce4e55` |
| `include/directional/pipeline/RemeshPipeline.h` | `ae207321e45ffb32ed346c0fac3a29bc690285fb` |
| `tests/SourceGridRecoveryAuthorityTests.cpp` | `258d3f1eddf6cf4bbdcf548cf94f94087cbcfd62` |

Definition and selector authority: [frozen definition](Architecture_M6_CP3_DEFN_P13_Source_Grid_Authority_Binding_20261208.md), [exact manifest](gates/Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Exact_Manifest.md), and [86-row TSV](gates/Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Slice_Case_Manifest.tsv). No inherited selector is rewritten and no new selector is registered.

## Frozen execution contract and actual results

Execute the complete frozen slice: **66 compiled API, ten completion and ten producer tests**, each manifest row in a fresh process using its declared owning binary. Each exact filter must select and execute its one intended test. Preserve all raw logs, exit results and resource records. Rows1-82 must match the TB247 raw logs after the existing timing-only normalization; row82 is now inherited, so the required comparison count is **82**, not 81. Rows83-86 have compiled assertions and no predeclared byte-log hashes.

All four appended rows use `directional_surface_cell_producer_tests`:

| Row / exact filter | Frozen assertions; each test independently observed PASS |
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

## Independently verified execution and artifact evidence

Outer ZIP SHA-256: result `53c08e34adcfb753e96ace72c7d5bc4c43897142ccccbe8befa4bcb818d6aa2d`; harness log `6a176722ea58e49a395e44939dd6f5ef09d34c0c241214d0257dee46f9f98c1a`; TB247 reference `31dcb49469d846241e114db1eff58b0cf5e4d7f537eeba5ae99a98b98463cb1f`. Result ZIP contains 263 entries, including its own SHA256SUMS; all other 262 hashes recompute exactly, with complete coverage and no duplicates. Prior TB247 archive's 250 internal hashes and manifest coverage independently verified.

Each of the 86 result-ledger entries was checked against raw Google Test output, exact expected identity, one RUN/OK/PASSED, zero process exit, zero GNU resource exit, full SHA-256 digest and normalized SHA-256 digest. **66 compiled API, 10 completion and 10 producer tests** passed. Every inherited raw log (rows1-82) was independently compared with the original TB247 archive after the frozen timing normalization; **82/82 equal**, including the same torus CornerSides `unsupported-arc-kind` receipt in row82. That refusal is still not proof of sheet discrimination.

Rows83–86 each passed in the unchanged compiled producer executable. Row83's test source asserts real-plane matched-authority success and same-face-count wrong-row refusal with one source-binding check and empty output; row84 asserts retained component/sheet provenance, row85 incomplete-field refusal, row86 two-call deterministic success on all eight prescribed fixtures. These are the compiled test assertions and observed passes, not additional mutation tests or independent geometry certification.

Preflight/postflight JSON inventories compare equal, including 1,690 archived source entries; immutable package, prior evidence, executable view, frozen selector files, harness and source checks preserved. Boundary flags: `preflight=true`, `postflight=true`, `valid_execution=true`, `runtimeExecution=true`, `compile=false`, `configure=false`, `relink=false`, `repair=false`, `registration=false`, `activation=false`, `semanticPromotion=false`, `full_gate_executed=false`, `unexecuted=[]`, `row_failure_count=0` and `errors=[]`.

**Tracker:** no observed runtime RED, abnormal exit, inherited-output change, or new regression candidate, so `Regression_Root_Cause_Tracker.md` has no new entry or stable-count adjustment. No 1,127-row strict gate or production integration run was performed. Test evidence awaits independent BD-1 Review.

## Retained acceptance and turn sequence

Membership 1215; CP2 491/491 accepted; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt 1/deferred 81; TB213 RED retained; production accepted=false; route B open. AX-2 identity/hash authority, source-grid eligibility and degraded-producer architecture, HF-2/CA-6b, ISO-2 and the prior obligations remain open. This focused slice does not replace the strict 1127-row gate, register tests, authorize a disposition claim or promote production/checkpoint acceptance.

CB-289 is complete (exact implementation and compile only). **TB-EXEC-248 COMPLETE: 86/86 PASS; 82/82 inherited matches; immutable artifacts verified.** TB-REV-248 is next and owns BD-1 adjudication only. Then retain separate PhaseFront vertex-publication definition and CB/TB/REV; separate PhaseFront quad-cycle definition and CB/TB/REV; source-grid eligibility definition; separately frozen HF-2, real reachable-input census, and split ISO-2 producer/consumer/verifier turns. Later scopes are conditional and are not assigned as a batch.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-TB-REV-248
Owner: Review Agent; independent review only.
Authority: TB248 execution report, CB289 build report, BD-1 in TB-REV-247-R1, source-grid binding definition, frozen 86-row manifest and prior TB247 evidence.
Source: 06bc06147d36d254230d49d46f10453193b48210. Run: 48194652003. Result: artifact 16232438478, ZIP SHA-256 53c08e34adcfb753e96ace72c7d5bc4c43897142ccccbe8befa4bcb818d6aa2d. Harness log: artifact 16233052663, ZIP SHA-256 6a176722ea58e49a395e44939dd6f5ef09d34c0c241214d0257dee46f9f98c1a.
Do: independently verify the 86/86 selected tests, 82/82 inherited normalized logs, result and prior ZIP checksums, pre/post immutable inventories, source and runner identity, and row83 foreign-authority negative plus rows84-86 controls. Inspect production guard placement, null/malformed-input precedence, one-check/no-products refusal, source row binding and any gaps in the actual witness. Record BD-1 discharge or a single narrow corrective successor with an independent falsifier; avoid claims beyond observed behavior.
Boundaries: no code/test/fixture/selector/package changes, rebuild, test rerun, registration, AX-2/D2 certification, full-gate/CP2 or production promotion. Stable 67/17/50 and TB213 RED remain unchanged.
Documentation: Review Agent updates ORIENTATION.md, review record, handoff, TODO, and CHANGELOG. If BD-1 passes, define only the PhaseFront vertex-identity publication successor; quad-cycle publication, source-grid eligibility, HF-2/ISO-2 and M7 degradation remain separate.
```
