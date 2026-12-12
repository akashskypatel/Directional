# M6-CP3-TB-REV-251-R1 — adversarial code and architecture review

2026-12-09 UTC. **Retain REV-251's exact BE-2b acceptance. Strengthen the BF-1 successor to require complete actual-cell coverage, and record BG-1: A8 does not bind source geometry.** No checkpoint or production promotion.

This review addresses implementation correctness, evidence scope and the architecture's remaining guarantees. It ran no Directional executable, compiler, new test, mutant or workflow. New counterexamples below are static deductions; the downloaded runtime artifacts establish only their already-executed positive premises.

## 1. Decision and architecture

Pipeline B's target remains deterministic, source-attached pure quadrangulation without global coordinate integration. A4 owns accepted cells, A5 their occurrences, A6 certified equivalence, A7 source-attached values and A8 independent verification. The architecture is appropriate; the remaining defects are missing checks at those existing ownership boundaries. Authentic labels and mutually consistent downstream products cannot substitute for the actual upstream object or the supplied source values.

| Item | Adjudication |
|---|---|
| CB292 / BE-2b | Accepted only for complete typed chart-component identity relative to authenticated wedge bindings and the established source graph. |
| BF-1 / P1 | Carried owner gap, now concretely sharpened: exact A4/A5 cell-domain equality is required, including omitted actual cells. Contains-only lookup is insufficient. |
| BG-1 / P1 | New static public-verifier source-geometry binding gap. Same-shaped source vertex matrices with different coordinates produce the same verification decision for unchanged products. |
| BF-2 and BE-3/4/5 | Retain separate owners. Cell ownership, ordered fans, lineage/equivalence, typed publication and producer eligibility remain distinct. |
| Production and checkpoint | No promotion; production accepted=false; route B open. The frozen CP2 copy-integrity contract and scoped BE-1/BE-2a/BE-2b/BD-1 results remain accepted. |

Origin was fetched before review. The previous checkout was clean but behind; the current working branch was fast-forwarded to entry `3fd3f2de0`. An isolated worktree now holds the configured branch; the temporary local branch was removed without publishing it. The entry beacon changes only STATUS. `review_check.py authority 07ceb5695e6e805e33e50ee5700c614da8065b49` confirms source ancestry and no code/test/build/fixture drift. Static conclusions therefore apply to the executed semantic source.

## 2. Primary evidence independently rederived

[Machine-readable recomputation](evidence/Architecture_M6_CP3_TB_REV_251_R1_Recomputed_Evidence_20261209.json). The original ZIPs, raw logs, source archive, selector and immutable inventories were reopened and independently checked. The original review is preserved in the [folded record](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-251-r1-folded-tb-rev-251-2026-12-09-utc).

| Original artifact | Exact identity | Independent result |
|---|---|---|
| CB292 package | Run 48406287799, artifact 16334468548; 42,329,388 B; SHA-256 `c96987227856ffed4ce99ad62184b71470a21152b4583ff15577f47a05df89d1` | 25/25 non-self checksums; exact coverage; GMP/GMPXX build and PRE_TEST receipts. |
| TB251 result | Run 48421613650, artifact 16343474438; 823,970 B; SHA-256 `d810d2ef54f2df6d19931ee1a90208a2e87e77d63a0a1b71971012405ca91c2f` | 355/355 checksums; 117 exact PASS; no skips, abnormal exits or RED. |
| Actual prior TB250 | Run 48370421588, artifact 16320565125; 811,901 B; SHA-256 `48a0ff6ddb6e5c296841ca58767de22fd6563786a90f5e8279dac6b7fc94b7ba` | 339/339 checksums; actual raw logs re-normalized, not copied predictions. |
| TB251 harness | Artifact 16342773461; 18,217 B; SHA-256 `84b493c42af7e4d12572ccc80f1f396288ac90f737d3ce9079cd98f50d016f17` | All 117 row objects and final boundary equal the result ledger. |

The 117 selections are 66 API, 10 completion and 41 producer cases. Every row has the exact single expected RUN/OK/PASSED identity, correct binary/filter, zero process and resource exit, and matching raw/normalized hashes. All **113 inherited normalized logs equal actual TB250**, using only frozen CRLF and numeric Google Test timing normalization; 42 are raw-byte identical. Rows 114–117 were unpredicted. Observed total wall time 696.60 seconds and maximum RSS 106,960 KiB are not comparative performance evidence.

The current selector is 25,827 bytes, SHA-256 `3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c`. Its entire 25,003-byte header-plus-113-row prefix equals TB250, SHA-256 `f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f`. No selector was changed or registered.

The source tar's PAX commit is `07ceb5695e6e805e33e50ee5700c614da8065b49` and its SHA-256 is `d0b56b40ef145af36b421ed782a997de7b3eee793a17533287aa1dee79f531b1`. All 1,716 regular-file bytes/sizes/modes/Git blobs match; 530 semantic executor paths, 26 package entries, 340 prior-result entries, 33 execution-view entries and four authority files match. Pre/post inventories are byte-identical. The only semantic delta from TB250 is RemeshPipeline.cpp and SurfaceCellTransitionQuotientTests.cpp.

The exact 17,563-byte diff, SHA-256 `3b05d2facafae0226094c711b40986c7963d74e2d51f46f8a1c7da6ea92a835b`, adds 27 product and 295 test lines. Reverse application in scratch recovers original blobs `aa674874a98ab92a6a6e872510b51037c640eb21` and `3aaf4a6eed269acd372e1012db324aa306200ee8`; postimages are `141e748c32155c808df033a9a620c1e5d5765fdb` and `2923c2774c1568c88140df6941c0d9094e2f5911`. The complete 626,708-byte old test file is an unchanged prefix.

Row 82 remains the early CornerSides `unsupported-arc-kind` refusal at region0, with sheets=3, multiSheetRegions=1, isolationSeams=12 and cutWalkArcs=56. Its normalized hash remains `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`. It proves neither Mesh-stage reachability nor sheet discrimination.

## 3. Why BE-2b acceptance survives adversarial review

The new partition at [RemeshPipeline.cpp](../../src/pipeline/RemeshPipeline.cpp):8411–8437 follows the entire previous source-incidence return at 8406–8409. Earlier nonempty-wedge validation makes front() safe. The full default comparison of [SourceChartComponentIdentity](../../include/directional/geometry/SourceChartTransitions.h):55–75 includes validity and the ordered, multiplicity-preserving typed (component,sheet,face) vector. Checked chart lookup re-resolves source topology and the exact chart (303–325); invalid index lookup returns an invalid sentinel (375–382).

One full identity comparison is performed per occurrence, and every binding's checked graph-local membership must equal the expected component. The local ordinal is not persisted as semantic identity. No sort, deduplication, repair, representative-face shortcut or cross-quotient single-component restriction was introduced. The existing graph is reused; the added O(m+(k+1)log F) comparison/lookup bound is static, not a benchmark.

| TB251 row | What the assertions actually discriminate |
|---|---|
| 114; tests:13179–13241 | Eight separate component-only changes: validity, empty/omitted/duplicate/reordered membership, and component/sheet/absent-face substitution. The last three preserve size, first member, sortedness and uniqueness. Full singleton findings and reversed record storage are checked. |
| 115; tests:13243–13322 | Literal disjoint four-face sets and two actual midline hard barriers independently define two equally sized components in one A0 source component. An authentic foreign identity with unchanged bindings is rejected. |
| 116; tests:13324–13382 | Both actual source rows move; real products rebuild; full support/region/component multisets retain multiplicity. A real split-sheet positive independently enumerates both members and requires a produced multi-sheet wedge. |
| 117; tests:13384–13461 | Six simultaneous faults preserve the exact earlier findings, including chart and component faults on different occurrences. This supports whole-partition priority. |

**Retained limitation:** no executed test changes only a later binding into another authentic chart component while preserving all earlier predicates. The all-binding loop is statically correct, but deletion of that loop is not dynamically distinguished by this suite. Valid multi-binding positives do not fill that gap. No independent mutant execution, general graph proof or full ordered-fan proof is claimed.

## 4. BF-1 refinement — P1: actual-cell ownership must include reverse coverage

### 4.1 Owner consistency remains unproved

The actual immutable [A4 cells](../../include/directional/geometry/SurfaceCellTracing.h):2108–2118, 2342–2343 own CellId and sourceTopologyRegion. A5 reads the actual owner at RemeshPipeline.cpp:4248–4253 and publishes it at 4673–4678. The [A8 APIs](../../include/directional/pipeline/RemeshPipeline.h):1625–1651 accept A0/A5/A6/A7 but no A4.

The existing BF-1 donor splice remains valid as a static falsifier: retain victim ID/point/placement and A6/A7 while copying an authentic same-support donor's full region/component/wedge/sheet/isolation tuple. BE-2b authenticates the donated tuple's chart facts; it cannot bind them to the victim's actual A4 cell. No later verifier partition reads those fields.

### 4.2 Contains-only lookup leaves complete cells invisible

The [frozen M6 contract](Architecture_M6_Frozen_Definitions.md):4902, 4944 requires every accepted A4 cell exactly once in A5. A future loop checking only that every submitted A5 CellId exists in A4 proves a subset, not equality:

    set(submitted A5 CellIds) == set(actual immutable A4 CellIds)

Existing A5 uniqueness/four-corner checks (8244–8286) are internal to submitted records. A6 coverage compares A6 with A5 (8858–8860), A7 compares with A6 (9050–9058), and final certificates compare counts with those same submitted vectors (9094–9163). These checks cannot independently detect coherent omission from every downstream stage.

**Complete static empty-domain deduction:** keep genuine nonempty A4/A0/source, empty copied A5/A6/A7 vectors, zero their counters and topology census, and retain required true invariant flags with geometricCoincidenceInferenceUsed=false. The A5/A6/A7 loops and set comparisons are vacuous, the computed components/loops/Euler are zero, and certificate checks agree; verify_records returns no findings. A4's factory itself rejects EmptyCells at SurfaceCellTracing.cpp:10775–10777. This deduction concerns the public record seam, not construction of empty immutable products, and was not executed.

**Stronger prospective nonempty falsifier:** overlap_fixture() is two topologically disconnected squares with distinct source vertex IDs (tests:549–588). Its genuine complete A5→A6→A7 products are verified by carried TB251 rows 89, 91, 93,101; row 101 also asserts at least two source regions. Keep the full actual A4 and source, partition actual A4 CellIds by its A0 component, and remove one whole component from copied downstream records while preserving all surviving IDs and payloads. Before pruning, require both subsets nonempty and independently prove that no relation, class, path, support certificate or boundary loop crosses the partition. Recompute only copied counts/census. A nonempty-only check and a submitted-ID lookup would both miss this proper-subset loss.

The next definition must freeze the exact records pruned, full omitted-cell findings and storage-order controls; it may not assume the non-crossing premises or call the unrun mutant a PASS. The same actual A4 input/index supports cell-domain equality and exact occurrence region binding, so they remain one bounded BF-1 ownership contract. Fan reconstruction, geometry, A7 projections and identity publication are excluded.

### 4.3 Preserve the real malformed-input contract

TB251 row 113 intentionally supplies empty hard-feature input with the actual hard-rail A0/A5/A6/A7 (tests:13140–13144). It expects the complete old A5/SourceIncidenceMismatch/a5:wedge-chart-owner finding set, not a new early A4-authority failure.

Deriving every input from A4 would remove that negative's input surface; an eager equality guard could change refusal precedence. The definition must explicitly settle the production API, the checked diagnostic/record seam and placement of new checks after prior whole-partition refusals. A same-topology square/split-isolation A4 pair is a candidate split-authority witness, but matching cell/region premises and differing sheet authority must be asserted. No legacy overload may silently bypass actual A4 checks. If the migration cannot preserve the inherited contract safely, return to review rather than weaken row 113.

## 5. BG-1 — P1: source vertex coordinates are absent from verification

### 5.1 Concrete immutable-product counterexample

The public SurfaceProductVerifier::verify and produce_verified_surface_products methods forward the supplied vertices into verify_records (RemeshPipeline.cpp:9170–9195). Inside the entire verifier, the only sourceVertices uses are its column and row counts (8211–8225). No coordinate coefficient is read.

Take genuine immutable A5/A6/A7 products from the verified square at z=0. Keep every product byte, F, topology/region/sheet authority and hard-feature set unchanged. Pass a same-shaped vertex matrix with all source z coordinates changed to 1. **The verification decision is necessarily unchanged, while published geometry remains at z=0 and the supplied source is at z=1.** This is a public-call static counterexample; no mutable-product factory or fabricated owner is required. It has not been run.

The [support resolver](../../include/directional/geometry/SurfacePointSupport.h):107–119,130–245 stores F and examines face/barycentrics. It has no V and does not inspect point.position. [SurfacePoint::valid](../../include/directional/geometry/SurfacePoint.h):33 checks face>=0. The A7 binding at RemeshPipeline.cpp:9028–9047 compares cached values to A5's representative and to each other, not to the supplied source geometry. Coherently translating the A5/A7 position copies with V fixed is a second record-seam falsifier; changing only A7 is not equivalent.

### 5.2 Scope and impact

Frozen M6 §§5.2–5.3 require source-attached coordinates, position derived from support and embedded values remaining on the intended source authority (5034, 5040, 5046). §6.2 permits independent source-support incidence checks (5070); RA-28a explicitly includes source vertices in A0 (5922). DESIGN §§5, 9 likewise require source attachment.

RA-29d at 6030–6036 froze the narrower A7-to-A5 exact-copy predicate; that predicate is implemented correctly. Carried row 90 moves A7 alone while leaving A5 fixed (tests:11588–11598), so it proves copy integrity, not source-coordinate binding. **Do not revoke CP2 or BE-2b, claim a new runtime RED, or infer that the default adapter emitted corrupt geometry.** The adapter passes the same V to its stages. The defect is that the independent public verifier cannot distinguish different supplied source geometry.

BD-1 checks source-face rows, BF-1 checks cell ownership and BE-3 checks lineage/equivalence. None owns this coordinate relationship. Adding A4 alone does not repair it: SurfacePhaseFrontProduct::make takes F and vertex count, not V (SurfaceCellTracing.h:2298–2301). No matching explicit source-coordinate owner was found in the current tracker, handoff, TODO, recent reviews or CP2 scope.

### 5.3 Separate bounded owner

Schedule **M6-CP3-DEFN-P13-A7-SOURCE-GEOMETRY-BINDING**, then its own CB/TB/REV. Freeze the source-value/arithmetic contract and failure precedence before implementation. Required discriminators are the genuine unchanged-product/translated-source negative, unchanged-source/coherently-translated-record negative, real regenerated positive on a translated source, and actual source-face-row permutation. A mismatch must produce the exact owning finding; reconstructing/replacing the supplied value, nearest-point repair, coordinate-based semantic identity and arbitrary new tolerances are prohibited.

This is a separate prerequisite for a full verified source-attachment or production claim. Its placement after the A5 fan work is scheduling, not a proved dependency. Do not expand the immediate BF-1 definition to repair geometry.

## 6. Ordered continuation and obligation disposition

The [BF-1 assignment](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#bf1-definition-review-folded-bf1-assignment-2026-12-10-utc) is corrected in place. Handoff and TODO carry identical NEXT_TURN and the same bounded sequence: BF-1 DEFN → its one CB → immutable TB → independent REV; BF-2 uniqueness; BF-2 full oriented fan; BG-1 source geometry; BE-3 lineage and A6 equivalence then A7 projection; BE-4 vertex then quad identity; BE-5 eligibility; separate HF-2 and ISO reachability/consumption work. No future CB number or implementation is invented before its definition.

| Obligation | Disposition |
|---|---|
| BE-1 / BE-2a / BE-2b / BD-1 | Retain exact scoped acceptance; every-binding component dynamic witness remains explicitly unproved. |
| BF-1 | Carried P1, strengthened actual domain/owner/authority contract and real omission falsifier; immediate definition only. |
| BF-2a / BF-2b | Carried duplicate-wedge and complete ordered fan/side/seam proof; separate CB/TB/REV boundaries. |
| BG-1 | New P1 static source-geometry completeness gap; distinct later definition and falsifiers, no stable-event increment. |
| BE-3a / BE-3b | Exact A7 lineage-set projection, independently checked A6 equivalence authority, then its A7 projection remain separate. |
| BE-4 / BD-2 / AX-2 | Checked typed vertex publication then quad cycles; no output-row or hash authority. |
| BE-5 / BD-4 | Source-grid eligibility and typed seam/occurrence/A3 consumption, distinct from M7 degradation. |
| BC-1 / ISO-1 / BD-3 / BD-5 / HF-2 / ISO-2 | Preserve early refusal only; real multi-sheet reachability, seam inventory and occurrence consumption remain open. HF-2 is not a proved universal prerequisite. |
| Other owners | BC-2/3, BB/BA/AZ, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a/6b, H/V, R5d, D7, general-input D11, HH1/HH2, AN-4/TB221 row 1134, resource/precision, production insertion, route B/QR5, four quality REDs, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50 and O41/switch retain prior evidence and owners. M7 remains separate. |

Membership 1215; accepted CP2 491/491; last strict TB220 1127/1127; TB221 prospective; stable 67 events/17 categories/50 recurrences; debt 1/deferred 81; TB213 RED; route B open; production accepted=false. No regression event, required-green registration, checkpoint promotion, D0 claim or performance attribution.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Current 3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c; complete prior prefix f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f. Focused, unregistered; selectors unchanged. |
| Decisive claims independently re-derived | Three original packages plus harness; 25/355/339 checksums, 117 exact PASS, 113 actual normalized matches, all source/inventory entries and exact patch pre/postimages; complete verifier reader/caller trace. |
| Non-vacuity checked | Four new tests inspected; later-binding limitation retained. BF-1 empty/proper-subset and BG-1 changed-source counterexamples are static, not new runtime evidence. |
| Prior obligations discharged/carried | Section6; no silent closure or count change. |
| Stable accounting | 67/17/50; debt 1/deferred 81; membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; TB213 RED; production=false. |
| New candidates/obligations recorded | BG-1 P1 static source-coordinate binding, separately owned; BF-1 completeness/refusal contract sharpened in tracker and assignment. |
| ORIENTATION currency line | TB-REV-251-R1, 2026-12-09 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Current acceptance/priority updated; witness reference records new prospective static falsifiers without promotion; missing upstream-domain/value dependency pattern recorded. |
| CHANGELOG | R1 entry added; original history retained. |
| ROADMAP | Checked: no checkpoint status change, no edit required. |
| Selector manifest | No selector addition/registration/promotion; unchanged. |
| LESSONS | Existing titles: Independence is derivation over the same semantic object; Derive the witness from the real semantic product; Partition and relation assertions must check structure; Each semantic fact has one producing authority; Use the exact complex named by the claim. No duplicate lesson. |
| Consolidation under CLEAN_UP_POLICY | Original REV251 preserved verbatim in D3; exact filename/role/verdict/bytes/lines/hash/blob indexed and live links repaired. Current CB292/TB251 and actual TB250 comparator retained; no frozen evidence/selector change. |
| Successor frozen | Exactly BF-1 definition, revised assignment and identical NEXT_TURN in handoff/TODO. CB, immutable TB and REV explicitly separate and conditional. |
| Turn boundary held | Runtime-free; no product/test/fixture/benchmark/build/selector changes; no new workflows. Analysis artifacts remain outside source tree. |
| review_check.py boundary | PASS: no product/test/fixture/build/selector mutation; all frozen selector hashes and rewrite-baseline durable headings preserved. Semantic authority ancestry and source-to-head equality also PASS. |
| Documentation drift audit | Zero errors. Four classified warnings: existing handoff/ROADMAP navigation budgets, plus handoff/orientation protected-change notices covered by this explicit user-authorized Review and standing orientation duty. No policy/normative rewrite or durable-section loss. Identical NEXT_TURN across assignment/handoff/TODO, identical 16-row forward sequence and exact verbatim original verified. |
| STATUS lifecycle maintained | Entry IN_PROGRESS via connector at 2026-12-09T23:24:14Z; final COMPLETE preserves that start and names BF-1 definition after durable publication. |
| Pushed to origin, branch in sync | Reviewed tree published to origin's configured working branch through the connected GitHub account; fetched publication and checked clean git status -sb with zero ahead/behind. Final direct COMPLETE beacon is fetched and checked again before the turn response. No PR comment required. |
