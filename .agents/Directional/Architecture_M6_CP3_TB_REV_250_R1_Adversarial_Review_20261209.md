# M6-CP3-TB-REV-250-R1 — adversarial code, design and architecture review

2026-12-09 UTC. **Retain TB-REV-250's BE-2a acceptance on the exact per-binding chart and actual source-input scope. No newly established defect invalidates that scoped verdict. A5 verification is still incomplete.** Complete the bounded BE-2b definition in this Review and authorize only the separate exact **M6-CP3-CB-292-P13-A5-CHART-COMPONENT-VERIFICATION** turn, followed by immutable TB-EXEC-251 and independent TB-REV-251.

This Review reopened original evidence and inspected source, tests, requirements and architecture. It did not compile, execute Directional/tests/mutants, trigger CI, or alter product/test/build/fixture files. The proposed patch is a planning artifact: unapplied, uncompiled and unexecuted. No full-gate, registration, activation, production acceptance or milestone promotion.

## 1. Authority and requirements

Origin was fetched before repository onboarding; the clean configured branch advanced from `c29e8f0e4` to reviewed head `8bd852766`. The entry lifecycle commit `f3600577e3f2f50c345ce7f7f77bbf9a8a69a6a3` changes STATUS only. The immutable semantic source remains **`7b444d8b3283d7fd9bcd78432930584012ffc295`**. All code locations below refer to that source. The source exists, is an ancestor, and all 533 live semantic tree entries, including three gitlinks, equal the package authority.

Directional's selected architecture is Pipeline B: source-attached pure-quad construction without global coordinate integration. Its governing requirements are typed single-writer authority, immutable checked stage boundaries, complete source/topological identity, deterministic behavior and independent verification. A8 must validate A5/A6/A7 evidence rather than trust a copied producer label. [DESIGN](DESIGN.md) §§5, 6.1–6.4, 7.1, 7.3, 8–10 and [frozen M6 R2](Architecture_M6_Frozen_Definitions.md) at 4889–4911 require a complete ordered cell-interior wedge within one chart component. They do not license a representative placement face as the wedge owner or a single region/component for every occurrence in a HardRail quotient.

Current milestones remain M0–M5 closed, M6 CP3 active, M7 verifier disposition/degradation and M8 production hardening pending. Contract-slice progress is real but does not establish representative production output quality. This review makes the next missing producer-to-verifier boundary concrete while preserving later actual-cell, fan, lineage and publication boundaries.

## 2. Recomputed original evidence

The three original archives were reopened. ZIP bytes, exact non-self checksum coverage, source inventories, process identities, exits and prior raw logs were recomputed; prior summaries were not used as a substitute. [Machine-readable receipt](evidence/Architecture_M6_CP3_TB_REV_250_R1_Recomputed_Evidence_20261209.json) keeps observed evidence separate from the prospective CB292 patch.

| Authority | Exact artifact / run | ZIP bytes and SHA-256 | Verified members / manifest SHA-256 |
|---|---|---|---|
| CB291 build | [16309123562 / 48356611338](https://github.com/akashskypatel/Directional/actions/runs/48356611338/artifacts/16309123562) | 42,226,538 / `fdf097a808eef8ee2665c5814dc74bb5dffbb442bcac7888ad3455fc3f853a89` | 25/25 / `adeed7508847c00c3c195ee924fe5d3e87d9382cd8a2fb8a9faeb5bae6fd233d` |
| TB250 result | [16320565125 / 48370421588](https://github.com/akashskypatel/Directional/actions/runs/48370421588/artifacts/16320565125) | 811,901 / `48a0ff6ddb6e5c296841ca58767de22fd6563786a90f5e8279dac6b7fc94b7ba` | 339/339 / `4e8120490b2f9ef7db706bf33fd6bb5464e07b58a72df15fd72787b4350ed76d` |
| Actual TB249 predecessor | [16241733867 / 48213697563](https://github.com/akashskypatel/Directional/actions/runs/48213697563/artifacts/16241733867) | 779,600 / `2a7feff1a6b23fede7b752d041ca6ef73dfa816d5623fc2e2107aea7f4287b8d` | 304/304 / `fb976b2b47ed4f1957220f0b47801d4e1a7c7c03d9d71f57a9b093ebcd8ab47c` |

TB250 has **113 unique exact RUN/OK/PASSED identities**, no skips/failures/abnormal terminations, and zero process and resource exits. Distribution is 66 API / 10 completion / 37 producer. All **105 actual inherited TB249 raw logs**, normalized solely for the frozen CRLF and numeric Google Test timing rules, match current normalized observations and predictions; 45 are already raw-byte identical. Rows 106–113 correctly have no prior predictions. TB249's own 86 predicted and 19 unpredicted rows were distinguished when validating its evidence. No template or current observation was substituted for a prior raw log.

The 25,003-byte selector SHA-256 is `f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f`; its complete 23,465-byte TB249 prefix is unchanged, SHA-256 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6`. Source tar SHA-256 is `1be1bdf28f041fc8afc76d44f8108b0c939ea2a874f1c7fde5c8f04a6370b90f`. All **1,709 regular source files** match inventory hashes/sizes and their actual Git blobs. Extracted inventory modes equal archived modes with group/other-write masking (`tar_mode & ~0022`, for example 0664→0644 and 0775→0755); pre/post extracted modes are equal. This is explicit extraction-mode equivalence, not literal tar/inventory mode equality. The 530 archived semantic paths differ from TB249 at precisely the two authorized product/test files; the 533 live semantic entries including gitlinks remain unchanged from compiled source. The frozen CB291 patch and its exact two pre/postimages agree with the archive; its old helper input-forwarding correction did not weaken inherited assertions or fixtures.

Pre/post immutable inventory bytes are identical, SHA-256 `33d8b8ec3ae2b981ced2fe654b3576bb4e99805ca57b427781151bf71ba84344`. Package, prior-result, authority and executor inventories, GMP/GMPXX linkage and PRE_TEST/runtimeExecution=false build receipts were checked. Complete-slice, valid-execution, preflight and postflight flags agree with the underlying records. Summed process wall time is 1003.53 s and maximum RSS 106752 KiB; these are runner observations, not a performance claim.

Row82 retains raw SHA-256 `68c982d7b6e31380d965ede389daf6f8310dee2aef728618fb73f3160ecdfecf`, normalized SHA-256 `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`, and the exact receipt:

```text
ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable
```

That remains an early-refusal witness, not sheet discrimination, Mesh-stage reachability or an isolation-seam certificate.

## 3. BE-2a code and witness assessment

[RemeshPipeline.cpp](../../src/pipeline/RemeshPipeline.cpp) 8293–8297 builds one source-bound graph after A0 and A5 indexing. At 8392–8404, every eligible binding resolves its canonical face through A0, obtains the actual graph chart and compares **the full typed chart**, including chart ID and canonical face ([SurfaceCellOwnership.h](../../include/directional/geometry/SurfaceCellOwnership.h) 122–134). [SourceChartTransitions.h](../../include/directional/geometry/SourceChartTransitions.h) 285–299 fails closed for unavailable/missing chart queries. Earlier support, sheet, owner and isolation checks remain at 8298–8391; the isolation finding-count guard is per occurrence.

The producer at 3958–3960 consumes actual PhaseFront hard-feature edges. The wrapper at 9143–9168 forwards explicit inputs; the adapter retains the explicit-set equality guard at 9313–9316 and A6 overload choice at 9347–9351, and forwards actual PhaseFront features at 9452–9455. This closes the previously inert input-forwarding boundary because the verifier now consumes the graph. No extra graph or public signature change is required.

The five new tests in [SurfaceCellTransitionQuotientTests.cpp](../../tests/SurfaceCellTransitionQuotientTests.cpp) 12905–13166 have distinct discriminating work:

| TB250 row | What it proves on the pinned fixture | Claim it does not prove |
|---:|---|---|
| 109 | A verified real two-chart hard-rail baseline rejects an authentic other chart ID and a constructible absent ID, with full singleton cell/occurrence locus and storage-order stability. | General chart construction correctness. |
| 110 | Another real canonical face with the same chart ID is rejected; ID-only equality is insufficient. | Complete component membership or actual A4 cell ownership. |
| 111 | A real multi-binding, multi-sheet occurrence rejects corruption of a later binding while the first stays valid; a first-binding-only chart check is insufficient. | A later-binding mixed-component check for BE-2b. |
| 112 | Actual reversed source-face rows, unchanged geometry and rebuilt products preserve full support/region/chart multisets with multiplicity; nonempty multi-face premises are asserted. | Full occurrence, ordered fan, quotient or general multi-region permutation invariance. |
| 113 | Literal independent two-by-four source triangle sets and two actual hard edges predict both charts within one A0 component. Actual feature inputs pass; empty features produce the exact nonempty chart-owner failure set. Public/diagnostic routes pass and agree; direct graph tally is exactly one build/eight rows/sixteen edges. | General graph algorithm proof, graph-build count on every route, full component identity or seam correctness. |

Rows 106–108 retain real relation-barrier, periodic and prior-diagnostic controls. Full new finding assertions include absent relation/quotient fields; blanket rejection is excluded by verified real positives. Counterfactual mutant distinctions above are static arguments, not executed mutants. An actual unavailable-graph runtime witness and a simultaneous-fault precedence matrix are not supplied by TB250 and are not credited to it.

**Verdict:** retain the existing scoped BE-2a acceptance. Retain BE-1 and BD-1 on their earlier exact scopes. No new semantic RED, accepted-green loss or stable event was observed.

## 4. Remaining correctness boundaries

### BE-2b — P1 carried static gap: the entire verifier ignores the occurrence component identity

`SurfaceOccurrence::chartComponent` is defined at [RemeshPipeline.h](../../include/directional/pipeline/RemeshPipeline.h) 838. The complete A8 `verify_records` at RemeshPipeline.cpp 8181–9140 never reads it. The legacy A6 relation/path component comparisons at 8701–8703 concern other fields and do not bind the occurrence's full identity to source authority. Consequently, changing only this A5 record field while retaining A6/A7 cannot change current A8's verdict. Invalid, empty, omitted, duplicated, reordered and foreign data are invisible to that reader.

This is a precise static statement about the verifier input. **Do not extend it to rerunning all producers.** A7 rejects invalid or empty identity at 7518–7521, otherwise collects only `member.component` at 7523–7525 and requires a singleton source-component set at 7543–7545. That aggregation cannot distinguish two chart components in the same source component or certify complete membership. The A5 producer itself checks complete identity for all wedge bindings at 4063–4087 and 4639–4645 and publishes it at 4673–4678. Copying producer state without independently checking it violates the intended A5→A8 boundary.

The existing type is suitable: [SourceChartTransitions.h](../../include/directional/geometry/SourceChartTransitions.h) 60–80,638–661 uses valid, sorted unique typed `(SourceComponentId, IsolationSheetId, canonical SourceFaceTopologyKey)` members. Checked chart-to-component lookup at 303–325 and complete identity access at 375–382 suffice. No new identity scheme, hash, persisted ordinal or producer writer is needed.

### BF-1 — P1 carried: authentic data is not bound to the actual A4 cell

A4 owns cell ID/region ([SurfaceCellTracing.h](../../include/directional/geometry/SurfaceCellTracing.h) 2108–2118); A5 consumes them at RemeshPipeline.cpp 4248–4253. A8's current API has A0 and A5/A6/A7 but no actual A4 product (RemeshPipeline.h 1634–1641). A5 cell records at 846–861 do not independently carry the authoritative A4 region. An authentic donor region/component/wedge tuple can pass source and component checks while belonging to the wrong victim cell. BE-2b does not close that relationship. Separate owner: **DEFN-P13-A5-A4-CELL-OWNER-BINDING → its own CB/TB/REV**; require the real same-support donor premise and missing/foreign-cell falsifiers against immutable A4 and the same A0.

### BF-2 — P1 carried: individually valid members do not prove a unique, complete ordered fan

Current checks operate per binding and deduplicate only sheet projection at RemeshPipeline.cpp 8317–8336. Duplicating a valid face preserves those checks and the proposed component equality, although the producer rejects a repeated face at 4607. The full ordered fan and cell-interior arc required by frozen R2 need actual incoming/outgoing side anchors and independent seam inventory. Separate **wedge-uniqueness** and then **cell-interior-fan verification** definitions/CB/TB/REV are retained. Duplicate rejection alone cannot be credited as fan completeness.

These are carried obligations, not newly executed failures or additional stable regression events. BE-3 exact A7 lineage and A6 equivalence authority/A7 projection, BE-4 typed vertex/quad publication and BE-5 source-grid eligibility remain later separate boundaries. Publishing more metadata before verifying these owners would preserve unchecked facts rather than establish identity.

## 5. Completed BE-2b definition and concrete successor

[Completed definition](Architecture_M6_CP3_DEFN_P13_A5_Chart_Component_Identity_20261209.md), [exact manifest](gates/Architecture_M6_CP3_CB292_TB251_A5_Chart_Component_Verification_Exact_Manifest.md), [unapplied patch](Architecture_M6_CP3_CB292_P13_A5_Chart_Component_Verification_Exact.diff) and [prospective selector](gates/Architecture_M6_CP3_CB292_TB251_A5_Chart_Component_Verification_Slice_Case_Manifest.tsv) now resolve all review/definition work for this boundary. The implementation agent receives one exact patch, not an open-ended architectural assignment.

The product change is **+27/-0 lines**, one separate A5 component partition. After the complete existing source-incidence partition succeeds, take the checked first binding's graph-local component, compare the full occurrence identity once against its expected complete vector, and require every binding's checked component to equal that same local value. The previously validated nonempty wedge makes `front()` safe. Invalid lookup/identity fails closed. No sorting/repair, representative-face inference, cross-quotient single-component requirement, new graph or API.

Complete failure contract: **A5 / SourceIncidenceMismatch / `a5:wedge-chart-component`**, exact occurrence cell and occurrence ID; relation and quotient class absent. One finding per failing occurrence; finalize/return before later A5 selected-step/value checks. Static worst-case added work per occurrence is `O(m + (k+1) log F)` for `m` identity members, `k` bindings and `F` source faces, with `O(1)` temporary memory. This compares the vector once per occurrence, not per binding, and is not a measured performance claim.

**Placement was critically revised before freezing.** An in-loop component check would change TB250 row113's exact earlier-refusal set: omitting features merges its two four-member components into one eight-member graph component, so some chart-zero bindings still have valid charts but old four-member identities. Component findings would be added to existing chart findings on other occurrences. The frozen separate partition follows the whole old report-return boundary, preserving existing refusal semantics for all occurrences. The sixth prospective precedence case explicitly puts chart and component faults on different records. No fixture-specific suppression or weakened assertion is introduced.

The test delta is **+295/-0 lines / 15,495 bytes**, appended after the entire **626,708-byte old test file**. Four independently reviewed prospective tests cover:

1. Eight component-only validity/vector/typed-member mutations; full singleton finding, storage reversal; typed substitutions preserve count, first member, sortedness and uniqueness.
2. An authentic equal-size foreign component within one A0 source component, using independently enumerated real hard-rail triangle membership with both components consumed.
3. Actual source-row reversal with full support/region/component multiset equality, plus real multi-face and multi-sheet positive membership.
4. Six simultaneous-fault controls preserving support/sheet/region/isolation/chart priority, including distinct occurrences.

**Coverage limit:** no real mixed-component later-binding negative preserving all earlier support/sheet/region/isolation/exact-chart premises is established. These tests do not dynamically distinguish deleting the all-binding component loop or checking only the first binding. The loop is statically reviewed and valid multi-binding positives remain; TB-REV-251 must retain this limitation. No fabricated premise or new produced-witness-debt count. The strongest proposed predicate proves component identity relative to the supplied authenticated bindings and established source graph; it does not prove that the wedge is the correct/complete A4 fan or the graph algorithm on arbitrary input.

Patch: **17,563 bytes**, SHA-256 `3b05d2facafae0226094c711b40986c7963d74e2d51f46f8a1c7da6ea92a835b`. Exact pre/post blobs:

| Path | Before | After |
|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `aa674874a98ab92a6a6e872510b51037c640eb21` | `141e748c32155c808df033a9a620c1e5d5765fdb` |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `3aaf4a6eed269acd372e1012db324aa306200ee8` | `2923c2774c1568c88140df6941c0d9094e2f5911` |

Prospective selector: **117 cases**, 66 API / 10 completion / 41 producer; **25,827 bytes**, SHA-256 `3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c`. Complete TB250 header/113 rows are the unchanged first 25,003 bytes. `git apply --check`, scratch postimage hashes, full inherited prefixes, unique identities and independent static peer review pass. These checks are not compilation or execution.

CB292 compiles/packages only three existing GMP/GMPXX targets and mechanically prepares the immutable component harness. TB251 then runs all 117 exact cases, with all 113 predictions derived from actual TB250 raw logs; the four new rows remain unpredicted. The manifest distinguishes TB250's 113 actual PASS rows from its 105 previously predicted rows, freezes complete inventories and exact normalization, and prohibits repair/rebuild/rerun in TB. Source/preimage drift, missing premises, compile failure, changed inherited output or RED returns to Review. If CI is long-running, record the run ID and end the turn rather than wait.

## 6. Obligations and trajectory retained

The full ordered 21-row sequence is identical in [handoff](Future_Chat_Session_Handoff.md#turn-sequence) and [TODO](../../TODO.md#active-bounded-turn-sequence--tb-rev-250-r1). Only CB292 is the immediate implementation assignment. Each later definition owns its own narrow CB/TB/Review boundary; the sequence is not one implementation turn.

| Obligation family | Disposition and separate owner |
|---|---|
| BE-1, BE-2a, BD-1, BC-1/ISO-1 | Retain exact prior scopes. ISO-1 is early torus refusal only. |
| BE-2b | Definition complete; CB292 → TB251 → REV251 remains prospective and unaccepted, with explicit witness limit. |
| BF-1; BF-2a; BF-2b | Actual A4 owner; uniqueness; complete ordered fan/side/seam proof, three separate boundaries before identity publication. |
| BE-3a; BE-3b | A7 lineage-set projection; independently checked A6 equivalence authority; then A7 equivalence projection, separately. |
| BE-4/BD-2/AX-2 | Vertex identity from checked retained owners, then quad-cycle publication; source/emission permutation, missing/wrong authority and collision refusals. Wrapper retains A5/A6/A7, not A0/A3. |
| BE-5/BD-4, ISO-2, BC-2/3 | Source-grid eligibility/containment; real reachable multi-sheet input; independent seam inventory, occurrence/quotient consumer, verifier, separate slices. No global sheet-inequality ban. |
| HF-2/CA-6b, BD-3/5 | Real interior-rail authority and controls; HF-2-before-ISO is scheduling, not a proved universal prerequisite. Row82 relational-oracle limits retained. |
| AU-4/65D, AU-5, AW-1, CA-4b/5a/6a, H/V, R5d | Exact typed authority and orientation, caller/validator/rail/lifetime and lineage obligations retain prior evidence and owners; count-only evidence is not timing attribution or insertion proof. |
| D7, general-input D11, HH1/HH2, AN-4/TB221 row1134 | Independent intersection/winding/domain/resource/overflow/precision and future gate diagnostics retained. No TB221 rerun or retrospective gate credit. |
| BB/BA/AZ, route B/QR5, production quality/insertion, M7 | Prior named findings remain; four residual quality REDs and CH3 B remain; M7 disposition/degradation is distinct. |
| OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50, O41/switch | Preserve their existing separate owners and downstream order: owner Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch. |

Unchanged accounting: **membership 1215; CP2 491/491; TB220 last strict 1127/1127; TB221 prospective; stable 67 events / 17 categories / 50 recurrences; produced-witness debt 1 / deferred 81; TB213 RED; route B open; production accepted=false.** No newly observed regression, stable event, debt increment or acceptance loss. Existing evidence, unresolved obligations and their named owners are preserved, not discharged by the new plan.

## 7. Review Agent closeout

| Duty | Disposition |
|---|---|
| Fetch, orientation, requirements and architecture | Completed; configured branch and source authority checked; orientation/design/frozen R2, lessons, active handoff/TODO and role policies read. |
| Independent evidence and accepted selector continuity | All original archive/manifests, 113 process results, 105 actual inherited logs, source/mode/inventory/Git checks above. |
| Adversarial code/test non-vacuity | BE-2a retained; complete-verifier component gap precisely established; BF-1/BF-2 and later limits preserved; proposed partition corrected before freeze. |
| Review/definition work | Completed bounded BE-2b definition, exact unapplied patch, four tests, 117-row prospective selector and build/TB manifest; identical NEXT_TURN and sequence in handoff/TODO. |
| ORIENTATION §3/§4/§7/§8 and tracker | Currency, acceptance scope, priority and witness/pattern references synchronized; no runtime witness or stable accounting promotion. |
| CHANGELOG / ROADMAP / selector manifest / LESSONS | CHANGELOG updated. ROADMAP checked: no checkpoint move, no edit. No required-green registration or existing selector change. Existing owner/structural-oracle/actual-path lessons applied; no duplicate lesson. |
| Consolidation | Original 62-line TB-REV-250 review and 19-line BE-2b assignment preserved verbatim in D3, indexed with exact bytes/hash/blob/preimage; live links repaired. Current CB291/TB250 reports and frozen definition/patch/selector authorities retained. |
| Runtime boundary | No compiler, Directional execution, test/mutant/CI run, product/test/fixture/build or existing selector mutation. Static Python/document/Git validation only. |
| Static closeout verification | `review_check.py authority` and `boundary` PASS with full Git history; protected durable sections and old selectors intact. Staged prose/data whitespace check is clean; the frozen `.diff` has one required blank context line flagged by generic whitespace checking, and `git apply --check` passes unchanged. Document drift audit against entry commit: 0 errors / 4 warnings (existing handoff/ROADMAP budget warnings, plus two protected-document change notices covered by the user's explicit changes authorization and required review updates). Handoff 30,454 bytes, below the 32,000-byte error threshold. Exact NEXT_TURN and 21-row sequence equality, both verbatim folds, patch applicability and old patch/selector bytes verified. |
| Publication | Documentation/planning commit `1613f2b297c1d01829797a1ead74dd026b60a523` published through an expected-head, non-force update on `agent/surface_cell_quad/p5-recover-bridge-healing`. Fetched remote tree `ab358bd639b11dd57f2dac09723df1d49384dbd4` equals the complete staged candidate; all 14 created blobs and two verbatim-preserved retirements match, report bytes reread through the connector, and local HEAD/working tree synchronized clean. This receipt records that verified publication before the final lifecycle beacon. |
| Lifecycle | Entry STATUS preserved; direct final COMPLETE beacon is the final repository write after verified documentation publication, successor CB292. |

The original reviewed text and superseded definition assignment remain recoverable in the [consolidated index](M6_Consolidated_Record.md) with exact preimages. Historical next-turn wording inside their verbatim sections is historical; the current successor is **M6-CP3-CB-292-P13-A5-CHART-COMPONENT-VERIFICATION**, exactly as frozen in the completed definition and duplicated in handoff/TODO.
