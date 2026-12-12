# M6-CP3-DEFN-P13-A5-CHART-COMPONENT-IDENTITY — completed bounded definition

2026-12-09 UTC; completed within [TB-REV-250-R1](Architecture_M6_CP3_TB_REV_250_R1_Adversarial_Review_20261209.md). **Planning authority only. The proposed product/test patch remains unapplied, uncompiled and unexecuted.**

## 1. Decision, ownership and scope

Freeze **BE-2b: independent full occurrence chart-component identity verification** as `M6-CP3-CB-292-P13-A5-CHART-COMPONENT-VERIFICATION`. This is one producer-to-verifier boundary, followed by its own immutable TB and Review. The preceding BE-2a chart/input contract remains accepted; BF-1 cell ownership, BF-2 fan validity and BE-3 lineage/equivalence remain separate.

Normative authority: `DESIGN.md` §§5, 6.1–6.4, 7.1, 7.3, 8–10; frozen M6 R2 at `Architecture_M6_Frozen_Definitions.md:4889–4911`. Every admissible wedge stays within one chart component. A5 already obtains a complete component identity and compares every binding's component (`RemeshPipeline.cpp:4063–4087,4639–4678`). A8's current `verify_records` never reads `SurfaceOccurrence::chartComponent`; A7's producer reads its valid/nonempty flag and source-component aggregate, which is a weaker predicate. Mutating only that record field while keeping A6/A7 fixed cannot affect current A8. Rerunning A7 is a different experiment and already rejects invalid/empty identities.

The expected graph identity is the valid, sorted unique vector of typed `(SourceComponentId, IsolationSheetId, SourceFaceTopologyKey)` members (`SourceChartTransitions.h:60–80,638–661`). A8 independently checks copied A5 state against the established graph built from actual source inputs; it neither reruns A5's wedge selection nor publishes replacement authority. This does not newly prove the graph algorithm on general input.

## 2. Predicate and partition placement

Reuse the **one existing** `SourceChartTransitionGraph` in `verify_records`. Preserve the entire existing A0, A5 indexing and A5 source-incidence partitions and their report-return boundaries. Insert a separate A5 chart-component partition **after the entire source-incidence partition succeeds**, before A5 selected-step/value binding.

For each occurrence:

1. The preceding BE-1 guard has established a nonempty wedge. Resolve its first already-checked full chart through `chart_component(SourceProjectionChart)` to select a candidate component within this graph.
2. Obtain `chart_component_identity(candidate)` by const reference. Require a nonnegative checked component and a valid expected identity.
3. Require full exact equality with `occurrence.chartComponent`, including validity, order, multiplicity, and every typed field of every member. Do not sort, deduplicate, repair or normalize the submitted value.
4. Resolve **every binding** through the same checked chart-component lookup and require the same graph-local component.
5. Accumulate one complete finding per failing occurrence, then finalize/return before later partitions if any component findings exist.

```text
stage = A5
code = SourceIncidenceMismatch
site = a5:wedge-chart-component
cell = occurrence.id.cell()
occurrence = occurrence.id
relation = absent
quotientClass = absent
```

The graph-local ordinal is only a checked membership lookup within this one live graph. It is never persisted or compared as semantic identity across graphs. The full typed member vector remains the semantic comparison. `chart_component(SourceProjectionChart)` re-resolves canonical face and verifies the complete actual chart; the identity accessor safely returns an invalid sentinel for invalid indices. Existing APIs suffice; no type, public signature or producer changes are needed.

**Why a separate partition is required.** TB250 row113 deliberately omits real hard barriers and pins the complete chart-owner failure set. The omitted-feature graph merges two four-member components into one eight-member component. Original chart-zero bindings still match that graph's chart, although their stored component has four members. An in-loop component check would add findings to that existing exact failure set. The chosen whole-partition order preserves existing refusals across all occurrences and tests the new identity only on valid preceding incidence. It is the verifier's existing dependency-partition architecture, not a special case for the fixture. The new precedence test covers faults on both the same and different occurrences.

Do not require representative `point.face` or `placement.selectedFace` to belong to the wedge. Do not require different occurrences in one certified HardRail quotient to share a chart component, region or sheet.

## 3. Cost and lifetime

For an occurrence with `m` component members and `k` wedge bindings, new worst-case work is `O(m + (k+1) log F)` with canonical face lookup over `F` source faces, and `O(1)` extra temporary storage. There is one full-vector comparison per occurrence, not per binding. Summed vector comparison work is bounded by the published membership data already present in A5. The source graph and borrowed source inputs outlive the pass; no pointer identity is used as semantic equality. This is static complexity, not a runtime performance claim.

## 4. Frozen tests and limits

All existing fixtures/helpers/assertions remain byte-identical. The [exact two-file patch](Architecture_M6_CP3_CB292_P13_A5_Chart_Component_Verification_Exact.diff) appends four tests after the entire old 626,708-byte test file. Every negative starts from a verified real producer-built baseline and compares the full singleton finding, including absent unrelated fields.

| Row | Exact new producer filter | Discriminating assertions |
|---:|---|---|
| 114 | `M6CP3.VerifierRejectsMalformedWedgeChartComponentIdentity` | Eight component-only mutations: false validity, empty vector, omission, duplication, reordering, changed source-component ID, sheet ID and canonical face. Typed-field substitutions preserve count, first member, sortedness and uniqueness. Storage reversal preserves the exact finding. |
| 115 | `M6CP3.VerifierBindsWedgeComponentToIndependentHardRailMembership` | Literal two-by-four hard-rail source triangle sets and actual barriers independently derive complete typed membership. Both components must be consumed. Substitute the authentic other component of equal size in the same A0 source component, leaving all bindings/A6/A7 unchanged. |
| 116 | `M6CP3.VerifierPreservesWedgeComponentsUnderSourceFacePermutation` | Rebuild after both actual square source rows move, retain geometry, compare full support/region/component multisets with multiplicity. Also require the real multi-face, multi-sheet isolation square to verify in its one complete component. This is not full occurrence/fan invariance. |
| 117 | `M6CP3.VerifierPreservesPriorFailuresBeforeWedgeChartComponent` | Six simultaneous-fault cases preserve existing support, sheet, region, isolation and later-chart refusal; the sixth puts component and chart faults on distinct occurrences. The full earlier partition retains priority. |

Inherited row113 remains unchanged and supplies public/diagnostic verified positives, exact omitted-feature failures and one direct graph-build tally. Existing source-row, relation-barrier, nonzero-periodic, A0/A5/A6/A7 tamper controls remain in the 113-row prefix.

**Explicit witness gap.** No real mixed-component later-binding negative has been established that preserves all old support, sheet, region, isolation and exact-chart premises. The proposed all-binding loop is statically reviewed, and valid multi-binding positives are frozen; these four tests do **not** dynamically distinguish a first-binding-only component checker. TB-REV-251 must retain that limitation and may not claim its runtime branch was independently discriminated. Do not fabricate or relabel a mixed fixture, or weaken an earlier guard to reach it. This gap is not a new produced-witness-debt count or permission to omit the all-binding predicate.

## 5. Exact implementation and execution sequence

[Exact manifest](gates/Architecture_M6_CP3_CB292_TB251_A5_Chart_Component_Verification_Exact_Manifest.md) binds the 17,563-byte patch, SHA-256 `3b05d2facafae0226094c711b40986c7963d74e2d51f46f8a1c7da6ea92a835b`, both pre/post blobs and [117-case TSV](gates/Architecture_M6_CP3_CB292_TB251_A5_Chart_Component_Verification_Slice_Case_Manifest.tsv).

- **CB-292:** apply only the +27 product / +295 test diff. Compile/package the three existing API/completion/producer targets with GMP/GMPXX and `runtimeExecution=false`; prepare only the mechanically adapted immutable harness. Static review and patch applicability are not compilation. If CI runs long, record the run and end the turn.
- **TB-EXEC-251:** execute all 117 exact selections from the immutable package in fresh processes. All 113 inherited normalized logs must equal actual TB250 observations. Four new rows have no fabricated prior prediction. Preserve raw/resource logs, inventories and every RED; no compile, repair or semantic rerun.
- **TB-REV-251:** independently rederive evidence and adjudicate complete typed component equality on the frozen scope, whole-partition priority, genuine independent oracle and honest all-binding witness limitation. Only then may a separately defined BF-1 cell-owner turn advance.

STOP for preimage/source drift, unavailable required test/binary, failed fixture premise, compile failure, changed inherited output or semantic RED. Preserve original evidence and route back to Review. No registration, production insertion, full gate, activation or milestone promotion.

## 6. Separate later work

BF-1 must bind the occurrence to its actual immutable A4 cell; authentic donor tuples pass exact component equality. BF-2a rejects duplicate wedge faces; BF-2b proves the complete oriented fan and seam inventory from actual side anchors. Neither follows from set equality. BE-3a lineage-set projection, BE-3b A6 equivalence authority and then A7 equivalence projection precede separate BE-4 vertex and quad-cycle publication. BE-5 source-grid eligibility, HF-2/ISO-2, route B/QR5, production quality/insertion and M7 degradation keep their existing owners. Handoff/TODO contain the full ordered sequence.

Unchanged authority: membership 1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; TB213 RED; route B open; production `accepted=false`.

## 7. Exact next turn

```text
NEXT_TURN: M6-CP3-CB-292-P13-A5-CHART-COMPONENT-VERIFICATION
Owner: Implementation Agent; one Code + Build turn, no Directional runtime.
Authority: TB-REV-250-R1 and completed M6-CP3-DEFN-P13-A5-CHART-COMPONENT-IDENTITY; exact two-file diff and CB292/TB251 manifest in .agents/Directional.
Do: apply only Architecture_M6_CP3_CB292_P13_A5_Chart_Component_Verification_Exact.diff (17563 bytes; SHA-256 3b05d2facafae0226094c711b40986c7963d74e2d51f46f8a1c7da6ea92a835b). Add the separate A5 component partition after the complete existing source-incidence refusal boundary. Reuse its source-bound graph; compare the complete typed component identity once per occurrence and check every binding's graph-local membership. Never sort or repair submitted identity.
Verify: exact pre/post blobs; the entire 626708-byte old test prefix and all 113 TB250 selector rows remain byte-identical. Compile/package directional_compiled_api_tests, directional_surface_cell_completion_tests and directional_surface_cell_producer_tests with GMP/GMPXX and runtimeExecution=false. Prepare only the mechanically adapted a5_chart_component_artifact_harness.sh specified by the exact manifest.
Falsifiers: eight component-only field/schema mutations; authentic equal-size foreign hard-rail component within one source component; independent complete membership, actual source-row permutation and multi-sheet positives; exact earlier-partition priority including faults on different occurrences. Component failures are A5 / SourceIncidenceMismatch / a5:wedge-chart-component with exact cell/occurrence and no extra locus fields. Mixed-component later-binding runtime witness remains explicitly unproved; do not fabricate it.
STOP: source/preimage drift, missing premise, compile failure or unexpected diagnostic returns to Review; no redesign or weakened assertions. If CI is long-running, record the run ID and end the turn instead of waiting.
Next: M6-CP3-TB-EXEC-251 runs the frozen 117-case immutable slice, requires all 113 actual TB250 normalized logs to match, then M6-CP3-TB-REV-251 adjudicates BE-2b on the stated scope.
Preserve: BE-1/BE-2a/BD-1 scoped acceptance; ISO-1 early refusal only; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; membership 1215; TB213 RED; route B open; production accepted=false.
Out of scope: BF-1 actual A4 owner, BF-2 uniqueness/full fan, BE-3 lineage/equivalence, BE-4 vertex/quad identity, BE-5 eligibility, HF-2/ISO-2, M7, registration, activation, promotion and full gate.
```
