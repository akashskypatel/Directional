# M6-CP3-CB-271 / TB-EXEC-230: chart authority cost census, exact manifest (2026-12-06 UTC)

Base `ee7894eec` (content equal to `414033c71` plus STATUS). The slice adds an inert diagnostic tally seam and two census tests.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB271_P13_Chart_Authority_Cost_Census_Exact.diff` | `2f744707c0a40b610cf1f4dfa2910ba94d6a18db0b58f0f0658cc16e6c356b42` | 10565 |
| Slice TSV `gates/Architecture_M6_CP3_CB271_TB230_Chart_Authority_Cost_Census_Slice_Case_Manifest.tsv` | `43be25771de725643100e564c59decd2b1f10ec36487d4bad3b34535a93d69b8` | 923 |

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/SourceChartTransitions.h` | `000b78bce452afa9db9e64088e74aea7243bdded` | `3187966244d03dddb27334d23fffb31a53adac23` | `21553d343a10d603e1faffe62ab7b3560fb396ac464c0793642e5ccd6736ead7` | `7d46217115cf2fe736fc1079a094555701839b5826e31a87db2a096f65d287af` | 36481 → 37473 | +22/−0 |
| `include/directional/validation/SourceAuthoritativeMeshValidator.h` | `d776eb976b1f577fa5ab335b27a6aa46712523e7` | `a4bd83c8caeeddade648c4a00d90e5208557dac0` | `ab0e2f01c556f4fd869e4b286db69d1b993763cbd51262640a1d98965ca6c59a` | `1250c3a651c35bea36e51bfe79f1ecf14bbf15c8f76af5888bc079bfee644d39` | 20391 → 21048 | +18/−0 |
| `src/validation/SourceAuthoritativeMeshValidator.cpp` | `76e9a3c16d7e2996bf2e355418012b8b74305445` | `80aa874129dd94845517322db182e2a91ca67262` | `abb1049936b8ebc22c70b7de97b47d514ff35bc9bb0464dc05726f0fcba51b60` | `108791e15b4c06808f79bd2a3674d32f0166867a2dd395b00c714706e744da47` | 56593 → 56811 | +3/−0 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `9e905b5ee5f4db834a1fa56126871719aca83c42` | `a547dcab1fa896435512ea94cdbc513279e66206` | `fb035c5885defff7e5af9744251ff1493dd2f5eb797bb6ba6e7f257fae168c6e` | `fb886e2f75535c0c3087bc3fe9a559ff0d580ea29a2fb4d9da34a3ca1b72a141` | 534938 → 540489 | +113/−0 |

No other path changes. The diff applies to the base (`git apply --check`). Added lines are at most 100 columns, and no plan IDs appear in code.

**Syntax check.** clang `-fsyntax-only` (GMP, `-include iterator`) on the patched test file, `SourceAuthoritativeMeshValidator.cpp` and `PureQuadCompletion.cpp` (which includes the patched graph header): 0 errors. The `-include iterator` flag works around the pre-existing libc++ `std::inserter` error at `SourceChartTransitions.h` (base line 529), which appears identically on the base. This is a sanity check only, not compile evidence.

## Seam (product; inert)

The seam adds two diagnostic tally structs of relaxed `std::atomic<uint64_t>` counters, each behind an inline function-local static:
- `source_chart_transition_build_tally()`: bound builds, face rows and distinct edges, counted in `build()` after the source binding and after the edge index;
- `chart_authority_resolution_tally()`: authority passes and records, counted in `resolve_compatible_chart` at the pass entry and per record.

No library code reads them. Nothing branches on them, prints them or digests them, and no struct layout changes. The cost is relaxed increments only.

**Risk:** it touches product files (two headers and one source file), is linked by every binary in `directional_core`, and adds one atomic increment per visited record on the validator hot path. The pipeline also runs component workers concurrently; the tallies are atomic, and tests read differences only in single-threaded test bodies after the static fixture run.

## Template derivation (recomputed from source)

- **Source.** TB-EXEC-229 result artifact 15963562544. It was downloaded fresh, and its ZIP SHA-256 is `fd29345ead1ec41bd0bd9f1bf85fa5093398568450b484b96a075ab1b19c9789`, equal to the TB-REV-229 record. The template is `raw/1.log`: raw `f64106205110962a9d28f9e62668d3f9f928f8786a01442cb9abbb102eca9829`, normalized `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e`, 346 lines.
- **Script.** Identity and suite substitution, then the TB228/TB229 harness normalizer (CRLF, `(N ms)`, `(N ms total)`). Script SHA-256: `27bf68a44c83ee0f1414e10d24bace17131b1e7248c490b03bdb05309d8c9d6f`.
- **Control.** From row 1 it reproduces TB229's observed row 2 normalized `774895c2…af6c1`.
- **Silence premise.** The new tests print nothing on PASS. Their helpers (`build_sphere_chain_final_validation_inputs` and its pipeline callees, listed in the DEFN) contain no `std::cout`, `std::cerr` or `printf`. The tallies print nothing.

## Slice rows

| Row | Test | Relation | Predicted normalized SHA-256 |
|---|---|---|---|
| 1 | `RegionQuadMeshChain.SphereChainVertexChartSetsPassTheOwnerCheck` | normalized-equal to TB229 row 1 (inertness guard) | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` |
| 2 | `RegionQuadMeshChain.SphereChainVertexChartSetWithANonIncidentChartIsRefused` | normalized-equal to TB229 row 2 (inertness guard) | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` |
| 3 | `RegionQuadMeshChain.SphereChainChartAuthorityPassVisitsEveryVertexRecordPerQuad` | new; template from TB229 row 1 | `1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65` |
| 4 | `RegionQuadMeshChain.SphereChainOwnerCheckBuildsOneChartGraphPerVertex` | new; template from TB229 row 1 | `f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e` |

**Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** The next full gate goes from the projected 1241 to 1243 (two new filters), with no registration in this turn.
