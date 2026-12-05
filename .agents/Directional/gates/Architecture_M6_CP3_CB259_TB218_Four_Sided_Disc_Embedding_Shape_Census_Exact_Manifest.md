# CB-259 exact manifest and TB-EXEC-218 contract (2026-12-03 UTC)

Authority:
- the four-sided disc embedding shape census definition (this turn);
- TB-REV-217 adversarial review TR1–TR7 and its NEXT_TURN;
- TB-REV-217 independent review;
- TB-EXEC-217, result `15758614626` (the comparator; row 1121's `region=all` minimum-angle and aspect lines and its worst lists are the derivation targets).

CB-259 is Code + Build only and test-only:
- apply exactly one diff;
- compile the CB-258 target set (`directional_core`, `directional_pipeline`, the four surface-cell test binaries, `directional_compiled_api_tests`, `directional_benchmarks`) with GMP/GMPXX and `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch. Do not adapt.

Base: HEAD `c46e1e7ce` (`ff12580d7` plus a STATUS-only commit). CB-258 is applied there: the test file's blob is `4f642125`, CB-258's postimage.

## `M6-CP3-CB-259-P13-FOUR-SIDED-DISC-EMBEDDING-SHAPE-CENSUS`

Diff `Architecture_M6_CP3_CB259_P13_Four_Sided_Disc_Embedding_Shape_Census_Exact.diff`: SHA-256 `0b9ab7d3bc98dc9120f02b0fa547873d1654377e12334d75ecd4b311ee616218`, 37,233 B, +730/−0, one path.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `4f642125a2679e5ef0653bbd851fa57decc69334` | `296b86c070b6f57b3b1a11cb39eed552d6754210` | `12c8a8fdd274ff971d8efddd7cc437e32bbf1bdf5f045a9a68b72464cbd46b6d` |

**What the diff changes.** One hunk, appended after the last line of the file (old line 8352; post lines 8353–9082). No existing line changes, so no helper or test that rows 1–1123 run changes a byte. No product, CMake, fixture or other test bytes change.
- **Two new tests,** both receipt-only:
  - 1124 `RegionQuadMeshChain.SphereChainDiscSquareEmbeddingShapeReceipt`;
  - 1125 `RegionQuadMeshChain.SphereChainWorstQuadsSquareAndLiftedShapeReceipt`.
- **New helpers,** in a new anonymous namespace:
  - `quad_disc_adjacency`, `straight_on`, `grid_line`, `strict_side_of`, `hub_spokes` and `derive_four_sided_disc_layout`, which derive each disc's class, rotation, spokes, hubs and blocks from its observable product data (DEFN D2);
  - `build_sphere_disc_squares`, which asserts the disc-stage premises and measures every disc quad in square space;
  - `counts_text`, `block_dims_text`, `longest_edge_row` and `kSphereWorstLocalQuads`.
- **Reused unchanged:** `sphere_chain_products`, `build_sphere_chain_attribution_inputs`, `assert_sphere_chain_places`, `SphereChainGateInputs`, `ChainMeshPlaces` and `print_rank_line`.

**Linking.**
- **No CMake change is needed.** `directional_compiled_api_tests` already compiles this file (`cmake/DirectionalTests.cmake:67`).
- **Where the functions live.**
  - `embed_four_sided_disc_in_unit_square` is declared in `include/directional/geometry/FourSidedDiscQuadrangulation.h:128` and defined in `src/geometry/FourSidedDiscQuadrangulation.cpp` (`CMakeLists.txt:212`, `directional_core`).
  - `evaluate_surface_quad_quality` (`SurfaceMeshOptimizer.h:818`), `quad_reference_surface_point`, `local_source_normal` and `effective_edge_target_size` are already called by row 1121. They are defined in `src/geometry/SurfaceMeshOptimizer.cpp` (`CMakeLists.txt:220`).
- **Not established.** Linking itself is not, because this turn was runtime-free.

**Check.**
- The diff passes `git apply --check` on HEAD `c46e1e7ce` (clean tree).
- It reverse-applies to the preimage `4f642125` and re-applies to the postimage `296b86c0`.
- `git diff --check` is clean. No added line exceeds 100 columns, and the code holds no plan, turn or row IDs.

**Warning flags.**
- **Project and CI.** The project sets no warning flags. CI (ubuntu-24.04 GCC) configures `-DCMAKE_BUILD_TYPE=Release` with no `-Werror`.
- **This check** used the Release optimization level and defines (`-O3 -DNDEBUG`) plus `-Wall -Wextra`, which is stricter than CI.

`-fsyntax-only` of the test translation unit, base blob vs post blob:
- **Setup.** Homebrew clang, `-std=c++20 -O3 -DNDEBUG -Wall -Wextra`, the GMP defines, `-include iterator`.
- **Result.** 0 errors on both, and 28→28 warnings. The warning multisets are identical once line numbers are stripped. All 28 come from existing headers; none is in the test file.
- **Negative controls.**
  - One unused local injected into row 1125 raises the count to 29.
  - Calling a missing member in `derive_four_sided_disc_layout` gives one error.
- **Not covered.** CI compiles with GCC, and GCC-only diagnostics are not covered.
- This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB259_TB218_Four_Sided_Disc_Embedding_Shape_Census_Full_Gate_Case_Manifest.tsv`

- 1125 rows, 1126 lines, 174,507 B. SHA-256 `cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3`.
- The first 1124 lines (header and rows 1–1123) are byte-identical to the TB217 TSV `60504caa9e9e7f13ca0133f05db61cd2f6b1e81a8affa975d0e504ed34de32d4`.
- New rows: binary `directional_compiled_api_tests`, identity prefix `defn-four-sided-disc-embedding-shape-census:`, GUARD, PASS:
  - 1124 `RegionQuadMeshChain.SphereChainDiscSquareEmbeddingShapeReceipt`
  - 1125 `RegionQuadMeshChain.SphereChainWorstQuadsSquareAndLiftedShapeReceipt`
- RR4 holds:
  - ids equal line positions;
  - identities and (binary, filter) pairs are unique;
  - no filter holds a wildcard;
  - each new filter names exactly one `TEST` in the post file;
  - there is no overlap with the deferred ledger v5 `fd433f54…` (81) by identity or by test.
- Membership: 1125 + 81 = **1206**, counted as TB217 counts it (1123 + 81 = 1204 there).

## `M6-CP3-TB-EXEC-218`

The comparator is TB217 result `15758614626`, under N1 (GoogleTest timing fields) and N2 (CRLF) only.

**Byte-equal rows (N1/N2), PASS: all 1123 inherited rows, rows 1119–1123 included.** The diff only appends, so every inherited row runs the same code as in TB217. A difference in any inherited row is a derivation error: STOP.

**New rows 1124–1125: PASS with a complete receipt.**
- **No expected log bytes.** Receipt values are recorded, not judged, and no outcome is predicted in the gate.
- **Value format.** Doubles are printed with 17 significant digits.
- **Determinism.** Every receipt is deterministic for a fixed binary and platform: plan-ordered regions, ordered maps and sets, and fixed loops.

**Rank-line format:** row 1121's. That is `<label> count=<n> nan=<k>`, followed by ` min=… p5=… p50=… p95=… p99=… max=…` when at least one value is not NaN. The rank values are `surface_optimizer_detail::percentile`, the gate's own function: the `floor(p·(n−1))`-th smallest. A class with no members prints `count=0 nan=0` and no ranks.

**Row 1124: 258 lines,** given the premises (six 1201-quad pentagon-triangle discs and two 32-quad grid discs). For each region in plan order:
- `SphereDiscLayout region=<r> counts=<n0,n1,n2,n3> quads=<q>` followed by either:
  - ` class=pentagon-triangle rotation=<0..3> g=<g1,g2,g3,g4,g5> hg=<> hu=<> hv=<> hub5=<vertex> hub3=<vertex>`;
  - or ` class=grid rotation=- g=- hg=- hu=- hv=- hub5=- hub3=-`.
- For each block, in name order (`grid`, or `pentagon-1-2`, `pentagon-2-3`, `pentagon-3-4`, `pentagon-4-5`, `pentagon-5-1`, `triangle-g-u`, `triangle-u-v`, `triangle-v-g`):
  - `SphereDiscBlock region=<r> block=<name> dims=<w>x<h> quads=<n>`, with w ≤ h;
  - then rank lines with the same prefix, for `edgeRatio` (four per quad), `minimumAngleDegrees` and `aspect`.
- Six disc lines, `SphereDiscSquare region=<r>` with:
  - `blocks=all` `minimumAngleDegrees`, `maximumAngleDegrees`, `aspect` and `edgeRatio`;
  - `blocks=bulk` `minimumAngleDegrees` and `aspect`.
- Then two lines: `SphereDiscSquare region=all blocks=all minimumAngleDegrees` and `SphereDiscSquare region=all blocks=bulk minimumAngleDegrees`.

Line count: 6 × (1 + 8 × 4 + 6) + 2 × (1 + 1 × 4 + 6) + 2 = 258.

**Row 1125: 86 lines,** in this order:
- `SphereChainWorstQuadLift minimumAngleDegrees region=all place=all` and `SphereChainWorstQuadLift aspect region=all place=all` (2);
- for each pentagon-triangle region in plan order, and for each local quad l in 0, 1, 29, 30, 31, 32, 33, 211, 212, 213, 241, 244, 271, 302 (6 × 14 = 84): `SphereChainWorstQuad region=<r> localQuad=<l> quad=<f> block=<name> dims=<w>x<h> blockSquareMinimumAngleDegrees=<> ring5=<k> ring3=<k> squareMinimumAngleDegrees=<> squareAspect=<> squareLongestEdge=<> squareLongestEdgeRatio=<> liftedMinimumAngleDegrees=<> liftedAspect=<> liftedLongestEdge=<> liftedLongestEdgeSizeRatio=<>`.

**Premises (a failure is STOP, routed to Review; it is not census evidence).**
- **Both rows,** in `build_sphere_disc_squares`:
  - the sphere chain completed;
  - `sides`, `discs` and `supports` each have eight entries;
  - each region has four sides, and its plan-order region id is the same in `sides` and `supports`;
  - each side count fits in `unsigned long`;
  - `embed_four_sided_disc_in_unit_square` on the counts, read as the chain's disc stage reads them, equals `chain.discs[r]` exactly (`EmbeddedFourSidedDisc::operator==`: quads, boundary, side starts, irregular vertices and exact positions);
  - `supports[r].disc == discs[r].disc`;
  - six discs have 1201 quads and two have 32;
  - `derive_four_sided_disc_layout` returns no premise for every disc (DEFN D2).
- **Row 1125 also:**
  - `build_sphere_chain_attribution_inputs` returns no premise. These are rows 1121–1123's premises, unchanged;
  - `assert_sphere_chain_places`;
  - every listed (region, local quad) of the six large regions joins exactly one gate quad.

**Derivation checks (same run; a mismatch is a derivation error, STOP).** Row 1125 replays row 1121's per-quad quality step with the same functions on the same inputs. Its `region=all` lines must equal row 1121's same-run lines, value for value. Row 1121 must in turn be byte-equal to TB217's.

| Row 1125 field | Must equal | TB217 value |
|---|---|---|
| `SphereChainWorstQuadLift minimumAngleDegrees region=all place=all` `count nan min p5 p50 p95 p99 max` | 1121 `SphereChainQuadLoop minimumAngleDegrees region=all place=all`, same fields | `7270 0 4.1990790903752577 18.803152863640424 49.812040281266427 74.484180919262997 84.953766894933736 89.063815686394264` |
| `SphereChainWorstQuadLift aspect region=all place=all`, same fields | 1121 `SphereChainQuadLoop aspect region=all place=all`, same fields | `7270 0 1.0012255832678643 1.0143343570361769 1.1494925353178045 8.0270024939134395 12.464171930890595 16.810994667942655` |
| For each (region, local quad) below, `quad=` and `liftedMinimumAngleDegrees` | 1121 `SphereChainQuadLoopWorst minimumAngleDegrees` | (0,211) quad 211 `4.1990790903752577`; (6,211) 5079 `4.2418728682818365`; (5,211) 3878 `4.3412827465212889`; (3,211) 2645 `4.3661871653132778`; (7,211) 6280 `4.4476274007018288`; (1,211) 1412 `4.453322098173734`; (0,31) 31 `5.4625589163303641`; (6,29) 4897 `5.4650306627501735`; (0,241) 241 `5.507213235939445`; (6,212) 5080 `5.513284703442646` |
| For each (region, local quad) below, `quad=` and `liftedAspect` | 1121 `SphereChainQuadLoopWorst aspect` | (0,31) 31 `16.810994667942655`; (6,29) 4897 `16.804791790255582`; (5,31) 3698 `16.529209766824401`; (3,29) 2463 `16.515275401255437`; (0,32) 32 `15.376988860109579`; (6,0) 4868 `15.371315098206781`; (5,32) 3699 `15.119240679765104`; (0,33) 33 `15.11763517507171`; (6,1) 4869 `15.112839970950585`; (3,0) 2434 `15.106494938757001` |

**Reading results.**
- **Premise failure** (an ASSERT above): STOP. Review decides; there is no rerun and no adaptation.
- **Any inherited row differing, or any derivation check failing:** derivation error, STOP.
- **Cost STOP.** Each of the following is STOP, not evidence, with no retry or rerun:
  - elapsed time over 600 s in `resources/<row>.time.txt`;
  - `HARNESS_TIMEOUT 600s` or exit 124;
  - the job ending before a verdict.
- **Planned ceiling.** A row between 450 s and 600 s is not a STOP. It is recorded as an estimate miss for Review.
- **Cost estimates** (from TB217's measured times; estimates, not measurements):

  | Row | Work | Estimate | Upper bound | Planned ceiling |
  |---|---|---|---|---|
  | 1124 | the sphere chain (row 1112: 54.09 s), eight more disc embeddings, layout derivation, 7270 planar quality evaluations | 55–110 s | 1112 + one more disc stage ≤ 2 × 54.09 ≈ 108 s, plus derivation | 450 s |
  | 1125 | rows 1121–1123's builder and places, row 1121's per-quad quality step without its per-edge loop, row 1124's discs on the cached chain, 84 target sizes | 60–155 s | 1121 (99.13 s) + 1124 (≤ 110 s) ≈ 210 s | 450 s |

  - **Expected gate-run increase:** about 115–265 s, and at most 2 × 450 s.
- **Routing (P1, P2, P3) is decided by TB-REV-218, not by TB-EXEC-218.** TB-EXEC records the receipts and the PASSes and claims no route.

**Pass rule.** All 1125 rows PASS. Byte-equal rows have zero tolerance.

**Not allowed:**
- product, validator, optimizer, pipeline, map, threshold or DESIGN changes;
- running the optimizer;
- a caller or option field;
- a tier, route-B or owner decision;
- promotion.
