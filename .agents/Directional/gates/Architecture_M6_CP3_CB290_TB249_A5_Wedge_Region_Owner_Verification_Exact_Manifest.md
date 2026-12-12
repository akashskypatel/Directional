# CB-290 / TB-EXEC-249 — A5 wedge-region owner verification exact manifest

Frozen by `M6-CP3-TB-REV-248-R1`, 2026-12-09 UTC. Planning authority only; no implementation or runtime acceptance.

## Exact code authority

Inspected origin head `d91ab8a5e7fc483ca52ef0daa9b1d03fd5c98bb5`; semantic source `06bc06147d36d254230d49d46f10453193b48210`. Documentation-only review commits do not change these input blobs.

Apply only [`Architecture_M6_CP3_CB290_P13_A5_Wedge_Region_Owner_Verification_Exact.diff`](../Architecture_M6_CP3_CB290_P13_A5_Wedge_Region_Owner_Verification_Exact.diff), **16,984 bytes**, SHA-256 `b80eef21f0b4b78b611f13a8d6a1b3331f861ed2f33941165c52355ba6f4b700`. It adds 19 product lines and appends 301 test lines; zero deletions. Original test source is a byte-identical prefix, including every old assertion location.

| File | Exact preimage Git blob | Exact postimage Git blob |
|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `e95fe04455f4a8979d71dadd76d6481bb6ce4e55` | `fea148efe09777edc070e3fb8742b4b5449b43f7` |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `2c82ecb93b5020952713f1cb5900b12004f699d7` | `ca2da5a71ba1cd4eb9d2050db2f246b72bdeb000` |

The diff passed `git apply --check` on the actual preimages and was independently source-reviewed. It remains unapplied. Static applicability does not certify compilation or any proposed runtime assertion.

## Frozen focused selector

File: [`Architecture_M6_CP3_CB290_TB249_A5_Wedge_Region_Owner_Verification_Slice_Case_Manifest.tsv`](Architecture_M6_CP3_CB290_TB249_A5_Wedge_Region_Owner_Verification_Slice_Case_Manifest.tsv).

- 105 unique sequential rows, identities and exact Google Test filters; 105 GUARD/PASS expectations.
- Complete file: 23,465 bytes, SHA-256 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6`.
- First **19,672 bytes** are the entire TB248 header and 86-row selector, byte-for-byte; SHA-256 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521`.
- Appended rows 87–98 are all 12 existing M6CP2 tests in source declaration order; 99–100 are existing A5 binding controls; 101–105 are the five new M6CP3 tests.
- Binary distribution: **66** `directional_compiled_api_tests`, **10** `directional_surface_cell_completion_tests`, **29** `directional_surface_cell_producer_tests`.
- This is unregistered focused evidence, not the 1127-row strict gate or a full CP2/CP3 gate. No old selector or membership is changed.

| Row | Exact appended filter (all use `directional_surface_cell_producer_tests`) |
|---|---|
| 87 | `M6CP2.VerificationReportUsesSemanticFindingOrderAndIsPermutationInvariant` |
| 88 | `M6CP2.VerifierRecomputesA0AndA5ElementaryIncidenceIndependently` |
| 89 | `M6CP2.VerifierRecomputesA6TopologyAndMembershipIndependently` |
| 90 | `M6CP2.VerifierRecomputesA7SupportAndCertificatePayloadsIndependently` |
| 91 | `M6CP2.VerifierRejectsEveryForbiddenRepairClassWithoutMutation` |
| 92 | `M6CP2.CertificateChainRequiresExactA5A6A7PayloadBinding` |
| 93 | `M6CP2.WeldPinchedRecordViewFailsIndependentManifoldness` |
| 94 | `M6CP2.PipelineRunsVerifierAfterA7BeforeAdapterProjection` |
| 95 | `M6CP2.AuthoritativeOptimizerProjectionStaysOnRepresentativeScope` |
| 96 | `M6CP2.A7WedgeTransitionWrongRegionRejects` |
| 97 | `M6CP2.A7WedgeTransitionTouchWithoutConnectivityRejects` |
| 98 | `M6CP2.A7ThreeSheetPartialConnectivityRejects` |
| 99 | `M6CP1.SourceFaceRowPermutationPreservesOccurrenceIdentity` |
| 100 | `M6CP1.SeamEndpointOccurrencesPublishCompleteCornerWedgeSheetAuthority` |
| 101 | `M6CP3.VerifierRejectsOccurrenceRegionOwnerMismatch` |
| 102 | `M6CP3.VerifierRejectsOutOfRangeOccurrenceRegionOwner` |
| 103 | `M6CP3.VerifierRejectsEmptyCornerWedgeAuthority` |
| 104 | `M6CP3.VerifierPreservesRegionBindingUnderSourceFacePermutation` |
| 105 | `M6CP3.VerifierRejectsForeignRegionAfterValidWedgeBinding` |

## Build boundary

CB-290 applies the exact two-file product/test diff and compiles/packages `directional_compiled_api_tests`, `directional_surface_cell_completion_tests` and `directional_surface_cell_producer_tests` through the durable compile workflow with `DIRECTIONAL_ENABLE_GMP=ON`, proven `gmpxx` and `gmp` linkage, and `runtimeExecution=false`. No generated test discovery, product executable, benchmark or CLI is run in CB. Preserve exact source, package, archive, binary, mode and checksum authority. If compile is long-running, record the run and yield instead of waiting, per the user instruction.

The implementation turn may prepare the TB249 control harness at `.agents/Directional/tools/a5_wedge_region_owner_artifact_harness.sh` by mechanically adapting the existing verified `.agents/Directional/tools/source_grid_authority_binding_artifact_harness.sh`. Its rules are frozen below; only package/source/archive identities necessarily become concrete after CB. This is control-plane work, not permission for a second product change or new test semantics. Use the existing durable dispatcher/reusable execution mechanism; no new workflow or transport route.

## Artifact-only TB249 rules

1. New package/source must match both postimage blobs and the complete frozen source inventory; exact build package metadata and archive checksum come from CB-290. Preflight rejects missing binaries, wrong fixture roots/modes, source drift, or absent named tests. No repair/rebuild/relink, generated discovery, selector edit or partial-package substitution.
2. Prior execution authority is TB248 run `48194652003`, result `16232438478`, ZIP size 751,881 and SHA-256 `53c08e34adcfb753e96ace72c7d5bc4c43897142ccccbe8befa4bcb818d6aa2d`; 262/262 internal checksum coverage. Prior semantic source is `06bc06147d36d254230d49d46f10453193b48210`.
3. Prepare predictions for **all 86** inherited rows from that actual prior artifact, not a copied report or generated expected log. Use only the predecessor's numeric Google Test timing normalization. Assert exact 105-row selector/19 appended filters/three owning binaries and unique identity/filter sets before execution.
4. Row82 retains the exact inherited torus receipt: `ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. Actual TB248 row82 raw SHA-256 `eeb3f382fd285ab4f8c938b63b31fdecfefe2e01b6b6cfde3503fccdac40643b` and normalized SHA-256 `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`. Do not reuse TB247's different raw timing hash as TB248 authority.
5. Execute each exact filter in a fresh process. Observe one selected RUN/OK/PASSED, process/resource exit zero and the matching test identity for every row. Rows 1–86 must match actual prior normalized bytes. Rows 87–105 are **unpredicted logs**, judged by exact executed assertions; do not fabricate a baseline log hash.
6. New negative tests require the sole complete finding `A5 / SourceIncidenceMismatch / a5:wedge-region-owner` with the exact mutated cell/occurrence and empty relation/quotient locus. The fifth test preserves a valid first binding and appends a foreign owner later, defeating a first-binding-only predicate. The permutation positive proves owner/wedge/support signature invariance only.
7. Preserve pre/post immutable inventories, raw/resource logs, result ledger, prediction bytes, execution-boundary flags and all failures. Execute/report the complete planned slice; no source/test/harness correction inside TB. A RED, changed inherited diagnostic or mismatch returns to Review without a semantic rerun. Do not add a new arbitrary runtime cutoff.
8. No registration, activation, full-gate claim, CP3/M7/D0/production promotion, timing attribution or claim that charts, equivalences, A7 projections or PhaseFront identities are repaired. Those owners remain open.

Expected successor after build is `M6-CP3-TB-EXEC-249`, then `M6-CP3-TB-REV-249`; no later implementation begins before that adjudication.
