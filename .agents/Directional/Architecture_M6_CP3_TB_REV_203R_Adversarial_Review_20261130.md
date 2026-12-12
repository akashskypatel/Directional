# M6-CP3-TB-REV-203R — adversarial review (2026-11-30 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md) accepted TB203R at 1082/1082:
- the 1081 unchanged rows give 566 exact, 513 N1 and 2 N3 (rows 172 and 174);
- the five receipts are byte-identical;
- row 1080 passes, and SS1 is discharged by a static counterfactual for the isolated multiply guard;
- HH2 and TT3 are carried to 65D, and OO4/RR3 to the census.

It froze `M6-CP3-DEFN-P13-SPHERE-QUALITY-CENSUS`.

The acceptance and SS1's discharge are **upheld**. There is one caveat on the static counterfactual: it is sound, because the arithmetic is fully determined at `QuadAssemblyResourceAdmission.cpp:77–101`.

This review makes two corrections:
- one premise the carried obligations rely on is false (UU1);
- the OO4 figure the census was framed around is a lower bound, not a count (UU2).

It is runtime-free. The evidence comes from a read-only Haiku census at `08a0f4408`; I spot-checked the decisive lines.

## Findings

**UU1 — TT3/HH2 as written cannot be met: the aggregate admission needs a built A4 record.**
- `admit_region_quad_assembly(const vector<RegionCornerSides>&, const vector<RegionFillTriangulation>&, budget)` (`QuadAssemblyResourceAdmission.h:110`, `cpp:154–191`) reads the fill triangulation's vertex, boundary and triangle sizes (`cpp:175–180`).
- `RegionFillTriangulation` is the output of the fill-fragment and triangulation stages (CB-224 and CB-226). Those stages have **no admission** of their own. The per-stage admissions are only at disc build `:351`, square map `:106`, quad support `:114` and assembly `:151`.
- So "aggregate admission before any dependent allocation" (TT3) is unsatisfiable. The fill stages, which are DESIGN §2.1 item 9's first allocations on this path, sit outside the global budget.
- **Realignment.** 65D's DEFN must define a staged admission:
  - (a) a checked admission for the fill fragments and the triangulation, taken from plan and A3 data (region boundary spans and breakpoint counts) before those stages allocate;
  - (b) the existing aggregate admission after the triangulation and before any disc, map, support or assembly allocation.

  Both need typed-refusal witnesses. This changes what 65D must contain. It does not block the census, which is test-only.
- **Minor.** The aggregate hard-codes `embeds=true` (`cpp:167`), while the disc stage uses `builder.embeds()` (`FourSidedDiscQuadrangulation.cpp:351`). For the sphere, which embeds, the two agree, so HR3's "admitted demand equals exact size" holds there. Off the sphere, the aggregate becomes an upper bound. 65D must either pass the real flag or document the aggregate as an upper bound.

**UU2 — OO4's "3 self-intersecting" is a first-failure lower bound.**
- The inter-face check `MeshValidator.h:426–452` returns after its **first** intersecting triangle pair, and records only the second face index.
- Per-face `quad_self_intersects` (`:150–154`) records every face, but no pair.
- So the receipt's 3 is "the intra-quad faces plus at most one inter-face hit". The true number of intersecting pairs is unknown and may be much larger. This is the RA-210 lesson: census every contact that a first-failure validator hides.
- `quadsOpposingSourceNormal` is test-side code (`tests/SurfaceCellTracingDisplayTests.cpp:4089–4129`), not a product predicate.
- `assembled_quad_mesh` drops origins. A face's regions must therefore be recovered through `complex.vertices[id].origins` (`CertifiedQuadComplexAssembly.h:~64–78`).
- **Realignment.** The census must:
  - test **every** non-adjacent face pair in test code, using the validator's own `triangles_intersect3` and the same tolerance;
  - list every intra-quad face;
  - bind each hit to its face ids, its regions (taken from the origins) and the predicate that reported it;
  - leave the validator unchanged (no weakening, and no early-return change in product code).

  The owner's Certified-vs-D1 question is asked against that exhaustive count, not against 3.

**UU3 — The N3 drift is carried with a candidate cause; product-order dependence is not established.**
- The rows that show only reordering vary from one comparison to the next:
  - TB203 versus TB202R: 164, 174, 176 and 179;
  - TB203R versus TB203: 172 and 174.
- All five are feature-rail tests in `directional_surface_cell_producer_tests`, so the reordering varies **from run to run**.
- The emitter is `GlobalTopologyPlan.cpp:1879`. Its order comes from region drafts sorted with `std::sort` (`:1111`), and region ids follow that order (`:1626`).
- An unstable sort whose ties depend on input order is the candidate cause (RA-204). If it is the cause, region ids could differ between runs on these fixtures.
- The multiset equality of whole records argues against an id change, but it is not proof. Legacy; not blocking the census.
- It must be resolved **before the 65D flip**, because 65D dispatches per region. That check goes in the census DEFN as a separate diagnostic CB (below).

**Upheld from TB-REV-203R:**
- the gate, inventories and receipts;
- SS1 discharged at the isolated unit, with TT2's scope;
- HR1 and HR2's pinned credit;
- OO3, RR4, NN3a and NN4a;
- the carried items: GG3 (including the latent chained-span conflict), O53, HH1, O50, O52, O51, D7, B1, B2 and J6;
- the timing observation, which is non-stable: −41.8% against the earlier +62%, which shows the runners are uncontrolled;
- stable 67/17/50, debt1/deferred81, CP2 491/491.

## Turn sequence (realigned)

1. **`M6-CP3-DEFN-P13-SPHERE-QUALITY-CENSUS` (NEXT).** Definition only; freeze exact diffs. It does three things.
   - **CB-238, the exhaustive sphere quality census (UU2).** Tests only.
     - It checks every non-adjacent face pair with `triangles_intersect3`, and every face with `quad_self_intersects`, at the validator tolerance.
     - It prints each offending face, its pair, the predicate and the regions taken from the origins. It also prints opposing-normal faces with their regions.
     - The output is a receipt; there is no tier assertion. One assertion checks that the receipt is not vacuous: the census must reproduce at least the validator's own findings, face for face.
   - **CB-239, the region-draft determinism diagnostic (UU3).** Tests only, for one of rows 164, 172, 174, 176 and 179.
     - It runs that row's plan build under a documented permutation of the input order and asserts that the region ids and boundaries are identical. It records the result rather than adapting to it.
     - A failure is a product defect, routed to a fix DEFN before 65D.
   - **One TB-EXEC-204 manifest,** with gate identities asserted unique (RR4).
2. CB-238, then CB-239, then TB-EXEC-204, then TB-REV-204. After that, the owner's Certified-vs-D1 question, asked with the exhaustive census.
3. Depending on the owner's answer: either a quality-mechanism DEFN under the exact certificate (RR3: positive weights in φ, or the optimizer held to the certificate), or none.
4. DEFN 65D per-disc dispatch.
   - It includes the UU1 staged admission (fill-stage admission from plan data, then the aggregate before downstream allocation, with witnesses) and the `embeds` flag.
   - Option-off first, then a separate flip.
   - It records per-row timing on the 27 sphere rows.
5. DEFN four-sided domain completion (O53, HH1).
6. GG3 → Vase → O50 → O41 and the switch.

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, changing dispatch or the veto outside step 4, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | My TB-REV-203 adversarial TT3 stated an "aggregate admission before any dependent allocation" obligation without checking the admission's inputs (UU1). My RR3/OO4 framing treated 3 as a count without reading the validator's early return (UU2). |
| Tracker | UU1 → 65D scope (staged admission, `embeds`). UU2 → CB-238 must be exhaustive. UU3 → CB-239, before the 65D flip. No new stable event. |
| Boundary | Runtime-free. No product, test, selector or gate change. |
