# M6-CP3-TB-REV-207 — adversarial review (2026-12-01 UTC)

## Situation

The [TB-REV-207 independent review](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md) accepted TB207 at 1091/1091 (run 46551817415, result 15443438599). It carried UU3 and froze the successor `M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY`.

This is a runtime-free static review at `9eabd7000`. Nothing was built or run.

## Verdict

Acceptance is upheld. The UU3 carry is upheld. The successor is kept, but its scope is amended by the findings below. The owner's Certified-vs-D1 decision is still pending and is not decided here.

## Findings

**XX1 — Root cause of the N3 drift, and a product defect.**

- `src/geometry/GlobalTopologyPlan.cpp:1900` emits `record=region_support_projection` from inside `emit_region_euler_certificate_diagnostics`, which starts at `:1867`. That function is called at `:2240–2241`, under `if (emitEulerDiagnostics)`.
- The literal `true` is passed at `:2589`, on the canonical-candidate success path. The literal `false` is passed at `:2837–2842`.
- So this write is not gated by `fragment_diagnostics_enabled()` (`:141–144`, consulted only at `:2539`). The sibling writes at `:1500`, `:1657`, `:1674`, `:1789`, `:1812` and `:1864` are guarded by `diagnostics != nullptr`, and the call at `:2247–2248` is guarded too.
- The environment variable `DIRECTIONAL_CP4AB_FRAGMENT_DIAGNOSTICS` is set nowhere in CI, in the harness allowlist (`.agents/Directional/tools/m6_cp3_targeted_artifact_harness.sh`, the environment block near line 411), or in any test setup. A repository-wide `git grep` at HEAD finds it only in code and in documentation.
- Therefore every product plan construction, reached through `src/pipeline/RemeshPipeline.cpp:12990`, writes to stderr. Under parallel components (`std::async`, `RemeshPipeline.cpp:17756–17759`), these writes come from worker threads. That explains the N3 record-order drift in rows 164, 172, 176 and 179. Those four rows and row 1091 all use `make_disconnected_rectangular_feature_pair_mesh`, which has two components.
- This upgrades REV:21 from "plausible cause, not proved exclusive" to a static attribution. This is the only ungated emitter of that record.
- Two defects follow. A library writes debug records unconditionally to stderr on the product path. And the gate's N3 tolerance can mask real order drift for as long as this noise exists.
- Realignment: fix the root cause by gating the write with the existing diagnostics switch, then remove the N3 tolerance.

**XX2 — Row 1091 can be vacuous (agrees with REV:43–45, and sharpened).**

- The test, `tests/SurfaceCellsPhase10Tests.cpp:11874–~11990`, compares only `kind`, `surfaceCellFailure` and `stage` when both runs reject. It does not assert that either run produced output.
- The worker split is established statically. There are two components. `workerCount = min(2, 2)` at `RemeshPipeline.cpp:17543–17547`. The async launch is at `:17756–17759`. The callback runs after the join, at `:17771–17774`.
- So the remaining gap is success and completeness, not branch reach.
- Required: both runs must produce output; the equality must be complete, including bitwise doubles (signed zero) and the lineage and stitch structures; and a negative-sensitivity witness must show that a deliberately perturbed copy compares unequal.

**XX3 — The capacity slack is not guarded.**

- The ≤10× slack target from the DEFN's AC1 is printed only (`tests/SurfaceCellTracingDisplayTests.cpp:4856–4877`). Only lower bounds are asserted (`:4878–4883`).
- The measured ratios meet the target. The maximum is 6.63 for triangulation triangles and 6.31 for fragment vertices (TB207 row 1087). So WW1 is discharged as a measurement, but a regression would pass silently.
- Realignment: assert that every printed ratio is ≤ 10.

**XX4 — Summed admission is still test-only.** No product caller of `admit_region_fragments`, `admit_region_triangulation` or `admit_region_quad_assembly` exists. The only callers are tests at `:4798`, `:4894`, `:4988` and `:4991`. That is correct for now. It is carried to 65D (SA3/AC2). No action.

**XX5 — The ~230k-face capacity is an estimate, not a measurement.** Row 1089 prints no totals. It is carried to 65D timing. No action.

## Own errors (Review Agent)

- CB-244 allowed matched-rejection equality, so row 1091 could pass without either run producing output (XX2).
- CB-243 left the slack target unasserted (XX3).
- The CB-244 DEFN attributed the drift to diagnostics but did not notice that the record was ungated. It proposed proving output equality instead of removing the cause (XX1).

## Realigned scope of `M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY`

The DEFN is runtime-free and tier-neutral. It freezes three narrow exact diffs and one gate.

- **CB-245 (product, one guard and one test).** Gate the `region_support_projection` emission behind the existing fragment diagnostics switch, consistent with its siblings. Add a test that captures stderr around a component plan build with the environment variable unset, and asserts that no `M3_CP4AB_FRAGMENT_DIAG` text appears. **Before freezing this CB, census every consumer of that text:** tests, the harness, gate comparators and receipts. Stop if any gate row or receipt depends on it. The selector manifest also mentions the variable (`Required_Green_Selector_Manifest.md:723`), and that reference must be covered by the census.
- **CB-246 (tests only).** Row 1091 must require that both serial and parallel runs produced output. The equality must be complete, including bitwise doubles (signed zero) and the lineage and stitch structures. Add a negative-sensitivity witness: a deliberately perturbed copy must compare unequal.
- **CB-247 (tests only).** Row 1087 must assert that every printed demand-to-actual ratio is ≤ 10.
- **TB-EXEC-208 gate.** Rows 1–1091 are retained, with the new rows added. RR4 uniqueness is asserted. The baseline comparison removes only complete `region_support_projection` records from the TB207 baseline. The N3 tolerance on the candidate is zero.

## Turn sequence

1. **`M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY` (NEXT).** Freeze the three diffs and the gate, after the consumer census in CB-245.
2. **CB-245, then CB-246, then CB-247.** Each is compile-only.
3. **TB-EXEC-208, then TB-REV-208.** This closes UU3 if all rows pass.
4. **The owner's Certified-vs-D1 decision,** at any time before 65D.
5. **DEFN 65D.** SA3/AC2 summed admissions, option-off first, 27-row timing, and the flip after UU3 is closed.
6. **O53/HH1 → GG3 → Vase → O50 → O41 and the switch.**

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | UU3 root cause found statically (XX1). AC2/SA3 and WW2 carried to 65D and φ. XX2 and XX3 open until CB-246 and CB-247. |
| Owner | Certified-vs-D1 pending; not decided here. |
| Boundary | Runtime-free static review. Documentation only: no product, test, selector, gate or DESIGN change on the branch. |
