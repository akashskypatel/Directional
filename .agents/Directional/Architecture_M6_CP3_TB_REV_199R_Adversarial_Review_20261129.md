# M6-CP3-TB-REV-199R — adversarial review (2026-11-29 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md) accepted the 1041-row gate (TB199R 1041/1041). It discharged TB199-KK2 and MM1–MM2 for the pinned fixtures, accepted the MM3 split premise on the sphere, and froze `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION`.

Its acceptance is **upheld**. This review sharpens the composition contract before that definition freezes code. Two of the frozen phrases would admit a wrong or meaningless certificate, and the definition needs two compile-only CBs, not one.

It is runtime-free.

## Evidence

- **TB199R results:**
  - TB198 → TB199R: 778 exact and 252 N1;
  - TB199 → TB199R, all rows except 1033: 577 exact, 459 N1 and 4 N3;
  - row 1033 has a byte-identical diagnostic prefix; only its two count failures disappear;
  - the row 1040 receipt is identical (1336 triangles, 116 free interior vertices, 26 splits).
- **No exact linear solver for A4 exists.** `GlobalConformityExactSolver` (`src/geometry/GlobalConformityExactSolver.*`) is A3's solver.
- **Canonical exact point factories exist:** `canonical_exact_source_edge_point` and `canonical_exact_source_face_point` (`ExactSourcePath.h:51–102`).

## Findings

**NN1 — "Exact orientation check on every image" must be a check in the plane, not on the surface.**
- A quad's four corners generally lie in different source faces, so no orientation predicate exists for a quad on the surface.
- **What certifies injectivity.** The certificate belongs to the region map φ, which takes the triangulated region onto the unit square. Two conditions together give injectivity by the same degree argument as ED4:
  - every region triangle's image is strictly counter-clockwise;
  - the boundary is mapped homeomorphically onto the square (corners at the square's corners, side vertices strictly ordered along their side).
- **What follows for the quads.** Each quad vertex is φ⁻¹ of a CB-222 position. CB-222 is injective (ED4) and φ is injective, so the composite is injective, and every quad is the φ⁻¹ image of a convex planar cell, which makes it an embedded disc on the surface.
- **Expectation.** Given the MM3 premise, Floater (2003) guarantees the exact solution passes this check. The check is a certificate with a typed refusal, not a step expected to fail.

**NN2 — Exact boundary conformity is the decisive falsifier.**
- Every boundary quad vertex's composed source point must *equal* `breakpoint_source_point(span, ordinal)`. The comparison is identity of canonical `ExactSourcePoint`s, with no tolerance.
- Every corner quad vertex must equal its corner walk node's point.
- This is what makes neighbouring regions share vertices exactly (DESIGN §3, A4: "no shared decision is recomputed"). Without it, a correct-looking interior map could drift its boundary samples.
- Boundary quad vertices sit at j/n_k, which is exactly where the breakpoints map. So the equality should hold by construction and must be asserted.

**NN3 — Points located on a shared edge or vertex must come out canonical.**
- A quad vertex whose image lies exactly on a mapped triangle edge or vertex must give a single canonical `ExactSourcePoint`, whichever incident triangle locates it. Such a point is an edge point or a vertex.
- The guard locates it through every incident triangle and requires the results to be equal.
- A point that falls outside the union of triangles, or inside two triangle interiors, gives a typed refusal (missing or ambiguous location).

**NN4 — Both stages need explicit work budgets.**
- **Solve.** An exact rational elimination costs O(n³). On the sphere n is at most about 25 free vertices per region (116 in total).
- **Point location.** Naive location costs O(T·Q). On the sphere that is about 170 triangles × about 1000 quad vertices per region, roughly 1.4M exact predicates in total.
- **Rule.** Count operations against a documented limit, with a typed `WorkLimitExceeded`. No acceleration structure is needed on the sphere; do not add one.
- HH2 (aggregate size) stays with domain completion.

**NN5 — Split the composition into two narrow CBs and one shared TB.**
- **CB-228, the region map φ.**
  - Boundary square positions (LL4): corners at square corners, breakpoint j of side k at j/n_k, and other boundary vertices evenly spaced strictly inside their breakpoint interval.
  - An exact rational uniform-weight solve for the free vertices, under the NN4 budget.
  - The NN1 certificate: strictly CCW images and a strictly ordered boundary.
  - Typed refusals: `BoundaryNotHomeomorphic`, `SingularSystem`, `ImageNotStrictlyPositive`, `WorkLimitExceeded`.
  - The receipt gives, per region: free vertices, minimum image orientation, and denominator bit length.
- **CB-229, quad vertex support.**
  - Locate every CB-222 quad vertex in φ's image, and return its face-barycentric `ExactSourcePoint` (NN3).
  - Guards: NN2 equality for every boundary and corner quad vertex, every quad vertex located exactly once, and determinism.
  - The receipt gives, per region: quads, quad vertices, located-on-edge and located-on-vertex counts.
- **One TB-EXEC-200** covers both, pinned to the eight sphere regions (MM4). genus_two is refused upstream with `NoCornerSides`.
- **No production caller** and no `RegionCellComplex` wiring. That is the sphere region construction step.

**Upheld from TB-REV-199R:**
- the gate and its comparisons;
- the TB199-KK2 discharge for the pinned fixtures;
- MM3 as the topological premise only, not as a proof of injective composition;
- every carried obligation (O53, HH1, HH2, II5, GG3, O50, O52, B1, B2, J6, D7, O51);
- stable 67/17/50, debt1/deferred81, CP2 491/491.

The N3 normalization on rows 164/172/174/176 is the established complete-record multiset rule. It is not new.

## Turn sequence (realigned)

| # | Turn | Scope |
|---|---|---|
| 1 | `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION` (NEXT, narrowed by NN1–NN5) | Definition only. Freeze CB-228 (region map φ) and CB-229 (quad vertex support) as exact diffs, plus the TB-EXEC-200 manifest. Sphere only. |
| 2 | CB-228 → CB-229 → TB-EXEC-200 → TB-REV-200 | — |
| 3 | DEFN 65B → CB → TB → REV | Reciprocal trace intervals (II5), before any produced disc is accepted. |
| 4 | DEFN four-sided domain completion → CB → TB → REV | O53, HH1, HH2. |
| 5 | DEFN sphere region construction | First production caller: `RegionCellComplex` from CB-229's output. |
| 6 | Rail/cut corners (GG3) → Vase → 65D (O50) → O41 and the switch | — |

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, changing dispatch or the veto, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | None new. The phrase "orientation check on every image" in my TB-REV-198 and TB-REV-199 adversarial sequences was imprecise. NN1 corrects it. |
| Tracker | NN1–NN5 added as composition falsifiers and as the split. No new stable event. |
| Boundary | Runtime-free. No product, test, selector or gate change. |
