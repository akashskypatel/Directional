# M6-CP3-TB-REV-253 — Independent BF-2a wedge uniqueness review
Date: 2026-12-10 UTC. Verdict: **ACCEPT on exact frozen CB294/TB253 scope only**. No full gate, registration, product promotion, source edit, or runtime during review. BF-2b is not discharged.

## Independent provenance and recomputation

Source 7a646b59a8535d291a41be10082ccbb7683916bd; compile run 48472100917/job 148898816603, package 16366288835; TB253 run 48480620560/job 148927268296, result 16371350957, harness log 16370882599, wrapper log 16370832690; prior original TB252 run 48448343840/job 148817964159/result 16354933901. Executor 5de70431fce94476d575f9acb6fab39b69241d74; harness blob 0c5ef7e9a647e7f390caf63237c1897c187b7d5d, SHA-256 e7ab78edf16b3eb809552d328cfe2ec70b0082e63d267697c5b5ae6f9b0cef04. Independently retrieved original archives, not copied reported verdicts. Compile job success/TB skipped; TB runtime success/compile skipped; wrapper empty environment and exit 0.

| Artifact | Recomputed ZIP SHA-256 | Complete checksums |
|---|---|---:|
| CB294 16366288835 | 49aed08b7d2a649b4a87c0083f06f9b320589b6a13c51e2f94d0601646fd4bb9 | 25/25 |
| TB253 16371350957 | bc01bc053c08830e8024dc523950c094120405bf7f9098e5d7b50140615472a4 | 384/384 |
| TB252 16354933901 | fe1afa0f4675dfe3f9189d3380d98530c8ddaf493ef38b99c112323094146379 | 369/369 |
| Harness 16370882599 | 2f67bb6e6a13e24eb5aab8319eece17bbbd3a6415045fdefe00c58b9157205b1 | CRC and member checks |
| Wrapper 16370832690 | 7f6a6b80f941103e44b5a79a43502084c19ef452fce671448edd23ff7cdc0f34 | CRC and member checks |

All archives have unique member paths and valid CRC. SHA256SUMS digests current e262b84ee2e1bd7a726c51763a03670cb53d6c6e27608de2c6d25213b0c08060, prior b7310cabe27910af46ff7462952ed0c69e8b15c861bffac3a40db0e54e4ad89e, package a67a8a60fc10f58074d4367e1d5fbc1abaa6418f5acbae6b507b466ce92ea436. Current 127-row selector 27,614 bytes SHA-256 776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd; exact header+122-row prefix 26,656 bytes SHA-256 e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e matches original TB252. 66 API/10 completion/51 producer. Independently normalized actual TB252 raw logs and compared actual TB253 logs: 122/122 exact normalized bytes (57 raw exact); frozen inherited file 58,372 bytes SHA-256 9e93615190dcdd58862538953ef4b6a635072fb7d672b2d310ced57e1ad67085, ordered digest 8874b7456e2deb88570021dda8084c0adc842548f50830890596119a1c375059. All 127 rows have exact identity/binary/filter, one RUN/OK/PASSED, zero process/resource exits, no FAILED/SKIP; harness ledger and FINAL match. Five unpredicted rows all PASS. Row82 ISO-1 remains early refusal only: ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable. Wall total 700.52 s and peak 106840 KiB observational, not promotion.

Pre/post inventory bytes match exactly: current SHA-256 4a085103f45ebfd2324a6542434baf6eb9a704f1185aafb977df8ed58dde0a68; prior 39a0ccc74cdee4e358b911585770f5aed8302d903c1fafc866a6d4541125e0e4. Source tar SHA-256 aa89be189af144af12dd0df2d9fdd1b40830312fde362223584e27536d27d6f0, correct PAX source, 1,736 regular archived source files including 530 semantic files, package 26 and predecessor 370 files; inventory paths/hashes/sizes and source tar modes checked; 33 execution-view entries agree with source/package. ZIP mode metadata where absent cannot be independently rederived. Exact frozen patch SHA-256 b70ecf72d981af65e45893c1ff0638b5f2dabe6b50e6d9ca002765b42f949b29. Reverse/forward git apply --whitespace=error in isolated scratch reproduced pre/post hashes and complete test prefix. Remote semantic comparison ed0cb58fdb243e94a8f07f4f5c6391763d9edce4..7a646b59a8535d291a41be10082ccbb7683916bd changes only src/pipeline/RemeshPipeline.cpp +18/-0 and tests/SurfaceCellTransitionQuotientTests.cpp +447/-0 among semantic paths. Static nm -C --defined-only gives exactly one body per selected test (127/127); readelf GMP all three, GMPXX API/producer, completion GMP dynamic plus generated GMPXX link evidence. No build or test executed in this review.

## Contract and adversarial test adjudication

DESIGN §§8–9 and frozen M6 R2 §3.2, §§6.1–6.3: A8 independently verifies submitted typed data; a local reject-only uniqueness predicate is not a reconstruction of complete cell-interior fan. Source RemeshPipeline.cpp 8540–8561 inserts fresh per-occurrence std::set<SourceFaceTopologyKey> after all actual A4 domain/region partitions, before A6. AuthorityIds.h:437 typed key default comparison covers its three SourceVertexIds. The set is local, no mutation or sorting of input; repeated insert emits one SourceIncidenceMismatch (stage A5, site a5:wedge-face-uniqueness, actual occurrence and cell, no relation/class) and breaks within that occurrence only, then continues other occurrences. Complete deterministic typed findings use existing finalizer (8155); earlier partitions and RA-11 labelled-placement authority remain untouched. Complexity O(sum b log b) time, O(max b) space. No singleton/global-face or chart-only proxy rule. Old predicates check each binding and deduplicate sheet projection; copying an authentic binding leaves them unchanged. Guard removal would accept the repeat under the old predicate, a static counterfactual, not an executed mutant.

| Row | Non-vacuity and decision |
|---|---|
| 123 | Genuine produced square A5/A6/A7, exact existing typed binding repeated; multiple copies still yield one exact finding. |
| 124 | Nonadjacent repeat with distinct last pair plus second affected occurrence; two full findings, not first-hit/global collapse. |
| 125 | Genuine ordinary, reversed-F-row and split-isolation fixtures; multi-face same-inner-chart/sheet and multi-sheet, cross-occurrence face reuse, typed domains by occurrence ID; sorted copies for comparison only. Exact finding invariant for ordinary/reversed source rows and storage. |
| 126 | Actual produced sorted occurrence IDs; later support/sheet/region/chart/component faults retain entire earlier refusal partition despite earlier authentic duplicate; multi-finding and identity controls, malformed F, real isolation and changed selected relation value. |
| 127 | Genuine actual-A4 ordinary/split authority and hard-feature mismatches, coherent foreign+omitted cell exact findings and same-support wrong actual cell-owner donor. Earlier partition wins, not duplicate. |

The fixtures build genuine products (make_m6cp2_verification_fixture, test source 11157 onward); helper bf1_expect_findings (13505) compares complete expected vectors under reversed cells, occurrences and relations; some targeted diagnostic calls reverse only occurrences, full reversals elsewhere. Producer occurrence sort (3728) supports earliest/latest premise. No skip, fabricated wedge or ignored rejection. No separate executed mutant or separate two-distinct-repeated-faces-in-one-occurrence case; one-finding property follows local break, and multiple-copy/multiple-occurrence runtime controls discriminate the intended behavior. Mixed-component later-binding runtime witness remains unproved. Do not infer complete ordered fan, actual coordinate binding, arbitrary geometric source correspondence or production from this scoped verdict. A complete binding tuple after authentication would be extensionally equivalent on these genuine-repeat tests; the source uses the required typed face identity.

## Obligations and exact successor

Discharged: BF-2a only. Retain BF-1, BE-1, BE-2a, BE-2b, BD-1 scoped, ISO-1 early refusal only. Carry BF-2b full ordered fan; BG-1 actual V extent/value (genuine V(0,3), translated same shape and coherent position negatives); BE-3a lineage unions, BE-3b A6 evidence then A7 projection, BE-4/BD-2 typed vertex/quad cycle, BE-5/BD-4 source-grid eligibility; BD-3/5, BC-1/2/3, BB/BA/AZ, AX-2, HF-2/CA-6b, ISO-2, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a, H/V, R5d, D7/D11, HH1/HH2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, four quality REDs, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50, O41/switch and M7; retain existing separate owners and sequence in [handoff](Future_Chat_Session_Handoff.md), [tracker](Regression_Root_Cause_Tracker.md) and TODO. No new regression candidate or stable loss. Membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; TB213 RED; route B open; production accepted=false.

```text
NEXT_TURN: M6-CP3-DEFN-P13-A5-CELL-INTERIOR-FAN-VERIFICATION
Owner: Review Agent; runtime-free BF-2b definition only.
Authority: Architecture_M6_CP3_TB_REV_253_A5_Wedge_Uniqueness_Independent_Review_20261210.md; Architecture_M6_Frozen_Definitions.md R2 §3.2 and §§6.1–6.3; DESIGN §§8–9.
Pin: CB294 source 7a646b59a8535d291a41be10082ccbb7683916bd/package 16366288835/run 48472100917; TB253 run 48480620560/result 16371350957/log 16370882599; 127-row selector SHA-256 776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd.
Freeze the independently checked actual cell-interior oriented wedge fan and exact crossed-seam inventory against actual immutable A4 incoming/outgoing positive-side anchors and A0 topology/region/sheet authority; distinguish vertex/edge/face support and real boundary/isolation crossings. Require genuine omitted, reversed and disconnected distinct-face fan negatives with earlier partitions valid, wrong/missing anchor and seam inventory negatives where applicable, exact findings, actual multi-face/multi-sheet and cross-occurrence face-reuse positives, source-row and storage reversal. Carry all 127 original TB253 actual normalized predictions. Do not reconstruct representative faces, sort or repair submitted fans, rerun the producer as an oracle, or weaken earlier partitions. Stop if actual anchors, required authority or real discriminating witnesses cannot be established; split any independently owned boundary into a separate bounded turn.
Definition only: exact prospective patch/manifest/selector and separate CB/TB/REV; no application, compilation, runtime, registration or promotion. BG-1, BE-3/4/5, HF-2/ISO-2 and M7 remain separate; production accepted=false.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact original TB252 header+122 bytes hash e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e; 127 rows hash 776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd. Neither is registered full gate. |
| Decisive claims independently re-derived | Original five ZIPs; 778 internal checksums, 127 ledger/process/log matches, 122 actual prior normalized matches, inventories, exact patch reverse/forward, 127 static bodies. |
| Non-vacuity checked | Five genuine falsifiers/controls and source inspection above; no mutation runtime claim. |
| Prior obligations discharged/carried | BF-2a discharged only; all listed above and handoff retain separate owners. |
| Stable accounting | Membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; TB213 RED; route B open; production accepted=false. |
| New candidates/obligations recorded | None; tracker updated with BF-2a disposition and BF-2b falsifiers. |
| ORIENTATION currency line | TB-REV-253, 2026-12-10 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 replace stale BF-2a and immediate next; §4 no independently changed pre-existing fixture state, five focused tests recorded here; §8 no new recurring defect pattern. |
| CHANGELOG | Added independent review entry. |
| ROADMAP | n/a: no checkpoint transition. |
| Selector manifest | n/a: no registered selector added or accepted; 127-row scoped manifest immutable. |
| LESSONS | n/a: no new defect pattern. |
| Consolidation under CLEAN_UP_POLICY | Consumed assignment/sequence preserved verbatim in D3; active handoff and TODO replaced. Existing original evidence reports retained for cross-reference and immutable provenance; no protected document removed. |
| Successor frozen | Only M6-CP3-DEFN-P13-A5-CELL-INTERIOR-FAN-VERIFICATION; falsifiers/stop boundary above. |
| Turn boundary held | Runtime-free, document-only; no product/test/selector mutation. |
| review_check.py boundary | Connector-only environment: live Git comparison is the boundary check; no local live Git checkout, so literal script against live graph unavailable. Remote post-commit changed paths verified during closeout. |
| `STATUS` lifecycle maintained | Entry IN_PROGRESS at 2026-12-10T16:09:00Z, no resume; final direct beacon after review document commit. |
| Pushed to origin, branch in sync | Direct connector commit/tree and non-force ref update with expected head, then remote ref and compare verification; no local tracking checkout for literal git status -sb. |
