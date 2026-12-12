# M6-CP3-DEFN-P13-STAGED-RESOURCE-ADMISSION — fill-stage admission before allocation (2026-11-30 UTC)

## Situation

This turn follows from the [TB-REV-205 successor determination](Architecture_M6_CP3_TB_REV_205_Successor_Determination_20261130.md). It is tier-neutral and runtime-free. The owner's Certified-vs-D1 decision is still pending. The turn carries UU1 and HH2 from [TB-REV-203R adv.](Architecture_M6_CP3_TB_REV_203R_Adversarial_Review_20261130.md) to a checked, pre-allocation admission.

A census of the code found three things:
- no product function runs the A4 chain. The chain is exercised only by tests, so there is no product pipeline to wire into in this turn;
- the sizes of the fill stages depend on exact coincidences of points and edges. An exact size before the stage runs is therefore not available, and a sound upper bound is required;
- the disc demand is zero for an unfit disc, which the disc build's input checks refuse.

## SA1 — CB-242: fill-stage admission function and witnesses

CB-242 adds `RegionFillShape`, `region_fill_shape`, `region_fill_resources` and `admit_region_fill`. Their inputs are pre-stage only: source faces, plan arcs and regions, the baseline, the schedules and the corner sides. They use the existing checked arithmetic and the existing failure types. The diff adds no product caller, so the function is unwired.

The bound is:
- E ≤ 5P + 3F;
- D = 2E;
- L ≤ 3F + 6P;
- rings ≤ D;
- R = D + B;
- ears ≤ R;
- splits ≤ 2T.

The bound on splits is tightened to 3T/2. Each split removes a dividing edge and creates none.

Three tests are appended, and each is a row of the gate:
- `FillDemandBoundsTheBuiltSphereFill` (row 1087) checks that the bound holds for the built sphere fill;
- `RefusesFillDemandOverBudgetOverflowingOrMismatched` (row 1088) checks the typed refusals;
- `SphereFillAndAggregateAdmitUnderTheDefaultBudget` (row 1089) checks that the sphere fill and the aggregate admit under the default budget.

Known limits:
- test 1 checks output sizes only. Temporaries therefore rest on the argument cited above, not on a measurement;
- a loose bound would still pass. The receipt prints the margin, so a loose bound is visible;
- the sphere only.

Verifier notes:
- the source-index refusal is at `EmbeddedGraphTopology.cpp:102`, not at lines 107–111;
- the claim that a face's edges are at most pieces plus the sum of (points + 1) was checked structurally only, not by a test.

## SA2 — embeds

The A4 path always embeds. `locate_region_quad_vertices` takes only an `EmbeddedFourSidedDisc` (`RegionQuadSupport.cpp:104`, `:111`, `:180`). `embed_four_sided_disc_in_unit_square` uses `QuadDiscBuilder builder(true)` (`FourSidedDiscQuadrangulation.cpp:403–405`).

The aggregate admission hard-codes `four_sided_disc_resources(counts, true)` at `QuadAssemblyResourceAdmission.cpp:172`. The earlier TB-REV-205 record cited line 167 for the same aggregate. Line 167 is in the loop that reads the counts, and the call itself is at 172.

Because the A4 path always embeds, the hard-coded `true` is correct for the sphere. CB-242 documents it in the aggregate's header comment as an upper bound for a disc that is only quadrangulated. No flag is added. The disc stage uses `builder.embeds()` at `FourSidedDiscQuadrangulation.cpp:351`, which is consistent.

## SA3 — obligations carried to the 65D DEFN

The 65D DEFN creates the product A4 call chain, and it must:
1. call `admit_region_fill` before `build_region_fill_fragments`;
2. call `admit_region_quad_assembly` after the triangulation and before any disc, map, support or assembly allocation;
3. admit the **sum** `add_resources(fill, aggregate)` against the one global budget. Two separate admissions would allow twice the budget, which violates the global budget of DESIGN §2.1 item 9;
4. map refusals to typed product failures.

The earlier handoff split the work as "admission function, then pipeline wiring, then the `embeds` flag". It is now CB-242 only. Wiring moves to 65D, and `embeds` is resolved by documentation (SA2).

## Turn sequence

1. **CB-242** (NEXT). Compile only.
2. **TB-EXEC-206**, then **TB-REV-206**.
3. **The owner's Certified-vs-D1 decision**, which can be answered at any time.
   - If Certified: a DEFN for positive mean-value weights in the product φ under the exact certificate, then CB, TB and REV.
   - If D1: the 11 implicated faces are named as item-10 misses in 65D.
4. **DEFN 65D per-disc dispatch**, carrying SA3. Option-off first, then a TB with timing on the 27 sphere rows, then REV, then the flip once UU3 is resolved.
5. O53/HH1 domain completion → GG3 → Vase → O50 → O41 and the switch.

Not allowed in any of these: deciding the tier; changing φ weights before the owner decides; changing dispatch or the veto; changing A3 counts or breakpoints or corner ownership; deleting slivers; repairing B1 or the fallback; weakening the validator; or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Owner decision | Pending. Not decided here. |
| Boundary | Runtime-free. Definition, one frozen exact diff, and one gate manifest. No product, test, selector or DESIGN change on the branch. |
