# M6-CP3-CB-281 / TB-EXEC-240: chain vertex typed authority, exact manifest (2026-12-08 UTC)

Base `cbbdb40c4`. The chain vertex lineage writer `assembled_mesh_source_provenance` now passes its written mesh through the existing typed-authority closure, `pure_quad_detail::validate_materialized_completion_domain_ownership`, called with no hard-feature edges. Every vertex lineage therefore carries `sourceTopologyRegions`, `sourceIsolationSheets` and `sourceCharts`. If the closure refuses, the writer returns the new typed refusal `AssembledMeshProvenanceFailureReason::UnclosedSourceAuthority = 3` and publishes nothing.

Unchanged: stitch identities, authoritative identities, cycle hashes, quad records, the gates, the backend enum, digests and `RemeshPipeline.cpp`. Contract and decisions: [DEFN](../Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Typed_Authority_20261208.md).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB281_P13_Chain_Vertex_Typed_Authority_Exact.diff` | `107fe298906c50d51454373bd2b49ca63139d2806add6de5fc8519414295e76e` | 20467 |
| Slice TSV `gates/Architecture_M6_CP3_CB281_TB240_Chain_Vertex_Typed_Authority_Slice_Case_Manifest.tsv` | `bf7ce044ab5091ad2d93bf279cd405aaae81cd95f395b62833bb3df7678ecd11` | 10537 |

The TSV header and rows 1–40 are byte-equal to the TB239 TSV (`03286eeb…35bf`); this was checked with `cmp`. Rows 41–46 are appended. No TSV line changes. One carried row changes in its test body: row 38, explained under Predictions.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | Lines | +/− |
|---|---|---|---|---|---|---|---|
| `include/directional/geometry/AssembledQuadMeshGeometry.h` | `29f4672afe3e8ffb0854f8fe51714a22cf7e2def` | `f08a18e9805aae4acb65fad9c5779325bc51cb6c` | `649c8821…178b` | `ec414ba6…67e1` | 12550 → 13164 | 262 → 272 | +17/−7 |
| `include/directional/geometry/RegionQuadMeshChain.h` | `7817eb7b85b02768bbf8638143b2fa432c2852d7` | `792a90c14e5b17799a9147036392df9c1d09ba5a` | `c2acb177…cabb` | `b81afa0f…2dcb` | 6297 → 6351 | 145 → 146 | +3/−2 |
| `src/geometry/AssembledQuadMeshGeometry.cpp` | `3fb5d1ff0a0aa17da90add3bdd2521df94cb6f02` | `aab928694f85b3dc549db1dd734a96e4e10737c2` | `deecf26e…0e0b` | `5484e1e2…9b1b` | 27567 → 27935 | 625 → 633 | +8/−0 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `0818db58c5ed237eb09688cc6686976796e4d700` | `9e50b8829b14102ac553c2f175f3e41b35344723` | `8786a353…b18b` | `dcaffaa4…5171` | 590160 → 602889 | 11792 → 12026 | +239/−5 |

- All four pre blobs are the CB-280 post blobs.
- On a clean scratch worktree at the base, `git apply --check` and `git diff --check` pass. Applying the diff reproduced all four post blobs.
- No other path changes.
- Added lines are at most 100 columns. There are no plan IDs in the code.

**Syntax check.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`, `/opt/homebrew/include`) on the patched `AssembledQuadMeshGeometry.cpp`, `RegionQuadMeshChain.cpp` (which includes the changed headers) and `SurfaceCellTracingDisplayTests.cpp`: 0 errors. The only warnings come from existing headers (GMP literal operators, `PCFaceTangentBundle.h` override). This is a sanity check only.

**Targets.** `directional_compiled_api_tests` runs rows 1–17, 19–23 and 29–46. `directional_surface_cell_producer_tests` runs 18 and 27–28, and `directional_surface_cell_completion_tests` runs 24–26; neither of these two binaries includes the changed test file, but both link the changed library sources. All three are compile-only in CB-281. No build files change.

## Predictions

Normalization uses script `dac283ac…b819`, the same script as CB-275 to CB-280. Templates come from the TB239 result `16116200358` (ZIP `4c3e46c5…1fbdf`) and the TB221 result `15834833236` (ZIP `3e8a91b3…dfca`), both downloaded fresh with ZIP hashes matching their records.

**Rows 1–40** keep their TB239 observed normalized hashes, as listed in the TB239 report and manifest. The chain, the writer and the closure have no print site (`AssembledQuadMeshGeometry.cpp`, `PureQuadCompletion.cpp`, `SourceChartTransitions.h` and `SurfacePointSupport.h` have no `cout`, `clog`, `cerr` or `printf`).

**Row 38** (`SphereChainVerticesCarryTheirExactSourcePoints`) has its three empty-list assertions (`tests/…:6865-6867` at the base) replaced:
- non-empty `sourceCharts`;
- `sourceTopologyRegions == {region_for_row(provenance row)}`;
- `sourceIsolationSheets == {sheet_for_row(provenance row)}`.

The old assertions encoded "left for the closure", which this slice changes on purpose. The new assertions are stronger, because they pin values. The test passes with the same output lines, so its prediction stays `01a4823f…1262`.

**Rows 41–46:**
- Rows 41–42 use the TB239 `raw/14.log` sphere template. Renamed to row 38, that template reproduces row 38's observed hash.
- Rows 43–44 use the TB239 `raw/29.log` silent template. Renamed to row 30, it reproduces row 30's observed hash.
- Rows 45–46 are accepted TB221 rows 1107 and 1109, predicted from their own 12-line logs. TB221 `raw/1107.log`, renamed to row 29, reproduces row 29's observed hash.

| Row | Test | Predicted normalized SHA-256 |
|---|---|---|
| 41 | `AssembledQuadMeshProvenance.SphereChainVertexLineageCarriesTheValidatedChartSets` | `ff124dc576991be55f57f841fe3aa3a4ef4b0ad5dd8dc2205e3d3ba79dd6ca8d` |
| 42 | `AssembledQuadMeshProvenance.SphereChainTypedAuthorityKeepsQuadRecordsAndVertexReference` | `77a977e477c7f0a19d43f4e939866e5e1ab96f55c900862198736499ee91f6c2` |
| 43 | `AssembledQuadMeshProvenance.RefusesLineageWithoutAPublishedSourceChart` | `d04ff45f823f08f4aec3c053d02fef42c57bf4f00f51270e85fd27f8e5768e71` |
| 44 | `AssembledQuadMeshProvenance.RefusesAmbiguousSheetAuthorityWithoutAPartialWrite` | `47755a2f41f960d5c28718646d7c0f9a790544ade4d72afd561ce3c4781a2016` |
| 45 | `AssembledQuadMeshProvenance.FacePointWeightsFollowTheFaceRowNotTheSortedKey` | `6430b195801e89da9c8dbd14e7d16b49ad14f9d5258241863318d45e375d56ad` |
| 46 | `AssembledQuadMeshProvenance.RefusesOutOfScopeInputsAtTheFirstOffendingVertex` | `27d51316341cd5fad113ec5ebadef4eeb38fbe36072266f7966b128e70148f2b` |

**Risks.**
- **Row 41** assumes the closure's rebind succeeds for every row incident to a chain vertex's support. If it fails for some row, the closure publishes a strict subset of the validated chart set, and row 41 goes RED. That RED is product evidence, routed to a revision of this rule and never to a weaker oracle.
- **Row 43** assumes `build_source_topology_regions` accepts a same-direction pair. It is orientation-blind (`SurfaceCellTracing.cpp:267-284`, `:11260-11617`), while the chart graph is not (`SourceChartTransitions.h:775`). Row 43 asserts that the graph is unavailable as a premise.
- **Rows 45–46** were last observed at TB221. Their positive controls now also run the closure.
- If any row passes with a different hash, the print-premise has failed; report the raw log.
- Any FAIL is a STOP.

**Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** `directional_compiled_api_tests` is projected to go from 1268 to 1272. Nothing is registered in this turn.
