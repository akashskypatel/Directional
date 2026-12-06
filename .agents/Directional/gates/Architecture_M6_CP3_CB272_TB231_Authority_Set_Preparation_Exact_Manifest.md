# M6-CP3-CB-272 / TB-EXEC-231: authority set preparation, exact manifest (2026-12-06 UTC)

Base `527409af1` (content equal to `ad6dbff22` plus STATUS). The validator prepares the vertex chart authority pass once per validation and reuses it across all of that validation's face and edge checks. Two witness tests are added.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB272_P13_Authority_Set_Preparation_Exact.diff` | `4f7afb37f8c9e582697385120dce7c3b9b76d2261cf8c85b8c8477041fb3554b` | 34548 |
| Slice TSV `gates/Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Slice_Case_Manifest.tsv` | `11cc26821fb76b6d78aac3efcf470312c72d76a6607a754d1a2590ba61a60cb1` | 1405 |

The TSV's header and rows 1–4 are byte-equal to the TB230 TSV (`43be2577…69b8`).

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/validation/SourceAuthoritativeMeshValidator.h` | `a4bd83c8caeeddade648c4a00d90e5208557dac0` | `aaea7724702381f75e39ab7345c0cfcc9d1f7868` | `1250c3a651c35bea36e51bfe79f1ecf14bbf15c8f76af5888bc079bfee644d39` | `59547a3d35b5326b45987c72d208e8b2881be4743817162eb83052df3a794a74` | 21048 → 23761 | +55/−0 |
| `src/validation/SourceAuthoritativeMeshValidator.cpp` | `80aa874129dd94845517322db182e2a91ca67262` | `f36e91697e8a6911213640fa947ef46bb27b3ca5` | `108791e15b4c06808f79bd2a3674d32f0166867a2dd395b00c714706e744da47` | `1265112dd70f84a58372de9926863263d12aab593ad1457f07d865ed2c3fa44f` | 56811 → 57969 | +221/−194 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `a547dcab1fa896435512ea94cdbc513279e66206` | `d81e4632893dce27f974f60334462645f3bd873e` | `fb886e2f75535c0c3087bc3fe9a559ff0d580ea29a2fb4d9da34a3ca1b72a141` | `1db62909d8311452cad8cd98b91944269828632c25ac1c979b0960eda2a36158` | 540489 → 549045 | +169/−0 |

No other path changes. The diff applies to the base. Added lines are at most 100 columns, and no plan IDs appear in code. Most of the `.cpp` −194 lines are the authority loop moving out of the else-branch: it is re-indented 2 columns, with no token change apart from the renames listed in the DEFN §B.

**Syntax check.** clang `-fsyntax-only` (GMP, `-include iterator`) on `SourceAuthoritativeMeshValidator.cpp`, `SurfaceMeshOptimizer.cpp` (a caller of the per-call overload) and the patched test file: 0 errors. This is a sanity check only, not compile evidence.

## Template derivation (recomputed from source)

- **Source.** TB-EXEC-230 result 15969494940. It was downloaded fresh, and its ZIP SHA-256 is `7d5de5bfabfff0232f5dcca1162823c083770f680f1a519c3d2b8a847807da5a`, equal to the TB230 record. The template is `raw/3.log`: raw `fc0589b4c1e9e5b97c23649110560754125dd9ff677f2da19ba20c184b098a37`, normalized `1a4b6024…3e65`, 346 lines.
- **Script.** Identity and suite substitution, then the harness normalizer. Script SHA-256: `27bf68a44c83ee0f1414e10d24bace17131b1e7248c490b03bdb05309d8c9d6f`.
- **Controls.** From row 3 the script reproduces TB230's observed rows 1 (`4ca8b531…cc8e`) and 4 (`f48ea13f…323e`).
- **Silence premise.** The new tests print nothing on PASS, and they reuse the helpers of TB230 row 3.

## Slice rows

| Row | Test | Relation | Predicted normalized SHA-256 |
|---|---|---|---|
| 1 | `RegionQuadMeshChain.SphereChainVertexChartSetsPassTheOwnerCheck` | TB230 row 1 (guard) | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` |
| 2 | `RegionQuadMeshChain.SphereChainVertexChartSetWithANonIncidentChartIsRefused` | TB230 row 2 (guard) | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` |
| 3 | `RegionQuadMeshChain.SphereChainChartAuthorityPassVisitsEveryVertexRecordPerQuad` | TB230 row 3 (guard; the per-call overload keeps its counts) | `1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65` |
| 4 | `RegionQuadMeshChain.SphereChainOwnerCheckBuildsOneChartGraphPerVertex` | TB230 row 4 (guard) | `f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e` |
| 5 | `RegionQuadMeshChain.SphereChainPreparedChartAuthorityResolvesEveryQuadAsThePerCallPass` | new; template | `ecca27ff3e13df4c9541e62b9e13e4bb4eb48fb0054e0b23bf234cd8181ca42a` |
| 6 | `RegionQuadMeshChain.SphereChainPreparedChartAuthorityRefusesAsThePerCallPass` | new; template | `0fb8b1ade6b55a4515e1519e990635f71e4076c502039c22e7e06f07fce246f2` |

**Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** The next full gate goes from the projected 1243 to 1245 (two new filters), with no registration in this turn.
