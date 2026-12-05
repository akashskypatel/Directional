# M6-CP3-TB-REV-209R — adversarial review (2026-12-01 UTC)

Reviews the [TB-REV-209R independent review](Architecture_M6_CP3_TB_REV_209R_Summed_Admission_Witness_Correction_Independent_Review_20261201.md). Runtime-free. No product, test, selector or TSV bytes change.

## AB1 — WC2 acceptance: concur

- CB-250 is commit `881336779`. It changes only `tests/SurfaceCellTracingDisplayTests.cpp`, +30/−9, blob `0516e2ac` → `bcbf4c32`, sha256 `ac824255…ff88`. This is the frozen diff.
- TB209R result `15512851985`: all 1098 rows PASS. Comparing raw logs with TB209 `15501335286` gives 645 exact, 453 equal after N1 only, and 0 unequal. Rows 1094–1098 are equal after N1 only. No N3, no strip rule and no line-count contract was used. The TSV `27539178…7c7c` is unchanged, and membership is 1179.
- No commit since `9fb5ba1ff` touches `src/`, `include/`, CMake, a TSV, a policy file or DESIGN.md.
- WC2 is accepted for the frozen test gate only. The TB209 STOP stands, and no credit is granted to it retrospectively.

## AB2 — Realignment: the seam and mesh stages are unadmitted, and the next turn adds a product caller

- `build_region_quad_mesh` calls the staged admission before fragments (`src/geometry/RegionQuadMeshChain.cpp:84`), before triangulation (`:97`), and before square maps (the aggregate, `:116`). `admit_region_quad_assembly` (`src/geometry/QuadAssemblyResourceAdmission.cpp:157–191`) sums the disc, square-map, quad-support and complex-assembly demands only.
- `certify_seam_reciprocity` (`RegionQuadMeshChain.cpp:162`) and `assembled_quad_mesh` (`:179`) allocate with no admission and no stated bound.
- The architecture requires this bound **before any production caller**, not only before the flip:
  - HH2, TB-REV-202 item 9;
  - TB-REV-200 ("the last item before a production caller");
  - ORIENTATION §7 ("HH2 checked arithmetic/resource bound before any unbounded or production caller");
  - DESIGN item 9 (one global, auditable budget).
  A default-off `SurfaceCellOptions` field still makes the chain reachable from production by any caller that sets it.
- **Review error:** [the summed-admission DEFN](Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_20261201.md) note (a) deferred the seam/mesh term to "before the 65D flip". That deferral was wrong. TB-REV-209R carried it forward as a 65D item and froze the caller DEFN as the next turn. That ordering is withdrawn.
- **Realignment:** insert `M6-CP3-DEFN-P13-SEAM-MESH-DEMAND-ADMISSION` before the caller DEFN, along with its CB, TB and REV.
  - Contract: one admission of seam and mesh demand, checked and summed into the same budget, called before `certify_seam_reciprocity` allocates. Its demand is derived from inputs already in hand (sides, supports, or admitted assembly counts), not from running the stage.
  - The three existing stage demands stay byte-unchanged, so rows 1094–1098 keep their meaning.
  - Witnesses:
    - a budget equal to the exact sum of the earlier stages refuses at the new stage, with a typed stage name, and `completed` ends at QuadSupports;
    - the refusal leaves the admitted total and stage count unchanged, checked against independently computed values;
    - the sphere chain still equals the stage-by-stage composition.
  - RR4 uniqueness is asserted. Every existing row stays raw-equal under N1/N2.
  - STOP if the seam demand cannot be bounded before the call without running the stage.

## AB3 — Allocations before the first admission must be stated

`build_region_boundary_schedules` (`:67`) and `build_region_corner_sides` run before the first admission (`:84`). The admission's own scratch (`region_fragment_shape` key vectors) is also unadmitted. These look linear in the topology plan, which is already allocated. The seam/mesh DEFN must either state that bound with source citations or admit it. "Looks linear" is not acceptance.

## AB4 — The caller DEFN, as frozen, is one monolithic slice

The frozen NEXT_TURN combines the option field, the decline taxonomy, the caller, the equality gate and the option-on witness. When it runs, after AB2, it must freeze at least two CBs:
- (i) the option field and the typed decline type, with no caller. It must establish whether any digest or receipt hashes `SurfaceCellOptions` (`include/directional/pipeline/RemeshPipeline.h:142`) or its size; if so, it proves option-off byte equality.
- (ii) the component-path caller.

It must also define what option-on produces: whether it replaces the component's output or is recorded alongside it. Typed declines, including budget exhaustion, must reach the disposition record (DESIGN `:847`) and must not fall back silently.

## AB5 — Carried

- Admission ordering is established by static review only.
- The witnesses cover the pinned sphere only.
- YY4 and YY5: 334 shared diagnostics.
- WW2, OO4/RR3, O50, O53/HH1, GG3 and Vase remain open.
- The owner's Certified-vs-D1 decision is required before the flip.
- The owner has not yet confirmed the ORIENTATION move or the REVIEW_TURN_POLICY §3.1 wording.
- No tier is decided and no CP3/497/D0/H4/V5 is promoted.

## Turn sequence

1. `M6-CP3-DEFN-P13-SEAM-MESH-DEMAND-ADMISSION` — **NEXT**. Runtime-free. Freezes one exact product+test CB diff and one TB manifest.
2. `M6-CP3-CB-251-P13-SEAM-MESH-DEMAND-ADMISSION`. Compile-only.
3. `M6-CP3-TB-EXEC-210`, then `M6-CP3-TB-REV-210`.
4. `M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER`, which freezes at least two CBs per AB4. Then those CBs, then their TB and REV.
5. The owner's Certified-vs-D1 decision, then the 65D flip DEFN: 27-row timing, O50 retirement, Amendment-19 flags, tier quality acceptance.
6. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
