# M6-CP3-TB-REV-221 — adversarial review of the region-pair row 1134 and successor scope (2026-12-04 UTC)

## Situation

TB-REV-221's acceptance of D7/C1 and its row 1134 adjudication stand ([independent review](Architecture_M6_CP3_TB_REV_221_Region_Pair_Intersection_Independent_Review_20261204.md)). The successor scope is realigned: the census must measure the exact map solve (BG1), not the separation charge. Runtime-free review; no build or test run.

## Background

Row 1134 calls `sphere_chain_products()`, which initializes `prescribed_sphere_run()` (tests/SurfaceCellTracingDisplayTests.cpp:771, :6510). That accessor emits 334 existing FieldTransportAtlas/FieldAlignedCurveNetwork lines.

## Assessment

- **AR1 (accepted; own error).** The pair-intersection DEFN predicted that row 1134 prints nothing beyond the GoogleTest lines. That prediction was false, and the review that directed the DEFN accepted it. The TB-REV-221 adjudication stands: no clean literal TB221 acceptance, no rerun, no suppression, and a prospective full-log comparison of row 1134. Lesson: trace every fixture accessor a new row calls before freezing an output prediction (TB209 precedent).
- **AR2 (gate economy).** All 1134 TB221 assertions passed. The prospective row 1134 log comparison belongs in the next narrow slice TB, against TB221 result 15834833236 under N1/N2. A full 80-minute gate is not needed for a test-only CB; a full gate is required only if CB-263 changes product code.
- **AR3 (main finding; realignment).** The TB-REV-221 successor scope centres on the separation charge n(n+1)/2 and region sizes. That charge is exact arithmetic, already pinned by rows 1131 and 1133, so a runtime census adds nothing. The binding scaling risk is BG1 (TB-REV-214 adversarial):
  - `map_region_to_unit_square` (src/geometry/RegionSquareMap.cpp:154) solves a dense n×n exact rational system by Gaussian elimination (:~267–345).
  - The WorkBudget charges n² up front plus per-row elimination and back-substitution steps (:16–27), about n³/3 operations, per rational operation, not per bit.
  - The default limit is 2^30 (RegionSquareMap.h:76), so refusal is expected near n ≈ 1,470 free vertices. This is an estimate; the DEFN must derive the exact n from the charge formula.
  - Solution numerator and denominator bit lengths are neither tracked nor bounded; only the weights are rounded to 32 bits (:74–97).
  - Sphere regions have at most 21 free source vertices, and no other fixture reaches the map (genus_two is refused at quad tracing; no test builds a RegionBoundarySchedule for another fixture). A sphere census therefore cannot measure scaling.
  - The census must call the map directly on a synthetic disc family with growing n, recording work units and solution bit lengths (counters, not wall time) against pre-registered predictions, with a decision rule for TB-REV-222 on whether an exact-solve DEFN must precede DEFN-P13-QUAD-LINEAGE.
- **AR4.** TR5 (272 s chart-authority cost) stays with DEFN-P13-DISPATCH-COMPONENT-CALLER, as TR5 assigned it, and is excluded from the census.
- **AR5.** Production region sizes are unknown. Vase has 1,274 source vertices and bunny_1k_random 502, but no region partition reaches the map on them. The decision rule must not depend on a production n; a production region-size census is carried to the dispatch-caller DEFN (R5).
- **AR6 (turn split).** DEFN (runtime-free) → CB-263 (compile only, test-only diff) → TB-EXEC-222-MAP-SCALING-SLICE (narrow) → TB-REV-222 (applies the registered decision rule).

## Carried

Everything TB-REV-221 carries, plus the owner route-B decision, pending in parallel. Owner items still pending: Certified-vs-D1, AF4, the ORIENTATION move and the REVIEW_TURN_POLICY §3.1 wording.

## Recommendation

The successor is the NEXT_TURN below, byte-identical:

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS
Owner: definition author; runtime-free; no product change.
Authority: Architecture_M6_CP3_TB_REV_221_Adversarial_Review_20261204.md (AR1-AR6); TB-REV-221 independent review (row 1134 adjudication); TB-REV-214 adversarial BG1; TB221 result 15834833236.
Do: define a census of the exact square-map solve (map_region_to_unit_square: dense n x n exact elimination; work per rational operation, limit 2^30; solution bits untracked) on a synthetic disc family calling the map directly with growing free-vertex count n (sphere regions have <=21; no other fixture reaches the map). Derive the exact work charge in n and the refusing n; register per-n predictions for work units and solution numerator/denominator bits, a per-row cost cap, and the TB-REV-222 decision rule for an exact-solve DEFN before DEFN-P13-QUAD-LINEAGE. Freeze the CB-263 diff (test-only; any product receipt hook justified and digest-neutral), a narrow TB-EXEC-222-MAP-SCALING-SLICE TSV (census rows + TB221 rows 1128-1134; full row 1134 log vs TB221 under N1/N2) and an exact manifest.
STOP: product solver change needed; ambiguous resource owner; predictions not derivable before runtime; any weakening of map certificate, work limit, admission, gate or validators; suppressed or reordered diagnostics.
Then: M6-CP3-CB-263-P13-REGION-MAP-SCALING-CENSUS (compile only) -> M6-CP3-TB-EXEC-222-MAP-SCALING-SLICE (full gate only if CB-263 changes product code) -> M6-CP3-TB-REV-222 (decision rule; exact-solve DEFN if required) -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner route-B decision pending in parallel.
Do not: run anything; re-census the separation charge (pinned by rows 1131/1133); include TR5; change map, weights, work limit, admission, construction, optimizer, validators, thresholds or A8; decide route B, QR5 or Certified-vs-D1; start 65D; promote CP3/497/D0/H4/V5.
```
