# M6-CP3-DEFN-P13-SEAM-MESH-DEMAND-ADMISSION — definition (DRAFT, 2026-12-01 UTC)

## Authority

- TB-REV-209R adversarial review AB2–AB3.
- The summed admission DEFN.
- DESIGN item 9 and `:847`.
- The row-1097 ruling: option 1.

Base `516d333e0`. Runtime-free.

## Design

- **A fourth admission stage, `ResourceAdmissionStage::SeamsAndMesh = 3`.** Seams and mesh are admitted once, together, after the aggregate. The demand is read from the built schedules, corner sides and quad supports. The order rule is unchanged: out of order is InputMismatch.
- **No new chain stage.** The chain refuses at `RegionQuadChainStage::Seams`, the stage that would have run. The admission refusal carries the precise typed stage.
- **The existing three demands and their functions are unchanged.**

## Demand derivation

Counts: W walk darts; R regions; Z schedule walk sides; O schedule-side runs (Σ `scheduleSideCount`); C side counts (Σ `count`); L the supports' local vertices; Q the supports' quads.

**`certify_seam_reciprocity`** (`SeamReciprocityCertificate.cpp`):
- An occurrence of span count n holds n + 1 points (`:163–169`). A side's occurrences cover its count, so points ≤ C + O.
- Records, 4W + 2R + 4Z + 7O + points in total:
  - walk uses and owners with their keys, plus one owner copy at a time (`:89–99`, `:43`, `:113`, `:234`): 4W;
  - region index and supported regions (`:91`, `:125`): 2R;
  - scheduled owners with their keys, spans and seams (`:105–108`, `:183–185`, `:191`, `:224`): 4Z;
  - occurrences with their keys, the incidence map, arcs, consumed arcs with their keys, and owner lists (`:124`, `:146`, `:152–173`, `:193`, `:220`, `:231`): 7O.
- Rationals: 3·points + O + Z (`:160`, `:169`, `:224`).

**`assembled_quad_mesh`** (`AssembledQuadMeshGeometry.cpp`):
- One position row and one id per global vertex, at most L (`:72–79`).
- Q quads (`:81–84`).
- 5 transient rationals per evaluation (`:38–58`).

All arithmetic is checked. A count that does not fit is CountOverflow.

## Pre-admission bounds

- **`build_region_boundary_schedules`** (`GlobalConformityBaseline.cpp`):
  - an incidence map of |baseline incidences| (`:988`);
  - R schedules (`:991`, `:1052`);
  - one side per walk ordinal, W in total (`:1047`);
  - a per-region incidence set no larger than its walk (`:994`).
- **`build_region_corner_sides`** (`RegionCornerSides.cpp`):
  - maps of |candidate traces| and |singularity ports| (`:45`, `:51–52`);
  - R results (`:84`, `:165`);
  - a per-region arc table sized to its schedule (`:93`);
  - corners and sides no larger than it (`:147`, `:163`).
- Both are linear in sizes already resident (plan, baseline, network). They are stated as bounds, not admitted.
- **The fragment shape scratch** is already admitted: 3P records and 2P rationals (`QuadAssemblyResourceAdmission.cpp:205`, `:209`).

## Witnesses and their falsifiers

All in `directional_compiled_api_tests`.
- **1099 `SeamMeshDemandBoundsTheBuiltSeamsAndMesh`.** A non-vacuity lower bound on the built sphere: the demand must be at least the built mesh's 2 × rows + seams, its quads, and the seam count. No mutation claim is made for this row; soundness rests on the cited static derivation.
- **1100 `SeamMeshRefusalLeavesTheAdmittedTotalUnchanged`.** It checks the admitted total and count before and after a refusal, against values computed independently in the test. Falsifiers:
  - a refusal records its demand or count;
  - the order check is skipped;
  - the refusal names the wrong stage.
- **1101 `RefusesSeamsAndMeshWhenTheBudgetCoversOnlyTheEarlierStages`.** Falsifiers: the check is removed (the seams have no entry admission of their own), or the refusal names the wrong stage. `completed` must end at `QuadSupports`.
- **1102 `SphereChainCompletesAtTheExactFourStageBudget`.** Falsifiers: the fourth stage is admitted twice, with a larger demand, or not at all.
- **Corrected expected value, row 1097:** three-stage sum → four-stage sum, with the fourth term from the staged functions.

## Frozen identities

- CB-251 diff `de777b84…b62f` (23,114 B, +316/−5).
- TSV `09a116ae…ff76` (1102 rows, membership 1183).
- See the exact manifest for the blobs.

## Carried

- **Ordering.** That each check precedes its stage's call is established by static review of `build_region_quad_mesh`, not by test.
- **Sphere only.**
- **Diagnostics.** YY4, and YY5 (the 334 unguarded fixture `std::clog` lines).
- **Owner.** The Certified-vs-D1 decision is needed before the flip.

## Turn sequence

CB-251 → TB-EXEC-210 → TB-REV-210 → DEFN-P13-DISPATCH-OPTION-OFF-CALLER.

## Review verification
- Review fix: the row 1099 comment and falsifier were narrowed to a lower-bound non-vacuity check. Soundness rests on the cited static derivation (same error class as ZZ4).
- Review ruling: row 1097's expected value is corrected from the three-stage to the four-stage admitted sum. This is exact equality, not weakened.
- Independent Haiku check: all 9 items PASS. The diff applies and reverse-applies on `516d333e0`. Post blobs: QuadAssemblyResourceAdmission.h `d040f79b`, RegionQuadMeshChain.h `cc528e00`, QuadAssemblyResourceAdmission.cpp `edd5f5d0`, RegionQuadMeshChain.cpp `c5247958`, tests `bcbf4c32` → `9eaeed46` (sha256 `dea92a72cb7a13e72c783e879378118d0b73d4c3756aba057cd6dd6233a26782`). Existing stage functions are byte-unchanged. `admit_seams_and_mesh` precedes `certify_seam_reciprocity` with no allocation between them. The TSV prefix is identical, RR4 is unique, and nothing is deferred; membership is 1183. -fsyntax-only gives 0 errors with warnings unchanged; this is not compile evidence.
- Output: none of the 12 chain-stage sources writes to a stream. The 334-line block comes only from the static `prescribed_sphere_run()`, once per process.
