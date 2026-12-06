# M6-CP3-CB-273 / TB-EXEC-232: chart authority tally scope, exact manifest (2026-12-06 UTC)

Base `8f2b64d5a` (content equal to `0073a606e` plus STATUS). This slice replaces both process-global atomic tallies with a thread-local scoped opt-in. The three count tests now count inside scopes, and one scope witness test is added.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB273_P13_Chart_Authority_Tally_Scope_Exact.diff` | `4fd3cdbc042de2a6ff380a0a3b4aaeca4a9b210c1c9022bb947035f7acce90f8` | 20022 |
| Slice TSV `gates/Architecture_M6_CP3_CB273_TB232_Chart_Authority_Tally_Scope_Slice_Case_Manifest.tsv` | `357bc4e17dc625d738adf2a27d247a0aeaf9abfda0d32855d0371844f8655160` | 1626 |

The TSV's header and rows 1–6 are byte-equal to the TB231 TSV (`11cc2682…0cb1`).

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/SourceChartTransitions.h` | `3187966244d03dddb27334d23fffb31a53adac23` | `1c5ebbcd0a68a6c5a4139f33c7051839e0bdebab` | `7d46217115cf2fe736fc1079a094555701839b5826e31a87db2a096f65d287af` | `dfe186e7d28984aeb4334cac9359ff9ca4bfad6a3ef2c41d4b9db0bbeb8b2d40` | 37473 → 38740 | +50/−15 |
| `include/directional/validation/SourceAuthoritativeMeshValidator.h` | `aaea7724702381f75e39ab7345c0cfcc9d1f7868` | `2810acc5bb3f1e7c0934057c2a82909984499c56` | `59547a3d35b5326b45987c72d208e8b2881be4743817162eb83052df3a794a74` | `3ee3e2509045560c652d8bab5677bcd8da5dcea8e6079b0a0bc7756870ac1ac1` | 23761 → 25038 | +41/−11 |
| `src/validation/SourceAuthoritativeMeshValidator.cpp` | `f36e91697e8a6911213640fa947ef46bb27b3ca5` | `bf756e20b0cbb8e1fe3835c2e1cc1d95e7236de6` | `1265112dd70f84a58372de9926863263d12aab593ad1457f07d865ed2c3fa44f` | `9f00c94cbd28ee6906433392dcf52a997ff6f9124077e72b135a0d46100013ed` | 57969 → 58370 | +18/−5 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `d81e4632893dce27f974f60334462645f3bd873e` | `568ec82d26a0af1a7016644556be2a9080803099` | `1db62909d8311452cad8cd98b91944269828632c25ac1c979b0960eda2a36158` | `963a9665a4561df21a7307a77bda10cc06c1ad4cb506ac560a6c10f77b0bcfb9` | 549045 → 553203 | +117/−29 |

The pre blobs equal the CB-272 post blobs. No other path changes, and the diff applies to the base. Added lines are at most 100 columns, and no plan IDs appear in code. `<atomic>` is removed from both headers (now unused); `<thread>` is added to the test file.

**Syntax check.** clang `-fsyntax-only` (GMP, `-include iterator`) on the test file, `SourceAuthoritativeMeshValidator.cpp`, `PureQuadCompletion.cpp` and `SurfaceMeshOptimizer.cpp` (both include the patched headers): 0 errors. This is a sanity check only, not compile evidence.

## Template derivation (recomputed from source)

- **Source.** TB-EXEC-231 result 15974525450. It was downloaded fresh, and its ZIP SHA-256 is `de8663018cc1b120e3e63ed4c574e86b39d245f845cbc4d02accdbd3c012d368`, equal to the TB231 record. The template is `raw/5.log`: raw `a2f2fcff42afdc98cf00687b1bc1467c2269bb5806b4bea09b08c82665a4188e`, normalized `ecca27ff…a42a`, 346 lines.
- **Script.** Identity and suite substitution, then the harness normalizer. Script SHA-256: `27bf68a44c83ee0f1414e10d24bace17131b1e7248c490b03bdb05309d8c9d6f`.
- **Controls.** From row 5 the script reproduces TB231's observed rows 3 (`1a4b6024…3e65`) and 6 (`0fb8b1ad…46f2`).
- **Silence premise.** Rows 1–6 print nothing on PASS, and the diff adds no output to them; their windows change, not their output. Row 7 uses the row 5/6 helper (`build_sphere_chain_chart_resolution_inputs`) and prints nothing on PASS, including in its sibling thread.

## Slice rows

| Row | Test | Relation | Predicted normalized SHA-256 |
|---|---|---|---|
| 1 | `RegionQuadMeshChain.SphereChainVertexChartSetsPassTheOwnerCheck` | TB231 row 1 | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` |
| 2 | `RegionQuadMeshChain.SphereChainVertexChartSetWithANonIncidentChartIsRefused` | TB231 row 2 | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` |
| 3 | `RegionQuadMeshChain.SphereChainChartAuthorityPassVisitsEveryVertexRecordPerQuad` | TB231 row 3 (scoped window) | `1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65` |
| 4 | `RegionQuadMeshChain.SphereChainOwnerCheckBuildsOneChartGraphPerVertex` | TB231 row 4 (scoped windows) | `f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e` |
| 5 | `RegionQuadMeshChain.SphereChainPreparedChartAuthorityResolvesEveryQuadAsThePerCallPass` | TB231 row 5 (scoped windows) | `ecca27ff3e13df4c9541e62b9e13e4bb4eb48fb0054e0b23bf234cd8181ca42a` |
| 6 | `RegionQuadMeshChain.SphereChainPreparedChartAuthorityRefusesAsThePerCallPass` | TB231 row 6 | `0fb8b1ade6b55a4515e1519e990635f71e4076c502039c22e7e06f07fce246f2` |
| 7 | `RegionQuadMeshChain.ChartAuthorityTalliesAreInactiveOutsideScopedOptIn` | new; template | `d8790bbc4085b6847f1598353ee7b08549d6d3d1e5e5cb449d0631a12345742a` |

**Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** The next full gate goes from the projected 1245 to 1246 (one new filter), with no registration in this turn.
