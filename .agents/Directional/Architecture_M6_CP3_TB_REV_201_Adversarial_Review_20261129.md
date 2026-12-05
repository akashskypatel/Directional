# M6-CP3-TB-REV-201 — adversarial review (2026-11-29 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md) accepted TB201 (1061/1061). It discharged NN3a, accepted NN4a for the pinned contract, and opened **PP1**: the seam certificate builds its span inventory only from the schedules it is given, so a span missing from both schedules is never checked. It also confirmed the OO3 vertex arithmetic: 6816 + 444 + 12 = 7272. It froze `M6-CP3-DEFN-P13-A4-FOUR-SIDED-DOMAIN-COMPLETION`.

The acceptance and PP1 are **upheld**. The successor is **re-ordered**.
- Four-sided domain completion does not block the sphere, because all eight sphere regions are in the domain.
- A census shows that "sphere region construction" would be a monolithic turn, because none of the stages after A4 can consume the new per-region product.

This review splits that work and puts the pure, exact sphere assembly first. That is the step that measures the OO3 predictions soonest.

It is runtime-free.

## Evidence

A Haiku agent did a read-only census at `fa90cfa14`.
- **A4 output.** No `RegionCellComplex` type exists. The new exact product is `RegionQuadSupport`:
  - region and disc;
  - one exact `ExactSourcePoint` per vertex (`RegionQuadSupport.h:65–70`).

  The legacy per-patch type is `PureQuadMesh`: double positions, quads and lineage (`PureQuadCompletion.h:371–390`).
- **A5.** `SurfaceOccurrenceComplexProducer::produce` requires the phase-front product (`RemeshPipeline.h:1032–1040`, `cpp:3929–3937`). It cannot consume per-region quads.
- **A6.**
  - `SurfaceQuotientProducer` is phase-front based (`RemeshPipeline.cpp:5693`).
  - `stitch_pure_quad_patches` (`PureQuadCompletion.cpp:3284`) merges vertices by lineage stitch identity (`:2842`), not by a certified seam.
- **A7.** `source_point_position` takes a double `SurfacePoint` (`SurfaceMeshOptimizer.cpp:105–118`). Nothing evaluates an `ExactSourcePoint`.
- **A8.**
  - `VerificationReport` is a list of findings (`RemeshPipeline.h:1558`).
  - `validate_pure_quad_completion` (`PureQuadCompletion.h:845`) checks pure quads, non-manifold elements and inverted elements.
  - `mesh_euler_characteristic` exists (`:746`).
- **Dispatch.**
  - The uniform veto is at `SurfaceCellTracing.cpp:15163–15171`.
  - No per-disc dispatch exists.
  - No test asserts the sphere's production quad count or tier.
  - `MilestoneGP26Tests.cpp:851–900` asserts the legacy recovery's 8 singular vertices only.
- **TB201 receipt:** `seams=18 seamPoints=480 chainedSpanArcs=0`.

## Findings

**QQ1 — Domain completion is not on the sphere's critical path. Split it in two.**
- **What blocks a production caller:**
  - **HH2**, a checked aggregate size and memory budget, with typed refusal, across quadrangulation, embedding, square map and location;
  - **PP1**, an independent seam inventory from the A2b plan, with witnesses for both schedules omitted, a wrong owner and under-consumption.
- **What does not block it: O53/HH1.** Completing the family coverage beyond UC4, and the independent oracle for each tuple, decide how many non-sphere regions are refused, which DESIGN routes to D2/D3. They are needed before Vase and general meshes, not before the sphere.
- **Order:** the HH2/PP1 hardening comes before the per-disc dispatch. O53/HH1 comes after the sphere and before rail/cut corners and Vase.

**QQ2 — Sphere region construction must be split. Assembly goes first, as a pure function.**
- **CB-232: exact sphere assembly.** A pure function. It takes every region's `RegionQuadSupport`, the CB-230 `CertifiedSeam`s and the plan's walk nodes, and returns one closed quad complex:
  - global vertices with exact support and provenance (region, local id);
  - quads in consistent orientation.
- **Merge rule** (DESIGN §3, A6: "only certified equivalences merge occurrences"):
  - boundary vertices are identified *only* by certified seam pairing (span, ordinal j ↔ n−j) or by walk-node identity at span ends and corners;
  - every identified class must also have one canonical `ExactSourcePoint`, or the merge is refused with `IdentifiedPointsDiffer`;
  - a merge by point equality alone is forbidden.
- **Structural checks, with typed refusals:**
  - every edge in exactly two quads, in opposite directions (`OpenOrNonManifoldEdge`);
  - one connected component;
  - χ from V − E + F.
- **Tests.** The OO3 predictions are asserted exactly:
  - F = 7270, E = 14540, V = 7272;
  - 14 valence-3 vertices, 6 valence-5, all others valence 4;
  - χ = 2.

  Each is computed by an independent counter in test code.
- **Negative witnesses:**
  - a dropped seam pair gives an open edge;
  - a tampered seam point gives `IdentifiedPointsDiffer`;
  - a merge offered by point equality only, with no certified pairing, is not performed.
- No dispatch, no pipeline change, no `PureQuadMesh` rewrite.

**QQ3 — A7 and A8 on the assembled sphere are a separate CB-233, and geometric inversion is a measurement, not an assertion.**
- **A7.** A new evaluator turns an `ExactSourcePoint` into 3D. It combines the exact barycentric coordinates with the source vertex coordinates, using exact dyadic arithmetic, and rounds once. It is deterministic.
- **A8.** The assembled mesh goes through the existing `validate_pure_quad_completion`. Pure-quad, manifold and Euler checks are asserted. `invertedElements` is printed in a receipt and not asserted.
- **Why inversion isn't asserted.** The map is injective at vertex level in the source chart. That says nothing about whether 3D quads with straight edges flip against the source normal. Uniform weights compress regions 1 and 7 heavily (TB200's minimum image area). Whether geometric inversion is a structural invariant (DESIGN §2.1) or a calibrated quality gate (D1) is the OO4 quality census's decision, made against DESIGN. Asserting zero now would pre-empt that decision.

**QQ4 — The production caller comes last, as its own DEFN.**
- 65D per-disc dispatch would replace the source-topology uniform producer, and the veto at `:15163`, for certified four-sided discs. It is the first production caller.
- It needs QQ2/QQ3 accepted and the QQ1 hardening done.
- It changes gated pipeline behaviour on every row that carries the sphere network (27 rows: TB-REV-192 adv.). So it needs the staged option-off witness, then a separate flip, as with CB-218 and CB-219.

**Upheld from TB-REV-201:**
- the gate (783 exact, 267 N1, 1 N3 across inherited rows; rows 1047–1051 unchanged);
- NN3a discharged;
- NN4a's pinned contract;
- PP1;
- the carried items (O53, HH1, HH2, GG3 including chained seams, O50, O52, B1, B2, J6, D7, O51);
- stable 67/17/50, debt1/deferred81, CP2 491/491.

## Turn sequence (realigned)

| # | Turn | Scope |
|---|---|---|
| 1 | `M6-CP3-DEFN-P13-A4-SPHERE-ASSEMBLY` (NEXT) | Definition only. Freeze **CB-232**, the exact assembly with OO3 falsifiers (QQ2), and **CB-233**, A7 evaluation plus A8 validation with inversion as a receipt (QQ3), plus one TB-EXEC-202 manifest. Pure functions, sphere only. |
| 2 | CB-232 → CB-233 → TB-EXEC-202 → TB-REV-202 | — |
| 3 | DEFN production-readiness hardening (QQ1) → CB → TB → REV | HH2: checked aggregate size and memory budget across all four stages. PP1: independent seam inventory and its witnesses. |
| 4 | Sphere quality census (OO4) | Name the DESIGN §2.1 structural invariants and the A8 calibrated gates. Classify geometric inversion. Expected tier. Whether the existing surface optimizer applies. |
| 5 | DEFN 65D per-disc dispatch (QQ4) → staged option-off CB → TB → REV → flip DEFN → CB → TB → REV | First production caller. |
| 6 | DEFN four-sided domain completion (O53, HH1) → CB → TB → REV | Coverage beyond UC4, plus the per-tuple oracle. |
| 7 | Rail/cut corners and chained seams (GG3) → Vase → O50 duplicate retirement → O41 and the switch | — |

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, changing dispatch or the veto outside step 5, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | My TB-REV-200 adv. sequence put domain completion before sphere construction, and treated sphere construction as one turn. The census disproves the second, and QQ1 corrects the first. |
| Tracker | PP1 and HH2 → hardening DEFN (step 3). O53/HH1 → step 6. QQ2–QQ4 recorded. Inversion classification goes to OO4. No new stable event. |
| Boundary | Runtime-free. No product, test, selector or gate change. |
