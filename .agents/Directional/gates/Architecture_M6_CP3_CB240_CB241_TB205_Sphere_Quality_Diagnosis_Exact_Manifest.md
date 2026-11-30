# CB-240 / CB-241 exact manifest and TB-EXEC-205 contract (2026-11-30 UTC)

Authority:
- [TB-REV-204 successor determination](../Architecture_M6_CP3_TB_REV_204_Successor_Determination_20261130.md): this turn is the tier-neutral sphere quality diagnosis. Its evidence is gathered for the owner's Certified-vs-D1 decision; no tier is decided here.
- [TB-REV-204 independent review](../Architecture_M6_CP3_TB_REV_204_Sphere_Quality_Census_Independent_Review_20261130.md).
- [TB204 execution report](../Architecture_M6_CP3_TB204_Sphere_Quality_Census_Execution_Report_20261130.md): the row-1083 receipt; result `15364252863`.
- DESIGN §2.1 item 10 and §4.9.

CB-240 and CB-241 are Code + Build only, and test-only:
- apply exactly two diffs, in order;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Both diffs apply on HEAD `d74f70f29`.

## `M6-CP3-CB-240-P13-SPHERE-QUALITY-DIAGNOSIS` — implicated faces bound to φ, test only

Diff [`Architecture_M6_CP3_CB240_P13_Sphere_Quality_Diagnosis_Exact.diff`](../Architecture_M6_CP3_CB240_P13_Sphere_Quality_Diagnosis_Exact.diff): SHA-256 `f4dbd2e6bf0d9b4b4425d011272599907b998311d0bc8a64b2c3434f01436431`, 13,473 B, +267/−0.

| Path | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `da6d2e62b9a3c8b6098e381e45b2f8290549228b9b6d1fd50f0f5e6fa98348ca` | `b9f6984aa7280f722c9e8e1f4da97615fba13255492941fefffc3079ca593598` |

**What the diff adds.**
- A test-local `quality_census` helper returns the quad hits, pair hits and opposed faces.
  - It uses the same validator route, pruning and normal definition as row 1083, and reuses row 1083's `self_intersection_issues` and `fan_is_well_conditioned` unchanged.
  - Row 1083's code is not touched.
- One appended test, `AssembledQuadMeshGeometry.SphereQualityDiagnosisBindsImplicatedFacesToPhi`. It recomputes the implicated set (no face id is hard-coded) and prints it as `SphereDiagnosisImplicated`.
- Each implicated face is bound through its vertex origins to the region-local quad(s) with the same global vertex set. One `SphereDiagnosisFace` line per binding prints:
  - the quad's exact unit-square (φ-domain) signed area and minimum corner angle;
  - that area relative to the region's median square area;
  - the 3D area and the four edge lengths;
  - non-planarity, measured as the distance between the lines of the two 3D diagonals;
  - the φ area ratio and its percentile in the region.
- One `SphereDiagnosisRegion` line per region (all 8) prints the φ area ratio's min, p1, p5, median and max.

**φ access route.** The quad disc's unit-square positions come from the public `embed_four_sided_disc_in_unit_square`, through the test helper `region_embedding`. The test asserts that this disc equals the support's disc.

**Definition.**
- The disc is laid out in the square by the fixed embedding, and φ only decides which 3D point each square position lands on.
- So φ's compression shows as a small square area per unit of 3D area. The φ area ratio of a local quad is (square area / 3D area) divided by the region's median of that quotient. Small values mean compression.

**Assertions (non-vacuity only):**
- the recomputed set is non-empty;
- every implicated face binds to at least one region-local quad;
- each region's embedding equals its support's disc.

**Falsifier (stated, not asserted).** If the implicated faces are not in their region's compression tail, meaning not below that region's p5 φ area ratio, the uniform-weight compression hypothesis is rejected.

## `M6-CP3-CB-241-P13-POSITIVE-WEIGHT-COUNTERFACTUAL` — test-side positive-weight φ, test only

Diff [`Architecture_M6_CP3_CB241_P13_Positive_Weight_Counterfactual_Exact.diff`](../Architecture_M6_CP3_CB241_P13_Positive_Weight_Counterfactual_Exact.diff): SHA-256 `3cf879a24a11c31c5b62205cbab3d0d9fcca89d21dcde68bddbf3221c5373788`, 8,421 B, +162/−0. It applies on top of CB-240.

| Path | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `b9f6984aa7280f722c9e8e1f4da97615fba13255492941fefffc3079ca593598` | `4e4d06d2bc9cdec8b9c35b9166a614cbf18f433cfb0ea16c42fa697916fc9cfd` |

**Static feasibility answer: yes, with no product change.**
- `RegionSquareMap` is a plain struct with public fields (`RegionSquareMap.h:57–64`).
- `locate_region_quad_vertices` accepts any map whose region and vertex count match (`RegionQuadSupport.cpp:108–110`) and whose triangle images all have positive area (`:167`). It reads only `map.positions` (`:186`). Nothing else ties it to the product solve.
- The uniform weights are hard-coded only inside `map_region_to_unit_square` (`RegionSquareMap.cpp:222`). That is why the test builds its own map rather than parameterising the product.
- Seams, assembly, mesh and census take the supports through their public APIs.
- The test-side solve is about 90 lines.

**What the diff adds.**
- `mean_value_square_map` keeps the product map's boundary positions and solves the remaining vertices exactly.
  - It uses mean-value weights (Floater 2003): tan(θ/2)/|x_j − x_i| from 3D corner angles, which are positive.
  - Each weight is read as the exact rational its double represents.
  - 3D positions come from the public `evaluate_exact_source_point`.
- One appended test, `AssembledQuadMeshGeometry.PositiveWeightPhiCounterfactualCensusIsPublished`, re-maps regions 1 and 7 only. It then runs quad support, seams, assembly, mesh and the census.
- It prints one `PositiveWeightPhiRegion` line per re-mapped region and one `PositiveWeightPhiCensus` line.

**Assertions:**
- both maps solve, and both supports are located;
- the seams certify and the assembly succeeds;
- the mesh is non-empty.

Counts are printed only, and no tier is asserted.

## Gate: `gates/Architecture_M6_CP3_CB240_CB241_TB205_Sphere_Quality_Diagnosis_Full_Gate_Case_Manifest.tsv`

- Full SHA-256: `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`; 1,087 lines (a header plus 1,086 rows).
- Prefix checks:
  - the first 1,085 lines (header plus rows 1–1084) hash to `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`, the TB204 manifest;
  - the first 1,083 lines hash to `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`.
- Row 1085: `defn-sphere-quality-diagnosis:assembledquadmeshgeometry.spherequalitydiagnosisbindsimplicatedfacestophi`, `directional_compiled_api_tests`, GUARD, PASS.
- Row 1086: `defn-sphere-quality-diagnosis:assembledquadmeshgeometry.positiveweightphicounterfactualcensusispublished`, `directional_compiled_api_tests`, GUARD, PASS.
- RR4: row ids equal their line positions, and identities and binary/test pairs are unique. Neither new identity or test is in the deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81), so membership is 1167.

## `M6-CP3-TB-EXEC-205` — artifact-only gate on the CB-240 + CB-241 package

**Inputs:**
- the CB-240 + CB-241 package;
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the 1086-row manifest above;
- the deferred ledger above;
- comparator: TB204 result `15364252863`, ZIP `01bc2aabeb71dd5352a8bf5ab35d7e5b2f456501303501f7af2b348c7e17712e`.

**Pass criteria:**
- All 1086 rows PASS.
- Rows 1–1084 are N1–N3-equal to TB204 result `15364252863`.
- Receipts at rows 1045, 1050, 1056, 1067, 1072, 1083 and 1084 are byte-identical.
- The new receipts are recorded verbatim:
  - row 1085: `SphereDiagnosisImplicated`, every `SphereDiagnosisRegion` and every `SphereDiagnosisFace` line;
  - row 1086: both `PositiveWeightPhiRegion` lines and the `PositiveWeightPhiCensus` line.
- **Expected cost.** TB204 rows 1083–1084 took 31.5 s together. Row 1085 repeats the census (about the same, plus linear binding work). Row 1086 repeats it once more, plus two exact solves of at most about 21 free vertices and two quad supports.

**Falsifiers.**
- Row 1085:
  - a recomputed implicated set that differs from the TB204 row-1083 receipt means the census is not reproducible. STOP.
  - an implicated face outside its region's p5 compression tail rejects the uniform-weight hypothesis. Record it; this is not a gate failure.
- Row 1086:
  - The row asserts structural success. Floater 2003 guarantees an injective convex-combination map when positive weights map onto the convex square boundary, and keeping the product boundary positions should give identical seam source points.
  - So a RED row 1086 falsifies the test-side counterfactual construction: either the solve, or the boundary-preservation reasoning. It is not a product regression and not evidence about the tier.
  - TB-EXEC-205 records it verbatim, with the printed stage and reason, and routes it to TB-REV-205. Rows 1–1085 are judged independently. Do not adapt.
- Any other row change means the CB changed behaviour outside its scope. STOP.
- Any non-zero process exit.

**Not allowed.** Any product, header or validator change; a tier decision or tier assertion; gate credit before TB-REV-205.

**Verification** (syntax only; this is not compile evidence):
- Both diffs apply in order with `git apply --check` / `git apply` on `d74f70f29`, and reverse-apply to a clean tree.
- `-fsyntax-only` with the earlier flags exits 0 at base, after CB-240 and after CB-241. The 24 location-stripped warnings are identical to base each time.
- The hashes above were computed in a temporary detached worktree, which was then removed. No `git stash` was used.
