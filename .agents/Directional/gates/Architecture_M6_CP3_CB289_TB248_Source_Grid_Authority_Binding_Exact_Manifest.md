# CB289 / TB248 supplied source-grid authority binding exact manifest

Frozen inspection source: `54baff766121dbbdb98f19b4f3b3ad6945e06d52`.

Exact diff: `Architecture_M6_CP3_CB289_P13_Source_Grid_Authority_Binding_Exact.diff`.
Diff SHA-256: `556915db98f548e211b6b9ba85b90d7cfb683f958354b9807ab0473faeff2aef`.

## File identities

| File | Before Git blob | After Git blob |
|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `649343f5fd19ebeb7481b9ee4dff534e5b8e6617` | `e95fe04455f4a8979d71dadd76d6481bb6ce4e55` |
| `include/directional/pipeline/RemeshPipeline.h` | `3f6750d6acec5a5b5d834cd0dcb0a220a9f0184c` | `ae207321e45ffb32ed346c0fac3a29bc690285fb` |
| `tests/SourceGridRecoveryAuthorityTests.cpp` | `70d43ef873848a878987b69549b9cf0a835ee571` | `258d3f1eddf6cf4bbdcf548cf94f94087cbcfd62` |

All three before Git blobs match the frozen repository tree. Exact isolated `git apply --check` and application succeeded; no product runtime or compilation was performed.

## Focused runtime slice

86 rows: preserve the exact TB247 header and first 82 rows, then append:

| Row | Binary | Exact filter |
|---|---|---|
| 83 | `directional_surface_cell_producer_tests` | `MilestoneGP26.SourceGridRecoveryRejectsForeignRowBoundAuthority` |
| 84 | `directional_surface_cell_producer_tests` | `MilestoneGP26.RecoveryPreservesComponentAndSheetProvenance` |
| 85 | `directional_surface_cell_producer_tests` | `MilestoneGP26.SourceCellRecoveryFailsClosedForIncompleteField` |
| 86 | `directional_surface_cell_producer_tests` | `MilestoneGP26.UniqueFieldAlignedRecoveryAcceptsEveryPrescribedFieldFixture` |

Inherited 82-row file SHA-256: `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0`.

Exact TSV: `Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Slice_Case_Manifest.tsv`, SHA-256 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521`. The first 18788 bytes equal the entire TB247 file. No inherited row is rewritten and no new selector is registered.

## Compile/package boundary

Compile the same three target families needed by the accepted slice: `directional_compiled_api_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_producer_tests`.

The code/build turn runs no product tests. The subsequent test turn runs the immutable package under the exact 86-row selector; the new row has no predeclared normalized-log hash. Rows 84–86 are existing tests newly selected as direct matched-source, invalid-input precedence, and all-eight-fixture compatibility controls. Row 86 checks that the new ingress strictness preserves every existing prescribed-field matching-authority case in a separate test process; it introduces no new fixture.

## Guard and falsifier

Guard only a non-null supplied `SourceTopologyRegions`. Require `matches_source_faces(mesh.F, mesh.V.rows())` once after the existing `InvalidSourceGridInput` check, before candidate construction. Keep null behavior unchanged. On mismatch, return `SourceGridRecoverySourceAuthorityMismatch` with no candidates or output.

The new committed-plane witness first proves matched-authority production. It then supplies a same-count authority built after swapping source face rows while keeping source geometry/field unchanged. It requires mismatch refusal, one binding check, and no partial payload. Deleting the guard or substituting a count-only check is predicted to allow the negative call to follow the same successful construction path as the positive control, causing the new test to fail. This is static reasoning only; no mutation run has been executed.

## Exclusions

No new identity schema, identity publication, cycle-hash changes, aggregator rewrite, projection changes, geometry changes, source-grid activation, degradation/disposition claim, or promotion.

## Caller census

The verified source snapshot contains one production invocation at RemeshPipeline.cpp:14436, seven default test invocations in SourceGridRecoveryAuthorityTests.cpp, and seven historical test invocations in MilestoneGP26Tests.cpp. All test invocations pass constructed source authority; no null invocation was found. MilestoneGP26Tests.cpp is built only under DIRECTIONAL_BUILD_HISTORICAL_TESTS (default OFF). The three exact patch input files match the verified snapshot byte-for-byte.

## Runtime evidence rules

Rows 1–82 must execute in fresh processes and preserve their TB247 raw logs after timing-only normalization, including the observed row82 receipt. Rows 83–86 have typed assertions but no predeclared byte-log hash. The whole frozen 86-row slice runs uninterrupted; no zero-selection pass, fixture edits, discovery generation, build, relink, permission repair, or package alteration. Extract executable payloads with mode-preserving unzip/tar. This complete focused slice does not replace the strict 1127-row gate, register tests, or authorize a production switch. A changed refusal, inherited-log mismatch or new RED returns to Review.
