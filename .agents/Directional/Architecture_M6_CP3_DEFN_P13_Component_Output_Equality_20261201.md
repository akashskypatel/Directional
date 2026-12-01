# M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY — fragment diagnostics gate and serial/parallel equality (2026-12-01 UTC)

## Situation

This definition answers the [TB-REV-207 adversarial review](Architecture_M6_CP3_TB_REV_207_Adversarial_Review_20261201.md), findings XX1–XX3. Those findings amend the TB-REV-207 successor scope. They identify the root cause of the N3 record-order drift (UU3) as an ungated product write, and they name two test gaps: row 1091 can pass vacuously, and the capacity slack is printed rather than asserted.

This turn is runtime-free and tier-neutral. Nothing was built or run. The owner's Certified-vs-D1 decision is still pending and is not decided here.

It freezes three compile-only exact diffs and one gate:
- CB-245, a product change that gates the stderr emission, with one test;
- CB-246, a tests-only serial-versus-parallel equality test;
- CB-247, a tests-only assertion on the row-1087 slack bound.

## CE1 — CB-245: gate the fragment diagnostics write (XX1)

**The change.** One argument at `src/geometry/GlobalTopologyPlan.cpp:2589` changes from the literal `true` to `diagnostics != nullptr`. Only the stderr text changes.

**Side-effect analysis.**
- The emitter, `emit_region_euler_certificate_diagnostics` (`:1867–1903`), only formats and writes to `std::cerr`.
- `emitEulerDiagnostics` is read only at `:2240`, and it is passed through at `:2301` and `:2404`.
- The support values are computed earlier, at `:2225–2239`, so gating the write does not change them.
- The other caller passes `false` (`:2840–2847`).

**Census of consumers.** No test, harness or comparator reads the text `M3_CP4AB_FRAGMENT_DIAG`. The local driver merges stderr into raw logs (`tools/m6_cp3_local_gate_driver.py:137–144`), so the text appears in raw logs but is not compared. The selector manifest mentions the environment variable at `Required_Green_Selector_Manifest.md:723`; that mention is prose and is addressed under the correction (a) below.

**The test.** It swaps the `std::cerr` buffer under RAII, clears and restores the environment variable, asserts that a marker is captured and that both component plans are built, and then asserts that no `M3_CP4AB_FRAGMENT_DIAG` text is present.

**Non-vacuity.** On the old bytes, the literal `true` writes the record, so the test would fail there.

## CE2 — CB-246: serial versus parallel equality (XX2)

**The configuration.** Row 172's configuration is used, because its production is already gate-asserted. The feature sits on component 0, and the entry is the final-validation counterfactual. Row 172 itself sets `parallelizeComponents = true` and `maxComponentThreads = 2` (tests `:10714–10715`) and asserts `is_produced` at `:10739`.

**Routing.** The entry reaches the aggregator at `src/pipeline/RemeshPipeline.cpp:19463–19472`. The worker count is `max(1, min(threads, components))` at `:17542–17548`, and the asynchronous launch is at `:17758`.

**The two runs.** Serial uses one thread and parallel uses two. Both runs must ASSERT that a result was produced. The comparison is `first_produced_run_difference`, which compares doubles bitwise through `std::bit_cast`.

**Coverage.** The covered and uncovered lists come from the author's report:
- per-component stage products are not exposed by this entry;
- `SourceTopologyRegions` has no `operator==`;
- a nested defaulted `operator==` may compare doubles with `==`, which would not be bitwise.

**Negative witnesses.** The test includes self-equality, a flip of the sign of zero, and an increment of a lineage `localVertex`. Each must be detected as a difference.

**Prediction and routing.** Production with one worker is a prediction, not a fact. A RED result is a product finding: production depends on thread count. It is routed to TB-REV-208 and is not adapted to.

**Row 1091 is unchanged by decision.** Its fixture configuration (feature on component 1, components from the cross-field entry) has no gate-asserted production. The author stopped correctly on the first draft, which would have needed a different production configuration. Row 1091 therefore remains a weaker check. UU3 closure rests on the new CB-246 test together with CE1.

## CE3 — CB-247: the slack bound (XX3)

Row 1087 now asserts that demand ≤ 10 × actual for all six printed ratios, with actual > 0 and overflow guarded. The TB207 values from the execution report (lines 60–61) pass:

| Ratio | Demand | Actual × 10 | Passes |
|---|---:|---:|---|
| 1 | 6207 | 9840 | yes |
| 2 | 192 | 1920 | yes |
| 3 | 14995 | 33460 | yes |
| 4 | 12010 | 33160 | yes |
| 5 | 8858 | 13360 | yes |
| 6 | 12547 | 27420 | yes |

No new test is added.

## CE4 — gate and TB-EXEC-208 rules

- The TSV is `gates/Architecture_M6_CP3_CB245_CB246_CB247_TB208_Component_Output_Equality_Full_Gate_Case_Manifest.tsv`, 1093 rows, SHA-256 `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`. Rows 1–1091 are byte-identical to TB207 (`6424dae4…312b`).
- Rows 1092 and 1093 use binary `directional_surface_cell_producer_tests`, identity prefix `defn-component-output-equality:`, and expect `PASS`.
- RR4 is asserted: row ids, identities and binary/test pairs are unique, and neither new pair is in the deferred ledger.
- Membership is 1174 (1093 + 81 deferred). TB207 was 1172.
- TB-EXEC-208 passes 1093/1093. Rows 1–1091 are N1/N2-equal to TB207 result `15443438599`, after removing only complete `region_support_projection` records from the TB207 baseline. The candidate N3 tolerance is zero, and any `M3_CP4AB_FRAGMENT_DIAG` text in a candidate raw log is a STOP.
- Receipts 1045, 1050, 1056, 1067, 1072 and 1083–1087 are byte-identical. Rows 1092 and 1093 are recorded verbatim.

## Verification

An independent Haiku pass is reported by the closeout brief, and I did not re-run it. Its results: hashes and blobs match; the chain applies and reverse-applies on `ad8f77f18`; `-fsyntax-only` gives 0 errors with warnings unchanged (21/27/24), which is not compile evidence; the change includes one product `-` line; no assertion was removed; there are no plan identifiers; there is no CMake, header or fixture change; the new names are unique.

In this turn I verified the three diff hashes and sizes, applied the chain in a scratch worktree (every blob and SHA-256 in the manifest matched), and checked the TSV (1093 rows, RR4, deferred ledger, membership 1174).

## Review corrections and recorded corrections

- **(a) Selector manifest prose.** `Required_Green_Selector_Manifest.md:723` states that the certificate emission sits behind `DIRECTIONAL_CP4AB_FRAGMENT_DIAGNOSTICS=1`. That is false at HEAD before CB-245, where the literal `true` at `:2589` makes it unconditional. After CB-245 it becomes true. The prose is left unedited, and this record is the correction.
- **(b) Citation.** The verifier corrected a citation: the TB207 report's ratio lines are 60–61, not 59–60.
- **Own errors (Review Agent).** None new in this definition. Earlier own errors are recorded in TB-REV-207 adversarial (XX1–XX3).

## Turn sequence

1. **CB-245** (NEXT). Compile only.
2. **CB-246.** Compile only.
3. **CB-247.** Compile only.
4. **TB-EXEC-208.**
5. **TB-REV-208.** Closes UU3 if green.
6. **The owner's Certified-vs-D1 decision,** at any time.
7. **DEFN 65D.** SA3/AC2 summed admissions; option-off first; 27-row timing; flip after UU3 is closed.
8. **O53/HH1 → GG3 → Vase → O50 → O41 and the switch.**

Not allowed in any of these: changing other product code or diagnostics; raising the budget; deciding the tier; wiring admission into product; changing φ weights or the solver; changing dispatch or the veto; changing A3 counts, breakpoints or corner ownership; deleting slivers; repairing B1 or the fallback; weakening the validator or any test; or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | XX1 (CE1) and XX2 (CE2) are frozen. XX3 (CE3) is frozen. XX4 and XX5 remain carried to 65D. UU3 closes only with TB-REV-208. |
| Owner | Certified-vs-D1 pending; not decided here. |
| Boundary | Runtime-free. Definition, three frozen exact diffs and one gate manifest. No product, test, selector or DESIGN change on the branch in this turn. |
