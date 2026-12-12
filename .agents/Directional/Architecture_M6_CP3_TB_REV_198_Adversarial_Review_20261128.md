# M6-CP3-TB-REV-198 — adversarial review (2026-11-28 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_198_Region_Fill_Domain_Independent_Review_20261128.md) accepted the 1030-row test gate. It opened three gaps in the oracles I froze in the [fill-domain DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Fill_Domain_20261128.md):
- **KK1:** area sum plus simple rings is not a partition proof;
- **KK2:** face-piece fractions are not pinned;
- **KK3:** set equality loses multiplicity, and edge pieces are excluded.

It froze `M6-CP3-DEFN-P13-A4-DISC-FILL-TRIANGULATION` with one bounded CB. Its acceptance and KK1–KK3 are **upheld**.

This review:
- owns the two oracle errors;
- splits the monolithic successor;
- adds the dividing-edge obstruction that the triangulation must handle;
- moves the boundary-position rule to its single owner.

It is runtime-free.

## Evidence

- **TB198 result `15281799637`** (ZIP `a497c365…1620`).
  - 1030/1030 pass.
  - Of 1023 inherited rows, 791 are exact and 232 differ only in elapsed times (N1).
- **Row 1029 receipt** (verbatim in the TB198 report):
  - sphere: 8 regions, 294 fragments, `53,32,16,46,16,46,53,32`;
  - genus_two: 14 regions, 244 fragments;
  - both fixtures: `zeroArea=0 collinear=0 faceInteriorWalkNodes=0`;
  - `slideTouching` is 20 on the sphere and 0 on genus_two.
- **Corner sides.** CB-220 publishes them on the sphere only. genus_two reports `unsupported-arc-kind` (GG3).

## Findings

**LL1 — My errors: KK1 and KK2 are defects in oracles I specified.**
- FD2 called "area sum = face area, rings closed, CCW, simple" an "exact coverage oracle", and JJ5 called it "exact, independent". TB-REV-198's two-half-rings counterexample disproves that.
- FD1's guards (ends, order, on-piece, reversal) do not constrain the fraction on a face piece. A monotone, symmetric warp passes all four.
- No product RED was observed. The repairs are test-only, and every existing assertion is kept.

**LL2 — The frozen successor bundles two independent changes. Split them.**
- TB-REV-198's NEXT_TURN puts three things in one bounded CB:
  - repairing the oracles of the accepted CB-223/CB-224;
  - a new product, the triangulation and side binding;
  - its resource limit.
- These can be tested independently, and the triangulation consumes the fragment partition. So the partition must be proved first, or a triangulation defect and a partition defect cannot be told apart.
- **The split:**
  - **CB-225, test only.** Strengthens KK1–KK3 against the unchanged CB-223/CB-224 products, as new rows alongside the old ones.
    - **KK1:** exact segment incidence. Every interior directed piece and edge interval is used once in each direction. Each face-triangle edge is covered exactly once by the outer intervals. No two rings cross or overlap.
    - **KK2:** every face-piece breakpoint equals the scheduled numerator over denominator, checked independently. The witnesses include an interior ordinal that is not the midpoint.
    - **KK3:** counted directed occurrences, edge pieces (slides, rails, cuts) included, against the planned walk.
    - Negative witnesses: a duplicated half-ring of equal area, and a symmetric warp. Each must fail for its intended reason.
  - **CB-226, triangulation and side binding** (LL3, LL4).
  - **One shared TB-EXEC-199.**

**LL3 — The dividing-edge obstruction is the real premise, and it is stronger than JJ2.**
- **Why.** The region boundary maps to a *weakly* convex square, because side vertices are collinear. Floater (2003) then requires that no interior edge has both endpoints on the same straight side. Such an edge, and every triangle it bounds that has all its vertices on that side, maps to a degenerate image under *any* positive weights.
- **JJ2 is a special case.** A triangle with all three vertices on one side has at least one interior edge whose endpoints lie on that side.
- **Where such edges arise:**
  - a mesh-edge interval whose two endpoints are both trace crossings on the same side;
  - a fragment diagonal between two breakpoints of one boundary piece.
- **Rule.**
  - Every interior edge with both endpoints on one logical side (a corner counts for both of its sides) is split at its exact midpoint, which becomes a free interior vertex.
  - Fragments are triangulated so that no diagonal joins two vertices of the same side.
  - Anything that remains gets the typed refusal `DividingEdgeOnOneSide`.
- **Receipt counts:**
  - interior edges with both ends on the boundary, split into same side and different sides;
  - splits made;
  - triangles;
  - free interior vertices per region.
- **Fragment shape.** Fragments are convex on both fixtures, since there are no walk nodes inside a face. In general they are only guaranteed simple, because a singular walk node inside a face can make a reflex fragment angle. So triangulation uses exact ear clipping in barycentric coordinates, and it never assumes convexity.
- **Arithmetic.** All exact, with no doubles. The work is bounded by the fragment ring sizes, and a typed refusal applies past an explicit limit.

**LL4 — Square positions belong to the composition map, not to the triangulation.**
- The triangulation binds three things:
  - each boundary vertex's logical side (from `RegionCornerSides`) and its cyclic order;
  - each corner;
  - each A3 breakpoint, inserted exactly once, at its CB-223 point, and only on the region's side of its piece.
- It assigns no square coordinates. The rule for placing boundary vertices that are not breakpoints belongs to the composition DEFN (ED2), so that it has a single writer.
  - Recommended rule: space them evenly inside their breakpoint interval, which is exact and monotone.
- Regions without corner sides (genus_two, GG3) are triangulated without binding, and the binding step refuses them with a typed reason. Binding is therefore exercised on the sphere only.

**LL5 — What the receipt does and does not settle.**
- `zeroArea=0` and `collinear=0` on both fixtures mean degenerate fragments need no handling path yet. A typed refusal stays.
- The 20 sphere fragments that touch a slide are exactly where KK3's edge-piece binding matters. CB-225 must cover them.
- Sliver regions 2 and 4 have 16 fragments each, so their fill domain exists and is not empty. O52 remains a quality item.

**Upheld from TB-REV-198:**
- the gate;
- the FD1 and FD2 implementations as built;
- KK1–KK3 as obligations;
- all carried items (O53, HH1, HH2, JJ4, ED4, II5, GG3, O50, O52);
- stable 67/17/50, debt1/deferred81, CP2 491/491.

## Turn sequence (realigned)

| # | Turn | Scope |
|---|---|---|
| 1 | `M6-CP3-DEFN-P13-A4-DISC-FILL-TRIANGULATION` (NEXT, narrowed) | Freeze **CB-225** (test-only KK1–KK3 oracles plus negative witnesses, LL2) and **CB-226** (exact triangulation and side binding under LL3 and LL4, with receipt and typed refusals), plus one shared **TB-EXEC-199** manifest. No square positions, no map, no production caller. |
| 2 | CB-225 → CB-226 → TB-EXEC-199 → TB-REV-199 | — |
| 3 | DEFN region composition → CB → TB → REV | Boundary square positions (LL4) and an exact uniform-weight solve under a work budget (JJ4). Point location gives face-barycentric quad vertices. Exact orientation check on every image. |
| 4 | DEFN 65B → CB → TB → REV | Reciprocal trace intervals (II5). |
| 5 | DEFN four-sided domain completion → CB → TB → REV | O53, HH1, HH2. |
| 6 | DEFN sphere region construction | First production caller (`RegionCellComplex`). |
| 7 | Rail/cut corners (GG3) → Vase → 65D (O50) → O41 and the switch | — |

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, changing dispatch or the veto, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | The FD1 and FD2 oracle claims and the JJ5 wording (LL1). |
| Tracker | KK1–KK3 owned by CB-225. LL3's `DividingEdgeOnOneSide` premise replaces JJ2. LL4 position ownership moves to composition. No new stable event. |
| Boundary | Runtime-free. No product, test, selector or gate change. |
