# M6-CP3-DEFN-P13-SPHERE-QUALITY-DIAGNOSIS — φ compression binding and positive-weight counterfactual (2026-11-30 UTC)

## Situation

Frozen by the [TB-REV-204 successor determination](Architecture_M6_CP3_TB_REV_204_Successor_Determination_20261130.md). This turn is tier-neutral, and the owner's Certified-vs-D1 decision remains **pending**.

It asks one question: were the 11 faces that the TB204 census implicated, all in regions 1 and 7, caused by the uniform-weight φ compressing those regions?

It freezes two tests-only, compile-only CBs and one gate. It is runtime-free: nothing was built or run, and no product, test or selector bytes change on the branch.

## QD1 — CB-240: bind the implicated faces to φ

New test `AssembledQuadMeshGeometry.SphereQualityDiagnosisBindsImplicatedFacesToPhi`, gate row 1085.

**The implicated set is recomputed, not hard-coded.** A test-local `quality_census` helper reuses CB-238's two helpers unchanged; the CB-238 test body is byte-unchanged.

**What it prints for each implicated face:**
- its region-local quad or quads, through the vertex origins;
- the quad's unit-square position, read through the public `embed_four_sided_disc_in_unit_square`;
- its φ area ratio, and that ratio's percentile within its region;
- its 3D area and edge lengths;
- its non-planarity, measured as the distance between the lines of its two diagonals.

It also prints, for every one of the eight regions, the distribution of the φ area ratio: min, p1, p5, median and max.

**Definition, which I accepted.** The quad grid is fixed in the unit square, and φ⁻¹ places each square point on the source. So the "φ area ratio" of a quad is its square area per unit of 3D area, normalised by its region's median. A small value means φ compresses that area, so the quad is coarse in 3D.

**Assertions.** Non-vacuity only:
- the set is non-empty;
- every face binds to at least one region-local quad;
- each region's embedding equals its support's disc.

**Falsifier, stated in advance and not asserted.** If the implicated faces are not below their region's p5 φ area ratio, the uniform-weight hypothesis is rejected. A rejection is recorded, not treated as a gate failure.

## QD2 — CB-241: positive-weight counterfactual

New test `AssembledQuadMeshGeometry.PositiveWeightPhiCounterfactualCensusIsPublished`, gate row 1086.

**Reachable without a product change.**
- `RegionSquareMap` has public fields (`RegionSquareMap.h:57–64`).
- `locate_region_quad_vertices` checks only the region and position count (`RegionQuadSupport.cpp:108–110`) and that every triangle image has positive area (`:167`).
- Uniform weights are hard-coded only inside the product solve (`RegionSquareMap.cpp:222`).

**How the test builds the map.**
- It re-maps regions 1 and 7 only, selected explicitly by region index; the other six keep their product supports.
- It uses mean-value weights from 3D corner angles, which are positive. Each double weight is read exactly as a rational, and the system is solved exactly. A weight that is not positive and finite refuses the map.
- It keeps the product boundary positions, so seams should be preserved.

**Downstream**, it uses only public product functions (`locate_region_quad_vertices`, `assemble_certified_quad_complex`, `evaluate_exact_source_point`, `assembled_quad_mesh`). It then runs the CB-238 census and prints the receipt, including how many vertices moved.

**Assertions:**
- support, seams and assembly all succeed structurally;
- exactly two regions are re-mapped;
- the mesh is non-empty.

It asserts no tier. A RED in row 1086 falsifies the test-side counterfactual construction, not the product, and goes to TB-REV-205. The other rows are judged independently.

**My review correction.** The first manifest treated a refusal in row 1086 as a recorded outcome, while the test asserts success. The manifest now says a refusal makes the row RED, and that RED falsifies the counterfactual construction, not the product.

## QD3 — Frozen successors

The exact identities are in the [exact manifest](gates/Architecture_M6_CP3_CB240_CB241_TB205_Sphere_Quality_Diagnosis_Exact_Manifest.md) (`08d2c01d…ec6d6`).

| CB | Diff | SHA-256 | Size | Test file |
|---|---|---|---|---|
| CB-240 | [`…CB240_P13_Sphere_Quality_Diagnosis_Exact.diff`](Architecture_M6_CP3_CB240_P13_Sphere_Quality_Diagnosis_Exact.diff) | `f4dbd2e6bf0d9b4b4425d011272599907b998311d0bc8a64b2c3434f01436431` | 13,473 B, +267/−0 | `SurfaceCellTracingDisplayTests.cpp` `da6d2e62…48ca` → `b9f6984a…3598` |
| CB-241 (on CB-240) | [`…CB241_P13_Positive_Weight_Counterfactual_Exact.diff`](Architecture_M6_CP3_CB241_P13_Positive_Weight_Counterfactual_Exact.diff) | `3cf879a24a11c31c5b62205cbab3d0d9fcca89d21dcde68bddbf3221c5373788` | 8,421 B, +162/−0 | `b9f6984a…3598` → `4e4d06d2…9cfd` |

**Gate.**
- 1086 rows; TSV `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`.
- Its first 1085 lines equal TB204's `3c9d18ef…43cc`.
- Membership is 1167.
- **RR4 is asserted:** all ids, identities and pairs are unique, and neither new pair is deferred.

**TB-EXEC-205:**
- All 1086 rows pass.
- Rows 1–1084 are N1–N3-equal to TB204 result `15364252863`.
- Receipts 1045, 1050, 1056, 1067, 1072, 1083 and 1084 are byte-identical.
- The receipts of rows 1085 and 1086 are recorded verbatim.

**Verification** (an independent Haiku pass, syntax only; this is not compile evidence):
- All hashes, sizes and the test-file chain match.
- The two diffs apply in order on `3620d6234` and reverse-apply exactly. They only append, and touch one file.
- `-fsyntax-only` gives 0 errors, and the 24 warnings are unchanged.
- The TSV prefix is identical, nothing is duplicated, and nothing is deferred.
- No literal face ids, no assertion of the hypothesis or of a tier, positive-weight refusal at B:67, no plan IDs, and no product, header or CMake change.
- I confirmed that region 1 and 7 are selected explicitly (B:128).

## Turn sequence

1. `M6-CP3-CB-240-P13-SPHERE-QUALITY-DIAGNOSIS` — NEXT. Compile only.
2. `M6-CP3-CB-241-P13-POSITIVE-WEIGHT-COUNTERFACTUAL`. Compile only.
3. TB-EXEC-205, then TB-REV-205. Then the owner's Certified-vs-D1 decision, asked with this evidence.
4. Depends on the owner's answer:
   - **if Certified:** a quality-mechanism DEFN under the exact injectivity certificate, informed by CB-241, then CB, TB and REV;
   - **if D1:** the item-10 misses are named, and items 1–9 are verified inside 65D.
5. DEFN P13 staged resource admission (UU1/HH2), then CB, TB and REV.
6. DEFN 65D per-disc dispatch: option-off first, then TB (timing on 27 rows), then REV, then the flip. UU3 must be resolved before the flip.
7. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, deciding the tier without the owner, changing dispatch or the veto outside step 6, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | TB-REV-204's diagnosis is frozen in QD1 and QD2. UU1, UU3 and OO4 are carried. |
| Owner questions | Certified-vs-D1 is still pending. It will be asked after TB-REV-205. |
| Boundary | Runtime-free. Definition, frozen diffs and manifest only. |
