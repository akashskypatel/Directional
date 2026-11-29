# M6-CP3-TB-REV-199 — adversarial review (2026-11-29 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_199_Region_Fill_Triangulation_Independent_Review_20261129.md) found TB-EXEC-199 at 1040 of 1041. It classified the single failure, row 1033, as a non-stable test-authority defect, not a product failure: genus_two has no face-supported breakpoints. It froze `M6-CP3-CB-227-P13-BREAKPOINT-FRACTION-WITNESS` as prose, with a broad independent support census.

The diagnosis is **upheld**. This review:
- owns the specification error;
- narrows CB-227 and freezes it as an exact diff, because the implementation agent receives exact diffs only;
- confirms that the triangulation now meets the embedding theorem's premise;
- carries the evidence forward to the composition DEFN.

It is runtime-free.

## Evidence

- **TB199 rows 1031–1041.** Every new guard passes except the two count assertions in row 1033, which fail on genus_two (`checked = 0`, `interiorNotMidpoint = 0`). No point comparison fails.
- **genus_two is whole-face and edge-supported:**
  - its 244 fragments equal its 244 triangles (row 1029);
  - the exact partition holds (row 1031);
  - there are 184 edge-piece occurrences (row 1035);
  - there are no walk nodes inside a face.
- **Row 1040 receipt (sphere):**
  - 1336 triangles;
  - 116 free interior vertices;
  - **26 midpoint splits** across regions 0–7: 0, 12, 0, 0, 0, 3, 0, 11;
  - 0 same-side and 116 different-side boundary-ended interior edges after splitting.

## Findings

**MM1 — My error: the TR1 witness requirement did not name its fixture.**
- TR1 said "assert at least one interior non-midpoint ordinal" and did not say that the sphere must supply it. CB-225 applied it to each fixture.
- genus_two's boundary arcs are mandatory/cut arcs along mesh edges, so it cannot supply a face-supported breakpoint.
- The product is not implicated.

**MM2 — Narrowed and frozen: CB-227.** The change is test-only and touches only row 1033's body.
- **Keeps** exact face-fraction equality for every face-supported ordinal.
- **Adds** exact edge-parameter equality for every edge-supported ordinal, computed with the existing `carrier_coordinates` reader.
- **Sphere:** face reach > 0 and interior non-midpoint reach > 0.
- **genus_two:** face reach = 0 as an explicit pinned premise, citing rows 1029/1031/1035, so any future face support fails visibly. Also edge reach > 0.
- **Both fixtures:** every ordinal resolves.
- **Messages** name the fixture, span, ordinal and carrier.
- **Not done:** TB-REV-199's proposed re-enumeration of the topology-to-schedule correspondence inside row 1033. It duplicates checks that already exist (DESIGN §7.3, no recomputation of shared decisions):
  - the baseline binding validator (`GlobalConformityBaseline.cpp:1008–1021`);
  - row 1024 (every ordinal on its carrier, in order);
  - row 1035 (counted occurrences, edge pieces included).
- The diff and its verification are in §Frozen successor.

**MM3 — The triangulation meets Floater's injectivity premise by construction.**
- **The theorem.** Floater (2003) proves that a convex-combination map onto a weakly convex boundary is one-to-one if and only if no dividing edge maps into the boundary. A dividing edge is an interior edge with both ends on the boundary.
- **How CB-226 meets it.**
  - CB-226 splits every interior edge whose ends lie on one logical side, and row 1037 asserts that none remain.
  - A free vertex whose neighbours all lie on one side would need a same-side link edge, which is excluded by the same rule.
  - The 26 measured splits show the premise was real, not hypothetical (LL3).
- **What is left for composition:** a boundary position rule that maps the boundary homeomorphically onto the square, and an exact solve.
- **JJ4 is confirmed by measurement.** The sphere regions have 116 free interior vertices in total (about 15 per region), so an exact rational solve per region is small.

**MM4 — Scope note for the composition DEFN.** genus_two has no corner sides (GG3), so composition can be exercised on the sphere only. That is acceptable for a sphere witness. It means the composition DEFN must not claim more than the sphere shows: its gate falsifiers must be pinned to the sphere's 8 regions, and genus_two is refused upstream.

**Upheld from TB-REV-199:**
- KK1 and KK3, including their negative witnesses;
- row 1034;
- TR2 rows 1037–1041;
- that a full re-execution is required before acceptance, with the last accepted gate still TB-REV-198 at 1030/1030;
- all carried items (O53, HH1, HH2, JJ4, LL4, II5, GG3, O50, O52, ED4);
- stable 67/17/50, debt1/deferred81, CP2 491/491.

## Frozen successor

- **CB-227:** [`Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Exact.diff`](Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Exact.diff).
  - SHA-256 `1dd7af1a2d55305775982e8a46c7b008dcd81bd0355e46e3755697bc1a10a71c`, 6,058 B, +58/−19.
  - Test file `50388b54…90b2ec` → `383f2e3d…62df`.
  - [Exact manifest](gates/Architecture_M6_CP3_CB227_TB199R_Breakpoint_Fraction_Witness_Exact_Manifest.md).
- **TB-EXEC-199R:**
  - the same 1041-row TSV (`c6b6e7df…df24`) and membership 1122;
  - rows 1–1030 N1–N3-equal to TB198;
  - every other row N1–N3-equal to TB199;
  - row 1033 PASS, and the only log expected to change.
- **Verification** (independent Haiku pass, syntax only; this is not compile evidence):
  - The diff applies on `fd12b6ac3` and reverse-applies exactly. Its hash, size and line counts match. The base test file equals the CB-226 postimage.
  - There is one hunk, confined to row 1033's comment and body; no other test or helper changes.
  - `-fsyntax-only` gives 0 errors, and the 24 warnings are identical before and after.
  - `carrier_coordinates`, `fraction_along_piece` and `face_piece_point_follows_schedule` are existing helpers (test file `:901`, `:945`, `:1649`).
  - The edge check compares `front()` only. That is correct, because `carrier_coordinates` returns the single edge parameter on an edge piece (its comment at `:896–898`).
  - The only gate reference in the code is a string in the genus assertion's message, which I accept.
  - The manifest's TB199 comparator is result `15290977872`.

## Turn sequence (realigned)

| # | Turn | Scope |
|---|---|---|
| 1 | `M6-CP3-CB-227-P13-BREAKPOINT-FRACTION-WITNESS` (NEXT) | Apply the exact diff. Compile only. |
| 2 | TB-EXEC-199R → TB-REV-199R | Artifact-only full gate, then independent acceptance of the 1041-row gate. |
| 3 | DEFN region composition → CB → TB → REV | Boundary square positions: corners at the square's corners, breakpoints at j/n_k, and other boundary vertices evenly spaced inside their breakpoint interval (LL4). An exact rational uniform-weight solve under a work budget (JJ4, MM3). Exact point location of the CB-222 quad vertices gives face-barycentric support. Exact orientation check on every image. Sphere only (MM4). |
| 4 | DEFN 65B → CB → TB → REV | Reciprocal trace intervals (II5). |
| 5 | DEFN four-sided domain completion → CB → TB → REV | O53, HH1, HH2. |
| 6 | DEFN sphere region construction | First production caller (`RegionCellComplex`). |
| 7 | Rail/cut corners (GG3) → Vase → 65D (O50) → O41 and the switch | — |

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, changing dispatch or the veto, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | TR1 did not scope its witness to a fixture (MM1). |
| Tracker | TB199-KK2 owned by CB-227. MM3 records Floater's premise as met by CB-226, pending acceptance. MM4 limits composition to the sphere. No new stable event. |
| Boundary | Runtime-free. The diff and manifest are frozen; no product, test, selector or gate change on the branch. |
