# M6-CP3-TB-REV-249 — A5 wedge-region owner verification, independent review (2026-12-09 UTC)

**Verdict: ACCEPT BE-1 only.** Accept the focused 105-case execution on its exact contract; retain BD-1 and ISO-1 only on their previously adjudicated scopes. No registration, full-A5/A7 verification, full-gate or production promotion.

## Independent authority and execution receipts

Working-branch entry head `d7452f6fc0334a65db936c14322696a2be742088` (STATUS-only entry commit); CB290 semantic source `c60253ba3ead46c09b92105c20246639de80c39e`, predecessor `06bc06147d36d254230d49d46f10453193b48210`. The connector independently returned complete recursive trees: 443 product/build/test/fixture blobs in each; predecessor→source differs only at RemeshPipeline.cpp and SurfaceCellTransitionQuotientTests.cpp, source→entry none. Source is ancestor, compare reports 13 ahead and zero behind. Exact patch reverse/forward application to the archived source restored both preimages and postimages; test append preserved existing bytes. No clone or product runtime/compile was run.

| Authority | Independently derived SHA-256 / result |
|---|---|
| Package 16240304248 (run 48210918663) | ZIP b0af5ec7fb23a3c5bd4133347cab5a0451b9f16f547196e20fab8f9aec709793; manifest fcf310b3c044060dfd7d8a16a1b0ee3140694d2588672aff0d7fa1bf3975cb7f; 25/25 exact covered files |
| Result 16241733867 (run 48213697563, job 147996240542) | ZIP 2a7feff1a6b23fede7b752d041ca6ef73dfa816d5623fc2e2107aea7f4287b8d; manifest fb976b2b47ed4f1957220f0b47801d4e1a7c7c03d9d71f57a9b093ebcd8ab47c; 304/304 exact covered files |
| TB248 result 16232438478 | ZIP 53c08e34adcfb753e96ace72c7d5bc4c43897142ccccbe8befa4bcb818d6aa2d; manifest 2b2c7f76b6532914c44bdb948f6bd3d23ea60e49d3917be87b164d85ba2dbef3; 262/262 exact covered files |
| Source archive | d2c11cd982642750518f632d91399f8c5cba3b5d9cc8df5ba592bf860e3152b6; 1701 archived paths checked |
| Frozen 105-row selector (23465 B) | 0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6 |
| First 86 rows (19672 B), equal actual prior manifest | 2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521 |
| Frozen patch (16984 B) | b80eef21f0b4b78b611f13a8d6a1b3331f861ed2f33941165c52355ba6f4b700 |
| TB249 pre/post inventories | f4afa10de8a2fd0536af6c463569a2e8dfff202fe1809b7bc3022271f3ba1e19; equal bytes |
| TB248 pre/post inventories | 5049bf07f5b14ada1d0037aeea37fb523dc3483c018f6ba0c2db89acb6736e50; equal bytes |

Git pre/post images: src/pipeline/RemeshPipeline.cpp e95fe04455f4a8979d71dadd76d6481bb6ce4e55 → fea148efe09777edc070e3fb8742b4b5449b43f7; tests/SurfaceCellTransitionQuotientTests.cpp 2c82ecb93b5020952713f1cb5900b12004f699d7 → ca2da5a71ba1cd4eb9d2050db2f246b72bdeb000. Only these two code blobs differ; no local source edit to the working branch. The three artifact archives were actually reopened, all listed bytes checked against manifest coverage, and each expected selection independently matched exactly one RUN/OK/PASS with zero exit and no skipped identity. 105/105, 86 inherited (every actual prior raw log normalized and compared with the actual new log, not simply prior predictions), 14 existing controls and 5 new tests. 19 appended rows have no fabricated inherited prediction. Existing normalization contract retained. Row 82 unchanged: raw 7ec769b5fa95f4189d3dc50615da746938b1ce7a6867b30d787af9d55191ffde; normalized bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5.

```text
ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable
```

The workflow mailbox on workflow-mailbox, not working branch, matches event/run/source/package/result; workload completed successfully. Source package archive is the immutable source of this Review, not a fresh snapshot of moving HEAD. No product runtime or new CI run.

## Semantic adjudication and falsifiers

Actual verifier at RemeshPipeline.cpp 8181ff checks exact A0 source binding and existing hard-edge validity; 8293–8333 independently checks occurrence support and wedge topology/sheets, with existing early refusal. New 8334–8354 uses short-circuit bounds and typed ID equality before `region()`; rejects empty bindings; each binding's canonical topology resolves its A0 row and actual region, and any absent/foreign owner rejects at A5 / SourceIncidenceMismatch / a5:wedge-region-owner, correct cell+occurrence with no unrelated relation/class. SourceTopologyRegions::make (SurfaceCellTracing.cpp 9498ff) ensures dense exact IDs, unique topology and binding completeness. This is not a row-index-as-semantic-ID rule. It does not demand the representative face be in the wedge or collapse all occurrences of a quotient class to one region. Old support/sheet refusal precedence follows from control flow and individual older falsifiers, not a newly executed simultaneous-mutant matrix.

| Row | Static non-vacuity and actual result |
|---|---|
| 101 | Producer-built baseline accepted; wrong existing A0 region, original wedge all owned; change only owner. Reverse records; singleton exact same failure. PASS. |
| 102 | Existing baseline; out-of-range typed region ID, no exception, singleton exact owner refusal. PASS. |
| 103 | Initially nonempty bindings/sheet projection; clear both, no isolation; exact owner refusal, not missing-sheet side effect. PASS. |
| 104 | Actual square source rows reverse; geometry same, all rows move; rebuild A5/A6/A7 and independently compare support/region/wedge topology multisets with multiplicity and check every owner. PASS; not full semantic identity. |
| 105 | Real hard-rail fixture with two user hard edges, same-support A6 quotient members in different A0 regions; preserve valid prefix, prove later donor's support incidence, recompute sheet projection; exact singleton owner refusal. Falsifies first-binding-only verification. PASS. The test selects cross-region quotient membership on a hard-rail fixture, not an explicit relation-kind oracle; no broader hard-feature/quotient claim. |

The 14 CP2/A5 controls pass, including prior A0/source, support, binding, isolation refusals, exact certificates and seam/wedge relations. Row 88 checks earlier failure sites individually. No fixture was altered, and no new mutant execution was performed in Review. The exact green evidence plus source and negative-premise analysis justify only BE-1.

## BE-2 next owner — actual chart graph input contract

A5 SurfaceOccurrenceComplexProducer::produce (RemeshPipeline.cpp 3957ff) constructs SourceChartTransitionGraph with the actual source rows, PhaseFront sourceTopologyRegions and PhaseFront hardFeatureEdges. Binding component at 4077, same component checks at 4633 and typed publication at 4673. SourceChartTransitions.h build (663ff) binds actual topology, joins orientation-compatible two-sided non-hard edges within the source component, and provides exact typed chart and full sorted component-member identity. The verifier's existing hard-edge argument (RemeshPipeline.h 1621) is not itself proof of binding to PhaseFront. Adapter 9296 checks a nonnull set against PhaseFront, but 9437 passes empty when null; public/diagnostic wrappers at 9481–9495 pass null; fixture helper at 11183 passes empty even for the hard-rail fixture. This does not invalidate BE-1's A0 ownership predicate, but blocks pretending the current verifier can independently rederive the correct BE-2 graph on every route.

Decision: census actual callers and exact graph inputs first; freeze only a bounded correction if necessary, then exact typed chart/component checking as a separate scope. Rejected: reuse copied A5 labels, derive from representative face or ordinal/hash, blindly accept default empty hard features, combine A7/PhaseFront with BE-2, or fabricate a multi-face/hard-feature witness. Exact successor and pre-build falsifiers in handoff/TODO; no implementation authorized here.

## Obligation disposition

BE-1 discharged on frozen owner contract; BD-1 discharged only on supplied source topology row binding; BC-1/ISO-1 scoped early refusal retained (not sheet discrimination). BE-2 caller/graph authority is next; BE-3a/3b exact A7 projections and A6 equivalence ownership, BE-4/BD-2 typed vertex then quad-cycle publication, BE-5/BD-4 actual source-grid eligibility, BD-3 independent ISO reachability sequencing and BD-5 relational owner proofs all carried. BC-2/3, BB/BA/AZ, AX-2 remainder, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a/6b, H/V, R5d, D7, general-input D11, HH1/HH2, HF-2, ISO-2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, four quality REDs, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50 and O41/switch retain their existing R1/tracker owners and prerequisites; M7 degradation remains distinct. No implied acceptance. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50, debt1/deferred81; TB213 RED; route B open; production accepted=false.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 19672 B SHA-256 2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521; exact actual TB248 manifest prefix. |
| Decisive claims independently re-derived | Three original archives, hash coverage, log joins, all selected exits, pre/post inventories, patch pre/post and recursive tree. See receipts. |
| Non-vacuity checked | Five exact source falsifiers and 14 controls; actual scope limitations above. |
| Prior obligations discharged/carried | BE-1 scoped discharged, BD-1/ISO-1 retained; all other named obligations above. |
| Stable accounting | Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50, debt1/deferred81; TB213 RED; route B open; production accepted=false. Focused package not registered/promoted. |
| New candidates/obligations recorded | BE-2 input/caller mismatch recorded in tracker; static obligation, not new stable loss. |
| ORIENTATION currency line | TB-REV-249, 2026-12-09 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 accepted scoped evidence; §4 witness reference updated; §7 BE-2 first priority, BE-1 discharged; §8 exact reader-input defect instance in reference. |
| CHANGELOG | Entry prepended; history retained. |
| ROADMAP | Checked; no checkpoint or milestone moved, no edit. |
| Selector manifest | n/a: focused 105-row slice accepted only, no required-green selector addition or promotion. |
| LESSONS | Existing Semantic ownership, identity, and dataflow — Each semantic fact has one producing authority; Witnesses, tests, and independent oracles — A test's actual assertion is its scope; A negative must reach the intended guard on a valid baseline. No duplicate lesson. |
| Consolidation under CLEAN_UP_POLICY | TB248 superseded execution report folded verbatim into volume D3, exact preimage indexed, live links replaced. R1 retained as unresolved BE-2–BE-5 owner; CB290/TB249 current authority retained. |
| Successor frozen | M6-CP3-DEFN-P13-A5-CHART-OWNER-VERIFICATION; handoff and TODO exact same assignment/falsifiers/STOP. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/build-source mutations. Exact artifact source used in lieu of clone/fresh source snapshot. |
| review_check.py boundary | Invoked on archive: cannot access Git rewrite baseline (four FAILs solely missing git history); archive selector hashes recomputed, connector verified baseline 8b7299b43764a6ba3444e5bc774a2f1b65e99731 ancestor and retained durable headings (handoff 4, orientation 1, tracker 0); actual remote pre/post trees and proposed changed docs are the authoritative boundary substitute. Do not mislabel local script PASS. |
| STATUS lifecycle maintained | Entry IN_PROGRESS published at 15:30:00Z before review; final beacon is separate last direct write after documentation and branch verification, with successor above. |
| Pushed to origin, branch in sync | GitHub connector commits directly on configured branch; verify actual ref and tree after documentation commit. No local git clone or git status -sb available. |

No temporary repo transport/triggers were created; workflows and mailbox preserved. Historical acceptance, all original selector bytes, protected policy files and append-only ledgers retained. No cleanup workflow required for absent temporary state.
