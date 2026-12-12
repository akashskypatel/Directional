# CB-292 / TB-EXEC-251 — A5 chart-component verification exact manifest

Frozen by `M6-CP3-TB-REV-250-R1`, 2026-12-09 UTC. [Completed definition](../Architecture_M6_CP3_DEFN_P13_A5_Chart_Component_Identity_20261209.md). **Planning only; not implemented, compiled or run.**

## Exact source and patch

Origin was fetched first; reviewed head `8bd852766`, entry beacon `f3600577e3f2f50c345ce7f7f77bbf9a8a69a6a3` changes only STATUS. Semantic predecessor is `7b444d8b3283d7fd9bcd78432930584012ffc295`, CB291 package `16309123562`. Later documentation commits do not alter these code preimages.

Apply only [the exact two-file diff](../Architecture_M6_CP3_CB292_P13_A5_Chart_Component_Verification_Exact.diff): **17,563 bytes**, SHA-256 `3b05d2facafae0226094c711b40986c7963d74e2d51f46f8a1c7da6ea92a835b`.

| File | Exact preimage Git blob | Exact postimage Git blob | Delta |
|---|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `aa674874a98ab92a6a6e872510b51037c640eb21` | `141e748c32155c808df033a9a620c1e5d5765fdb` | +27/-0 |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `3aaf4a6eed269acd372e1012db324aa306200ee8` | `2923c2774c1568c88140df6941c0d9094e2f5911` | +295/-0 |

Product predicate: separate A5 component partition after the **whole** source-incidence refusal boundary, full typed identity once per occurrence, checked graph-local equality for every binding, same graph. Complete failure: A5 / SourceIncidenceMismatch / `a5:wedge-chart-component`, cell/occurrence only. No repair or producer/API change. Old test prefix is exactly **626,708 bytes**; four appended tests add 15,495 bytes. Existing helpers, assertions and fixtures remain unchanged. `git apply --check`, exact scratch postimages and independent static peer reviews passed; no compiler or runtime was invoked.

## Exact focused selector

[117-row TSV](Architecture_M6_CP3_CB292_TB251_A5_Chart_Component_Verification_Slice_Case_Manifest.tsv): **25,827 bytes**, SHA-256 `3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c`. Unique sequential rows/identities/filters, all GUARD/PASS with asserted_site `-`; distribution **66 API / 10 completion / 41 producer**.

The entire TB250 header and 113 cases are the first **25,003 bytes**, unchanged, SHA-256 `f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f`. Append only:

| Row | Exact filter in `directional_surface_cell_producer_tests` |
|---:|---|
| 114 | `M6CP3.VerifierRejectsMalformedWedgeChartComponentIdentity` |
| 115 | `M6CP3.VerifierBindsWedgeComponentToIndependentHardRailMembership` |
| 116 | `M6CP3.VerifierPreservesWedgeComponentsUnderSourceFacePermutation` |
| 117 | `M6CP3.VerifierPreservesPriorFailuresBeforeWedgeChartComponent` |

This is an unregistered focused slice, not the full strict gate or CP3 acceptance. Existing selector bytes and membership do not change. New rows are judged by their exact assertions, not predicted log templates.

## Code + Build boundary

Apply only the frozen diff and compile/package `directional_compiled_api_tests`, `directional_surface_cell_completion_tests` and `directional_surface_cell_producer_tests` through the durable compile workflow with `DIRECTIONAL_ENABLE_GMP=ON`, verified GMP/GMPXX linkage, PRE_TEST discovery and `runtimeExecution=false`. Do not execute Directional, generated test discovery, benchmark or CLI. Verify both postimage blobs in the source archive, all three binaries/modes, complete source/gitlink inventory, metadata and checksum coverage. If compilation runs long, record the run and end the turn.

CB may prepare `.agents/Directional/tools/a5_chart_component_artifact_harness.sh` by mechanically adapting the verified `a5_chart_binding_artifact_harness.sh`. Keep the normalizer, exact single-test checks, resource parser, runner, namespace-aware static symbol lookup, complete source/fixture/mode/dependency verification, immutable inventories and failure classification. New source/package/archive/executor hashes are frozen only after the build. No new workflow infrastructure.

## Mechanical TB251 harness contract

1. Bind this manifest, exact patch, new TSV and unchanged TB250 TSV in the authority map. Turn is `M6-CP3-TB-EXEC-251`; total117, inherited113, four exact appended filters, distribution66/10/41. Prefix extraction includes the header and113 rows (`splitlines(keepends=True)[:114]`). Require exactly the two prescribed semantic file changes relative to actual TB250 inventory, with these postimage blobs.
2. Use the completed CB292 package's exact source/archive/binaries. Preserve the full semantic comparison across source, headers, tests, builds, workflows and other root code; exclusions remain only `.agents/**`, `CHANGELOG.md`, `STATUS`, `TODO.md`. **Do not pre-freeze the new source inventory count as1709**: definition/review/build documents legitimately change archive size. Derive and verify its complete inventory from the actual package.
3. Prior authority is **TB250**: run `48370421588`, result `16320565125`, ZIP811901 bytes, SHA-256 `48a0ff6ddb6e5c296841ca58767de22fd6563786a90f5e8279dac6b7fc94b7ba`; non-self manifest SHA-256 `4e8120490b2f9ef7db706bf33fd6bb5464e07b58a72df15fd72787b4350ed76d`, exact339/339 coverage. Prior source `7b444d8b3283d7fd9bcd78432930584012ffc295`, compile package `16309123562`. Prior boundary: planned/attempted/executed/passed113, normalized_equal105, complete/valid/preflight/postflight true; no unexecuted/error/mutation flags.
4. Derive all **113 predictions** from actual TB250 raw logs with only the existing CRLF and numeric Google Test timing rules. Prior rows1–105 must have matching prior predictions and predicted_log_equal=true; prior106–113 correctly have none/null and now become inherited actual observations. Keep these distinct constants; do not blindly replace105 with113 everywhere. Update prior labels/inventory roots to TB250/prior250 consistently.
5. Row82 prior raw SHA-256 is `68c982d7b6e31380d965ede389daf6f8310dee2aef728618fb73f3160ecdfecf`; normalized SHA-256 `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`. Literal receipt remains `ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. Early refusal only.
6. Execute every exact filter in a fresh process. Require exactly one selected RUN/OK/PASSED identity and zero process/resource exits. All113 inherited normalized logs must match actual TB250; no warning/diagnostic allowance and no new normalization. New rows114–117 have no predeclared log prediction. Keep no global runtime cutoff and continue collecting all planned outcomes after a RED.
7. Preserve exact complete failure assertions, independent full-member hard-rail oracle, real permutation/multi-sheet positives and global source-incidence precedence. Existing row113's omitted-feature failure vector and public/diagnostic/tally assertions stay unchanged. **No dynamic mixed-component later-binding falsifier is claimed**; the real premises remain unestablished and cannot be fabricated.
8. Archive raw/resource logs, all113 actual prior prediction files, exact ledger, failure classification, pre/post inventories and complete non-self SHA256SUMS. Retain schema and all mutation flags false. A bad immutable authority or missing test stops before runtime. A failed premise, changed inherited log or semantic RED is reported intact and returned to Review without repair, relink, rebuild or semantic rerun.

Successor execution is `M6-CP3-TB-EXEC-251`, followed by `M6-CP3-TB-REV-251`. BE-2b remains unaccepted until then; static applicability does not imply either compilation or execution. BF-1/BF-2, BE-3/4/5, HF-2/ISO-2, M7 and production keep separate owners. No full gate, registration, activation or promotion. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false.
