# M6-CP3-DEFN-P13-ADMISSION-CAPACITY-COMPONENT-ORDER — two-stage fill capacity and serial-parallel equality (2026-11-30 UTC)

## Situation

This turn follows from the [TB-REV-206 successor determination](Architecture_M6_CP3_TB_REV_206_Successor_Determination_20261130.md). It addresses two findings:
- **WW1:** the fill demand bound of CB-242 is too loose to wire. Its triangle term is about 88× the measured sphere triangles, so the default budget binds at about 24,000 faces, which blocks wiring at ordinary mesh sizes.
- **WW3 (UU3):** the N3 record-order drift in the diagnostic output is localized to component worker threads, but no test yet shows that product outputs are equal under serial and parallel component execution.

It freezes two narrow compile-only CBs, one tests-only, and one gate. It is runtime-free: nothing was built or run. It decides no tier, and the owner's Certified-vs-D1 decision is still pending.

## AC1 — CB-243: two-stage fill admission (WW1)

CB-243 replaces CB-242's single fill demand with two stages, and leaves no orphaned code.

**Fragment stage.** It is admitted from F (source faces) and the plan. It adds the per-face maxima of pieces and edge points, and counts only the peak per-face working storage.

**Triangulation stage.** It is admitted from the built fragments' ring vertices, ears, breakpoints and corners. T0 = ears + b, and splits ≤ ⌊3T0/2⌋. Only the peak per-region working storage is counted.

**Coefficient corrections against CB-242.** Face-piece keys are 6, not 5. Per-point rationals are 15, not 20.

**Slack target.** At most 10× per component on the sphere. The split bound (triangles ≤ 4·T0) is the irreducible factor.

**Static estimates, to be measured by TB-EXEC-207.** The fragment stage is about 6.3× (vertices), 1× and 3.4×. The triangulation stage is about 4.2× (vertices) and 4.6–8.3× (triangles). Binding capacity is about 230,000 source faces at the sphere's ratios, against 23,977 before. These are static estimates and are not yet measured.

**Vase.** No Vase receipt is provided. No test helper drives `vase.off` into the fill snapshots, and Vase is still completion-RED with GG3 open. Its capacity there is unmeasured.

**Tests.** Tests 1087–1089 were changed. The verifier listed every removed assertion with its replacement, and no checked property was lost. New row 1090 is `QuadAssemblyResourceAdmission.RefusesTriangulationDemandOverBudgetOverflowingOrMismatched`.

## AC2 — the composition restated (SA3)

The header documents the composition: admit the fragments, then the triangulation, then the aggregate, each against what remains of the one budget. Equivalently, `admit_resources(add_resources(...))`.

Summing over-counts fragment working storage that has already been freed. That over-count is conservative. The fragment domains that are live during triangulation are counted in the fragment stage, which is why the sum is required.

No product API enforces this composition yet. 65D must.

## AC3 — CB-244: serial-versus-parallel component equality (WW3, UU3)

**Static finding.** Component runs are stored and read by index, not by completion order. The relevant sites are `src/pipeline/RemeshPipeline.cpp:17751`, `:17762`, `:17773`, `:17807–17809` and `:18060–18065`. The counterfactual path's equivalent block is at `:19590–19611`. Execution is truly concurrent: `std::launch::async` with a worker count of 2 (`:17541–17548`, `:17758`, `:19603`).

The N3 drift is therefore attributed to diagnostics emitted from worker threads. This attribution comes from the static reading and is not a measured proof.

**Row 1091.** `SurfaceCellAuthorityContractCutover.SerialAndParallelComponentExecutionProduceIdenticalOutputs` compares, in index order:
- outcomes, region ids and canonical boundaries;
- arc and rail counts, completed patches and product fields;
- cross-field matrices, provenance and lineage scalars.

Known omissions:
- lineage stitch-identity structs;
- other stage products;
- only four failure fields on rejection.

~~If row 1091 is GREEN, UU3 closes for product outputs.~~ TB-REV-207 correction: row 1091 accepts the specified comparisons only. Matched rejection is permitted; no receipt proves the produced branch, and stitch identities and other consumed stage products are omitted. UU3 remains open until a nonvacuous complete semantic comparison passes independent review. The original equality obligation is not weakened.

## Turn sequence

1. **CB-243** (NEXT). Compile only.
2. **CB-244.** Compile only.
3. **TB-EXEC-207**, then **TB-REV-207**.
4. **The owner's Certified-vs-D1 decision**, at any time.
   - If Certified: a DEFN for positive φ weights plus WW2.
   - If D1: the misses and WW2 are named in 65D.
5. **DEFN 65D per-disc dispatch**, carrying AC2 (SA3): three summed admissions against one budget, with typed failures. Option-off first, then a TB with timing on the 27 sphere rows, then REV, then the flip once UU3 is closed.
6. **O53/HH1 → GG3 → Vase → O50 → O41 and the switch.**

Not allowed: deciding the tier; changing φ weights or the solver; raising the budget; wiring admission into product; changing dispatch or the veto outside step 5; changing A3 counts or breakpoints or corner ownership; deleting slivers; repairing B1 or the fallback; weakening the validator; or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | None new in this turn. The TB-REV-206 successor determination records its own error about CB-242's capacity. |
| Verification | The diff hashes and blobs were checked by applying both diffs in order in a scratch worktree at HEAD `0b4c9cc32`. The independent Haiku pass (hashes, apply and reverse-apply, `-fsyntax-only` with 0 errors and unchanged warnings; not compile evidence) and the bound claims are reported as PASS by the closeout brief. |
| Boundary | Runtime-free. Definition, two frozen exact diffs, and one gate manifest. No product, selector or DESIGN change on the branch. |
