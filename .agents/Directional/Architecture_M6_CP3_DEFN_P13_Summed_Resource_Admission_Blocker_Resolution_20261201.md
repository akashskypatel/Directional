# M6-CP3-DEFN-P13-SUMMED-RESOURCE-ADMISSION — blocker resolution (2026-12-01 UTC)

## Situation

The [design stop record](Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_Stop_20261201.md) blocked this DEFN. Its finding was that the summed admission has no product allocation to precede until the chain has a product caller, and that caller belongs to 65D dispatch. The owner instructed the Review to resolve the block. This record resolves it. The owner may override it.

The Review chose option 2, realized in stages. This decides no tier and changes no product code, dispatch or veto.

## Facts

These are the facts I rechecked against the repository at `fbb798fd9`.

- DESIGN `.agents/Directional/DESIGN.md:46` (item 9): global, auditable budget.
- DESIGN `:847`: budget exhaustion is a disposition input with a typed refusal, not a hard failure.
- DESIGN `:56–57` and `:250`: D0 and D1 differ only in whether the calibrated item-10 quality gates are met. D1 is the disposition when structure verifies and a quality gate is missed.
- DESIGN `:231`: A4 is local construction per region.
- TODO `:625`: 65D is per-disc dispatch with typed declines. It retires O50 and fixes the Amendment-19 flags at `src/pipeline/RemeshPipeline.cpp:13310`.
- **Correction.** TODO `:185` is a superseded owner block, not the admission design. The design is in the [staged admission DEFN](Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md) (SA1–SA3) and the [admission capacity DEFN](Architecture_M6_CP3_DEFN_P13_Admission_Capacity_Component_Order_20261130.md) (AC1–AC3).
- `include/directional/pipeline/RemeshPipeline.h:142–143` and `:172`: `SurfaceCellOptions` has no option that selects the route.
- **Correction.** The summed `admit_resources` is defined at `src/geometry/QuadAssemblyResourceAdmission.cpp:146` (declared at header `:103`). The brief cited `:157`, which is `admit_region_quad_assembly`. Staged admissions: `admit_region_fragments` at header `:163`; `admit_region_triangulation` at header `:220` and `cpp:389`; `admit_region_quad_assembly` at header `:117`. The budget is `kQuadAssemblyResourceBudget` (header `:52–53`).
- Test-side chain helpers in `tests/SurfaceCellTracingDisplayTests.cpp` at `:2214`, `:1125`, `:2230`, `:2640`, `:2900`, `:3213`, `:3624` (the helpers, in pipeline order).

## Resolution

- **Option 2 is adopted.** The summed-admission wiring belongs to 65D, and it is defined where a product caller of the chain is introduced.
- **Option 1 is rejected.** It is speculative code with no caller, and it cannot satisfy "before allocation".
- **Option 3 is rejected as a standalone end state.** It is adopted only as the first slice of 65D, which gains its pipeline caller in the very next slice.

## Realignment

- **R1. The tier gate applies to the flip, not to the option-off slices.** This corrects the earlier records (TB-REV-207, the TB-REV-208R determination and the stop record), which said Certified-vs-D1 is required before 65D. By DESIGN `:56–57` and `:250`, the tier only fixes which quality acceptance the strict gates require and how a miss is dispositioned. The route, the admission and the option-off equality are tier-independent. A Certified answer later changes the φ weights inside the chain's map stage, not the chain interface. D1 names the misses at the flip.
- **R2. 65D is split into narrow slices.**
  - **(a)** This resumed DEFN freezes two compile-only CBs and the TB-EXEC-209 manifest.
    - *CB-248, staged summed admission as a product function.* Fill admission runs before fragments. Triangulation admission comes from the built fragments. The aggregate admission runs before the disc, map, support and assembly stages. All are summed with checked exact arithmetic against one `kQuadAssemblyResourceBudget`, including the admission's own scratch. The result is a typed refusal that names the stage, with the actual `embeds` flag. It ships with unit witnesses.
    - *CB-249, product chain function.* It composes plan snapshots, fragments, triangulation, square maps, supports, seams, the certified complex and the mesh. It calls the CB-248 admission at each stage boundary, before that stage allocates. It has no pipeline caller yet. Its witnesses: the sphere result is bit-equal to the existing test-helper composition; a reduced-budget refusal names its stage and shows that no later stage ran; an ordering witness fails if a check is removed or moved after its stage's allocation.
    - *Gate.* The TB208 TSV plus the new rows. RR4 is asserted. Existing rows are zero-tolerance equal to the TB208 and TB208R references.
  - **(b)** The next DEFN, `M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER`, adds a default-off `SurfaceCellOptions` field and the component-path caller with typed declines. Option-off output stays equal on every row. A structural witness covers the option-on case. No flip.
  - **(c)** The owner's Certified-vs-D1 decision, then the 65D flip DEFN: 27-row timing, retirement of O50, the Amendment-19 flags at `RemeshPipeline.cpp:13310–13312`, independent acceptance, and quality acceptance per tier.
- **R3. Label conflict.** TODO `:2109` and `:2583` use "65D D8 `…A3-CONSUMPTION-RECEIPT-VALIDATION`" historically. The canonical meaning of 65D is now per-disc dispatch. This is noted here, and the history lines are not rewritten.

**Stop conditions carried:** a stage demand not computable before its allocation; any dispatch or pipeline change (forbidden until slice b); a budget raise; any φ, veto, A3, corner, sliver, B1 or validator change; deciding the tier; any change to current outputs.

## Turn sequence

1. Resume `M6-CP3-DEFN-P13-SUMMED-RESOURCE-ADMISSION`, re-scoped per R2(a). **NEXT.**
2. CB-248 (compile-only), then CB-249 (compile-only).
3. TB-EXEC-209, then TB-REV-209.
4. `DEFN-P13-DISPATCH-OPTION-OFF-CALLER`, then its CBs, then a TB and REV.
5. The owner's Certified-vs-D1 decision (any time; required before the flip).
6. The 65D flip DEFN (27-row timing, O50 retirement, Amendment-19 flags, quality acceptance per tier), then CB, TB and REV.
7. YY5 library-diagnostics DEFN.
8. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

## Closeout

| Duty | Answer |
|---|---|
| Owner decision | The owner instructed the Review to resolve the block; the Review chose option 2 in stages. The owner may override. |
| Tier | Not decided. R1 moves the tier gate to the flip. |
| Boundary | Documentation only. No product, test, selector, gate or DESIGN change. |
