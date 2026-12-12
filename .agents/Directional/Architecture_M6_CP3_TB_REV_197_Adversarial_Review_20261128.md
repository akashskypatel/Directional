# M6-CP3-TB-REV-197 — adversarial review (2026-11-28 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_197_Four_Sided_Disc_Planar_Embedding_Independent_Review_20261128.md) accepted the 1023-row test gate and the isolated exact unit-square embedding. It confirmed ED1–ED5, with its own bilinear Jacobian proof. It also showed two limits:
- the verifier is not a topology certificate (a disjoint unit quad passes);
- row 1020 does not discharge HH1.

It froze `M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN`. Its acceptance is **upheld**. This review:
- corrects one of my own claims;
- shapes the fill domain around its only consumer;
- fixes the arithmetic reading;
- splits the successor into narrower turns.

It is runtime-free.

## Evidence

A Haiku agent did a read-only census at `f28946fdd`; nothing was built or run.
- **Fragment data.**
  - `SurfaceCutGraphFaceCertificate` (`SurfaceCutGraph.h:57–74`) holds orbit, counts, anchor arc and disc flag. It holds no points.
  - A fragment is an orbit of oriented arcs (`EmbeddedGraphTopology.h:~112`).
  - Exact crossings exist as `CutCrossingBinding {key, ExactUnitParameter, node}` and `CarrierContactBinding` (`:~55–79`).
  - No fragment polygon is stored.
- **Breakpoint evaluation.** The only evaluator is `edge_arc_schedule` (`SurfaceCellTracing.cpp:14852–14935`), in the legacy accepted-cut path. It handles **edge pieces only**. The baseline validator checks numerators only.
- **Corner sides.** `RegionCornerSides {region, corners{node, scheduleSide, quarterTurns}, sides{firstScheduleSide, scheduleSideCount, count}}` (`GlobalConformityBaseline.h:425–450`).
- **Degeneracies.**
  - Slides along a carrier edge (`SurfaceCellTracing.h:1465`) and exact vertex hits (`:1262`) exist.
  - A2a′ excludes cuts on slide carriers.
  - No code handles zero-area fragments.
- **Exact types.**
  - Face points are barycentric `FieldExactRational` (`ExactSourcePath.h:32–35`).
  - Mesh vertices are IDs; their positions are `double` in `TriMesh`.
  - `ExactGeometry.h` has `signed_face_area`.
- **Existing placement code.** Legacy placement projects 3D targets by BVH (`PureQuadCompletion.cpp:304`). No code charts or unfolds a region.
- **Sphere fixture.** `sphere_prescribed.obj` has **98 vertices and 192 faces**.

## Findings

**JJ1 — Correction: HH1 was not discharged (my error).**
- My [embedding DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md) closeout said "HH1 applied to the new rows".
- Row 1020 checks the embedding of each input, but the producer itself decides which inputs are in the domain. TB-REV-197 is right.
- HH1 stays with the domain-completion DEFN.

**JJ2 — Shape the fill domain around its only consumer, the composition map.**
- **What every route needs.** All three routes below need the same object: an exact triangulated disc.
  - Its vertices are exact face-barycentric source points.
  - Its boundary vertices are the walk nodes, every A3 breakpoint, and every point where a trace crosses or touches a mesh edge.
  - Its interior vertices are the mesh vertices inside the region.
  - It carries the side assignment from `RegionCornerSides`.
- **No 3D geometry is needed for injectivity.**
  - A uniform-weight convex-combination map needs only the combinatorics and the boundary positions.
  - Locating a point inside a mapped triangle gives that point's exact barycentric coordinates in its source face. So every quad vertex becomes an exact `ExactSourcePoint`.
  - The `double` mesh coordinates matter only for quality, which §4.9 keeps separate.
- **Missing premise.** No triangle may have all three vertices on one square side, with a corner counting for both of its sides.
  - A triangle like that maps to a degenerate image under *any* solver. It is the triangulation counterpart of Floater's no-dividing-edge condition.
  - It arises naturally when breakpoints split one straight piece of a trace inside a face. Fanning to that piece's other vertices then gives collinear triangles.
  - The fill domain must therefore know the side assignment, and must check this premise with a typed refusal.

**JJ3 — Breakpoint evaluation is partial, duplicated and has the wrong owner.**
- `edge_arc_schedule` evaluates edge pieces only. Most trace pieces cross face interiors.
- Under A4D3, the schedule lookups belong to the A3 module. O50 already records this function as the duplicate.
- **Fix: one A3-module function from `ConformityBreakpointLocation` to `ExactSourcePoint`.**
  - On a face piece it interpolates the barycentric coordinates between the piece's ends. This is exact, because a piece is straight in its face's barycentric coordinates.
  - On an edge piece it uses the edge parameter.
- **Falsifiers:**
  - ordinals 0 and n land exactly on the span's ends;
  - reversing the span maps ordinal j to n−j at the same point (D7b);
  - every point lies on its piece;
  - points are strictly ordered along the span;
  - on edge pieces the result equals `edge_arc_schedule`.

**JJ4 — The arithmetic reading needs no owner question.**
- §5.1's stop condition is specifically "any proposed change that introduces a **global** factorization into the default path". It also says "A4 is local and parallel per region".
- **Default route (A).** Each region gets an exact rational uniform-weight solve, under an explicit work budget, with a typed refusal.
  - DESIGN already routes budget exhaustion to D3 (§ near l.847).
  - On the sphere each region has tens of interior source vertices, so this is cheap.
- **(B)** A floating-point solve followed by exact certification, falling back to D2/D3. It is not needed.
- **(C)** A linear-time combinatorial convex drawing with a prescribed convex outer polygon, after Chiba, Yamanouchi and Nishizeki (1984). This is the solve-free successor if the budget turns out to bind on fine meshes.
- The composition DEFN freezes (A). The owner may override.
- Uniform weights ignore the metric, so distortion is a carried quality item (A8/M7), not an injectivity item.

**JJ5 — Degenerate fragments and the coverage oracle.**
- Slides along mesh edges exist on the sphere: they are the arrivals' final radial-edge slides.
- Slivers 2 and 4 lie between nearly coincident traces.
- Nothing proves that every fragment has positive area.
- **Exact, independent coverage oracle.**
  - For every source face, the barycentric signed areas of all its fragments, summed over all regions, equal that face's area.
  - Every fragment is positive.
- Measure this on the sphere and genus_two *before* designing the triangulation (RA-192 lesson: prove where a representation fails before rewriting it).

**Upheld:**
- the gate (1023/1023; 762 exact, 257 N1);
- ED1–ED5 within UC4;
- the ED4 topology premise. A8 owns the whole-mesh topology check, and A4 keeps producer-certified discs.
- O53, HH1, HH2, the 65B placement, and the stable 67/17/50 count.

## Turn sequence (realigned)

| # | Turn | Scope |
|---|---|---|
| 1 | `M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN` (NEXT, narrowed) | Freeze two compile-only CBs and one shared TB. **CB-223**: the A3-module breakpoint location evaluator (JJ3), with its falsifiers. **CB-224**: exact region fragment polygons assembled from A2a′ orbits, plus the per-face exact coverage oracle and sphere/genus_two receipts. The receipts are fragments per region, zero-area or collinear fragments, and slide pieces. No triangulation, no map. |
| 2 | CB-223 → CB-224 → TB-EXEC-198 → TB-REV-198 | — |
| 3 | DEFN fill-domain triangulation and boundary binding → CB → TB → REV | Insert breakpoints and assign sides. JJ2 premise checked with a typed refusal. Shaped by the TB198 degeneracy evidence. |
| 4 | DEFN region composition → CB → TB → REV | Route (A) under JJ4. Point location gives quad-vertex face-barycentric support. Exact orientation check on every mapped triangle and quad. |
| 5 | DEFN 65B → CB → TB → REV | Before any produced disc is accepted. |
| 6 | DEFN four-sided domain completion → CB → TB → REV | O53, HH1, HH2. |
| 7 | DEFN sphere region construction | First production caller (`RegionCellComplex`). |
| 8 | Rail/cut corners (GG3) → Vase → 65D → O41 and the switch | — |

Not allowed in any of these: changing A3 counts or breakpoints, deleting slivers, B1 or fallback repair, changing dispatch or the veto, or promoting CP3/497/D0/H4.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | The HH1 overclaim in the embedding DEFN closeout (JJ1). That record now carries a correction note. |
| Tracker | Note against HH1 that it is not discharged. JJ3 noted under O50 (breakpoint evaluator duplicate). JJ5 coverage oracle added to the fill-domain falsifiers. No new stable event. |
| Boundary | Runtime-free. No product, test, selector or gate change. |
