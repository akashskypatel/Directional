# M6-CP3-DEFN-P13-A4-DISC-EMBEDDING — A4 disc embedding, slice 1 (2026-11-28 UTC)

## Situation

[TB-REV-196 adv.](Architecture_M6_CP3_TB_REV_196_Adversarial_Review_20261128.md) narrowed this definition. It settles:
- who owns interior vertex placement (II3);
- the embedding route and its arithmetic (II4).

It freezes only slice 1, an exact planar embedding of the accepted four-sided disc. It is runtime-free: nothing was built or run, and no product, test or selector byte changes on the branch. The frozen diff, the gate manifest and the static checks are described in §ED6.

## ED1 — Ownership (II3)

- **What DESIGN says.**
  - DESIGN §3: A4 publishes `RegionCellComplex`, and A7 publishes source-attached geometry from A0 and A6.
  - DESIGN §5.1: "A4 is local and parallel per region. A5–A9 are combinatorial."
  - No stage may write into an earlier stage's object (§3).
- **Decision.**
  - A7 has no local solve and reads no region data, so it cannot choose where interior vertices go.
  - The per-vertex exact source support is decided in A4 and carried by `RegionCellComplex`.
  - A7 only evaluates that support into geometry, so there is a single writer.
- **The planar positions** in slice 1 are an internal intermediate of A4. They are not a published product.

## ED2 — Route and arithmetic (II4)

- **What DESIGN says.**
  - §5.1 says the default path "contains no global linear system and no numeric factorization".
  - §4.9 names Tutte's barycentric embedding as *one* route to an injective map without optimization.
  - The barycentric A4 row of §16.2 belongs to Pipeline A, the optional future path. It is not normative for Pipeline B.
- **Decision for the combinatorial disc.** No solve is needed. The disc is built from rectangular grid blocks, so a closed-form exact placement exists (ED3).
  - No linear system, no iteration and no floating point.
  - Exact GMP rationals throughout; the denominators stay small (ED6).
  - This avoids the Tutte premise questions (weak convexity, same-side chords) and the bit growth of an exact solve.
- **Target.** The unit square.
  - Side k runs from square corner k to corner k+1, counter-clockwise from (0,0).
  - Its j-th boundary vertex sits at parameter j/n_k.
- **Contract for the later composition slice.**
  - The region-to-square map must place each A3 breakpoint (D7b, non-uniform along its arc) at the matching uniform position j/n_k on the square.
  - All non-uniformity is then absorbed by that map, and A3 breakpoints are never moved.
  - Whether that map needs a local solve, and whether §5.1 allows it, is decided in that slice's DEFN. If it needs a factorization, that is a question for the owner.

## ED3 — Closed-form placement

- **Grid:** bilinear placement at (i/a, j/b).
- **Pentagon–triangle (UC4).**
  - The glue side is the straight chord X1–X5. Both of its ends are boundary vertices (`FourSidedDiscQuadrangulation.cpp:193`, `:229–230` at CB-221).
  - So the three-block fan fills the corner triangle (X5, corner, X1), and the five-block fan fills the convex pentagon that remains.
  - Every side piece and spoke is divided evenly. Because g1 + g4 = hu + hv, the two fans agree on the chord.
  - Each hub sits at the exact centroid of its spoke ends.
  - Each block (hub, Eᵢ, Xᵢ₊₁, Eᵢ₊₁) is filled bilinearly from its four corners.
- **Why the map is injective.**
  - Each fan polygon is convex, and every spoke end lies strictly inside one of its sides, at least one edge from each end.
  - So the spoke ends form a convex inscribed polygon that contains their centroid, and every block quadrilateral is strictly convex.
  - A bilinear map of a strictly convex quadrilateral is injective and has straight iso-lines. So every cell is a strictly convex counter-clockwise quad, and adjacent blocks get identical points along the side they share.

## ED4 — Independent exact verifier

`verify_planar_quad_disc_in_unit_square(quads, boundary, sideStarts, positions)` uses its own arithmetic and never calls the placement code. It returns a typed failure, never a bool:
- `MalformedInput`;
- `BoundaryPositionMismatch` (the failing boundary index);
- `CellNotStrictlyConvex` (the failing quad, checked by four exact corner orientations > 0);
- `AreaMismatch` (the sum of signed areas is not 1).

**Why these checks prove injectivity.** For a consistently oriented quad disc whose boundary image runs around the square once, the number of cells covering a point, counted with orientation, equals the boundary's winding number about that point. Every cell counts +1, so the map is injective.

The verifier does not re-check the combinatorial disc topology. That is the producer's contract, and the CB-221 structural checker tests it.

## ED5 — API and boundary

- **API.**
  - `embed_four_sided_disc_in_unit_square(sides)` returns either `EmbeddedFourSidedDisc {disc, positions}` or the existing failure.
  - It fails exactly when `quadrangulate_four_sided_disc` fails.
  - Positions are `FourSidedDiscPoint {ENumber x, y}`.
  - CB-221's structs and functions are unchanged.
- **Accepted deviations from the authoring brief.**
  - Positions are filled in by the same internal builder, behind an off-by-default flag. This avoids a second copy of the topology code. Row 1020 asserts that the disc is identical for every tuple.
  - The header includes the existing `ENumberGMP.h`, which three public headers already include. This brings three warnings that live in that header, and none from new code.
- **Not included.**
  - No production caller.
  - HH2: the 2^16 side cap is not a resource bound; this is carried to the domain-completion DEFN.
  - O53, the domain gap, is carried there as well.

## ED6 — Frozen successor

The exact identities and the TB-EXEC-197 contract are in the [exact manifest](gates/Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Exact_Manifest.md).

| CB | Diff | SHA-256 | Size | New gate rows |
|---|---|---|---|---|
| CB-222 | [`…CB222_P13_Four_Sided_Disc_Planar_Embedding_Exact.diff`](Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Exact.diff) | `3752b0b92ac33e56a64e00531a0a84ff1d49b0d94aebad7794df92fb4d73100d` | 27,130 B, +479/−21 | 1020 `EveryInDomainBoxInputEmbedsInTheUnitSquare`, 1021 `SphereRegionSchedulesEmbedInEverySymmetry`, 1022 `PlanarQuadDiscVerifierRejectsEachTamper`, 1023 `RepeatedEmbeddingsGiveExactlyEqualPositions` |

What the new rows test:
- **Row 1020** asserts every in-domain tuple of [1,10]^4 individually, 2300 in total. Each embeds, its disc equals the quadrangulation, and the verifier accepts it. Inputs outside the domain fail exactly as the quadrangulation does.
- **Row 1021** covers the three sphere schedules in all eight symmetries.
- **Row 1022** tampers the embedded (30,35,35,32) disc. Each tamper must give its own typed failure:
  - reflecting an interior vertex gives a cell that is not convex;
  - shifting `boundary[1]` gives a boundary mismatch;
  - reversing quad 0 gives a cell that is not convex;
  - an out-of-range id gives malformed input;
  - dropping a quad gives an area mismatch. Every remaining cell is still convex, so only the area check can catch it.
- **Row 1023** checks that repeated calls give exactly equal positions.

**Authoring and verification.** An Opus sub-agent wrote the diff against ED1–ED5, and I reviewed the API, the placement and the verifier. Two independent Haiku checks follow.

**Independent static check of the rule** (scratch Python, exact `Fraction`, before the diff existed):
- All 2,324 runs pass: the 2,300 in-domain tuples plus the three sphere schedules in eight symmetries, 119,753 quads in all.
- Every check holds: strictly convex counter-clockwise cells, the boundary, chord and hub points, the points on shared block sides, and an area sum of exactly 1.
- The largest denominator is 20 bits. The smallest corner orientation is 1/36750, at (30,35,35,32).
- A negative control (perturbing the chord spacing) failed as it should.

This checks the rule, not the C++ code. TB-EXEC-197 is the first execution of the C++.

**Diff verification** (independent Haiku pass, syntax only; this is not compile evidence):
- The diff applies on `a4269fd7d` and reverse-applies exactly. Its hash, size and line counts match.
- All six pre- and postimage hashes match the manifest.
- `-fsyntax-only` gives 0 errors at both pre and post.
- Warnings go from 0 to 3 per file, all inside `ENumberGMP.h` (2 × `-Wunused-parameter`, 1 × `-Wdeprecated-copy`). None are in new code.
- No plan identifier appears in the added code.
- The failure order of `quadrangulate_four_sided_disc` is preserved (post `:344–362`).
- The path that does not embed creates no positions, and vertex numbering is unchanged.
- The four existing tests are byte-unchanged.

**Gate manifest:** 1023 rows, SHA-256 `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`. Its header plus rows 1–1019 equal TB196's `6c8be9c2…833b`, and membership is 1104.

## Turn sequence

1. CB-222 — NEXT. Compile only.
2. TB-EXEC-197, then TB-REV-197.
3. DEFN fill domain (A4D2 part 3).
4. DEFN region composition (ED2 contract).
5. DEFN 65B.
6. DEFN four-sided domain completion (O53, HH1, HH2).
7. DEFN sphere region construction.
8. Rail/cut corners → Vase → 65D → O41 and the switch.

Steps 3 to 6 each run CB, then TB, then review.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | II3 is decided (ED1) and II4 is decided (ED2, ED4). II2's split is honoured: slice 1 only. HH2 and O53 are carried. **Correction ([TB-REV-197](Architecture_M6_CP3_TB_REV_197_Four_Sided_Disc_Planar_Embedding_Independent_Review_20261128.md); [adv.](Architecture_M6_CP3_TB_REV_197_Adversarial_Review_20261128.md) JJ1):** this row first said HH1 was applied. Row 1020 checks the embedding of each input, but the producer decides domain membership, so HH1 is **not** discharged. |
| Owner questions | None for slice 1. The local solve for the composition slice may need one (ED2). |
| Boundary | Runtime-free. Definition, frozen diff and manifest only. |
