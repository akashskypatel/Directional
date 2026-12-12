# CB-260 / CB-261 exact manifest and TB-EXEC-219 / TB-EXEC-220 contracts (2026-12-04 UTC)

Authority:
- the four-sided disc balanced embedding definition, `Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md` (D1–D11);
- TB-REV-218 adversarial review AR1–AR9, with the corrections in DEFN D9;
- TB-EXEC-218, result `15780961441`: the comparator for every inherited row.

**What the CB turns may do.**
- CB-260 and CB-261 are Code + Build only. Each applies exactly one diff and compiles the CB-258 target set: `directional_core`, `directional_pipeline`, the four surface-cell test binaries, `directional_compiled_api_tests` and `directional_benchmarks`, with GMP/GMPXX and `runtimeExecution=false`.
- Any hash, path, patch, blob or compile mismatch is a STOP. Do not adapt.

**Base.**
- HEAD at definition time is `41f0d4b15`. The base blobs below are what matter; later docs-only commits do not change them.
- Slice 2 touches only `tests/SurfaceCellTracingDisplayTests.cpp`, which slice 1 does not touch. Its base is therefore both slice 1's postimage of that path and the HEAD blob `296b86c0` (TB218's post-CB-259 blob).

## `M6-CP3-CB-260-P13-FOUR-SIDED-DISC-BALANCED-PARAMETERS` (slice 1)

Diff `Architecture_M6_CP3_CB260_P13_Four_Sided_Disc_Balanced_Parameters_Exact.diff`:
- SHA-256 `cbed8eb41c2ed842168c69c3f384cd9c9fe4e6b89b9ea76432f24ea9ed35b208`;
- 19,495 B, +221/−37, 6 paths (one new file).

| Path | Pre blob | Post blob | Post SHA-256 | +/− |
|---|---|---|---|---|
| `include/directional/geometry/FourSidedDiscQuadrangulation.h` | `fbf0affbfe107d8b0a59e22aa9f555288dcd27c0` | `c77b2e5dfcffc7d37031d1da77687b50f5585514` | `dea8e174e490152f669936cacde574ee8c3f96fb1a2a5cbb1bc137aea512aea3` | 6/4 |
| `include/directional/geometry/QuadAssemblyResourceAdmission.h` | `d040f79bee0af7090409c50281d4255d4305f074` | `81be8a71bd86d1cb756d7f1a04f70b865d22056f` | `b786192604ed0b8a38df103e9bde3b84249b90414fe7119b79ebf72a1948e5b7` | 3/2 |
| `src/geometry/FourSidedDiscQuadrangulation.cpp` | `454d5c44a4c9a129bfc9eb3de4f9537e7609fc01` | `cedf00653ad1669675649a756d0b66e72ecad4d3` | `bc268eede0df9a280103cca6ba55508ac6599a1482c6e655d33693629e6871e7` | 37/16 |
| `src/geometry/PentagonTriangleSpokes.h` (new) | — | `382e6bd1c7471ee3aa9618371e793f82cf0561a1` | `e730eb4def01e22faf7cd1ff5857e9611d5a8ca11fc42b86ae66c297f760a87d` | 60/0 |
| `src/geometry/QuadAssemblyResourceAdmission.cpp` | `37fd2d12a6a4040467d5eb275694ca36ae0075fd` | `61e9498ea8b3d0d636592086b4594399011a8d40` | `8176e97d2386f750ce07009e38b6ee23b107c17ea655e8ec416a84cd05789c23` | 16/15 |
| `tests/FourSidedDiscQuadrangulationTests.cpp` | `e8df78d3fac4a273edab13d46c932905c744b2bf` | `9f4ac2d33f75d7c32134fc913d2e06e6f87d9447` | `24048daca46a112500e4a3a77de6b98f4db541ee7777a014ff3e5d0621976019` | 99/0 |

**What the diff changes.**
- **New private header `PentagonTriangleSpokes.h`.** It holds one inline function, `detail::pentagon_triangle_spokes`, which implements the spoke choice of DEFN D1. It is the only copy of that choice.
  - CMake needs no change. Private headers in `src/geometry/` are not listed there (for example `ArcFaceVisits.h`, included by `GlobalTopologyPlan.cpp`).
- **`pentagon_triangle` (F).**
  - It takes its spokes from the shared function.
  - hub5 is placed at the exact intersection of the lines through spoke ends 1, 3 and 2, 4.
  - hub3 is unchanged (centroid), and so are the boundary placement, chord, paths, bilinear blocks and vertex creation order.
  - The comments at F:36–48 and F:235–245 carry the interval argument and the convexity argument.
- **`pentagon_triangle_quads`** counts Q = Σ g_i g_{i+1} + hg·hu + hu·hv + hv·hg from the shared spokes, using the existing checked `add` and `multiply`. The fit and overflow checks are unchanged.
- **Doc comments** at H:117–125 and `QuadAssemblyResourceAdmission.h:72–77`.
- **Two new tests**, appended after the file's last line. No existing test line changes.
  - `FourSidedDiscQuadrangulation.LayoutCountsFollowTheSpokeChoice` (post line 469);
  - `FourSidedDiscQuadrangulation.EveryInDomainInputToSixteenEmbedsAtItsAdmittedSize` (post line 492).

## `M6-CP3-CB-261-P13-SPHERE-CHAIN-BALANCED-ROW-REGISTRATION` (slice 2)

Diff `Architecture_M6_CP3_CB261_P13_Sphere_Chain_Balanced_Row_Registration_Exact.diff`:
- SHA-256 `81385d9b07e528ebda09348ebd4dd4cb95c09bf257f5d43ed448976e08034b29`;
- 29,053 B, +219/−139, 1 path.

| Path | Pre blob (slice-1 post = HEAD) | Post blob | Post SHA-256 |
|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `296b86c070b6f57b3b1a11cb39eed552d6754210` (SHA-256 `12c8a8fd…6b6d`) | `a0e9fae27359b38f3134b0c42224fe6fdf636cce` | `68a186d855bd5e8f39ba319915b596d22898b05153d44a33d0afc4efc1473f45` |

**What the diff changes** (T = post-image line numbers):
- **Row 1063** (T:3793): 5974 / 11948 / 5976, with the derivation in its comment.
- **Row 1116** (T:7414): the census quad hits are now found by running the census on the uniform-weight chain through the public seam, assembly and mesh stages. Each hit is bound to its region-local quad by its four global vertices. Every previous assertion stays, and one premise is added: `ASSERT_FALSE(census.quadHits.empty())`. The fixed pairs (1, 1166) and (7, 269) are gone.
- **Layout derivation.**
  - `hub_spokes` (T:8518) is used only for hub3 (centroid contract).
  - The new `glued_hub_spokes` (T:8565) cuts hub5's interior spoke where it meets the glued side.
  - `derive_four_sided_disc_layout` (T:8607) now derives the glued side from hub3's interior spoke end. It adds the exact premise that hub5 lies on lines e1e3 and e2e4 (T:8739).
- **`build_sphere_disc_squares`** (T:8894): the premise is now six 985-quad discs and two 32-quad discs.
- **Row 1124** (T:8996): code unchanged; its premises change through the helpers.
- **Row 1125** is renamed `SphereChainBlockSquareAndLiftedShapeReceipt` (T:9070), and its fixed local-quad join is retired.
  - It prints square and lifted rank lines per block and for each hub's ring-0 quads.
  - It asserts premises only.
  - `kSphereWorstLocalQuads` and `longest_edge_row` are removed: they are orphans of the retired join.

## Verification (definition turn; no build, link or run)

**Applying the diffs.** In worktree `CLAUDE_bal_wt` from `41f0d4b15`, with a clean tree:
1. Slice 1 passes `git apply --check`, then applies. `git apply --numstat` reports 6/4, 3/2, 37/16, 60/0, 16/15 and 99/0, and the post blobs match the table.
2. Slice 2 passes `git apply --check` on the slice-1 postimage, then applies (219/139). The post blob is `a0e9fae2`.

**Hygiene.**
- `git diff --check` is clean.
- No added line exceeds 100 columns.
- No added code line holds a plan, turn or row ID (pattern `M6|CP3|CB-?NN|TB-?N|DEFN|RA-N|ARN|QR5|P13`).

**Model check.** A line-by-line Python emulation of `pentagon_triangle_spokes` equals the DEFN D1 rule, with every count ≥ 1, on all 424,441 fitting canonical inputs with sides ≤ 40. This is a model, not evidence.

**`-fsyntax-only`, base vs post** (not compile evidence):
- **Files:** F, the admission source, `FourSidedDiscQuadrangulationTests.cpp` and T.
- **Flags:** `-std=c++20 -O3 -DNDEBUG -Wall -Wextra -DUSE_GMP_ENABLED`.
- **Homebrew clang 23.1.5** (with `-include iterator`): 0 errors on both. Warning counts are 6→6, 23→23, 6→6 and 28→28, and the multisets are identical once line numbers are stripped.
- **GCC 16** (Homebrew): 0 errors. Warning counts are 2→2, 15→15, 2→2 and 23→23, with identical multisets.
- **Negative controls:**
  - injected unused locals in T raise clang's count from 28 to 30;
  - a missing member in `PentagonTriangleSpokes.h` gives one error in the admission source.

## Gate TSVs (column format exactly TB218's: `row kind identity test binary expect asserted_site`)

**Narrow slice TSV.** `gates/Architecture_M6_CP3_CB260_TB219_Four_Sided_Disc_Balanced_Parameters_Disc_Slice_Case_Manifest.tsv`:
- SHA-256 `e6e37403d0dbae7cd6b12ca918af2b414de610962be8458ca839ee909ec2ea99`;
- 4,632 B, 22 rows, 23 lines;
- membership **22**. The deferred ledger is not part of the slice.
- Each line is the full-gate line with only `row` renumbered:

| Slice rows | Full-gate rows |
|---|---|
| 1–8 | 1016–1023 (completion binary) |
| 9–10 | 1126–1127 (completion binary, new) |
| 11–22 | 1079, 1080, 1081, 1087, 1088, 1089, 1090, 1094, 1095, 1096, 1099, 1100 (`directional_compiled_api_tests`) |

**Full-gate TSV.** `gates/Architecture_M6_CP3_CB261_TB220_Four_Sided_Disc_Balanced_Embedding_Full_Gate_Case_Manifest.tsv`:
- SHA-256 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`;
- 174,977 B, 1127 rows, 1128 lines.
- The first 1125 lines (the header and rows 1–1124) are byte-identical to the TB218 TSV `cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3`.
- **Row 1125 is renamed:**
  - identity `defn-four-sided-disc-balanced-embedding:regionquadmeshchain.spherechainblocksquareandliftedshapereceipt`;
  - test `RegionQuadMeshChain.SphereChainBlockSquareAndLiftedShapeReceipt`;
  - binary `directional_compiled_api_tests`, GUARD, PASS.
- **New rows 1126–1127**, with identity prefix `defn-four-sided-disc-balanced-embedding:`, binary `directional_surface_cell_completion_tests`, GUARD, PASS:
  - `FourSidedDiscQuadrangulation.LayoutCountsFollowTheSpokeChoice`;
  - `FourSidedDiscQuadrangulation.EveryInDomainInputToSixteenEmbedsAtItsAdmittedSize`.
- **Checks.**
  - ids equal line positions;
  - identities and (binary, test) pairs are unique;
  - no filter holds a wildcard;
  - each new filter names exactly one `TEST` in the post files;
  - the old 1125 test name exists in no post file;
  - the deferred ledger v5 (81) contains none of the three new names.
- **Membership:** 1127 + 81 = **1208** (TB218: 1206). The tests are +2 new plus 1 renamed; the old name is removed.

## Derivation table (exact; DEFN D4)

All six pentagon-triangle discs have S = 4, g5 = 1 and hg = hu = hv = 3. The selection takes its balanced branch on all six (D ≥ B + 2, D ≤ A + B, C ≥ A + 2, C ≤ A + B).

| Region | Counts | Rotation | A,B,C,D | (x, y, g5) | g1..g5 | Block dims w×h (p1-2, p2-3, p3-4, p4-5, p5-1; triangles 3x3 ×3) | Quads | V |
|---|---|---|---|---|---|---|---|---|
| 0 | 30,35,35,32 | 3 | 32,30,35,35 | (4,2,1) | 4,28,28,2,1 | 4x28, 28x28, 2x28, 1x2, 1x4 | 985 | 1052 |
| 1 | 31,35,35,31 | 3 | 31,31,35,35 | (3,3,1) | 3,28,28,3,1 | 3x28, 28x28, 3x28, 1x3, 1x3 | 985 | 1052 |
| 2, 4 | 1,32,1,32 | – | grid | – | – | 1x32 | 32 | 66 |
| 3 | 30,32,35,35 | 0 | 30,32,35,35 | (2,4,1) | 2,28,28,4,1 | 2x28, 28x28, 4x28, 1x4, 1x2 | 985 | 1052 |
| 5 | 32,30,35,35 | 0 | 32,30,35,35 | (4,2,1) | 4,28,28,2,1 | as region 0 | 985 | 1052 |
| 6 | 32,35,35,30 | 3 | 30,32,35,35 | (2,4,1) | 2,28,28,4,1 | as region 3 | 985 | 1052 |
| 7 | 35,31,31,35 | 1 | 31,31,35,35 | (3,3,1) | 3,28,28,3,1 | as region 1 | 985 | 1052 |

**Derivations.**
- Quads: the pentagon blocks hold 958 in every layout (for example 112 + 784 + 56 + 2 + 4), and the triangles 27. Total 985.
- Vertices: V = Q + P/2 + 1 = 985 + 66 + 1 = 1052 per pentagon-triangle disc, and 32 + 33 + 1 = 66 per grid.
- Admission equals construction in every region.
- Sphere: F = 5974, E = 11948, V = 5976.
- Hand cases: (4,4,6,6) → 20 / 31; (2,10,8,8) → 56 / 71 (the fallback branch); (3,3,7,7) → 25 / 36 (the fallback branch).
- Domain (model): box ≤ 16 has 32768 even inputs, 256 grids and 19688 in-domain inputs, with 0 certificate failures, 0 formula mismatches and 1,849,832 pentagon-triangle quads.

**Exact receipt predictions:**
- **1067:** `SphereQuadComplexAssembly built=1 V=5976 E=11948 F=5974 chi=2 components=1 valences=3:14,4:5956,5:6, originsPerVertex=1:5520,2:444,3:12,`
- **1050:** `quads=985 quadVertices=1052 boundaryVertices=132` for regions 0, 1, 3, 5, 6, 7. Regions 2 and 4 are unchanged. The other fields are receipt-only.
- **1124 layout lines:** `SphereDiscLayout region=<r> counts=… quads=985 class=pentagon-triangle rotation=<table> g=<table> hg=3 hu=3 hv=3 hub5=6 hub3=7`. Grids are unchanged. The `SphereDiscBlock … dims=` and `quads=` values are as in the table. Rank values are predicted in DEFN D5 to ±0.01.
- **1119 and 1120:**
  - `quads=5974`, `vertices=5976`, `quadToSourceSampleCount=53766`;
  - unchanged: `singularities=8`, `optionsTargetSize=0.037180947090814431`, `sourceToOutputSampleCount=1344`, `requiredSingularityValenceTargetCount=8`.
- **1121:**
  - `fieldDegrees region=all edges=all count=23896`;
  - `edges=seam count=924`;
  - `edges=interior count=22972`;
  - quad-loop counts 5974.
- **1122:**
  - `chartResolvedQuads region=all count=5974 of=5974`;
  - `sampleValue region=all place=all count=53766`;
  - per pentagon-triangle region `count=8865`; grid regions `count=288`.
- **1123:** `sampleDistance count=1344`; reverse output triangles 11948.
- **Line counts:**
  - row 1124: 258 lines (as in TB218);
  - row 1125: 3 + 6 × (8 blocks + 2 hubs) × 6 = 363 lines;
  - row 1116: 1 + one line per bound census quad hit.

## `M6-CP3-TB-EXEC-219-DISC-SLICE` (narrow TSV, after CB-260)

**Pass rule.**
- All 22 rows PASS.
- The 20 inherited rows are byte-equal to TB218 result `15780961441` under N1 (GoogleTest timing fields) and N2 (CRLF) only.
- No Review turn follows a PASS.

**STOP on any of these:**
1. a compile or link failure in CB-260;
2. any certificate failure, in slice row 5 (1020), 6 (1021) or 10 (N2);
3. admission ≠ construction for any input (slice row 10 or 11);
4. domain counts other than 5000/100/2300 (rows 1 and 5) or 32768/256/19688 (row 10);
5. slice row 9 values other than the derivation table;
6. any inherited row red or not byte-equal;
7. slice row 10 elapsed time above 329.54 s (the TB218 maximum row). Otherwise its time is only recorded.

The estimate for row 10 is 10–30 s, from row 1020's 0.82 s and the box-16 quad count. Ceilings for the other rows: 2 × their TB218 time with a 30 s floor, capped at 600 s.

Between the slices, the tree is knowingly red on rows 1063, 1116, 1124 and 1125 (DEFN D7). No full gate run in that window is evidence.

## `M6-CP3-TB-EXEC-220` (full TSV, after CB-261)

**Pass rule.** All 1127 rows PASS. The row classes are in DEFN D6.
- **(d) inherited rows:** byte-equal to TB218 under N1/N2. That is every row except 1050, 1067, 1072, 1083, 1085, 1086, 1116 and 1119–1125, and the new rows 1126–1127. Row 1063 passes with byte-equal log bytes.
- **(a) exact predictions above:** a mismatch in an asserted value (1063, the 1124/1125 premises, 1126) is a STOP. A mismatch in a receipt-only exact field (1050, 1067, 1119–1123 counts) is a derivation error: STOP, routed to Review.
- **(b) receipt-only values:** recorded, not judged.
- **(c) behaviour-risk rows** 1085, 1110, 1112, 1115 and 1116: red → STOP to Review. No test is edited to green.
- The 1116 negative control vanishing (no census quad hit, or the uniform-weight lift certifying) is a STOP.

**Cost STOPs.**
- the total gate time above 1.10 × 5398.83 s = 5938.7 s;
- any row above 600 s (`HARNESS_TIMEOUT`, exit 124, or the job ending before a verdict);
- any inherited row whose workload is unchanged or reduced taking more than 2 × its TB218 time, with a 30 s floor.

Rows 1116, 1125, 1126 and 1127 have rewritten or new workloads and use the 600 s cap only.

**Expected cost.**
- Chain rows fall by about 18% (quads 7270 → 5974).
- Row 1083's candidate pairs fall by about 32%.
- Row 1116 rises to about row 1085's cost (15.85 s).
- Row 1125 stays at or below its TB218 time (99.78 s).
- Rows 1126 and 1127 add about 10–30 s.

**Not a STOP, recorded:**
- the H-field-construction falsifier outcome, read by TB-REV-220 (DEFN D5);
- `accepted=false`;
- grid-region control differences, which are explained first.
