# M6-CP3-TB-REV-206 — successor determination after the owner-decision stop (2026-11-30 UTC)

## Situation

The [TB-REV-206 independent review](Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md) accepted TB206 at 1089/1089 for the frozen test gate only. It left the successor UNKNOWN, pending the owner's Certified-vs-D1 decision. The owner asked the Review Agent for the next steps.

This record amends only the successor field. It decides no tier and changes no acceptance.

The review's accepted scope is SA1 (the three pinned witnesses) and SA2 (the conservative embed bound). SA3, UU1/HH2 and UU3 remain open.

## Findings

**WW1: the fill bound's capacity blocks wiring.**

The CB-242 fill demand is linear in the source faces F, the path pieces P and the breakpoints B. The coefficients come from `region_fill_resources` in `src/geometry/QuadAssemblyResourceAdmission.cpp` at HEAD, lines 230–277:
- vertices = 174F + 279P + 18B + (W + 2L + C + 2R);
- triangles = 247F + 410P + 41B;
- exact numbers = 240F + 428P + 27B.

I recomputed each coefficient from the code. The triangle coefficient comes from ring = D + B, where D = 2E and E = 5P + 3F (cpp:235–236, 258). The triangulation gives splits = 2·ring and triangles = 5·ring (cpp:260–262). The fill triangle term is ring + 8·triangles = 41·ring (cpp:272). Hence 247F + 410P + 41B.

The sphere receipt (F = 192, P = 116, B = 960) gives ring = 3272:
- triangle bound 134344, against 1528 measured. The bound is 87.9× the measurement;
- vertex bound 83724, against 4300 measured. The vertex part alone is 83052, and the remaining 672 is W + 2L + C + 2R;
- exact-number bound 121648, against 6088 measured.

The measured-to-bound ratios are 5.14% for vertices, 1.14% for triangles and 5.00% for exact numbers.

The default budget is `kQuadAssemblyResourceBudget` (vertices 2^24, quads 2^24, triangles 2^24, exact numbers 2^26; header lines 51–52). Triangles bind first.
- At P = B = 0, the triangle limit is F ≤ 67,923, since 2^24/247 = 67,923.95 and 247 × 67,923 = 16,776,981 ≤ 2^24.
- At the sphere's P/F and B/F ratios, the limit is F ≤ 23,977, since 2^24/699.71 = 23,977.44.

No committed fixture is near this limit that I checked. The OFF header of `benchmarks/fixtures/milestone-g/vase.off` reads 1274 vertices and 2404 faces. I did not survey every fixture.

Once 65D wires the admission, ordinary meshes of a few tens of thousands of faces would be refused, even though their actual storage is roughly 1/20 to 1/90 of the budget.

DESIGN.md states no input scale. The relevant text is `.agents/Directional/DESIGN.md:240–242`, which I quote and check below. A tighter staged demand is therefore the correct fix, not a budget change.

The cause is that the triangulation's demand is bounded from pre-fragment shape counts. The bound on the ring (ring ≤ D + B) compounds through the factor 41·ring. The fragments' actual ring sizes are known only after `build_region_fill_fragments` runs.

Realignment:
- three stages: the fragment stage admitted from F and P; the triangulation stage admitted from the built fragments' actual ring sizes and B, before triangulation allocates; then the aggregate;
- every coefficient justified with a file and line;
- a demand-against-actual receipt per stage on the sphere and on the Vase;
- a stated slack target, which the DEFN chooses and justifies;
- SA3's single global budget still applies to the sum of the stages.

**WW2: the square-map exact demand is quadratic.**

`region_square_map_resources` (`QuadAssemblyResourceAdmission.cpp:105–113`) charges the square map's exact term as free² + 4·free + 4·vertexCount, where free is the number of free vertices in the region (cpp:112–113). One region with about 8192 free vertices exhausts the 2^26 exact budget alone: 8192² = 2^26, and the linear terms push it past the budget.

DESIGN.md:240–242 says the default path has no global linear system and no numeric factorization, and that A4 is local and parallel per region. It states no per-region cost. The square map solves a dense exact system per region, so its exact storage is quadratic and its time cubic in the region's free vertices. That is a scaling risk for large regions, not a stated DESIGN violation.

WW2 touches φ. It is therefore carried to whichever turn next changes φ: the Certified φ DEFN, or the 65D capacity statement if the owner chooses D1. No φ change happens before the owner decides.

**WW3: UU3 is localized but not closed.**

In TB206, N3 differences appear only in rows 176 and 1084. They are in the `M3_CP4AB_FRAGMENT_DIAG record=region_support_projection` stderr diagnostics, emitted at `GlobalTopologyPlan.cpp:1864` and `:1900` and gated by the environment variable read at `:142`. Both sets contain 3706 records, as a multiset.

Row 1084's in-process checks passed, both the same-input strict order and the permutation multiset. Its receipt is byte-identical.

Both tests run with `parallelizeComponents = true` and `maxComponentThreads = 2` (`tests/SurfaceCellsPhase10Tests.cpp:1072–1073` and `:11635–11636`).

The inferred cause is that diagnostic emission from component worker threads interleaves by thread schedule. This is not proven.

Closing UU3 requires a test that the product outputs, not the diagnostics, are identical under serial and parallel component execution on the same fixture. That test is needed before the 65D flip.

**Unchanged.**
- SA1 and SA2 are accepted.
- SA3 is carried to 65D.
- OO4/RR3 and the other carried items are as TB-REV-206 lists them.
- The +22.96% inherited case-wall change is a non-stable observation on uncontrolled hosted runners.
- The review_check.py exit 1 came from missing history objects in the review's scratch repository. The review records that the selector and product checks pass. This is noted, not a finding.

## Determination

**The successor is `M6-CP3-DEFN-P13-ADMISSION-CAPACITY-COMPONENT-ORDER`. It is tier-neutral and runtime-free.** It freezes narrow exact-diff CBs:
- **(a)** staged fragment and triangulation demand, with a tight triangulation demand computed from the built fragments. It includes sphere and Vase receipts and refusal witnesses. The budget does not change.
- **(b)** a tests-only serial-versus-parallel component output-equality test (UU3).
- One TB-EXEC-207 manifest, with RR4 uniqueness asserted.

## Turn sequence

1. **`M6-CP3-DEFN-P13-ADMISSION-CAPACITY-COMPONENT-ORDER` (NEXT)**, then its CBs, TB-EXEC-207 and TB-REV-207.
2. **The owner's Certified-vs-D1 decision**, which can be answered at any time.
   - If Certified: a DEFN for positive mean-value weights in φ under the exact certificate. It also addresses WW2.
   - If D1: the 11 misses are named in 65D, together with the WW2 capacity statement.
3. **DEFN 65D per-disc dispatch**, carrying SA3: the fill-stage, triangulation-stage and aggregate admissions are summed against one global budget, with typed failures. Option-off first, then a TB with timing on the 27 sphere rows, then REV, then the flip once UU3 is closed.
4. **O53/HH1 → GG3 → Vase → O50 → O41 and the switch.**

Not allowed in any of these: deciding the tier; changing φ weights or the solver before the owner decides; raising the budget; changing dispatch or the veto outside step 3; changing A3 counts or breakpoints or corner ownership; deleting slivers; repairing B1 or the fallback; weakening the validator; or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Owner decision | Pending. Not decided here. |
| Own errors (Review Agent) | (1) My staged-admission DEFN accepted a triangulation bound whose slack compounds (41·ring), and I did not compute its capacity against the budget. I recorded only that "a loose bound would still pass". (2) My earlier claim that SA1 discharges the fill-stage part of UU1 holds for correctness, not for capacity. (3) The first brief for this record contained capacity figures that were off by a few (67,920 and ~23,978), and a DESIGN paraphrase that overstated the text ("local O(n) intent"). The docs pass caught both. The figures are now 67,923 and 23,977, and the WW2 wording follows DESIGN.md:240–242. |
| Boundary | Documentation only. Successor determination; no product, test, selector, gate or DESIGN change. |
