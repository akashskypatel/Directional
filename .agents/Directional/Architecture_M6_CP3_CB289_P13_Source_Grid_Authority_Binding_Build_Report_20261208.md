# M6-CP3-CB-289 — source-grid supplied-authority binding (compile only)

## Outcome

The exact frozen three-file change is implemented and compiled successfully. The immutable package is verified; product tests, test discovery, benchmarks and other Directional runtime were not executed. BD-1's runtime proof remains pending TB-EXEC-248 and independent TB-REV-248. No production or checkpoint acceptance is implied.

## Exact implementation

Semantic source: [`06bc06147d36d254230d49d46f10453193b48210`](https://github.com/akashskypatel/Directional/commit/06bc06147d36d254230d49d46f10453193b48210). Its parent comparison contains only `RemeshPipeline.cpp` +6/-0, `RemeshPipeline.h` +4/-0, and `SourceGridRecoveryAuthorityTests.cpp` +48/-0. Frozen diff SHA-256: `556915db98f548e211b6b9ba85b90d7cfb683f958354b9807ab0473faeff2aef`.

The source-grid recovery entry validates non-null supplied authority with its existing `matches_source_faces` owner before candidate construction. A mismatch returns `SourceGridRecoverySourceAuthorityMismatch` with no candidates or products. Existing malformed-input precedence and null behavior remain unchanged. The new real-plane test requires matched-authority success before testing a same-count foreign row binding, the exact refusal, one check and empty products. That witness is compiled, not executed.

| Source file | Verified post Git blob |
|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `e95fe04455f4a8979d71dadd76d6481bb6ce4e55` |
| `include/directional/pipeline/RemeshPipeline.h` | `ae207321e45ffb32ed346c0fac3a29bc690285fb` |
| `tests/SourceGridRecoveryAuthorityTests.cpp` | `258d3f1eddf6cf4bbdcf548cf94f94087cbcfd62` |

## Verified build and artifact authority

- [Compile run `48189020354`](https://github.com/akashskypatel/Directional/actions/runs/48189020354); [workload job `147911892044`](https://github.com/akashskypatel/Directional/actions/runs/48189020354/job/147911892044).
- Request event: `6e199bef03ea6afc4fec3cc58f183f78fd8384b6`. The request event is orchestration authority; compiled source is `06bc06147d36d254230d49d46f10453193b48210`.
- Terminal successful build verified at `2026-12-08T23:57:36Z`.
- Package artifact: `16231586273` / `m6-cp3-cb-289-result-48189020354`.
- Package ZIP SHA-256: `c810ecc909ee5602b550d13469a060df6b60a7eda58ca84c0335224fa76cd617`.
- Packaged source archive SHA-256: `76fb02c2bd28dba63bde132f34ad062194717c8fe105b356f5cef00f06c4279e`.
- Internal package checksums: **25/25 verified**; exact source post-blobs and clean source-status evidence verified.
- Exact requested targets: `directional_compiled_api_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_producer_tests`.
- Exact arithmetic backend: **GMP**. The workflow's packaged generated authority-kernel link-command evidence verifies both `gmpxx` and `gmp`; `directional_core` carries public GMP/GMPXX linkage. This is not a claim that separate generated link-command receipts were packaged for each requested test target.
- Boundary evidence: `runtimeExecution=false`; compile/package only.
- Package artifact size: 42038723 bytes.

| Diagnostic artifact | ID | Verified ZIP SHA-256 |
|---|---|---|
| m6-cp3-cb-289-log-48189020354 | `16232066296` | `10235feeb10173d12b61b50f994ac097f00b76bdd7053ed79d7519a15946f445` |

## Verification notes

- Every non-manifest package file is covered once by the independently verified SHA256SUMS.
- All 1690 packaged source blobs independently match the exact semantic-source Git tree.
- All three packaged executables preserve execute permission and have ELF headers; none was executed.
- The generated GMP link evidence is for the authority-kernel build target; requested targets inherit directional_core public GMP/GMPXX linkage. Per-requested-target link lines are not claimed.
- The packaged source reproduces all three frozen postimage blobs and the unchanged 86-row manifest/82-row prefix.
- Preflight/full compile exits are zero; source status is clean; PRE_TEST/runtime-free metadata is retained.
- All three top-level dependency revisions match the compiled commit gitlinks; all nine recursive submodule receipt entries are initialized and clean.
- Independent ZIP/source verification reconfirmed all package checks. Static ELF inspection retains GMPXX and GMP dependencies in API/producer binaries and GMP in completion; no per-binary GMPXX dependency claim is made.

## Packaged binary inventory

| Path | SHA-256 | Archived mode |
|---|---|---|
| `bin/directional_compiled_api_tests` | `514e6b007ad40514259200565e9909b276192670820541b8ffbbe5eea31009fe` | `0o755` |
| `bin/directional_surface_cell_completion_tests` | `af2f698412dec5e0a6d2e41a1da6e6ef505342e15af0878423ffd962fa184a6d` | `0o755` |
| `bin/directional_surface_cell_producer_tests` | `612a4d47e7f58e8bd7df1d7b9d10aa332a52b7211e609caa5593601291274dd5` | `0o755` |

## Retained acceptance and next evidence

Membership 1215; CP2 491/491 accepted; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt 1/deferred 81; TB213 RED retained; production accepted=false; route B open. No accepted-green registration, stable regression change, activation, disposition claim or promotion. AX-2 identity/hash authority and degraded-producer architecture remain open.

The existing compile run was resumed for verification; the frozen patch was not reapplied and no duplicate build was dispatched. The durable dispatcher request is retained. No temporary repository caller, marker, patch payload or cleanup manifest was created for this CB. No Google Drive transport was used, and the user-authorized operating-policy retirement remains intact.

Frozen runtime authority contains 86 rows, SHA-256 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521`. Its first 18,788 bytes preserve the complete TB247 header and 82 rows, SHA-256 `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0`. CB289 did not run that slice or prepare a new TB harness. TB248 executes each row in a fresh process using its declared owning binary, retains rows1-82 raw logs for timing-only normalization/comparison, and reports new-row assertions without inventing predicted log hashes. The complete slice runs uninterrupted even when a runtime row is RED; complete evidence and tracker classification precede Review, with no repair or acceptance advance. Preflight identity/mode failures prevent execution; zero selection or postflight immutable-hash failure invalidates it.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-TB-EXEC-248
Owner: Implementation agent; artifact-only Test + Benchmark.
Authority: Architecture_M6_CP3_CB289_P13_Source_Grid_Authority_Binding_Build_Report_20261208.md; DEFN-P13-SOURCE-GRID-AUTHORITY-BINDING and frozen CB289/TB248 exact manifest.
Package: artifact 16231586273; compiled source 06bc06147d36d254230d49d46f10453193b48210; ZIP SHA-256 c810ecc909ee5602b550d13469a060df6b60a7eda58ca84c0335224fa76cd617.
Do: verify the immutable package and execute the complete frozen 86-row slice (SHA-256 2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521), each row in a fresh process using its declared owning binary. Preserve the exact 82-row TB247 prefix and rows1-82 raw logs for timing-only normalization/comparison; rows83-86 require matched-source success, foreign same-count authority refusal with one check/no products, invalid-input behavior, and eight-fixture compatibility.
Boundary: no rebuild, relink, repair, new discovery, package/fixture/selector edits, registration, activation or promotion; extract with mode-preserving unzip/tar. Run the complete 86-row slice uninterrupted; a runtime RED does not authorize shortening it. No TB harness work or runtime occurred in CB289.
Evidence: publish the execution report, preflight/postflight immutable-package hashes, per-row raw logs and result ledger. Classify every observed RED in Regression_Root_Cause_Tracker.md with supported root cause, falsifier and owner; change stable accounting only when its criteria are met.
Invalid execution: a preflight source/package/hash or executable-mode mismatch prevents execution; zero selection or a failed postflight immutable-hash check invalidates the execution. Preserve the failure evidence; do not repair the package.
On runtime RED, changed refusal or inherited-log mismatch: retain the complete slice evidence and route Review without repair or advancing acceptance.
Then: M6-CP3-TB-REV-248 adjudicates BD-1 only. PhaseFront publication, source-grid eligibility, AX-2, HF-2/ISO-2 and M7 degradation remain separately scoped and conditional.
```

Turn sequence: CB-289 complete (implementation/compile only) -> TB-EXEC-248 (pending immutable 86-row execution) -> TB-REV-248 (pending binding-only adjudication) -> separate PhaseFront vertex publication definition -> separate PhaseFront quad-cycle definition -> source-grid eligibility definition -> separately frozen HF-2/ISO-2 and later sequence. Later work is conditional, not a combined assignment.
