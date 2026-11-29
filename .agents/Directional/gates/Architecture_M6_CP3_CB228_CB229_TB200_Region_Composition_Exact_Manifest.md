# CB-228, CB-229 exact manifest and TB-EXEC-200 contract (2026-11-29 UTC)

Authority:
- [region composition DEFN](../Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md) (NN1–NN5);
- [TB-REV-199R adv.](../Architecture_M6_CP3_TB_REV_199R_Adversarial_Review_20261129.md) NN1–NN5 and [TB-REV-199R](../Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md);
- DEFN A4 disc embedding ED1–ED4; fill triangulation TR1–TR3; DESIGN §3, §4.9, §5.1, §5.2.

Both CBs are Code + Build only, applied in order:
- apply exactly one diff each;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-228-P13-REGION-SQUARE-MAP` — region map φ onto the unit square, compile only, not wired

Diff [`Architecture_M6_CP3_CB228_P13_Region_Square_Map_Exact.diff`](../Architecture_M6_CP3_CB228_P13_Region_Square_Map_Exact.diff): SHA-256 `0c48f470664afcee34b497463fd6c3aaf1557792bae2b4e8f8089878ccc1ea24`, 31,126 B, +672/−0. It applies on the TB199R source state (HEAD).

| Path | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|
| `CMakeLists.txt` | `1a37e132db0a2beccafeef31682748304237df7c80aa7ac9e0caa93b96dd48cd` (CB-226 postimage) | `177d77d37d7c3e7f67996ccc863ba6366ae81b2efe839f43ed73803fd20b693b` |
| `include/directional/geometry/RegionSquareMap.h` (new) | — | `d2a96076d845e8da6c3020840424fcbb90cf330eb7e1d6425fcb3d89523ee101` |
| `src/geometry/RegionSquareMap.cpp` (new) | — | `e1b23938df08edeb0d9c032df6446755441f1059df2f91f5077fda40fdc70031` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `383f2e3d21ddf8b3bfb96e550462be281c4236045e81d9da8450943a156162df` (CB-227 postimage) | `80c37f80c5b7cb03736e39892bda5e3895f6f0c816233670ed187cca382141b2` |

Content: the exact region map φ onto the unit square. Boundary positions follow LL4: corners at square corners, breakpoint j at j/n_k, and other boundary vertices evenly spaced. Free vertices come from an exact rational uniform-weight solve under a work budget. The NN1 certificate requires every triangle image strictly CCW and a homeomorphic boundary. Refusals: `BoundaryNotHomeomorphic`, `SingularSystem`, `ImageNotStrictlyPositive`, `WorkLimitExceeded`, `InputMismatch`. Sphere only; no production caller.

## `M6-CP3-CB-229-P13-QUAD-VERTEX-SUPPORT` — quad vertex support, compile only, not wired

Diff [`Architecture_M6_CP3_CB229_P13_Quad_Vertex_Support_Exact.diff`](../Architecture_M6_CP3_CB229_P13_Quad_Vertex_Support_Exact.diff): SHA-256 `a8b2a7665d2bd7b69700163350249dcb1025fc00deb2f82547f488865bdff6f4`, 31,607 B, +627/−0. It applies on the CB-228 postimage.

| Path | Preimage SHA-256 (CB-228 postimage) | Postimage SHA-256 |
|---|---|---|
| `CMakeLists.txt` | `177d77d37d7c3e7f67996ccc863ba6366ae81b2efe839f43ed73803fd20b693b` | `a5e769901c6a17e4cae79657e7f274fcda81e4f1c07eb0766117e35052f52af8` |
| `include/directional/geometry/RegionQuadSupport.h` (new) | — | `9a30a7f617c08d750d57fae6f59da15010f8230a1ca917a703d4a632a71ca7df` |
| `src/geometry/RegionQuadSupport.cpp` (new) | — | `6cff2b392bd5888d27eca84399dbe62fc7d74c925a92ff9b9236fa55989028b2` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `80c37f80c5b7cb03736e39892bda5e3895f6f0c816233670ed187cca382141b2` (CB-228 postimage) | `456ba6e680dbff65f17888d383875876d8681def286d9ba399e584f828248f38` |

Content: locates each CB-222 quad vertex in the image of φ and returns its canonical face-barycentric `ExactSourcePoint`. The NN3 refusals are `AmbiguousLocation` and `MissingLocation`. The NN2 refusal is `BoundaryNotConforming`. Also `WorkLimitExceeded` and `InputMismatch`. Sphere only; no production caller.

Pre- and postimage hashes were computed by applying both diffs in order in a temporary detached worktree at HEAD, which was then removed.

## `M6-CP3-TB-EXEC-200` — full gate on the CB-229 package

**Inputs:**
- the CB-229 package (CB-228 applied beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the **1051-row manifest** `Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Full_Gate_Case_Manifest.tsv`, full SHA-256 `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`. Its header plus rows 1–1041 are byte-identical to the TB-EXEC-199R manifest (`c6b6e7df…df24`). It appends ten GUARD rows (1042–1051) on binary `directional_compiled_api_tests`, identity prefix `defn-a4-region-composition:`;
- deferred `fd433f54…64ce` (81), so membership is 1132;
- TB-EXEC-199R comparator: result artifact `15295435625` (ZIP `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba`), from the [TB-EXEC-199R report](../Architecture_M6_CP3_TB199R_Breakpoint_Fraction_Witness_Execution_Report_20261129.md).

**Comparisons:**
- All 1051 rows must PASS.
- Rows 1–1041 must be N1–N3-equal to TB199R result `15295435625`.
- Rows 1042–1051 must PASS.
- The receipts in rows 1045 and 1050 must be recorded verbatim in the report.

**Falsifiers.**
- A failure at row 1042 names a typed refusal or an NN1 breach. That would falsify the MM3/Floater premise.
- A failure at row 1047 is an NN2 conformity breach. Record the region, side and index.
- A failure at row 1048 is an NN3 breach.
- A failure at row 1046 or 1051 means a negative witness is vacuous.

**Not allowed.** Production wiring; any change to A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; dispatch or veto change; CP3/497/D0/H4 promotion; gate credit before TB-REV-200.

**Verification** (independent Haiku pass on the frozen diffs; syntax only, not compile evidence):
- Both diffs apply in order on `b051adda1` and reverse-apply exactly. Hashes, sizes and line counts match, and every pre- and postimage hash matches this manifest.
- The test hunks only append; no existing test changes.
- `-fsyntax-only` gives 0 errors at every step. The test file's warnings are unchanged (24). Each new `.cpp` has 19 warnings, all from existing headers.
- Each CMake change adds exactly one source file.
- All ten test names match the TSV. The public functions `map_region_to_unit_square` and `locate_region_quad_vertices` have no production caller.
- The new product files contain no double or float. A double appears only in the receipt test's print.
- The NN2 test calls `breakpoint_source_point` itself. Its `side_breakpoint_index` is a test-side helper built from the schedule and corner-side inputs.
- One "A3" appears in a doc comment; it is the DESIGN stage name.
- Authority: [region composition DEFN](../Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md) (RC1–RC4).
