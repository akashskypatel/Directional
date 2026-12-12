# M6-CP3-TB-REV-205 — successor determination after the owner-decision stop (2026-11-30 UTC)

## Situation

The [TB-REV-205 independent review](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md) accepted TB205 at 1086/1086 for the frozen test gate only. It decided no tier, and it left the successor UNKNOWN, pending the owner's Certified-vs-D1 decision.

The owner has not decided. The owner asked the Review Agent to determine the next steps.

This record amends only the successor field. It does not change the acceptance, and it does not decide the tier.

## Evidence

[TB205 execution](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md) supplies the numbers below.

**Row 1085: QD1's frozen falsifier fired.** Of the 11 implicated faces, none lies below its region's p5 φ area ratio. Region 1's p5 is 0.384763 and region 7's p5 is 0.381438. The lowest implicated percentile is 13.3222, at face 2397. Three faces sit in the upper tail:
- face 2367, at p100 (ratio 6.65569);
- face 6271, at p99.6669 (ratio 7.52916);
- face 6338, at p100 (ratio 60.861).

The compression-tail hypothesis, as frozen, is rejected.

**Row 1086: the intervention removes every measured hit.** Only regions 1 and 7 were re-mapped, using positive mean-value weights. 21 and 20 free vertices moved, all of them. The mesh keeps V, E and F at 7272, 14540 and 7270. Quad self-intersections go from 2 to 0. Pair intersections go from 6 to 0, across 7768 pairs tested. Opposed normals go from 1 to 0. No face is implicated.

**Reading.** Replacing the uniform weights with positive shape-aware weights in those two regions removes every hit the census sees. The mechanism is not the low-ratio tail, and it is not yet identified. The upper-tail placement of three faces is an observation only, not a confirmed mechanism.

**Observation.** TB205 shows no N3 rows: 779 exact and 305 N1 among the 1084 prior rows. That is consistent with run-to-run N3 drift, so UU3 stays open before the 65D flip. It is not evidence that the drift is gone.

**Limits.**
- One fixture, two regions, and a test-side construction.
- The census inherits the validator's skip of pairs that share a vertex, so adjacent folds are measured only through the opposed-normal count.
- No other fixture is shown clean.

## Own error (Review Agent)

QD1's falsifier was one-sided. It tested only the low tail, and it was frozen without considering that uniform weights distort both tails. The rejection stands as recorded. It is not re-read after the fact as a confirmation. Causal attribution rests on QD2 alone, and QD2 is a single-fixture construction.

## Owner question (pending, not decided here)

- **Certified (D0)** now has a concrete candidate: positive mean-value weights in the product φ, checked by the existing exact positive-area certificate at `RegionQuadSupport.cpp:167`, followed by a DEFN, CB, TB and REV.
- **D1** would name the 11 faces as item-10 misses inside 65D.

No tier is decided here.

## Determination

**The successor is `M6-CP3-DEFN-P13-STAGED-RESOURCE-ADMISSION`. It is tier-neutral.** Both branches need it before 65D. The admitted sizes depend on triangulation counts, not on the φ weights, so a later weight change does not invalidate it.

It must define:
- **(a)** a checked fill-stage admission, computed from plan and A3 data (region boundary spans and breakpoint counts), before the fill-fragment and triangulation stages allocate;
- **(b)** the existing aggregate admission, after triangulation and before any disc, map, support or assembly allocation;
- **(c)** the actual `embeds` flag. `QuadAssemblyResourceAdmission.cpp:167` hard-codes `true`, while the disc stage uses `builder.embeds()` at `FourSidedDiscQuadrangulation.cpp:351`. Alternatively, the aggregate is documented as an upper bound;
- **(d)** a typed-refusal witness per stage;
- **(e)** admitted demand equal to the exact size on the sphere.

The work is split into small exact-diff CBs, each of which can be compiled and tested on its own: first the admission function and its witnesses, unwired; then the wiring, in pipeline order; then the `embeds` flag. After them come one TB-EXEC-206 manifest, with RR4 uniqueness asserted, and then TB-REV-206.

## Turn sequence

1. **`M6-CP3-DEFN-P13-STAGED-RESOURCE-ADMISSION` (NEXT)**, its CBs, then TB-EXEC-206, then TB-REV-206.
2. **The owner's decision.** It can be answered at any time before step 3.
   - If Certified: a DEFN for the φ positive-weight mechanism (product code, all regions, exact certificate), then CB, TB and REV.
   - If D1: the misses are named in 65D.
3. **DEFN 65D per-disc dispatch.** Option-off first, then a TB with timing on the 27 sphere rows, then REV, then the flip. UU3 must be resolved before the flip.
4. O53/HH1 domain completion → GG3 → Vase → O50 → O41 and the switch.

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, deciding the tier without the owner, changing φ weights before the owner decides, changing dispatch or the veto outside step 3, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Owner decision | Pending. Not decided here. |
| Boundary | Documentation only. Successor determination; no product, test, selector or gate change. |
