# M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING — definition (2026-12-04 UTC)

## Situation

This turn defines one shared spoke choice and one hub5 placement rule inside the certified pentagon-triangle family. It freezes two exact diffs as independently testable slices:
- **CB-260:** product, plus the disc and admission rows;
- **CB-261:** the sphere chain and census row registration.

It also freezes a 22-row slice TSV, a 1127-row full-gate TSV and their manifest.

The turn was runtime-free: nothing was built, linked or run, and `-fsyntax-only` is not compile evidence. Every number below labelled "model" comes from an exact rational model of `pentagon_triangle`, run with `python3 -I` outside the repo. It is a prediction, not evidence; under the old rule it reproduces TB218's layouts and u-v block values exactly.

**Authority:**
- the [TB-REV-218 adversarial review](Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md): AR1–AR9 and its turn split are binding, except for the corrections in D9;
- the [TB-REV-218 independent review](Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md);
- [TB-EXEC-218](Architecture_M6_CP3_TB218_Four_Sided_Disc_Embedding_Shape_Census_Execution_Report_20261203.md), result `15780961441`: the comparator;
- the [shape census definition](Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md) (D2, the layout derivation);
- the Review acceptance of this definition's design note, with its hybrid check (D10).

**Abbreviations:**
- F = `src/geometry/FourSidedDiscQuadrangulation.cpp`;
- H = its header;
- S5 = `src/geometry/PentagonTriangleSpokes.h` (new);
- Q = `src/geometry/QuadAssemblyResourceAdmission.cpp`;
- T = `tests/SurfaceCellTracingDisplayTests.cpp`;
- U = `tests/FourSidedDiscQuadrangulationTests.cpp`.

Line numbers are post-image.

## Design

### D1 Spoke choice (one function, S5)

**Notation.** For canonical sides (A, B, C, D) of the first fitting rotation:
- S = (C+D−A−B)/2 and δ = (C−D+B−A)/2;
- the family leaves x = g1, y = g4 and g5 free;
- g3 = A−x, g2 = B−y, hg = S−g5, hv = x+δ, hu = y−δ (F:17–35).

**Positivity intervals:**
- x ∈ [max(1, 1−δ), A−1];
- y ∈ [max(1, 1+δ), B−1];
- g5 ∈ [1, S−1].

They are non-empty exactly on the stated domain: A ≥ 2, B ≥ 2, C+D ≥ A+B+4 and A+B ≥ |C−D|+4.

**Rule.**

```
g5 = 1                                   (hg = S - 1, as before)
if 1 <= D-B-1 <= A-1 and 1 <= C-A-1 <= B-1:   x = D-B-1, y = C-A-1   (balanced)
else:                                          x = A-1,   y = B-1     (the previous extremes)
```

- **Balanced branch.** hv = x+δ = hg and hu = y−δ = hg, so the triangle is count-equilateral: three hg × hg blocks in the corner. Its legs, 2·hg steps on C and on D, keep the side spacing. The long spokes g2 and g3 run almost the full sides B and A.
- **Model effect** on the six sphere discs (all balanced), interior edges:

  | Measure | Before | After |
  |---|---|---|
  | Deviation from the nearest square axis, P50 | 22.22° | 2.98° |
  | Deviation from the nearest square axis, P95 | 44.40° | 7.23° |
  | Edge ratio to side spacing, P99 | 9.02 | 2.13 |

- **Fallback branch.** Where balancing would need clamping, the spokes are exactly the previous choice. D10 shows why.
- **Unchanged:**
  - the rotation order (first r in 0..3 that fits, F:378);
  - the family;
  - the irregular-vertex count;
  - the domain;
  - the header theorem.

**Proof that the rule picks inside the intervals for every in-domain input:**
- **Balanced branch.**
  - x ∈ [1, A−1] by the condition, and x = hg−δ ≥ 1−δ because hg = S−1 ≥ 1 (S ≥ 2 in the domain). So x is in its interval.
  - The same argument holds for y, with δ replaced by −δ and A by B.
  - hv = hu = hg ≥ 1.
- **Fallback branch.** x = A−1 and y = B−1 are the upper ends of non-empty intervals. In particular hv = A−1+δ ≥ 1 ⟺ A+B ≥ D−C+4, and hu = B−1−δ ≥ 1 ⟺ A+B ≥ C−D+4.
- **g5.** g5 = 1 ≤ S−1.

**Overflow.** Every value is formed without overflow, given the precondition that A+B and C+D are representable and the rotation fits:
- B+2 ≤ A+B and A+2 ≤ A+B;
- hv and hu in the fallback are halved from A+B−2−|C−D| ≥ 2 and are at most A+B−3.

The construction is bounded by the side cap. The admission checks A+B, C+D and the fit before calling S5 (Q:43–50).

### D2 Geometry: hub5 rule; everything else unchanged

**Unchanged:**
- boundary positions (`along`, F:275–292), side counts and A3 counts;
- the glued side, the straight chord X1→X5 divided evenly;
- spokes and side pieces divided evenly (`path`);
- block interiors filled bilinearly from their corners (`block`);
- vertex creation order, so hub5 = 6 and hub3 = 7 locally;
- hub3 at the centroid of onGlued, onU, onV.

X1 and X5 move only because the counts move.

**Changed.** hub5, previously the centroid of e1..e5, is now the exact intersection of lines e1e3 and e2e4: hub5 = e1 + t(e3−e1), with t = ((e2−e1) × (e4−e2)) / ((e3−e1) × (e4−e2)) (F:299–311).
- **Reason.** On the balanced sphere discs, the centroid hub5 gives square minimum angle about 21.5° and P5 about 66°. The diagonal rule gives 35.90° and 78.8° (model).

**Convexity for all in-domain inputs** (F:235–245, H:117–125). No input is covered only per instance.
1. **The fan polygons are strictly convex.** Pentagon X1..X5 has X2..X4 at square corners and X1, X5 strictly inside sides D and C. The triangle is X5, freeCorner, X1.
2. **The spoke ends are in strictly convex position.** Each lies strictly inside a distinct consecutive side, because every count is ≥ 1. A line meets the boundary of a strictly convex polygon in at most two points, so no three spoke ends are collinear.
3. **Each hub is strictly inside its spoke-end polygon.**
   - The diagonals of the strictly convex quad e1e2e3e4 cross strictly inside it, so the denominator is non-zero, and that quad lies inside the pentagon e1..e5.
   - A non-degenerate triangle's centroid is strictly inside it.
4. **Block quads are strictly convex.** For block quad (hub, e_i, X_{i+1}, e_{i+1}), the four left turns come from: the hub strictly left of the sides carrying e_i and e_{i+1}; the strict corner at X_{i+1}; and the hub strictly left of e_i e_{i+1}.
5. **Cells are strictly convex.** The bilinear Jacobian of a strictly convex quad is affine in u and in v and positive at the corners, so it is positive everywhere. Iso-lines are straight, so every cell is strictly convex and counter-clockwise.

The proof uses only "every count ≥ 1". It therefore covers both branches of D1.

**The certificate is unchanged.** `verify_planar_quad_disc_in_unit_square` returns `PlanarQuadDiscFailure{reason, quad, boundaryIndex}` and is called only by tests. Production rests on the theorem, with `certify_region_quad_lift` downstream (RegionQuadMeshChain.cpp:201).

### D3 Shared source and admission (AR4)

- **One copy of the choice.** `detail::pentagon_triangle_spokes` (S5) is consumed by `pentagon_triangle` (F:253) and by `pentagon_triangle_quads` (Q:53). There is no second copy.
- **Admission formula.** Q = g1g2 + g2g3 + g3g4 + g4g5 + g5g1 + hg·hu + hu·hv + hv·hg, using the existing checked `add` and `multiply`. Any overflow is the existing `CountOverflow`.
- **Unchanged:** vertices = Q + P/2 + 1, exact numbers = 2V, the fit and overflow checks, rows 1079–1081 (relational), and the cap test.
- **Doc comments:** the formula is documented at `QuadAssemblyResourceAdmission.h:72–77`.
- **API and CMake.** The public API is unchanged. CMake is unchanged, since private headers are not listed.

### D4 Exact table (eight sphere discs)

All six pentagon-triangle discs take the balanced branch, with S = 4, g5 = 1, hg = hu = hv = 3, and triangle blocks 3x3 ×3.

| Region | Counts | Rotation | A,B,C,D | δ | (x, y, g5) | g1..g5 | Pentagon blocks | Quads | V |
|---|---|---|---|---|---|---|---|---|---|
| 0 | 30,35,35,32 | 3 | 32,30,35,35 | −1 | (4,2,1) | 4,28,28,2,1 | 4x28 28x28 28x2 2x1 1x4 | 985 | 1052 |
| 1 | 31,35,35,31 | 3 | 31,31,35,35 | 0 | (3,3,1) | 3,28,28,3,1 | 3x28 28x28 28x3 3x1 1x3 | 985 | 1052 |
| 2, 4 | 1,32,1,32 | – | grid | – | – | – | 1x32 | 32 | 66 |
| 3 | 30,32,35,35 | 0 | 30,32,35,35 | +1 | (2,4,1) | 2,28,28,4,1 | 2x28 28x28 28x4 4x1 1x2 | 985 | 1052 |
| 5 | 32,30,35,35 | 0 | 32,30,35,35 | −1 | (4,2,1) | 4,28,28,2,1 | as 0 | 985 | 1052 |
| 6 | 32,35,35,30 | 3 | 30,32,35,35 | +1 | (2,4,1) | 2,28,28,4,1 | as 3 | 985 | 1052 |
| 7 | 35,31,31,35 | 1 | 31,31,35,35 | 0 | (3,3,1) | 3,28,28,3,1 | as 1 | 985 | 1052 |

**Derivations.**
- **Quads:** 4·28 + 28·28 + 28·2 + 2·1 + 1·4 = 958, and the same 958 for the other two layouts. Triangles hold 27. Total 985.
- **Vertices:** V = 985 + 66 + 1 = 1052; for the grids, 32 + 33 + 1 = 66.
- **Admission** equals construction in every region.
- **Sphere:**
  - F = 6·985 + 2·32 = 5974; E = 11948; V = 5976;
  - valences 3:14, 4:5956, 5:6;
  - origins 1:5520, 2:444, 3:12 (6444 local vertices; boundary identification unchanged).

**Hand cases (U:469), model-verified:**

| Input | Branch | g | hg, hu, hv | Q | V |
|---|---|---|---|---|---|
| (4,4,6,6) | balanced | 1,3,3,1,1 | 1,1,1 | 20 | 31 |
| (2,10,8,8) | fallback (D−B−1 < 1) | 1,1,1,9,1 | 1,5,5 | 56 | 71 |
| (3,3,7,7) | fallback (D−B−1 > A−1) | 2,1,1,2,1 | 3,2,2 | 25 | 36 |

A pure balanced rule would give 32 for (2,10,8,8), so that case pins the fallback.

**Domain (model, box ≤ 16, the U:492 sweep):** 32768 even inputs, 256 grids, 19688 in-domain inputs, 0 certificate failures, 0 admission-formula mismatches.

### D5 Predictions (model; pre-registered; not evidence)

**Square space, per block.** Each cell gives minimum angle (min / P5), maximum angle and aspect max. Regions 3 and 6 mirror regions 0 and 5.

| Block | Regions 0, 5 | Regions 1, 7 |
|---|---|---|
| p1-2 | 78.12/79.07, 101.70, 1.65 | 78.21/78.69, 101.67, 2.13 |
| p2-3 | 78.29/80.00, 101.88, 1.14 | 78.44/80.24, 101.79, 1.10 |
| p3-4 | 78.12/78.24, 101.82, 3.07 | as p1-2 |
| p4-5 | 35.90/35.90, 135.09, 3.43 | 50.89/50.89, 135.00, 3.35 |
| p5-1 | 64.62/64.62, 135.00, 3.43 | as p4-5 |
| triangle g-u, v-g | 45.00/45.00, 131.19, 3.00 | same |
| triangle u-v | 47.49/47.49, 143.13, 1.34 | same |

**Per disc.**

| Regions | Minimum | P5 |
|---|---|---|
| 0, 3, 5, 6 | 35.90° | 78.75° |
| 1, 7 | 45.00° | 78.90° |

**Pooled:**
- minimum angle: min 35.90°, P5 78.82°;
- maximum angle: max 143.13°;
- aspect: P95 2.03;
- bulk: P5 78.96°, min 45.00°.

**For comparison, TB218 measured:** u-v P5 20.22°, min 5.66°, max 176.18°; disc P5 23.50°; aspect max 17.81.

**Hub quads:**
- hub5 quads: minimum ≥ 35.90° (TB218 measured 6.12°);
- hub3 quads: 47.49° to 143.13° (u-v), 76.26° to 108.43° (g-u, v-g).

The 45° and 135° chord corners at X1 and X5 are this family's floor (D9).

**Lifted rows 1119–1123.**
- **Exact:** quads 5974; vertices 5976; 53766 quad-to-source samples; field edges 23896 (seam 924, interior 22972); forward samples 8865 per pentagon-triangle region; 11948 reverse triangles.
- **Unchanged:** singularities 8, `optionsTargetSize`, source-to-output samples 1344.
- **Control:** grid regions 2 and 4 have unchanged quads and supports, so their 1121 interior field P50 (7.0231°) and their 1122 lines should repeat.
- **Direction only:**
  - expected to rise: `angleMinDegrees` (4.20), `angleP5Degrees` (26.07), scaled-Jacobian min and P5, `sizeP5`;
  - expected to fall: `angleMaxDegrees` (178.28), `angleP95Degrees`, `aspectP95` (8.03), `sizeP95`, `fieldP95`;
  - undetermined: `aspectP99` (the strips' share rises from 64/7270 to 64/5974), warpage, and the sample maxima.
- `accepted=false` may persist. It is recorded, not a STOP.

**H-field-construction falsifier (AR3).**
- **Threshold.** In TB-EXEC-220, row 1121's `fieldDegrees region=all edges=interior` p50 must be ≤ 15.0°. The same must hold for each pentagon-triangle region's interior p50.
- **If any is above 15.0°,** H-field-construction is rejected and H-map is reinstated for the field family.
- **Basis.**
  - The square axis deviation P50 falls from 22.22° to 2.98° (model).
  - The lift-plus-field residual on axis-aligned edges is 7.02° (the grid control). In the pentagon regions the lift added about 3° (25.20 against 22.22).
  - That makes an additive estimate of about 10°. 15.0° leaves 5° of margin and is more than 10° below 25.20°.
- TB-REV-220 decides. Square-space data alone are not field attribution.

### D6 Row registration (by exact search; manifest "Derivation table")

**(a) Exact-predicted changes:**
- **1063** (T:3793): 5974 / 11948 / 5976, valences 14 / 6. The log stays byte-equal.
- **1067** receipt line (manifest).
- **1050** fields `quads` and `quadVertices`.
- **1119–1123** counts (D5).
- **1124** layout and block-dimension lines (D4); its premise is now 985/32.
- **1125:** row renamed `SphereChainBlockSquareAndLiftedShapeReceipt`, with 363 lines and premises only.
- **1126** `FourSidedDiscQuadrangulation.LayoutCountsFollowTheSpokeChoice` (D4 hand cases and sphere symmetries).
- **1127** `FourSidedDiscQuadrangulation.EveryInDomainInputToSixteenEmbedsAtItsAdmittedSize` (certificate plus admission equals construction, over box ≤ 16).

**(b) Receipt-only changes (recorded, not judged):**
- the other 1050 fields;
- 1072 (ranges);
- 1083 (`faces=5974`, pair counts);
- 1085 and 1086 (quads per region, implicated lists);
- 1116 (hit lines);
- the quality values in 1119–1125.

**(c) Behaviour-risk rows.** 1085 (`implicated` non-empty), 1110 (final authority accepted), 1112 (no self-intersection or opposed pair), 1115 (lift certificate) and 1116 (negative control: a census quad hit exists and is refused).
- Red → STOP to Review. Never edited to green.

**(d) All other rows.** Byte-equal to TB218 result `15780961441` under N1/N2 only. This includes:
- disc rows 1016–1023;
- admission rows 1079–1081, 1087–1090, 1094–1096, 1099–1100;
- 1056 (seams);
- 1087 (fill);
- chain budget rows 1082, 1097, 1098 and 1101–1105.

**Inherited sites edited, with derivations in their comments:**
- T:3788–3810 (row 1063);
- T:7405–7494 (row 1116, census found by search, all assertions kept);
- T:8512–8593 (hub3 centroid kept; `glued_hub_spokes` new);
- T:8595–8863 (glued side from hub3; hub5 diagonal premise);
- T:8884–8971 (985 premise);
- T:9058–9162 (row 1125 rewritten).

**Not edited:**
- the 42 construction references in U (none depends on the parameters);
- the admission tests (relational);
- the comment in 1086 on "regions 1 and 7, most compressed". It may go stale, and Review should flag it rather than edit it without a receipt.

### D7 Red between slices

CB-260 compiles alone: T is untouched and no public symbol changes. Between CB-260 and CB-261:
- **certainly red:** rows 1063 (7270), 1116 (`ASSERT_LT(1166, 985)`), and 1124 and 1125 (1201 premise, centroid hub5 premise);
- **possibly red:** 1085, 1110, 1112 and 1115.

TB-EXEC-219 runs only the 22-row slice TSV. No full gate in that window is evidence.

### D8 STOPs and cost

The manifest sections TB-EXEC-219 and TB-EXEC-220 are binding.

**TB-EXEC-219 STOPs:**
- a compile failure;
- any certificate failure;
- admission ≠ construction;
- domain counts other than 5000/100/2300 or 32768/256/19688;
- slice row 9 values other than D4;
- any inherited slice row red or not byte-equal;
- slice row 10 over 329.54 s.

No Review turn follows a PASS.

**TB-EXEC-220 STOPs:**
- an asserted exact mismatch;
- an exact receipt-field mismatch (a derivation error);
- any (c) row red;
- the 1116 control vanishing;
- the total time above 5938.7 s (1.10 × 5398.83);
- any row over 600 s;
- an unchanged-or-reduced inherited row over 2 × its TB218 time.

The 2× rule has a 30 s floor. That floor is a precision of the accepted note: without it, sub-second rows would STOP on noise. Rows 1116, 1125, 1126 and 1127 use the 600 s cap only.

**Cost (estimates).**
- Chain rows fall by about 18% (7270 → 5974 quads).
- Row 1083's pairs fall by about 32%.
- Row 1116 rises to about row 1085's 15.85 s, because it now runs the census.
- Row 1125 stays at or below 99.78 s.
- Row 1127 takes 10–30 s; row 1126 under 1 s.
- Net: below TB218's 5398.83 s.

### D9 Corrections to the TB-REV-218 adversarial review

- **AR2.** "Set the hub3 placement" is not needed. The selection removes hub3's near-collinearity through the chord position (u-v maximum 176.18° → 143.13° with hub3 still the centroid). The hub rule that must change is hub5's (D2).
- **AR5.** "Bands near-square" is only partly achievable. The g5 = 1 band quads reach aspect 3.43, and the straight chord leaves 45°/135° corners at X1 and X5.
- **AR6.** The 42 construction references in U need no edit, since none depends on the parameters. Only new rows 1126 and 1127 are added.
- **AR8.** The tree is knowingly red between CB-260 and CB-261 (D7). That is acceptable only because no full gate in that window is evidence.
- **AR9.** A numeric lifted bound is derivable only for counts. Angles and aspect get directions only (D5).

### D10 Hybrid check (model, box ≤ 10: 2200 pentagon-triangle inputs; mid-size: 150 random inputs, sides 16–40)

The "worse" columns count inputs whose disc minimum angle is worse than the previous rule's. "Clamped" and "unclamped" split those inputs by whether x or y had to be clamped.

| Rule (hub5 by diagonals) | Better | Worse (clamped / unclamped) | Same | Box-wide worst disc minimum | Mid-size worse | Mid-size worst |
|---|---|---|---|---|---|---|
| Previous rule | – | – | – | 13.13° | – | 2.76° |
| Clamped balanced (design note) | 1336 | 544 (400 / 144) | 320 | 9.79° at (2,10,10,6) | 5 (all clamped) | 2.01° |
| **Hybrid (D1)** | 740 | **268** (124 / 144) | 1192 | **13.13°** | **0** | **2.76°** |

**Adopted: the hybrid.** The adoption criteria were:
- (a) fewer worse inputs: 268 < 544;
- (b) the worst disc minimum not below the proposal's: 13.13° ≥ 9.79°;
- (c) the proof holds: it uses only positivity, and the fallback is the previous in-interval choice.

**Details.**
- The sphere is unclamped, so its values are unchanged.
- Clamping occurs on 1540 of 2200 box inputs and 83 of 150 mid-size inputs.
- The 124 clamped-worse hybrid inputs differ from the previous rule only by the hub5 rule.
- The 144 unclamped-worse inputs are common to both rules.

### D11 Risks

- **Regression on general inputs.** The square-quality regression on general inputs (D10: 268 worse in box ≤ 10) is a registered risk, not a production change.
  - The quad chain has no product caller until 65D.
  - The general-input regression set must be re-evaluated by the degraded-producer DEFN and the 65D DEFN.
- **Lift distortion.** The lift may still produce small angles where the map compresses. The lifted directions are a hypothesis.
- **Uniform-weight census.** Rows 1085 and 1116 depend on the uniform-weight map still producing census hits with the new discs.
- **Chord corners.** The 45°/135° chord corners cap the hub-quad improvement.
- **Layout derivation.** T's derivation now depends on hub3's centroid contract and on the glued side meeting exactly one hub5 line. A failure is a premise STOP, never a wrong label.

## Sequence

1. CB-260 → TB-EXEC-219-DISC-SLICE, with no Review on a PASS.
2. CB-261 → TB-EXEC-220 → TB-REV-220. TB-REV-220 re-attributes the residual, reads the D5 falsifier, and rebuilds the QR5 owner packet only for the residual.
3. Owner route-B decision, if a residual remains.
4. `DEFN-P13-REGION-PAIR-INTERSECTION` → CB-262 → TB-EXEC-221 → TB-REV-221.
5. `DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-263 → TB-EXEC-222 → TB-REV-222.
6. `DEFN-P13-QUAD-LINEAGE` (R5d).
7. `DEFN-P13-DISPATCH-COMPONENT-CALLER`.
8. Hard-feature scope DEFN.
9. Isolation-seam sheet authority.
10. `DEFN-P13-DEGRADED-REGION-PRODUCER` slices, which re-evaluate D11.
11. Owner Certified-vs-D1, then the 65D flip DEFN.
12. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-260-P13-FOUR-SIDED-DISC-BALANCED-PARAMETERS
Owner: implementation; compile-only; apply exact diff only.
Authority: Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md (D1-D11); Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md (AR1-AR9 with DEFN D9 corrections); gates/Architecture_M6_CP3_CB260_CB261_TB219_TB220_Four_Sided_Disc_Balanced_Embedding_Exact_Manifest.md (sha256 88dcc55d5eeb7ddda1d94ec3afc29b9b1e82ae7252a20ffeff66ff592f1699b0).
Do: verify Architecture_M6_CP3_CB260_P13_Four_Sided_Disc_Balanced_Parameters_Exact.diff sha256 cbed8eb41c2ed842168c69c3f384cd9c9fe4e6b89b9ea76432f24ea9ed35b208 (19,495 B, +221/-37, 6 paths incl. new src/geometry/PentagonTriangleSpokes.h); git apply --check then apply on the manifest's base blobs (H fbf0affb, QuadAssemblyResourceAdmission.h d040f79b, F 454d5c44, Q 37fd2d12, U e8df78d3); confirm the manifest's post blobs; compile the CB-258 target set with CI flags (GMP/GMPXX, runtimeExecution=false); commit exactly the diff. STOP on hash/apply/blob mismatch or compile/link error; do not edit the diff.
Then: TB-EXEC-219-DISC-SLICE (TSV gates/Architecture_M6_CP3_CB260_TB219_Four_Sided_Disc_Balanced_Parameters_Disc_Slice_Case_Manifest.tsv sha256 e6e37403d0dbae7cd6b12ca918af2b414de610962be8458ca839ee909ec2ea99, 22 rows; 20 inherited rows byte-equal to TB218 result 15780961441 under N1/N2; STOP on certificate failure, admission != construction, domain counts other than 5000/100/2300 or 32768/256/19688, slice row 9 values other than DEFN D4, any red, slice row 10 >329.54 s; no Review on PASS) -> CB-261 (diff Architecture_M6_CP3_CB261_P13_Sphere_Chain_Balanced_Row_Registration_Exact.diff sha256 81385d9b07e528ebda09348ebd4dd4cb95c09bf257f5d43ed448976e08034b29, T 296b86c0 -> a0e9fae2) -> TB-EXEC-220 (TSV sha256 06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f, 1127 rows, membership 1208; row classes DEFN D6; (c) rows red -> STOP to Review; cost STOPs DEFN D8) -> TB-REV-220 (residual only; reads the 15.0 deg falsifier) -> owner route-B decision if a residual remains -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-262 -> TB-EXEC-221 -> TB-REV-221 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-263 -> TB-EXEC-222 -> TB-REV-222 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate the D11 general-input regression) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: run tests or the gate in the CB turn; apply the CB-261 diff in CB-260; run the full gate between CB-260 and CB-261 as evidence; edit diffs, tests or TSVs; change thresholds, validators, optimizer, tier, map, A3 counts or boundary positions; leave the pentagon-triangle family or add irregular vertices; claim field attribution from square-space data; choose a QR5 option; start 65D or a quality-stage DEFN; promote CP3/497/D0/H4/V5.
```

## Carried

- All TB-REV-218 obligations and owner items;
- CH3 B, with QR5 option (i) withdrawn;
- 65D held;
- the stable accounting 67/17/50, debt1/deferred81 and CP2 491/491.

No promotion.
