# M6-CP3 DEFN — supplied source-grid authority binding (2026-12-08)

## Decision

The review freezes one corrective slice: validate a supplied `SourceTopologyRegions` at entry to `recover_unique_field_aligned_source_quads`. This closes a source-ownership boundary gap independently of the outstanding AX-2 identity/hash and degraded-producer work.

Approved implementation successor: `M6-CP3-CB-289-P13-SOURCE-GRID-AUTHORITY-BINDING`.

Inspection authority is `54baff766121dbbdb98f19b4f3b3ad6945e06d52`. Verified snapshot `7cfd0e8dc0f0bc0cdbd5e247f9946340cd4bbd5e` has byte-identical copies of all three patch input files. The root review establishes source equivalence beyond these files.

## Defect and owner

The producer entry at `src/pipeline/RemeshPipeline.cpp:11177-11188` checks source/field shapes only. Later source-point publication at 11755-11764 copies component and sheet from supplied authority by source row, with no exact source binding check. Matching dimensions do not establish that those rows describe the same source faces.

`SourceTopologyRegions::matches_source_faces` already owns the exact row-to-topology predicate and referenced-ID bounds check (`include/directional/geometry/SourceTopologyRegions.h:158-214`). Its documented contract explicitly excludes face count as sufficient authority. This corrective calls that existing owner once, before candidate construction. It neither derives fresh authority nor alters source topology.

## Exact behavior

1. Existing malformed source/field input continues to fail first with `InvalidSourceGridInput`.
2. If `sourceAuthority` is non-null, call `matches_source_faces(mesh.F, static_cast<std::size_t>(mesh.V.rows()))` exactly once.
3. A false result returns immediately with `success=false`, `failure=SourceGridRecoverySourceAuthorityMismatch`, no candidates and no mesh, provenance or lineage products.
4. A matching supplied authority follows the existing producer unchanged.
5. The existing null branch remains unchanged. This slice neither strengthens nor certifies its contract.

The API remains unchanged. The header gains only a comment describing the supplied-authority check and the unchanged null path.

## Exact diff and manifest

Apply only `Architecture_M6_CP3_CB289_P13_Source_Grid_Authority_Binding_Exact.diff`, SHA-256 `556915db98f548e211b6b9ba85b90d7cfb683f958354b9807ab0473faeff2aef`.

The accompanying `gates/Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Exact_Manifest.md` records exact before/after Git blobs and the focused selector. Changed files: `src/pipeline/RemeshPipeline.cpp`, `include/directional/pipeline/RemeshPipeline.h`, `tests/SourceGridRecoveryAuthorityTests.cpp`.

The patch passed isolated `git apply --check` and application on exact source bytes. These are static patch checks; no compilation, product runtime or mutation execution occurred during definition/review.

## Real witness and falsifiers

New test: `MilestoneGP26.SourceGridRecoveryRejectsForeignRowBoundAuthority`, owned by `directional_surface_cell_producer_tests`.

Use the committed `plane__surface_cells` source mesh and field. First require a successful nonempty recovery with authority built from that exact mesh. Keep mesh, field and excluded-edge inputs fixed. Build the negative authority after exchanging the first and last face rows; its face count is unchanged, but its row-to-topology bindings no longer match the mesh. Explicitly establish that premise before invoking recovery.

The negative call must report the named mismatch, exactly one binding check, zero candidate/matched counts, and empty output vertices, positions, provenance, vertex lineage, quads and quad lineage. The positive control prevents an always-refusing producer from satisfying the test.

Static mutant prediction: deleting the guard or replacing it with a face-count-only comparison lets this same-count foreign authority reach the original recovery computation. Both authority constructions use the same default component/sheet labels, so the pre-change code consumes equivalent scalar labels, ignores the topology-binding difference and follows the positive construction path. The new test would then fail its refusal and no-output assertions. Reversing the predicate fails the positive control. This is source-derived inference, not an executed mutant result.

## Focused runtime authority

Freeze 86 rows: preserve the exact TB247 header and 82 rows byte-for-byte (file SHA-256 `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0`), then append in order:

| Row | Binary | Exact filter |
|---|---|---|
| 83 | directional_surface_cell_producer_tests | MilestoneGP26.SourceGridRecoveryRejectsForeignRowBoundAuthority |
| 84 | directional_surface_cell_producer_tests | MilestoneGP26.RecoveryPreservesComponentAndSheetProvenance |
| 85 | directional_surface_cell_producer_tests | MilestoneGP26.SourceCellRecoveryFailsClosedForIncompleteField |
| 86 | directional_surface_cell_producer_tests | MilestoneGP26.UniqueFieldAlignedRecoveryAcceptsEveryPrescribedFieldFixture |

The exact TSV is `gates/Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Slice_Case_Manifest.tsv`, SHA-256 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521`; its first 18788 bytes are the immutable TB247 file. Row 83 has no predicted normalized-log digest. Rows 84–86 remain existing tests and pin matching-source provenance, invalid-input behavior, and all eight prescribed-field matching-authority recovery fixtures. No registration or full-gate acceptance is inferred from this focused slice.

## Caller census

A complete `rg` search of the verified snapshot found one production invocation at `RemeshPipeline.cpp:14436`, passing `retainedSourceAuthority`; seven calls in `SourceGridRecoveryAuthorityTests.cpp`; and seven in `tests/MilestoneGP26Tests.cpp`. All inspected test calls construct authority for the test mesh and pass its address. No null invocation was found. The historical file is owned only by `directional_surface_cell_historical_tests`, behind `DIRECTIONAL_BUILD_HISTORICAL_TESTS`, which defaults OFF (`cmake/DirectionalTests.cmake:6-9,562-581`). The historical target need not be newly enabled for this slice.

## Narrow turn sequence

1. `M6-CP3-CB-289-P13-SOURCE-GRID-AUTHORITY-BINDING`: apply the exact three-file diff and compile/package `directional_compiled_api_tests`, `directional_surface_cell_completion_tests`, and `directional_surface_cell_producer_tests` through the established GMP/GMPXX CI path. No product runtime; no semantic changes beyond this diff. Stop if source blobs differ or compilation fails.
2. `M6-CP3-TB-EXEC-248`: run the frozen 86-row slice against that immutable package. No rebuild, repair, new discovery or selector edits. Publish the positive and negative results exactly, including any RED.
3. `M6-CP3-TB-REV-248`: independently review exact source/package identity, raw refusal/positive evidence, no partial products, one binding check, invalid-input precedence and preserved 82-row prefix. Discharge only supplied-source binding if proved. AX-2 identity/hash authority remains open.
4. Return to the separately bounded PhaseFront identity-publication definition, with retained typed authority and representation-order falsifiers; do not combine it with source-grid construction or degradation architecture.
5. Continue the separately owned source-grid/degraded-producer definition and the existing HF-2/ISO-2 and later sequence under fresh frozen authority. This guard does not satisfy those contracts.

## STOP and exclusions

No identity schema or cache publication, cycle-hash implementation, geometry modification, projection change, aggregation rewrite, null-policy change, source-grid activation, new disposition claim, accepted-green registration, checkpoint or production promotion. If these become prerequisites, retain this turn's narrow boundary and return the unresolved ownership decision to review.

## Runtime evidence rules

Rows 1–82 must execute in fresh processes and preserve their TB247 raw logs after timing-only normalization, including the observed row82 receipt. Rows 83–86 have typed assertions but no predeclared byte-log hash. The whole frozen 86-row slice runs uninterrupted; no zero-selection pass, fixture edits, discovery generation, build, relink, permission repair, or package alteration. Extract executable payloads with mode-preserving unzip/tar. This complete focused slice does not replace the strict 1127-row gate, register tests, or authorize a production switch. A changed refusal, inherited-log mismatch or new RED returns to Review.
