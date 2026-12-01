# M6-CP3-DEFN-P13-SUMMED-RESOURCE-ADMISSION — design stop (2026-12-01 UTC)

## Situation

The [TB-REV-208R successor determination](Architecture_M6_CP3_TB_REV_208R_Successor_Determination_20261201.md) set this DEFN as the next turn. It asks for a checked, summed resource admission for the component and aggregate path, placed before the first dependent allocation, with ordering and refusal witnesses.

Before any diff, manifest or CB was frozen, the orchestrator checked the product path. This record stops the turn on that finding. No diffs, TSV or manifest were frozen. No build or run happened, and nothing changed in product code or tests.

## Finding

The orchestrator's grep of `src/` and `include/` found the following.

- The quad-assembly chain has no product caller outside its own files. The chain is `RegionFillFragments`, `RegionFillTriangulation`, `RegionSquareMap`, `RegionQuadSupport`, `SeamReciprocityCertificate`, `CertifiedQuadComplexAssembly`, `FourSidedDiscQuadrangulation` and `QuadAssemblyResourceAdmission`.
- `RemeshPipeline.cpp` does not call the chain. The aggregate component implementation (`RemeshPipeline.cpp:17459`, with the `std::async` launch at `:17758`) runs `remesh_surface_cells_from_cross_field_impl` (`:15531`). That builds the plan (`:12990`) and hands it to tracing (`:13100`). It allocates no fill, triangulation, disc, square-map, support or assembly storage.
- So the "first dependent allocation" that the turn must precede does not exist in the product. It first appears when the 65D per-disc dispatch gives the chain a product caller, as TB-REV-204's successor determination (step 5) sets out.
- Dispatch changes are forbidden in this turn. That is a stop condition in the TB-REV-208R successor determination.
- Gating the aggregate implementation instead would bound allocations the product never makes, and could refuse inputs that produce results today. That would violate the requirement that admitted outputs stay unchanged.
- The triangulation demand is computed from built fragments (the CB-243 staged design), not from plan data alone. It can therefore be wired only at a fragment-to-triangulation boundary inside a caller.

## Reviewer error

The TB-REV-208R successor determination assumed that the product component path allocates chain storage. It does not. The successor was ill-posed. TB-REV-207 XX4's phrase "test-only" meant that the chain is unreached, not merely that the admission is unwired.

## Options

The budget stays `kQuadAssemblyResourceBudget` under every option. TB-REV-206 forbids raising it.

1. **An unwired, compile-only summed-admission function.** It is a checked sum of the three stages plus scratch, with an explicit `embeds` flag. The flag is always true on this path (`RegionQuadSupport.cpp:104`, `:111`, `:180`). Unit witnesses are included. It does not meet the "before allocation" obligation, and it is speculative code without a caller.
2. **Recommended: fold the wiring into the 65D per-disc dispatch DEFN.** The summed admission is wired, with its ordering and refusal witnesses, at the point where that DEFN introduces the product caller. The witnesses must fail if the check is removed or moved after the fragment and triangulation allocations. 65D still waits for the owner's Certified-vs-D1 decision, so the only open step before it is that decision.
3. **A product chain orchestrator with no pipeline caller.** Admission is wired inside it. It creates new product surface whose only users are tests, and it needs an owner ruling.

## Closeout

| Duty | Answer |
|---|---|
| Owner decision | Choose option 1, 2 or 3. Option 2 is recommended. Owner Certified-vs-D1 is still pending and is required before 65D. |
| Boundary | Documentation only. Design stop; no product, test, selector, gate or DESIGN change. |
