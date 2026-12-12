# M6-CP3-DEFN-P13-A5-CHART-OWNER-VERIFICATION — completed bounded definition

2026-12-09 UTC; completed within [TB-REV-249-R1](Architecture_M6_CP3_TB_REV_249_R1_Adversarial_Review_20261209.md). **Planning authority only. No proposed product change has been applied, compiled or executed.**

## 1. Decision and scope

Freeze **BE-2a: exact per-binding chart verification, with the input forwarding it requires**, as `M6-CP3-CB-291-P13-A5-CHART-BINDING-VERIFICATION`. The single semantic boundary is A5 `CornerWedgeFaceBinding::chart` versus the chart owned by the actual source graph. Full `SurfaceOccurrence::chartComponent` membership identity is a separate BE-2b definition/CB/TB/REV.

An input-forwarding-only slice is rejected because the current verifier reads `hardFeatureEdges` only for A0 edge existence. Actual PhaseFront hard edges already exist in the source, so forwarding them alone cannot change a valid-input verdict. Pair forwarding with its first meaningful reader. Combining component identity, actual A4 cell ownership, full fan traversal, A7 fields or public lineage would cross independently testable boundaries and is also rejected.

Normative authority: `DESIGN.md` §§5, 6.1–6.4, 7.1, 7.3, 8–10; frozen M6 R2 at `Architecture_M6_Frozen_Definitions.md:4889–4911`; BE-2 in TB-REV-248-R1; the actual producer at `RemeshPipeline.cpp:3956–3959,4063–4087,4639–4678`. The graph is the established source/chart authority. A8 reconstructs a read-only graph from bound source inputs and independently compares the A5 values; it does not reuse A5's binding-selection decision or publish repaired bindings. This slice does not newly prove the graph implementation on general inputs.

## 2. Actual input and caller census

| Boundary / route at CB290 source | Actual authority and action |
|---|---|
| `SurfaceOccurrenceComplexProducer::produce` | Constructs graph from `sourceFaces`, `phaseFront.sourceTopologyRegions()`, `phaseFront.hardFeatureEdges()`. These exact semantics own the expected chart. |
| `SurfaceProductVerifier::verify_records` | Explicit source matrix, A0 authority and hard-feature-set arguments. Build one graph per invocation after A0 and A5 indexing checks; resolve each binding's A0 topology to the actual row. |
| `SurfaceProductVerifier::verify` and `produce_verified_surface_products` | Forward their explicit source/A0/hard-feature arguments unchanged. No signature or product-envelope change. |
| Main production adapter with nonnull features | Existing equality guard requires the supplied set to equal PhaseFront's set. Preserve that guard and existing A6 overload dispatch. The verifier always receives PhaseFront's own set. |
| Public `build_authoritative_phase_front_mesh` | Its null optional pointer describes the adapter call route, not an empty semantic feature set. Forward PhaseFront's set to verification. |
| `build_authoritative_phase_front_mesh_with_diagnostics` | Same rule as public route; diagnostics remain output-only. |
| `verify_m6cp2_records` test helper | Mechanically replace its literal empty features with its fixture PhaseFront's actual set. Preserve all old assertions and fixtures. |
| Other direct verifier/product-wrapper tests | Their explicit empty sets are square or deliberate A0-negative inputs; retain them as explicit test inputs. No global replacement of every empty set. |

The exact source matrices, A0 and feature references outlive the local graph. Do not lend a graph with different inputs or copy A5 chart labels as expected values. No new graph construction inside the occurrence/binding loops. Existing tally scopes in tracing-display tests cover graph/identity readers, not verifier calls, and source-grid/optimizer counters cover different functions; there is no authorized count-change allowance for inherited tests.

## 3. Frozen product predicate and failure contract

Keep current A0/source and A5 identity checks intact. In the A5 source-incidence partition construct one `SourceChartTransitionGraph(sourceFaces, sourceAuthority, hardFeatureEdges)`.

For each occurrence preserve the existing support-resolver, support-incidence, wedge-face/sheet, BE-1 region-owner and wedge-isolation checks and their per-occurrence refusal priority. If the isolation loop adds a finding for that occurrence, skip its new chart check. For **every** wedge binding that reaches the new check:

1. Resolve `binding.face` through the actual A0 `row_for_topology`.
2. Ask the bound graph for `chart(row)`.
3. Require a returned chart and full exact equality with `binding.chart`, including both the typed `FieldChartId` and canonical topology face.

An absent lookup, unavailable graph/chart, wrong chart ID or wrong chart face emits one occurrence-level finding:

```text
stage = A5
code = SourceIncidenceMismatch
site = a5:wedge-chart-owner
cell = occurrence.id.cell()
occurrence = occurrence.id
relation = absent
quotientClass = absent
```

Do not emit one finding per bad binding. Keep semantic report sorting unchanged. `chart()` already fails closed when the graph is unavailable; that path is statically established here, not a new measured graph-unavailability witness. Earlier source-invalid inputs remain rejected by their existing checks.

Do not require representative `point.face` or `placement.selectedFace` to belong to the wedge. Do not require all occurrences in a HardRail quotient to share a region or chart. Do not infer semantic membership from chart ordinals: the comparison uses the graph's complete typed chart for the actual bound face.

## 4. Frozen witnesses and counterfactuals

The exact test source is in the [unapplied two-file diff](Architecture_M6_CP3_CB291_P13_A5_Chart_Binding_Verification_Exact.diff). Existing fixtures are unchanged; all negatives first require successful verification of a real producer-built baseline. The complete finding above is asserted, including empty unrelated locus fields.

| New filter | Non-vacuity and exact discriminator |
|---|---|
| `M6CP3.VerifierRejectsWedgeChartIdSubstitution` | Real hard-rail fixture has two published charts. Change only the first binding's chart ID to the other existing chart, then to an ID constructible for extent 3 but absent from this two-chart graph. Same face/sheet/support/region; exact singleton rejection in both cases and after occurrence-storage reversal. |
| `M6CP3.VerifierRejectsWedgeChartFaceSubstitution` | Real two-triangle square; substitute the other actual source face inside `binding.chart.face`, retaining the binding's true face and chart ID. Defeats an ID-only comparison. |
| `M6CP3.VerifierRejectsLaterWedgeChartAfterValidPrefix` | Existing split-isolation producer must publish a wedge with at least two bindings and sheets. Its graph has one chart; mutate only the last binding's chart ID, preserve the entire valid prefix and isolation evidence. Defeats checking only the first binding. |
| `M6CP3.VerifierPreservesWedgeChartsUnderSourceFacePermutation` | Both actual source rows move, geometry is unchanged, products are rebuilt. Require nonempty wedges and an actual multi-face wedge, compare complete typed charts against the square's one-chart source oracle, then compare support/region/chart multisets with multiplicity. Not full occurrence/quotient identity or multi-region permutation. |
| `M6CP3.VerifierUsesPhaseFrontChartBarriersAcrossCallRoutes` | The real 3×3 hard-rail grid has eight exact triangles and sixteen edges. Edges `(1,4)` and `(4,7)` separate two four-face chart components within one source component. Independent literal triangle sets plus full sorted A0 component/sheet/face members determine chart order. Verify every A5 chart, one graph build/8 rows/16 edges in the direct verifier, exact failure set when features are deliberately omitted, and successful verified output from both public and diagnostic routes. |

The final test makes input forwarding necessary: the producer's two charts cannot verify against the empty-feature graph's single chart. Replacing the new check with unconditional success, removing the check, keeping the empty adapter fallback or checking only one field/binding causes a frozen assertion to fail. These are static counterfactuals, not executed mutant experiments.

Three additional unchanged controls are selected: `M6CP3.A5ChartBarriersConsumeTypedHardFeatureAuthorityAcrossRelationKinds` (actual ordinary, HardRail and periodic barrier semantics), `M6CP1.NonzeroZ4WitnessPassesProductionCompletionOwnership` (public adapter on real periodic/hard-feature authority), and `M6CP1.A5PhaseFrontSourceFailuresKeepDistinctDiagnostics` (earlier source refusal). Existing TB249 source/support/isolation/BE-1 controls remain in the exact 105-row prefix.

## 5. Exact implementation and immutable execution

[Exact manifest](gates/Architecture_M6_CP3_CB291_TB250_A5_Chart_Binding_Verification_Exact_Manifest.md) binds pre/post blobs, the **18,873-byte patch SHA-256 `e2a241d6f4355e030584536fb496e72be1bda333f2ee5394e495285a340a959a`**, and the [prospective 113-case TSV](gates/Architecture_M6_CP3_CB291_TB250_A5_Chart_Binding_Verification_Slice_Case_Manifest.tsv).

- **CB-291:** apply only the two-file patch; product +18/-5 and test +281/-3. The old test helper's feature argument is the only old test-source semantic change; every old assertion and fixture remains intact. Compile/package the three existing API/completion/producer targets with GMP/GMPXX and `runtimeExecution=false`; prepare only the mechanically adapted immutable TB250 harness described in the manifest. Static applicability and peer review do not prove compilation. If CI is long-running, record the run and end the turn.
- **TB-EXEC-250:** execute the immutable 113-case focused slice, one exact selection per process. All 105 actual TB249 normalized logs must match; the three extra controls and five new cases have no fabricated log predictions. Reopen actual TB249 result bytes for predictions; preserve raw/resource logs, findings/assertions, inventories and every RED. No rebuild, repair, discovery, mutation or arbitrary cutoff.
- **TB-REV-250:** independently adjudicate BE-2a only, exact inputs and all fields/bindings, real barriers and public routes, one graph construction, earlier refusal priority and honest permutation scope. Full component, cell/fan, A7, identity and production remain open.

STOP on source/preimage drift, absent test or binary, changed inherited output, failed fixture precondition, compile failure or a semantic RED. Preserve evidence and return to Review; do not weaken a premise, invent an owner, edit a selector or change the patch during TB. A missing multi-face square premise is a prospective test failure to adjudicate, not permission to remove that assertion.

## 6. Separate later owners

BE-2b must compare the complete valid `SourceChartComponentIdentity` and every binding's component, including its full sorted unique member set; equal numeric labels are insufficient. BF-1 then binds occurrences to actual A4 cell owners. BF-2a uniqueness and BF-2b complete ordered fan/side/seam inventory remain independent slices. BE-3a lineage-set projection and BE-3b equivalence provenance follow separately before BE-4 typed vertex/quad-cycle publication. BE-5 source-grid eligibility, HF-2/ISO-2, and M7 degradation remain distinct. Handoff and TODO contain the complete ordered sequence.

BE-1 and BD-1 remain discharged only on their scopes. TB249 105/105 and 86/86 inherited, TB248 86/86 and 82/82 inherited, CP2 491/491, TB220 strict 1127/1127, TB221 prospective, membership 1215, stable 67/17/50, debt 1/deferred 81, TB213 RED, route B open and production `accepted=false` remain unchanged. No required-green registration or promotion is authorized.

## 7. Exact next turn

```text
NEXT_TURN: M6-CP3-CB-291-P13-A5-CHART-BINDING-VERIFICATION
Owner: Implementation Agent; one Code + Build turn, no Directional runtime.
Authority: TB-REV-249-R1 and completed DEFN-P13-A5-CHART-OWNER-VERIFICATION; exact two-file diff and CB291/TB250 manifest in .agents/Directional.
Do: apply only Architecture_M6_CP3_CB291_P13_A5_Chart_Binding_Verification_Exact.diff (18,873 bytes; SHA-256 e2a241d6f4355e030584536fb496e72be1bda333f2ee5394e495285a340a959a). Build one source-bound chart graph per verifier call and check every binding's full typed chart; forward actual PhaseFront hard features in the adapter and record helper. Preserve earlier per-occurrence support/sheet/region/isolation refusals, the nonnull feature-set equality guard and A6 overload behavior.
Verify: exact pre/post blobs, unchanged old assertions and fixtures, five appended tests; the old helper's feature argument is intentionally corrected. Compile/package directional_compiled_api_tests, directional_surface_cell_completion_tests and directional_surface_cell_producer_tests with GMP/GMPXX and runtimeExecution=false. Prepare only the mechanically adapted immutable a5_chart_binding_artifact_harness.sh specified in the exact manifest.
Falsifiers frozen: same-face wrong existing/absent chart ID; wrong chart face; corrupt later chart after a valid prefix; actual source-row permutation/multi-face positive; independent two-chart hard-rail oracle, empty-feature negative, public/diagnostic positives and one verifier graph build. Exact negatives: A5 / SourceIncidenceMismatch / a5:wedge-chart-owner with complete occurrence/cell locus.
STOP: source drift, missing test/fixture premise, compile failure or unexpected diagnostic returns to Review; do not redesign the patch or weaken assertions. If CI is long-running, record the run ID and end the turn instead of waiting.
Next: M6-CP3-TB-EXEC-250 executes only the frozen 113-case immutable slice (105 exact inherited rows + 3 existing controls + 5 new tests), requiring all 105 actual TB249 normalized logs to match; then M6-CP3-TB-REV-250 adjudicates BE-2a only.
Preserve: BE-1/BD-1 scoped acceptance; TB249 105/105 and 86/86 inherited; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; membership 1215; TB213 RED; route B open; production accepted=false.
Out of scope: full component identity (BE-2b), actual A4 cell binding (BF-1), wedge uniqueness/full fan (BF-2), A7 lineage/equivalence, PhaseFront vertex/quad identity, source-grid eligibility, HF-2/ISO-2, M7 degradation, registration and promotion. No representative-face-in-wedge or single-region-per-quotient restriction.
```
