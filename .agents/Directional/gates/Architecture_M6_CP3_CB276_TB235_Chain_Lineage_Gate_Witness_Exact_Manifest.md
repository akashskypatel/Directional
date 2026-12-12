# M6-CP3-CB-276 / TB-EXEC-235: chain lineage gate witness, exact manifest (2026-12-06 UTC)

Base `f8c3232f5` (content equal to `0648ab244` plus STATUS). The slice extracts the pipeline's inline completed-output lineage gate into a named helper that the pipeline calls, and adds two tests.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB276_P13_Chain_Lineage_Gate_Witness_Exact.diff` | `a7f04e8656058b1cf54093d7404ecc8733135e4cf63465bbebcc8f67cb4fcad7` | 11243 |
| Slice TSV `gates/Architecture_M6_CP3_CB276_TB235_Chain_Lineage_Gate_Witness_Slice_Case_Manifest.tsv` | `b0bfca1eb9f51ae5df3bf058b12b9d15c4ab572ed9a854091ffe8dd2acba5ff9` | 3047 |

The TSV's header and rows 1–11 are byte-equal to the TB234 TSV (`b77bc5bc…9805`). Rows 12–13 are appended.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/PureQuadCompletion.h` | `ffcb099cb8025ab2ae29c9b28a91f90e5de4157b` | `8c90ed887ec4aa4b9771f45c15642a1f4962cfc8` | `02d7d05b5b89ec0f3a718e48bc7e290167ca9c36d35d604e90f896911ecb8451` | `30ee196d64d1f0c19e1778d365f93eebd7834dd956d3badc5f0dc6348db68c62` | 32917 → 33560 | +11/−0 |
| `src/geometry/PureQuadCompletion.cpp` | `358817e8c4d8aba7c0fe3dd0f2f9c063313be1fb` | `cfbd3653f383029d5dc5a861c1a3a35a98647b36` | `1dfb00b350913d777a3ab44649f4e589bd09c7665861ab215479a94e808300db` | `4d4c29eb376146e6887729065f3fe8fb2c0f11755e82072299b1e28a0ce3761d` | 180555 → 182271 | +33/−0 |
| `src/pipeline/RemeshPipeline.cpp` | `7097063d20374b513b3b3672e86f0d1e881604f6` | `0da27831f9c84f4ff63d4a35d3f6ba51d3293389` | `5da1fcc98dcb08b21279a3ba59ccd81861bc1f2fc3f2d2bf2ba3acd2c979dd03` | `e78a2269136a191280dd89558b453a5b1e3ffc56ea498f77b62223f4da43e183` | 936386 → 935161 | +5/−27 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `d70e037023966ca6f0e9758710fce92d2c29d338` | `3c367a63da49c375cef61dbe2a53cbbe067f254c` | `25283ef8fff5af950863c6b035fa9cf2cdf97562cf6b9e9eef4b9a8684dbe1bb` | `a2c0ef9902af1c1ea0c253974e7e226d99b96918feeeb7b4ee3f8ed4ff9710f3` | 561727 → 565336 | +69/−0 |

No other path changes; `git apply --check` passes on the base. Added lines are at most 100 columns; no plan IDs in code.

**Syntax check.** clang `-fsyntax-only` (GMP, `-include iterator`) on the three .cpp files after applying: 0 errors. Sanity check only.

## Accepted rows affected by the extraction

None expected. The helper body is the removed pipeline block with the same expressions in the same order (two size-and-`valid()` conditions with short-circuit `all_of`, the paired-boundary call on the same mesh and faces, `valid` as their conjunction, the same three reasons in the same `if/else if` order). The pipeline passes the same objects (`completedVertexLineage`, `completedVertices.rows()`, `completedQuadLineage`, `completedQuads.rows()`, `aggregateLineageMesh`, `meshWhole.F`). The local becomes `const`; its only later reads are `:14730` (`lineageValidation.valid`) and `:14792` (`.failure`) post-image, plus the snapshot copy at `:14482`. So every TB220/CP2 row that observes `outputLineageValidation`, the completion gate or its failure text sees identical values. This is a static argument; TB-EXEC-235 runs only the slice.

## Template derivation

- **Source.** TB-EXEC-234 result 16004502812, downloaded fresh; ZIP SHA-256 `fbda25a0ec39ab0dd30811f1ca0f78e9ddaa7c630771574ae18bce62117deefe`, equal to the TB234 record. Template `raw/11.log`.
- **Script** SHA-256 `dac283ac5e782387b83552f8ddeffc70526007857589be8d1c3608fd56d8b819` (same method as CB-275).
- **Controls.** From row 11 the script reproduces TB234 rows 4, 8 and 9 (`f48ea13f…323e`, `a373cf85…4500`, `4375977e…446b`).
- **Cross-suite caveat.** Rows 12–13 are in suite `AssembledQuadMeshProvenance`; the script substitutes the suite on the filter, RUN/OK and "1 test from" lines. No retained log of this suite was used as a control, so a suite-specific line difference would show as a mismatch, not a failure.
- **Silence premise.** The new tests use `sphere_chain_products`, `prescribed_sphere_run` (already in rows 1–11), `assembled_mesh_source_provenance` and the helper. `AssembledQuadMeshGeometry.cpp` and `PureQuadCompletion.cpp` contain no `std::cout`, `std::cerr` or `printf`.

## Slice rows

Rows 1–11: TB234 observed normalized hashes, unchanged (see the CB-275 manifest).

| Row | Test | Relation | Predicted normalized SHA-256 |
|---|---|---|---|
| 12 | `AssembledQuadMeshProvenance.SphereChainMeshFailsTheCompletedOutputLineageGate` | new; template (cross-suite) | `3795e61b907c2d9c3c66dfd8570bcfe5407c52f143cd784f5e52b69fa728664d` |
| 13 | `AssembledQuadMeshProvenance.SphereChainLineageGateReadsVertexThenQuadLineage` | new; template (cross-suite) | `76ac26e1cfee6042e5acf1f430c75470a37a0d89ebb7772b307b9332e0e44905` |

**Time.** No wall-clock prediction. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** Projected 1250 → 1252, with no registration in this turn.
