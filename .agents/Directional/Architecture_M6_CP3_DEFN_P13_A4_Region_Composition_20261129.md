# M6-CP3-DEFN-P13-A4-REGION-COMPOSITION — region square map and quad vertex support (2026-11-29 UTC)

## Situation

This turn was narrowed by [TB-REV-199R adv.](Architecture_M6_CP3_TB_REV_199R_Adversarial_Review_20261129.md) NN1–NN5. It freezes two compile-only CBs and one shared gate, on the sphere only:
- **CB-228** builds the exact map φ from each triangulated region onto the unit square.
- **CB-229** puts each CB-222 quad vertex on the surface through φ, as an exact source point that equals A3's breakpoints on the boundary.

genus_two is refused upstream (`NoCornerSides`, GG3). Nothing is wired into production; `RegionCellComplex` is the sphere region construction step. This turn is runtime-free: nothing was built or run, and no product, test or selector byte changes on the branch.

## RC1 — CB-228: region square map φ

**Function.** A pure A4 function in `RegionSquareMap.{h,cpp}`. It maps the CB-226 triangulated region to exact GMP rational (`ENumber`) positions in the unit square. The square is the same one CB-222 uses: side k runs from corner k to corner k+1, counter-clockwise from (0,0).

**Boundary positions (LL4).**
- Corners go to the square's corners.
- Breakpoint j of side k goes to j/n_k.
- Any other boundary vertex between breakpoints j and j+1 goes to (j + i/(m+1))/n_k.
- **Accepted deviation:** j is derived from (span, ordinal) through the schedule, counting a chained span once. φ checks that the values of j run consecutively along each side, and refuses `BoundaryNotHomeomorphic` if they don't. CB-226 stores no side index.

**Interior positions.** Every free vertex is the uniform-weight average of its neighbours, solved by exact rational elimination. A3's solver is not coupled in.

**NN1 certificate.**
- Every triangle image is strictly CCW.
- The boundary images are strictly ordered along their sides, with the corners exact.
- Together these prove injectivity by the degree argument, which the code states in a comment.
- By Floater (2003) and the MM3 premise, the exact solution should pass. The certificate is a check with a typed refusal, not a step expected to fail.

**Typed refusals:**
- `BoundaryNotHomeomorphic`;
- `SingularSystem`;
- `ImageNotStrictlyPositive` (with the triangle);
- `WorkLimitExceeded` (explicit, with checked size arithmetic);
- `InputMismatch`.

**Receipt** per region: free vertices, the minimum image twice-area (converted to a double for display only; the product holds no doubles), and the maximum denominator bit length.

## RC2 — CB-229: quad vertex support

**Function.** A pure function in `RegionQuadSupport.{h,cpp}`. For each region it takes the CB-222 `EmbeddedFourSidedDisc`, refusing `InputMismatch` if the side counts differ, and φ.

**How it places each quad vertex.**
- It finds every triangle of φ's image that contains the vertex's square position.
- It maps the barycentric coordinates of that mapped triangle onto the triangle's source vertices, which all lie in one face.
- It returns a canonical `ExactSourcePoint` through the existing factories.

**Checks and refusals.**
- **NN3.**
  - A position on a mapped edge or vertex must give the identical canonical point through every incident triangle; otherwise it refuses `AmbiguousLocation`.
  - A position outside every triangle refuses `MissingLocation`.
- **NN2.**
  - Every boundary quad vertex must equal `breakpoint_source_point(span, ordinal)` exactly.
  - Every corner quad vertex must equal its corner walk node's point.
  - Otherwise it refuses `BoundaryNotConforming`.
- **Also:** `WorkLimitExceeded`. A non-positive triangle image is refused again here as `InputMismatch`.

**Output per region:** the CB-222 quads plus one exact source point per quad vertex.

## RC3 — Tests

All tests are new cases in `directional_compiled_api_tests`, appended after the existing ones, and run on the sphere only.

**`RegionSquareMap`:**
- **Every region maps onto the square with a certified image.** All eight regions; test code re-checks the orientations, boundary order and corners independently.
- **No genus region reaches the map.** Every genus_two triangulation is `NoCornerSides`.
- **Determinism:** repeated maps are equal.
- **Receipt** is printed.
- **Each tamper is refused for its own reason:**
  - copying one breakpoint vertex's tags onto another gives `BoundaryNotHomeomorphic`, with vertices and triangles unchanged;
  - swapping a triangle's orientation gives `ImageNotStrictlyPositive` at that triangle, with its undirected edges unchanged;
  - a work limit of 1 gives `WorkLimitExceeded`.

**`RegionQuadSupport`:**
- **Every sphere quad vertex has an exact, conforming source point.** The test itself calls `breakpoint_source_point` and the corner node point, and checks equality for every boundary and corner quad vertex.
- **Points on shared image edges read the same through every triangle.** Every quad vertex is located through every triangle that holds it, the results must be equal, and some vertices must lie on shared edges.
- **Determinism:** repeated supports are equal.
- **Receipt** is printed.
- **Each tamper is refused for its own reason.** The tampered-breakpoint case moves a face-interior breakpoint vertex halfway toward its boundary successor. φ stays unchanged, so the old checks pass, and only the NN2 check refuses it, as `BoundaryNotConforming` at that boundary quad vertex. A work limit of 1 gives `WorkLimitExceeded`.

## RC4 — Frozen successors

The exact identities are in the [exact manifest](gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md).

| CB | Diff | SHA-256 | Size | New gate rows |
|---|---|---|---|---|
| CB-228 | [`…CB228_P13_Region_Square_Map_Exact.diff`](Architecture_M6_CP3_CB228_P13_Region_Square_Map_Exact.diff) | `0c48f470664afcee34b497463fd6c3aaf1557792bae2b4e8f8089878ccc1ea24` | 31,126 B, +672/−0 | 1042–1046 |
| CB-229 (on CB-228) | [`…CB229_P13_Quad_Vertex_Support_Exact.diff`](Architecture_M6_CP3_CB229_P13_Quad_Vertex_Support_Exact.diff) | `a8b2a7665d2bd7b69700163350249dcb1025fc00deb2f82547f488865bdff6f4` | 31,607 B, +627/−0 | 1047–1051 |

**TB-EXEC-200:**
- All 1051 rows must pass.
- Rows 1–1041 must be N1–N3-equal to TB199R.
- The receipts in rows 1045 and 1050 are recorded verbatim.

**Falsifiers:**

| Failing row | What it falsifies |
|---|---|
| 1042 | The MM3/Floater premise, or names its typed refusal. |
| 1047 | NN2 conformity. Record the region, side and index. |
| 1048 | NN3 canonical location. |
| 1046 or 1051 | A negative witness is vacuous. |

**Authoring and review.** An Opus sub-agent wrote both diffs against RC1 and RC2 with no stop. I reviewed the boundary rule, the certificate, the NN2 test's independence and the witnesses.

**Verification** (independent Haiku pass, syntax only; this is not compile evidence):
- Both diffs apply in order on `b051adda1` and reverse-apply in order exactly. Their hashes, sizes and line counts match.
- Every pre- and postimage hash matches the manifest.
- The test hunks only append; no existing test changes.
- `-fsyntax-only` gives 0 errors at every step.
- The test file's warnings are unchanged (24). Each new `.cpp` has 19 warnings, all from existing headers.
- Each CMake change adds exactly one source file.
- The ten test names are as listed. The public functions `map_region_to_unit_square` and `locate_region_quad_vertices` have no production caller.
- The new product files contain no double or float. A double appears only in the receipt test's print, at `:2805`.
- The NN2 test calls `breakpoint_source_point` itself. Its `side_breakpoint_index` (`:2671`) is a test-side helper built from the schedule and corner-side inputs.
- One "A3" appears in a doc comment; it is the DESIGN stage name, which I accept.

**Gate manifest:** 1051 rows, SHA-256 `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`. Its header plus rows 1–1041 equal TB199R's `c6b6e7df…df24`, and membership is 1132. The comparator is TB199R result `15295435625`.

## Turn sequence

1. CB-228 — NEXT. Compile only.
2. CB-229. Compile only.
3. TB-EXEC-200, then TB-REV-200.
4. DEFN 65B: reciprocal trace intervals (II5).
5. DEFN four-sided domain completion (O53, HH1, HH2).
6. DEFN sphere region construction: `RegionCellComplex` from CB-229, the first production caller.
7. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.

Steps 4 and 5 each run CB, then TB, then review.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | NN1–NN5 are frozen in RC1–RC4. LL4, JJ4 and MM3 are applied, MM4 on the sphere only. O53, HH1, HH2, II5, GG3 and O50 are carried. |
| Owner questions | None. |
| Boundary | Runtime-free. Definition, frozen diffs and manifest only. |
