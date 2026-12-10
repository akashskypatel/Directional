# CB-294 / TB-253 — exact BF-2a wedge uniqueness manifest

2026-12-10 UTC. **Frozen, unapplied, static-only definition artifact.** The [owning DEFN](../Architecture_M6_CP3_DEFN_P13_A5_Wedge_Uniqueness_20261210.md) authorizes only the bounded CB-294 implementation below, followed by separate immutable TB-EXEC-253 and independent TB-REV-253. No new compile or runtime outcome is claimed. BF-2b complete ordered fan, BG-1 geometry binding, BE-3/4/5 and all carried production obligations remain separate.

## Immutable baseline

Semantic source `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4`; CB293 run `48444187187`, package `16354590799`, ZIP SHA256 `11f325a7fe701591ce7d8b8cf57d895199a53405509a99b3f5de579c45b5a8a8`. Actual TB252 comparator: run `48448343840`, result `16354933901`, ZIP SHA256 `fe1afa0f4675dfe3f9189d3380d98530c8ddaf493ef38b99c112323094146379`. The accepted 122-row selector is 26,656 bytes, SHA256 `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`, Git blob `dad0c74218d2f1d9235b4d21d0098f8979bcc18a`.

## Exact patch and source identities

[Unapplied patch](../Architecture_M6_CP3_CB294_P13_A5_Wedge_Uniqueness_Exact.diff): **25,241 bytes**, SHA256 `b70ecf72d981af65e45893c1ff0638b5f2dabe6b50e6d9ca002765b42f949b29`. Exactly two semantic source paths, +465/-0 overall: +18 in the verifier and +447 appended test lines. No prior test body or existing source predicate is changed.

| Path | Preimage: Git blob / SHA256 / size | Postimage: Git blob / SHA256 / size | Delta |
|---|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `2838a37efe31430550e30abda348b6594f8303f9` / `47ac8c88ea7a6bd0f957e22d90c09214224eac156405a97d6148a36a17cc35c7` / 941657 B | `4556b2e95fd052af2a21638f4a1f64cf3b0e9f9d` / `d910b93a0c7c7bc019517d6418e6511da904d593e5c8c25d1b74b74b7a7c1e03` / 942319 B | +18/-0 |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `cba653d25145928b672dcf7bb76de399209fff4b` / `9a5ffe9c443958637ab300acfc7b79938e542eacd1cecfe168bd1374fd692cf1` / 664992 B | `fbe3ba85136484615ba87e386130f546d96530d6` / `d11b8eb9c490c44a3576cd1a22dfc8e14d0323bc42c7d942c3061e9477b77813` / 688225 B | +447/-0 |

The verifier adds one whole-collection partition after actual A4 source/domain/region checks and before A6. It checks `SourceFaceTopologyKey` uniqueness independently within each occurrence, emits one exact A5 / SourceIncidenceMismatch / `a5:wedge-face-uniqueness` finding per affected occurrence, and preserves all earlier complete refusal partitions. Cell and occurrence loci are present; relation and quotient loci absent. Existing finalization ordering remains unchanged. No repair, global/singleton/chart/sheet uniqueness, new graph construction, API/header change or full-fan reconstruction.

## Selector and actual inherited expectations

[Prospective selector](Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Slice_Case_Manifest.tsv): **127 rows**, 66 API / 10 completion / 51 producer; **27,614 bytes**, SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`, Git blob `bf17808fc596c0299ce6fb7659a3819b89842fdf`. Encoding is actual TAB-separated fields and LF-separated lines. The first 26,656 bytes are byte-identical to the complete accepted TB252 selector, including its header and 122 rows. All 127 identities and filters are unique; every binary assignment is exact, with contiguous row numbers.

[Actual TB252 inherited log hashes](Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Inherited_Log_Hashes.json): **58,372 bytes**, SHA256 `9e93615190dcdd58862538953ef4b6a635072fb7d672b2d310ced57e1ad67085`, Git blob `31e3f605298f456d433a5465acf54e871ea029a5`. All **122** cases bind row, identity, filter, binary, original raw SHA256 and independently normalized actual-log SHA256; ordered `row<TAB>normalized_sha256<LF>` digest `8874b7456e2deb88570021dda8084c0adc842548f50830890596119a1c375059`. Normalization permits only CRLF normalization and the frozen GTest timing substitutions. CB/TB must preserve these expectations and create no prediction for appended rows123–127. New tests have `GUARD`, expected `PASS`, asserted_site `-`, binary `directional_surface_cell_producer_tests`, and identity prefix `defn-a5-wedge-uniqueness:m6cp3.`.

| Row | New exact test identity |
|---|---|
| 123 | `M6CP3.VerifierRejectsRepeatedGenuineWedgeFace` |
| 124 | `M6CP3.VerifierReportsAllRepeatedWedgeFaces` |
| 125 | `M6CP3.VerifierPreservesDistinctWedgeFacesUnderSourceFacePermutation` |
| 126 | `M6CP3.VerifierPreservesPriorPartitionsBeforeWedgeUniqueness` |
| 127 | `M6CP3.VerifierPreservesA4PartitionsBeforeWedgeUniqueness` |

The exact patch freezes genuine baseline assertions, a repeated authentic seam-free binding, nonadjacent duplicate and multiple affected occurrences, same-sheet/same-FieldChartId distinct-face positives, real multi-sheet positives, source-row permutation, top-level storage reversal, and earlier complete source/identity/chart/component/selected-step/A4 refusal controls. Complete finding vectors are required; no substring or selected-finding substitute. These are prospective tests, not observed runtime witnesses. The three-field binding and placement-provenance distinction follows RA-11; no per-face branch authority is introduced.

## Separate execution boundaries and stop rules

1. **M6-CP3-CB-294-P13-A5-WEDGE-UNIQUENESS:** apply this exact patch to verified preimages; three GMP-backed targets only: `directional_compiled_api_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_producer_tests`. GMP ON, generated authoritative GMP/GMPXX link command, `PRE_TEST`; no tests, discovery, Directional executables or benchmarks. Record the actual semantic source/archive/package identities and immutable inventories. Mechanically adapt the predecessor immutable artifact harness only as detailed in the owning DEFN; preserve normalization, resource capture and pre/postflight immutability. Documentation/control bookkeeping is excluded from the two-path semantic delta, but no additional semantic source edit is allowed.
2. **M6-CP3-TB-EXEC-253:** execute the exact 127 selectors, one identity per fresh process, against the immutable CB-294 package; all 122 actual inherited normalized logs must match. No configure/compile/relink, discovery, source/test/fixture/selector repair, registration, activation, promotion or full-gate claim. New rows have no prediction files. Preserve PASS and RED evidence and all immutable pre/post inventories.
3. **M6-CP3-TB-REV-253:** independently reopen package/result evidence, rederive hashes and 122 inherited comparisons, check all five new exact finding/control vectors and non-vacuity, then adjudicate BF-2a only. BF-2b full ordered-fan verification requires its own DEFN/CB/TB/REV.

Stop on a preimage, patch, selector, identity, package, expectation, dependency or inventory mismatch; missing genuine fixture premises; unexpected earlier masking of an isolated duplicate witness outside the explicit precedence controls; any changed inherited normalized log; compile failure; or semantic RED. Do not silently repair the patch, weaken assertions, invent evidence, retry a semantic RED, or substitute a different input. Return the precise condition to Review/Definition. For long CI, dispatch and end the turn rather than waiting in chat.

Membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false. No registered/full-gate/checkpoint/production acceptance is changed by freezing this slice.
