# CB-291 / TB-EXEC-250 — A5 chart binding verification exact manifest

Frozen by `M6-CP3-TB-REV-249-R1`, 2026-12-09 UTC. [Completed definition](../Architecture_M6_CP3_DEFN_P13_A5_Chart_Owner_Verification_20261209.md). **Planning only; not implemented, compiled or run.**

## Exact source and patch

Reviewed origin head `7565bb340`; semantic predecessor `c60253ba3ead46c09b92105c20246639de80c39e`; R1 entry `f9dbb558b32bd54195a70f3ba8bf692cfd5b13d0` changes only STATUS. Later documentation commits do not alter the input blobs below.

Apply only [the exact two-file diff](../Architecture_M6_CP3_CB291_P13_A5_Chart_Binding_Verification_Exact.diff), 18,873 bytes, SHA-256 `e2a241d6f4355e030584536fb496e72be1bda333f2ee5394e495285a340a959a`.

| File | Exact preimage Git blob | Exact postimage Git blob | Diff |
|---|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `fea148efe09777edc070e3fb8742b4b5449b43f7` | `aa674874a98ab92a6a6e872510b51037c640eb21` | +18/-5 |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `ca2da5a71ba1cd4eb9d2050db2f246b72bdeb000` | `3aaf4a6eed269acd372e1012db324aa306200ee8` | +281/-3 |

Product semantics: one source-bound graph, full typed chart comparison for every binding, existing per-occurrence refusal priority, PhaseFront hard-feature forwarding at adapter. Test semantics: five appended tests and the existing record helper's actual feature forwarding. Existing assertions and fixtures are unchanged. The old entire test-file prefix is deliberately **not** byte-identical: the helper changes +2/-3 lines. All other old test bytes are preserved; the separate new suffix adds 279 lines. Do not copy CB290's unchanged-whole-prefix claim into CB291.

`git apply --check` and independent static review of the exact diff passed. No compiler, runtime or mutation test was invoked. The working product/test files remain the preimages.

## Exact focused selector

[113-row TSV](Architecture_M6_CP3_CB291_TB250_A5_Chart_Binding_Verification_Slice_Case_Manifest.tsv): 25,003 bytes; SHA-256 `f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f`. Unique sequential rows, identities and test filters; all GUARD/PASS with asserted_site `-`.

The first 23,465 bytes are the complete TB249 header and 105 cases, unchanged; SHA-256 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6`. Distribution: 66 API / 10 completion / 37 producer. Append only these eight producer cases:

| Row | Exact filter in `directional_surface_cell_producer_tests` |
|---|---|
| 106 | `M6CP3.A5ChartBarriersConsumeTypedHardFeatureAuthorityAcrossRelationKinds` |
| 107 | `M6CP1.NonzeroZ4WitnessPassesProductionCompletionOwnership` |
| 108 | `M6CP1.A5PhaseFrontSourceFailuresKeepDistinctDiagnostics` |
| 109 | `M6CP3.VerifierRejectsWedgeChartIdSubstitution` |
| 110 | `M6CP3.VerifierRejectsWedgeChartFaceSubstitution` |
| 111 | `M6CP3.VerifierRejectsLaterWedgeChartAfterValidPrefix` |
| 112 | `M6CP3.VerifierPreservesWedgeChartsUnderSourceFacePermutation` |
| 113 | `M6CP3.VerifierUsesPhaseFrontChartBarriersAcrossCallRoutes` |

Rows 106–108 are unchanged existing controls; 109–113 are new tests. This is an unregistered focused slice, not the full 1127-row strict gate or CP3 acceptance. Existing selectors/membership do not change.

## Code + Build boundary

CB-291 applies only the frozen product/test patch and compiles/packages `directional_compiled_api_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_producer_tests` using the durable compile workflow, GMP and GMPXX, `DIRECTIONAL_ENABLE_GMP=ON`, PRE_TEST discovery and `runtimeExecution=false`. No Directional executable, generated test discovery, benchmark or CLI runs during CB. Verify both exact postimages in the packaged archive, all three binaries/modes, source/gitlink inventory, metadata and checksum coverage. If compilation runs long, preserve the run ID and end the turn instead of waiting.

CB may prepare `.agents/Directional/tools/a5_chart_binding_artifact_harness.sh` by mechanically adapting the existing verified `a5_wedge_region_owner_artifact_harness.sh`. Preserve normalization, single-process execution, source/fixture/mode/dependency checks, namespace-aware static symbol lookup, resource-exit rules, immutability snapshots, complete-result collection and failure classification. The semantic source/package/archive hashes become concrete only from the completed build. Use the durable dispatcher and payload writer; no new workflow infrastructure.

## Mechanical TB250 harness changes and execution contract

1. Freeze this manifest, the exact patch, new TSV and original TB249 TSV in the authority map; use the new harness path and turn `M6-CP3-TB-EXEC-250`. Require precisely 113 unique selections, the exact 105-row prefix, eight exact appended filters and distribution 66/10/37. Check the complete code/build/test/fixture inventory: exactly the two prescribed code changes relative to CB290, no unrelated drift.
2. Use the resulting CB291 package's exact source, archive and binaries. Preflight must match the two postimage blobs above. Preserve three-target/GMP/GMPXX checks, executable modes, fixture roots, source binding and static named-test-body presence. Do not reuse a package lacking any selected test.
3. Prior runtime authority is **TB249**: run `48213697563`, result `16241733867`, ZIP 779,600 bytes, SHA-256 `2a7feff1a6b23fede7b752d041ca6ef73dfa816d5623fc2e2107aea7f4287b8d`; manifest SHA-256 `fb976b2b47ed4f1957220f0b47801d4e1a7c7c03d9d71f57a9b093ebcd8ab47c`, 304/304 exact coverage. Prior semantic source `c60253ba3ead46c09b92105c20246639de80c39e`, prior package `16240304248`. Prior boundary: planned/executed/passed=105, normalized_equal=86, preflight/postflight true, no unexecuted or mutation flags.
4. Recompute all **105** predictions from actual TB249 raw log bytes. Prior rows 1–86 have `predicted_log_equal=true` and matching prior prediction files; prior rows 87–105 have no prediction and `predicted_log_equal=null`. These last 19 are now actual inherited observations, not fabricated expectations. Adapt the old harness's 86/82 constants to 105/86 at these distinct scopes; do not replace numbers blindly.
5. Row82 is still the same scoped torus receipt. Actual TB249 raw SHA-256 `7ec769b5fa95f4189d3dc50615da746938b1ce7a6867b30d787af9d55191ffde`; normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`. Its literal observed_receipt remains `ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. Do not retain TB248's different raw timing hash.
6. Run every exact filter in a fresh process. Each row must select exactly one matching RUN/OK/PASSED and exit zero in both process/resource records. Require all 105 inherited normalized logs to match actual TB249. Rows 106–113 have **no predeclared log prediction**; judge their actual exact assertions. No new normalization, warning/count allowance or arbitrary timeout.
7. New chart-negative tests assert complete A5 / SourceIncidenceMismatch / `a5:wedge-chart-owner` findings at the mutated occurrence/cell, absent relation/class. Row113 predicts the entire sorted failure set when actual valid hard features are omitted. Do not weaken this into failure-anywhere or a count-only check. Preserve public/diagnostic positive and the independent 2×4-face oracle, the one-build/8-row/16-edge tally, and all old assertions.
8. Archive raw/resource logs, prior prediction bytes, execution ledger, pre/post inventories, complete result manifest and boundary flags. Execute/report all planned cases and every RED; a failed premise or changed inherited log returns to Review without package/harness/test repair or semantic rerun. Stop before runtime for bad immutable authority or a missing test/binary. No registration, activation, relink, repair, full gate or promotion.

After build: `M6-CP3-TB-EXEC-250`, then `M6-CP3-TB-REV-250` adjudicates **BE-2a only**. BE-2b full component membership, BF-1 A4 cell ownership, BF-2 fan completeness, A7 lineage/equivalences, PhaseFront identity, source-grid eligibility, HF-2/ISO-2 and M7 stay separate. Membership 1215, CP2 491/491, TB220 strict 1127/1127, TB221 prospective, stable 67/17/50, debt 1/deferred 81, TB213 RED, route B open and production accepted=false unchanged.
