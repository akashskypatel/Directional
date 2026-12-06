# M6-CP3-CB-275 / TB-EXEC-234: shared chart graph for the owner check, exact manifest (2026-12-06 UTC)

Base `e06aefccb` (content equal to `8c485d109` plus STATUS). The slice changes one product wrapper and adds three tests.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB275_P13_Shared_Chart_Graph_Owner_Exact.diff` | `263e68edd32f950d21baa9a73dcb956e050a756216833c453d77a3f88bc19f20` | 9704 |
| Slice TSV `gates/Architecture_M6_CP3_CB275_TB234_Shared_Chart_Graph_Owner_Slice_Case_Manifest.tsv` | `b77bc5bc6f429cf78b17e8dbf7df76e485c5569b62a0d4322188f79d6fb69805` | 2579 |

The TSV's header and rows 1–8 are byte-equal to the TB233 TSV (`b37d8bd1…56fa`). Rows 9–11 are appended.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/PureQuadCompletion.h` | `0f10a7a15088b3c760fd9765c907859eecc6db57` | `ffcb099cb8025ab2ae29c9b28a91f90e5de4157b` | `c9a8d90dddf8ee25dc5d0a6f4a1136497e45b9230731eca6024e9d784d1032eb` | `02d7d05b5b89ec0f3a718e48bc7e290167ca9c36d35d604e90f896911ecb8451` | 32556 → 32917 | +6/−1 |
| `src/geometry/PureQuadCompletion.cpp` | `85187c83e0bedb36614ac694fe63310d8a6d70db` | `358817e8c4d8aba7c0fe3dd0f2f9c063313be1fb` | `4da63b685af6456539123717d3c988204587041a24b3a6bdf226d2f89748f1e1` | `1dfb00b350913d777a3ab44649f4e589bd09c7665861ab215479a94e808300db` | 180143 → 180555 | +14/−6 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `601489479e9c2005f94061376107ed8b70e5ee6a` | `d70e037023966ca6f0e9758710fce92d2c29d338` | `ff3ca42b5a3f76ab689ad2e8e6ebe71f24e967719dd7f5ea74214d0a606e7e6c` | `25283ef8fff5af950863c6b035fa9cf2cdf97562cf6b9e9eef4b9a8684dbe1bb` | 555618 → 561727 | +123/−0 |

The test pre blob equals the CB-274 post blob. No other path changes, and `git apply --check` passes on the base. Added lines are at most 100 columns, and no plan IDs appear in code. No RemeshPipeline call site changes; existing callers keep the four-argument call, which takes the defaulted null graph and builds per call as before.

**Syntax check.** clang `-fsyntax-only` (GMP, `-include iterator`) on `PureQuadCompletion.cpp` and the test file after applying: 0 errors. This is a sanity check only.

## Template derivation (recomputed from source)

- **Source.** TB-EXEC-233 result 15996706533, downloaded fresh; ZIP SHA-256 `5ef2366195b224455d56f690129bb0dad8851251241b787016b5fd126c79465f`, equal to the TB233 record. Template `raw/8.log`, 346 lines.
- **Script.** Identity and suite substitution, then the harness normalizer (CRLF, `(N ms)`, `(N ms total)`). Script SHA-256 `dac283ac5e782387b83552f8ddeffc70526007857589be8d1c3608fd56d8b819` (recreated; same method as earlier turns).
- **Controls.** From row 8 the script reproduces TB233's observed rows 3, 4, 5 and 8 (`1a4b6024…3e65`, `f48ea13f…323e`, `ecca27ff…a42a`, `a373cf85…4500`). Row 4 uses the same chart-set fixture as rows 9–11.
- **Silence premise.** Rows 9–11 use only `sphere_chain_chart_set_inputs` (rows 1, 2, 4), `chain_vertex_chart_set_lineage`, `add_canonical_face_chart`, `source_face_contains_support` and the owner check. `PureQuadCompletion.cpp` and `SourceChartTransitions.h` contain no `std::cout`, `std::cerr` or `printf` (0 matches). The tests print nothing on PASS.

## Slice rows

| Row | Test | Relation | Predicted normalized SHA-256 |
|---|---|---|---|
| 1 | `RegionQuadMeshChain.SphereChainVertexChartSetsPassTheOwnerCheck` | TB233 row 1 | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` |
| 2 | `RegionQuadMeshChain.SphereChainVertexChartSetWithANonIncidentChartIsRefused` | TB233 row 2 | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` |
| 3 | `RegionQuadMeshChain.SphereChainChartAuthorityPassVisitsEveryVertexRecordPerQuad` | TB233 row 3 | `1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65` |
| 4 | `RegionQuadMeshChain.SphereChainOwnerCheckBuildsOneChartGraphPerVertex` | TB233 row 4 | `f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e` |
| 5 | `RegionQuadMeshChain.SphereChainPreparedChartAuthorityResolvesEveryQuadAsThePerCallPass` | TB233 row 5 | `ecca27ff3e13df4c9541e62b9e13e4bb4eb48fb0054e0b23bf234cd8181ca42a` |
| 6 | `RegionQuadMeshChain.SphereChainPreparedChartAuthorityRefusesAsThePerCallPass` | TB233 row 6 | `0fb8b1ade6b55a4515e1519e990635f71e4076c502039c22e7e06f07fce246f2` |
| 7 | `RegionQuadMeshChain.ChartAuthorityTalliesAreInactiveOutsideScopedOptIn` | TB233 row 7 | `d8790bbc4085b6847f1598353ee7b08549d6d3d1e5e5cb449d0631a12345742a` |
| 8 | `RegionQuadMeshChain.SphereChainValidatorPreparesAuthorityOnceWithScopedTally` | TB233 row 8 | `a373cf85ed505cf931fb4c50ba99ba85063a96e18c47c3e1f9408cf8ae854500` |
| 9 | `RegionQuadMeshChain.SphereChainOwnerCheckWithASharedChartGraphMatchesThePerCallCheck` | new; template | `4375977e6f9e4662b015a56a050a00d6ac0673144bc11357ae5befc711e1446b` |
| 10 | `RegionQuadMeshChain.SphereChainSharedChartGraphOwnerCheckRefusesANonIncidentChart` | new; template | `8ec3f37921f831d06a375e50f28b1ef473549eb96f7b735602f73537f0ea8333` |
| 11 | `RegionQuadMeshChain.SphereChainOwnerCheckIgnoresAWrongBindingChartGraph` | new; template | `b8d37865613f5247bfefb425d1b586a6303842f52c3ce2ef7620ea47bbfaec1f` |

Rows 1–8 re-run on the post blobs because the product wrapper changed; they are expected unchanged because the four-argument call is behaviourally identical.

**Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** The next full gate goes from the projected 1247 to 1250, with no registration in this turn.
