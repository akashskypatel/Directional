# M6-CP3-CB-279 / TB-EXEC-238: quad lineage gate invariants, exact manifest (2026-12-07 UTC)

Base `cb8d69bdd`. Both completed-output lineage gates (`validate_completed_output_lineage`, `validate_pure_quad_output_lineage`) gain three record-level checks, each with one typed failure. They run after the existing vertex, quad-count and paired checks, and only when those pass:
1. `OutputQuadLineageRowMismatch`: every record's `outputQuad` equals its row.
2. `QuadLineageRegionBackendMismatch`: region is `>= 0` on `CertifiedRegionAssembly` records and `-1` on all others.
3. `DuplicateCertifiedRegionQuadLineage`: no two `CertifiedRegionAssembly` records share `(region, operationLocalQuad)`.

Five witnesses are added. Two accepted pipeline rows (27–28) are carried as runtime guards of the product gate caller. `PureQuadFaceLineage::valid()`, the enum, both digests, every writer, `sourcePatch` and `RemeshPipeline.cpp` are unchanged.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB279_P13_Quad_Lineage_Gate_Invariants_Exact.diff` | `7c8d8e89a58e70aaadd1ce672145d85c6dbc0ebd7bc4a6b047427106e64a80ff` | 10288 |
| Slice TSV `gates/Architecture_M6_CP3_CB279_TB238_Quad_Lineage_Gate_Invariants_Slice_Case_Manifest.tsv` | `8b5b89072277a0992426e7f3f7895dc4f4525791017d4d45bbc8786fc0a3291b` | 6595 |

The TSV header and rows 1–18 are byte-equal to the TB237 TSV (`ecab2f82…39ef`), checked with `cmp`. Rows 19–28 are appended. Rows 1–26 are byte-equal to the first freeze of this TSV (`b363604c…eda1`, commit `e84f354b1`); rows 27–28 were added by the amendment.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/PureQuadCompletion.h` | `f8280ad51fc68bc6e44355ffa2bc7fb0d34718eb` | `1c07b56f6f7ede8e93e3288f07b051102e1646e7` | `f89caec41e3131219c392acf6cf6ab7ed72621138346b782f5b9c638352ddcce` | `5394cb525f8be190cdae39f7c94d4a4b3f79327e64d81f0d6fc1fdf438d077b1` | 34058 → 34669 | +10/−2 |
| `src/geometry/PureQuadCompletion.cpp` | `cfbd3653f383029d5dc5a861c1a3a35a98647b36` | `deb653aff4c480679bfcf1ec3a2049369d03dbca` | `4d4c29eb376146e6887729065f3fe8fb2c0f11755e82072299b1e28a0ce3761d` | `104c55a74072a71032c1746b5f99a99165ea120f4729fa367e327a753701aa1b` | 182271 → 183876 | +38/−1 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `ef5559e4387542456ea8a8c1720005070c934e61` | `dead214bcfcad2bf994852c950efaf34b553622b` | `b70367106a109334fa6d92a0995664e5f5a20f51dcc4930de587655ca74c02f0` | `366ad910bea1f41b1302328e5dd5166ccfa80bf11ef32896301ed2f642a09d34` | 574111 → 577712 | +89/−0 |

- The header and test pre blobs equal the CB-278 post blobs.
- `git apply --check` passes on the base. Applying the diff in a scratch worktree reproduced all three post blobs.
- No other path changes. The three deleted lines are the old header comment tail and the pure-quad gate's one-line body, which is rewritten in its existing one-line style.
- Added code lines are at most 100 columns, except that rewritten one-line body, which was already longer. There are no plan IDs in the code.

**Syntax check.** clang `-fsyntax-only` (`-DUSE_GMP_ENABLED`, `-include iterator`, `/opt/homebrew/include`) on the patched `PureQuadCompletion.cpp`, `SurfaceCellTracingDisplayTests.cpp` and the unchanged `PureQuadCompletionPhase18Tests.cpp` against the patched header: 0 errors. The only warnings come from existing headers (GMP literal operators, `PCFaceTangentBundle.h` override), not from the changed lines. This is a sanity check only.

**Targets.** Each target is required by the rows it runs:

| Target | Rows | Why |
|---|---|---|
| `directional_compiled_api_tests` | 1–17, 19–23 | |
| `directional_surface_cell_producer_tests` | 18, 27–28 | inherited |
| `directional_surface_cell_completion_tests` | 24–26 | existing `validate_pure_quad_output_lineage` rows |

## Template derivation

- **Sources.** TB-EXEC-227 result `15946492790`, downloaded fresh. Its ZIP SHA-256 `322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf` matches the TB227 and TB237 records. Silent template: `raw/1.log` (`RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift`).
- **Script.** SHA-256 `dac283ac5e782387b83552f8ddeffc70526007857589be8d1c3608fd56d8b819`, the same script as CB-275 through CB-278.
- **Controls.** The same template reproduces TB237's observed rows 15 (`a898c690…d9ca`, compiled API) and 18 (`12b109ab…6722`, producer binary). Row 18 confirms gtest framing is the same across binaries.
- **Silence premise.**
  - The new tests and the Phase 18 rows call only `PureQuadCompletion.cpp` (row 26 also calls `complete_pure_quad_patch`). That file has no `std::cout`, `std::clog`, `std::cerr` or `printf`, and includes only its own header and `SourceChartTransitions.h`.
  - Print sites under `src/` are in `FaceCurvature`, `EmbeddedGraphTopology`, `GlobalTopologyPlan`, `RegularizedProxyMesh`, `SurfaceCellTracing`, `RemeshPipeline` and `FieldTransportAtlas`. None of these rows uses them.

## Slice rows

Rows 1–18 keep TB237's observed normalized hashes:
- Rows 12 and 14 have no quad lineage. They still fail at `MissingOutputVertexLineage` and `MissingOutputQuadLineage` respectively, before the new checks.
- Row 13's control records `{q, 0, Pattern, q}` meet all three checks, so the gate still accepts with an empty failure.
- Rows 15–18 do not call the gates.

| Row | Test | Binary | Predicted normalized SHA-256 |
|---|---|---|---|
| 19 | `AssembledQuadMeshProvenance.LineageGatesAcceptRowAlignedRegionQuadRecords` | compiled API | `3cd5d68f1ea24760f1881fe011bfa9cf045fcfa64472b341bef644c0769da862` |
| 20 | `AssembledQuadMeshProvenance.LineageGatesRejectAPermutedOutputQuad` | compiled API | `53e2f04321bef5a338ec159b27cd7cd025485e1f02e269fb4723d4e6dc0990fb` |
| 21 | `AssembledQuadMeshProvenance.LineageGatesRejectADuplicateRegionQuad` | compiled API | `498ce348423be33c20e5fa0be33f2368c4c60889552b5784a795c0878f60fe5a` |
| 22 | `AssembledQuadMeshProvenance.LineageGatesRejectRegionAssemblyWithoutARegion` | compiled API | `9a52bb67fa8afaf57e07016a67786f02965b8dee67b09f3f8a8d76aed0cd0ee0` |
| 23 | `AssembledQuadMeshProvenance.LineageGatesRejectARegionOnAnotherBackend` | compiled API | `db6535a857d2d2dc2e435ca16e38086c00c7317e0e23fc75ad01c85f95c55120` |
| 24 | `PureQuadCompletionPhase18.P18RejectsPairedSourceTriangleBoundaryProofFixture` | completion | `0cb07754cca0dc008f6b2e5837295ec457ecc03d01bff22ab62dcce5e6fb5170` |
| 25 | `PureQuadCompletionPhase18.P18PairedBoundaryDetectionIsDiagnosticUnlessExplicitlyRejected` | completion | `f6682b389bd6d4ba030fa1aea83e5a4c5a171e6f2a1f9bfd597b70f65ac65ac9` |
| 26 | `PureQuadCompletionPhase18.P18FailsClosedWhenQuadLineageIsMissing` | completion | `ff71b00882caea7a91a9e0977195d048eaa41a052667e99b7f3bfec655e8c5ce` |

| 27 | `SurfaceCellsPhase10.ExactCommittedPlaneUsesAuthoritativeProductionProducerBoundary` | producer | `cf1c7f5641da7a378411d483d9a736cd18d175e0c065dee099045e793264bf2b` |
| 28 | `SurfaceCellAuthorityContractCutover.DisconnectedAggregationPublishesGlobalOwnerAndRebuildsIdentityCaches` | producer | `3697a6b813c8b1dd14e22498fd3266d646f757f0a73e0d782896a3f30e516736` |

- **Rows 27–28** are accepted TB221 full-gate rows (TSV `080bc2f4…6386`, rows 280 and 169, identities `selector:238` and `selector:127`). Their predictions are the normalized hashes of their own TB221 logs:
  - Source: TB221 result `15834833236`, ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`, downloaded fresh and matching the TB221 report. Raw `raw/280.log` `37d4b507…db6d` and `raw/169.log` `d561f36f…e7ca` equal the TB221 ledger.
  - Both logs are silent (12 lines). TB221 wall time was 1.14 s and 0.96 s.
  - Cross-check: `raw/280.log` with its identity replaced by row 19's gives row 19's prediction (`3cd5d68f…`). The TB221 and TB227 framings are therefore identical.
  - Risk: product changes between TB221 and this base (CB-263 to CB-278) are not re-observed on these rows. `tests/SurfaceCellsPhase10Tests.cpp` has no commit since 2026-12-04. A FAIL is a STOP (see the DEFN). A PASS with a different hash means the rows were not silent; it is reported with the raw log.
- **Rows 24–26** are existing tests with no slice log yet. Their predictions rest on the silence premise and on the completion binary sharing the gtest framing that row 18 confirmed for a second binary. A PASS with a different hash on rows 24–26 alone is a premise miss, not product evidence; it is reported with the raw log.
- **Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.
- **Membership.**
  - `directional_compiled_api_tests` is projected to go from 1256 to 1261.
  - The completion and producer binaries gain no tests. Rows 24–28 are existing tests.
  - Nothing is registered in this turn.
