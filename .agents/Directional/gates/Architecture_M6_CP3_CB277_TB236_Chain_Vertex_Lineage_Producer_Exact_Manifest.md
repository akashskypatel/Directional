# M6-CP3-CB-277 / TB-EXEC-236: chain vertex lineage producer, exact manifest (2026-12-06 UTC)

Base `43b499361` (content equal to `36b6eac87` plus STATUS). The slice wires the existing source provenance writer into the chain's Mesh stage, retargets row 12's subject to the pre-writer mesh (coordinator ruling, option 1), and adds one product-path witness.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB277_P13_Chain_Vertex_Lineage_Producer_Exact.diff` | `bc9e87887ceb0619615b68c516a0d5d3db441c56a0ec196e3190173278302b85` | 9053 |
| Slice TSV `gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Slice_Case_Manifest.tsv` | `9ddbf81fcd156d855ce45910a15db7282ad151b205c187480385443e1f46182a` | 3289 |

The TSV's header and rows 1–13 are byte-equal to the TB235 TSV (`b0bfca1e…5ff9`). Row 14 is appended.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/RegionQuadMeshChain.h` | `f67684898740baa9383b61f25abd69d14facffac` | `7d73a98ba2c427f1253776b1cc56b461e2997395` | `228268e6ea9a876b6974dbb4a40e0736531805e0dbad76a788f94fbaaeacbdc6` | `448a6dc51f37db7b07090076d0c3f72d2d830af57ba3cbc8d6cfe1cba6b38b19` | 5967 → 6177 | +4/−1 |
| `src/geometry/RegionQuadMeshChain.cpp` | `3afc6b30133d6ad660174af6240e5e2e3d44cc66` | `5ad8edfeb69fa681d7d989b603698ee9590e760b` | `305e5641a1c2a071a1e2904b44fdcf6d298d91364408fc997d54518443fdf01d` | `669ffa67e196f24bb6d85576bccd9e095a6ea272f9c3f9abdb0f46b14609bde5` | 10782 → 11185 | +6/−1 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `3c367a63da49c375cef61dbe2a53cbbe067f254c` | `041d18e689f314ddf8821b1e8fb453d882b6e952` | `a2c0ef9902af1c1ea0c253974e7e226d99b96918feeeb7b4ee3f8ed4ff9710f3` | `96d10e98a342927f049afc50dc72c2ed820e8a7be7dd2f59f8ef4f0fb1bdba48` | 565336 → 569923 | +95/−8 |

The test pre blob equals the CB-276 post blob. No other path changes; `git apply --check` passes on the base. Added lines are at most 100 columns; no plan IDs in code. No RemeshPipeline change.

**Syntax check.** clang `-fsyntax-only` (GMP, `-include iterator`) on `RegionQuadMeshChain.cpp` and the test file after applying: 0 errors. Sanity check only.

## Template derivation

- **Source.** TB-EXEC-235 result 16012560252, downloaded fresh; ZIP SHA-256 `454dbc47eae6712e4927826373cb7ecd0ed5da55aed9a8a556c39b344a718d43`, equal to the TB235 record. Template `raw/13.log` (suite `AssembledQuadMeshProvenance`).
- **Script** SHA-256 `dac283ac5e782387b83552f8ddeffc70526007857589be8d1c3608fd56d8b819` (same method as CB-275/276).
- **Controls.** From row 13 the script reproduces TB235's observed rows 12 (same suite; `3795e61b…664d`, also recomputed directly from `raw/12.log`), 4 and 11 (`f48ea13f…323e`, `b8d37865…ec1f`).
- **Row 12 stays identical.** Its name, assertions and output are unchanged; only its subject mesh changes, and nothing it calls prints. Predicted = observed `3795e61b…664d`.
- **Silence premise.** `RegionQuadMeshChain.cpp`, `AssembledQuadMeshGeometry.cpp` and `PureQuadCompletion.cpp` contain no `std::cout`, `std::cerr` or `printf`; the chain header states nothing is printed. On PASS the new test prints nothing.

## Slice rows

Rows 1–13: TB235 observed normalized hashes, unchanged.

| Row | Test | Relation | Predicted normalized SHA-256 |
|---|---|---|---|
| 14 | `AssembledQuadMeshProvenance.SphereChainProductMeshCarriesReferenceVertexLineage` | new; template (same suite) | `845ce34d4ba2845f6ee01d7c663e3470ce7ee8e3410ef2c616d497687edaa4d6` |

**Time.** No wall-clock prediction. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** Projected 1252 → 1253, with no registration in this turn.
