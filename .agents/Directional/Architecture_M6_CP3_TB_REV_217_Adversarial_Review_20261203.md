# M6-CP3-TB-REV-217 — adversarial review of the sphere-chain quality attribution (2026-12-03 UTC)

Scope: adversarial review of [TB-REV-217](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md). Read against the TB217 raw receipts (result `15758614626`, raw/1121.log `f769bfd9…`, raw/1122.log `c2eb7047…`, raw/1123.log `a260e233…`) and the producer source. Runtime-free. The 1123/1123 measurement acceptance stands. This review corrects the attribution, withdraws the QR5 recommendation, and re-sequences the successor.

## TR1 — The worst shape elements repeat at the same local quads in every unequal-side disc (corrects TB-REV-217)

TB-REV-217 read the worst-ten lists as spread out ("interior across six regions") and concluded that H-local cannot explain the shape family. The receipts show the opposite. The six large regions (0, 1, 3, 5, 6, 7; 1201 quads each) are combinatorially identical, and their extremes sit at the same local quad indices:

| Measure | Values | Local quads, by region |
|---|---|---|
| Minimum angle | 4.20–4.45° | local 211 in regions 0, 6, 5, 3, 7 and 1 |
| Warpage | 117.5–132.4° | local 271 and 213 in regions 1, 7, 0, 6, 5 and 3; local 244 (region 0 only) and 302 (region 6 only) |
| Aspect | 15.1–16.8 | local 29 to 33 and local 0 to 1 (corner, irregular and seam places), in regions 0, 6, 5 and 3 |
| Size ratio, high | 14.7–15.1 | local 0, 29 to 32, in regions 0, 6 and 1 |

Each worst list holds only ten entries, and the values are nearly tied, so a region missing from a list does not show that it is free of the defect. The minimum-angle list (local 211 in all six regions) is the only list that is complete across the six regions. For the size and aspect defects, the per-region P99 values carry the evidence that they occur in every large region: size-ratio P99 is between 11.88 and 12.43 in each of regions 0, 1, 3, 5, 6 and 7.

The cause is therefore a defect repeated in the construction of each region, not a spread-out interior distortion.

## TR2 — Root-cause candidate: the parameters of the unequal-side disc construction

All six large regions are unequal-opposite-side discs (DD5, TB-REV-195). They are filled by the pentagon-triangle class in `src/geometry/FourSidedDiscQuadrangulation.cpp`, which fixes the spokes at `g = {a-1, 1, 1, b-1, 1}` (:236–241). It also places each hub at the centroid of its spoke ends (:283–296). The header (:30–40) calls this choice "optimal", but only in the sense of maximising the fillable domain, not shape.

A block one quad thick then has to reach from the boundary to a hub near the middle of the square. With side counts of about 30–35, that is about half a side, or roughly 15–17 boundary units. This matches the receipts:
- size-ratio maximum 15.08;
- size-ratio P99 about 12 in every large region, so at least 48 long edge occurrences per region;
- aspect 16.81 and minimum angles of about 4–5.5°.

The long quads also sag away from the source surface:
- Forward-distance P95 is 0.39–1.11 at the seam, irregular and corner places, against 0.032 in the interior.
- The forward maximum, 1.246, is at quads 0 and 1.
- The worst six reverse samples are nearest quad 4899 (region 6, local 31, seam) and the next four quad 0 (region 0, local 0, irregular); the reverse maximum is 1.3107.

The control is the two equal-side grid-class discs (regions 2 and 4), which use the same square map and lift. They give a field median of 7.02°, a minimum angle of 55° or more, and warpage at most 18.3°.

This is a candidate cause, not yet a proven one. Nobody has measured whether the defect quads are already malformed in square space.

## TR3 — The H-map attribution overclaims

"The mean-value map has no field term" predicts imperfect alignment. It does not predict alignment that is no better than random. For an interior edge, a uniform random direction gives a median of 22.5°, P5 of 2.25° and P95 of 42.75°. The receipt gives 25.20°, 3.79° and 43.34°, the same in all six pentagon-triangle discs.

Interior quads are also strongly sheared: the scaled Jacobian median is 0.74 and the minimum-angle P5 is 17.6°. The grid-class discs, under the same lift, reach 7°. The pentagon-triangle embedding in square space may already be sheared, so H-map is downgraded to unresolved, split between construction and lift. Seam alignment (median 0°) still rules out a gross field-frame error.

## TR4 — The QR5 recommendation is withdrawn

TB-REV-217 recommended option (i), field-aware in-producer placement. The binding aspect, warpage-maximum and distance failures, and possibly the angle and field failures, trace to a degenerate parameter choice inside an already-certified construction family. Correcting that choice under the unchanged DESIGN §4.9 is fixing a producer defect, not a route-B quality-stage option. It needs no owner decision.

This departs from the preregistered CH3 routing (B means owner escalation). The departure is justified by TR1–TR3. The owner packet is re-assembled only for the residual left after the construction is corrected and re-measured. 65D and any quality-stage DEFN stay blocked. No tier or route-B option is chosen here.

## TR5 — Cost of the chart authority

Rows 1119 and 1120 produce 64 byte-identical gate fields, at 327.05 s and 54.71 s. On this input, vertex chart authority costs about 272 s (83%) and has no measured effect. The finding is carried to R5 and the AC2 caller budget. DEFN-P13-DISPATCH-COMPONENT-CALLER must justify this cost or measure it.

## TR6 — The two strips are O52, not a binding cause

Regions 2 and 4 are equal-side strips one quad wide: 32 quads and 66 seam edges each. Their transverse edges are 1.45–4.61 times the target size (median 3.36), and their aspect is at most 5.27. They match the O52 slivers found in TB-REV-195. With 64 quads they do not bind any gate limit; O52 is carried.

## TR7 — Successor and sequence

The next turn is a census only, with receipt rows and no product change. It confirms or refutes TR2 cheaply, as a pure function of the side counts, before any product edit. It also becomes the baseline for the later fix.

The region-pair validity slice moves behind the construction fix. The construction fix is on the critical path to the production gate and the owner packet, and it changes the near-fold quads that the pair checks would examine.

Accepted unchanged: the measurement acceptance, CH1–CH5, QR1–QR4, QR6, A8 owning cross-region pairs, and all carried obligations listed in TB-REV-217.
