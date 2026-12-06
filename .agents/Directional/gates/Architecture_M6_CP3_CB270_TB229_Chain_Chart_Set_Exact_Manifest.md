# M6-CP3-CB-270 / TB-EXEC-229: chain chart set, exact manifest (2026-12-06 UTC)

Base `15e9ea75c`. This is a test-only slice: no product, header, CMake or fixture change.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB270_P13_Chain_Chart_Set_Exact.diff` | `be531a9e20d2223297affbe33dbd7727f51e49ddeecce7a25037e5bbb265682d` | 8762 |
| Slice TSV `gates/Architecture_M6_CP3_CB270_TB229_Chain_Chart_Set_Slice_Case_Manifest.tsv` | `598eed255157e21082b225c0e3c9b04dcd83d7da29f516b64cf3643356bd83dd` | 465 |

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `c2b79d3b145643c775d474557de39f372436201d` | `9e905b5ee5f4db834a1fa56126871719aca83c42` | `87a8e9ab44eecac9b6732209530fb1e0943913df7d8c9c1ae7a052a0e82f21ba` | `fb035c5885defff7e5af9744251ff1493dd2f5eb797bb6ba6e7f257fae168c6e` | 526836 → 534938 | +160/−0 |

No other path changes. The diff applies to the base (`git apply --check`). Added lines are at most 100 columns, and no plan IDs appear in code.

clang `-fsyntax-only` (GMP) on the post-image: 0 errors with `-include iterator`. Without that flag, the base and the post-image fail identically, with one pre-existing libc++ error (`SourceChartTransitions.h:529`, `std::inserter`, which lacks `<iterator>`). This is a sanity check only, not compile evidence.

## Linkage

The binary is `directional_compiled_api_tests` (`cmake/DirectionalTests.cmake:59-67`). It links `directional_core`, which contains `src/geometry/PureQuadCompletion.cpp` (`CMakeLists.txt:211`). Reachability:
- `pure_quad_detail::canonical_authoritative_identity` is declared at `PureQuadCompletion.h:765`;
- `SourceChartTransitionGraph` is public (`SourceChartTransitions.h:188`);
- both headers are included through `RemeshPipeline.h:54/58`.

## Template derivation (recomputed from source)

- **Source.** TB-EXEC-228 result artifact 15951402369. It was downloaded fresh, and its ZIP SHA-256 is `234c22e64ffff308440798ddac74c9f3e8711292bd497af944c28cc412e1d20d`, equal to the TB228 record. The template is `raw/33.log` (346 lines; normalized `b8ecebef…0c3e62`, equal to the TB228 ledger row 33).
- **Script.** It replaces the full test identity, then the suite name on the `[----------] 1 test from` lines (at line end and before ` (`). It then normalizes with the TB228 harness normalizer: CRLF, plus `(N ms)` and `(N ms total)`. Script SHA-256: `da33ca3cf13865f2b26577ce7b0b29e625f2aefc2b35d7fd0024baa1945bf8b6`.
- **Controls.** From row 33, the script reproduces the TB228 observed normalized rows 34 (`a7f6e075…5ab5561`, same suite) and 35 (`d977683d…0f8692a`, different suite).
- **Silence premise.** The chain itself prints nothing:
  - no `std::cout` or `std::cerr` appears in any chain-stage source (the only geometry printer is `GlobalTopologyPlan.cpp`, which is already in the fixture run);
  - TB228 row 6 (a full chain run) equals row 33 except for its own test-side `SeparationCandidates` receipt lines.
  - The new tests print nothing on PASS.

## Slice rows

| Row | Test | Relation | Predicted normalized SHA-256 |
|---|---|---|---|
| 1 | `RegionQuadMeshChain.SphereChainVertexChartSetsPassTheOwnerCheck` | new; template from TB228 row 33 | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` |
| 2 | `RegionQuadMeshChain.SphereChainVertexChartSetWithANonIncidentChartIsRefused` | new; template from TB228 row 33 | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` |

**Time.** No wall-clock prediction is made. Each row runs one chain (TB228 row 6 took 12.44 s) plus 5,976 owner checks, and each owner check builds its own `SourceChartTransitionGraph`. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** The next full gate goes from 1239 to 1241, with no registration in this turn.
