# M6-CP3-CB-274 / TB-EXEC-233: validator chart authority once per call, exact manifest (2026-12-06 UTC)

Base `27030c8d0` (content equal to `d56cb7267` plus STATUS). This is a test-only slice: it adds one test.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB274_P13_Validator_Chart_Authority_Once_Per_Call_Exact.diff` | `80c62d329a1c29bd36b5f193856fcd0a9632113b20ef8209a705135672285fc7` | 2879 |
| Slice TSV `gates/Architecture_M6_CP3_CB274_TB233_Validator_Chart_Authority_Once_Per_Call_Slice_Case_Manifest.tsv` | `b37d8bd1e50cbd25d041d2712b912a225c2effef83303311aea09df8cfc156fa` | 1871 |

The TSV's header and rows 1–7 are byte-equal to the TB232 TSV (`357bc4e1…5160`).

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `568ec82d26a0af1a7016644556be2a9080803099` | `601489479e9c2005f94061376107ed8b70e5ee6a` | `963a9665a4561df21a7307a77bda10cc06c1ad4cb506ac560a6c10f77b0bcfb9` | `ff3ca42b5a3f76ab689ad2e8e6ebe71f24e967719dd7f5ea74214d0a606e7e6c` | 553203 → 555618 | +43/−0 |

The pre blob equals the CB-273 post blob. No other path changes, and the diff applies to the base. Added lines are at most 100 columns, and no plan IDs appear in code. Row 1110 (`AssembledQuadMeshProvenance.SphereChainMeshPassesTheFinalSourceAuthorityValidator`) is untouched.

**Syntax check.** clang `-fsyntax-only` (GMP, `-include iterator`) on the test file: 0 errors. This is a sanity check only.

## Template derivation (recomputed from source)

- **Source.** TB-EXEC-232 result 15985305987. It was downloaded fresh, and its ZIP SHA-256 is `619ef468e625d70f24c1b25dba73d297976d870836f1bb683c18ce1c349cdef7`, equal to the TB232 record. The template is `raw/7.log`: raw `dc30514d2536a6142330ab99efbb599676bce91d96d7765e3cb77a64970d0ccf`, normalized `d8790bbc…742a`, 346 lines.
- **Script.** Identity and suite substitution, then the harness normalizer. Script SHA-256: `27bf68a44c83ee0f1414e10d24bace17131b1e7248c490b03bdb05309d8c9d6f`.
- **Controls.** From row 7 the script reproduces TB232's observed rows 3 (`1a4b6024…3e65`) and 5 (`ecca27ff…a42a`).
- **Silence premise.**
  - The new test's helpers are `build_sphere_chain_final_validation_inputs` (already used by rows 3 and 5–7) and `sphere_chain_final_validation_options`, which only fills fields.
  - `validation_issue_names` builds a string only for failure messages.
  - The validator sources contain no `std::cout`, `std::cerr` or `printf` (`src/validation/*.cpp`: 0 matches).
  - The test prints nothing on PASS.

## Slice rows

| Row | Test | Relation | Predicted normalized SHA-256 |
|---|---|---|---|
| 1 | `RegionQuadMeshChain.SphereChainVertexChartSetsPassTheOwnerCheck` | TB232 row 1 | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` |
| 2 | `RegionQuadMeshChain.SphereChainVertexChartSetWithANonIncidentChartIsRefused` | TB232 row 2 | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` |
| 3 | `RegionQuadMeshChain.SphereChainChartAuthorityPassVisitsEveryVertexRecordPerQuad` | TB232 row 3 | `1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65` |
| 4 | `RegionQuadMeshChain.SphereChainOwnerCheckBuildsOneChartGraphPerVertex` | TB232 row 4 | `f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e` |
| 5 | `RegionQuadMeshChain.SphereChainPreparedChartAuthorityResolvesEveryQuadAsThePerCallPass` | TB232 row 5 | `ecca27ff3e13df4c9541e62b9e13e4bb4eb48fb0054e0b23bf234cd8181ca42a` |
| 6 | `RegionQuadMeshChain.SphereChainPreparedChartAuthorityRefusesAsThePerCallPass` | TB232 row 6 | `0fb8b1ade6b55a4515e1519e990635f71e4076c502039c22e7e06f07fce246f2` |
| 7 | `RegionQuadMeshChain.ChartAuthorityTalliesAreInactiveOutsideScopedOptIn` | TB232 row 7 | `d8790bbc4085b6847f1598353ee7b08549d6d3d1e5e5cb449d0631a12345742a` |
| 8 | `RegionQuadMeshChain.SphereChainValidatorPreparesAuthorityOnceWithScopedTally` | new; template | `a373cf85ed505cf931fb4c50ba99ba85063a96e18c47c3e1f9408cf8ae854500` |

**Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** The next full gate goes from the projected 1246 to 1247, with no registration in this turn.
