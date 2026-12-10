# M6-CP3-TB-REV-252 — independent BF-1 actual A4 cell-owner binding review

2026-12-10 UTC. **BF-1 independently accepted on the exact CB293/TB252 frozen scope.** 122/122 exact PASS; all 117 actual TB251 normalized logs match, five new unpredicted cases pass, no new RED and no accepted-green loss. This is not full-gate, checkpoint, registration, activation, or production acceptance. BF-2a is the sole next definition. No successor implementation or runtime in this review.

## 1. Authority and independent byte evidence

The owning [execution report](Architecture_M6_CP3_TB252_A5_A4_Cell_Owner_Binding_Execution_Report_20261210.md), [build report](Architecture_M6_CP3_CB293_P13_A5_A4_Cell_Owner_Binding_Build_Report_20261210.md), [definition review](Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_Adversarial_Review_20261210.md) and [exact manifest](gates/Architecture_M6_CP3_CB293_TB252_A5_A4_Cell_Owner_Binding_Exact_Manifest.md) locate evidence, but their reported counts were not the oracle. Reopened original immutable ZIPs, derived checksums and selected-run receipts with a separate local read-only Python script, and inspected exact archived source. No build, executable, mutation test, or repair was run.

| Original archive / role | Size | ZIP SHA256 | Complete non-self manifest coverage |
|---|---:|---|---|
| CB293 package 16354590799 / run 48444187187 | 42453249 | 11f325a7fe701591ce7d8b8cf57d895199a53405509a99b3f5de579c45b5a8a8 | 25/25; manifest 3d41dc426d84ef6c425ee4257d6854fa4c35205a28aeb9945398f77f72a30f75 |
| TB252 result 16354933901 / run 48448343840 | 834131 | fe1afa0f4675dfe3f9189d3380d98530c8ddaf493ef38b99c112323094146379 | 369/369; manifest b7310cabe27910af46ff7462952ed0c69e8b15c861bffac3a40db0e54e4ad89e |
| TB251 comparator result 16343474438 / run 48421613650 | 823970 | d810d2ef54f2df6d19931ee1a90208a2e87e77d63a0a1b71971012405ca91c2f | 355/355; manifest 4bbc32b395d4c24176c14c8e03781f844f993c807b815022c2d58fbb3ac3dba1 |
| TB252 harness log 16356860276 | 18815 | cfd349618ebd1bc7b4e1e7cede1109af0e81c2640735dfd6249d67435339055e | Every 122 row JSON and FINAL boundary exactly equal result ledger |

Semantic source ed0cb58fdb243e94a8f07f4f5c6391763d9edce4; source archive SHA256 8178350c8c9a602b0d9ea5a9a2254138039ab24c6f28a6cd8c2222a73ba720e8, PAX comment is the source SHA. 1727 regular source files; current pre/post inventory exact SHA256 39a0ccc74cdee4e358b911585770f5aed8302d903c1fafc866a6d4541125e0e4, prior 88cd253765b0ec6ba99fd8ea8519827a998664552857c196b99614e510a7ae33. Inventory byte and size checks cover source, 26 package files, 356 prior files, 33 view files, 517 semantic executor entries plus 13 top-level executor entries; executable mode preserved with group/other write masking. Executor c261f48f82a2ecf2a6d8690ecc74a65f86761ebe; harness Git blob 1e37125f5a26845a919f19f791ec962f30bb0913 / SHA256 2c79c16d73f5902ddc48b6d4c9e8e3ae81ca06846dc88c19a66f00f2452e885e; dispatcher event 2ddd27404e5757b84b245bddb4cbadba85084270, request SHA256 4dbcb082d99d62c1c4e18f89a609ea41ac093ef46e9fc1b8a8e66a0e61c3980a, no environment override. Orphan mailbox record and GitHub runtime job 148817964159 confirm success, compile/noop/drive skipped.

Selector 26656 bytes, SHA256 e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e, blob dad0c74218d2f1d9235b4d21d0098f8979bcc18a; first 25827 bytes **exactly equal** original 117-row selector, SHA256 3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c, blob 617bc3fb64eaaa27763c5ccc8465352d58ee1c5e. 66 API / 10 completion / 46 producer; exact binary/filter/identity and RUN/OK/PASSED for every row; zero process/resource exits, no extra/failed/skipped test, all raw and normalized hash and elapsed/RSS receipts checked. All 117 original raw logs independently normalized using only CRLF and frozen GTest timing substitutions; each matches the new normalized raw log and stored prediction bytes. 56 raw logs byte-identical. Ordered row<TAB>hash<LF> digest ab959f8257eeeccc02371c1f5d2ed656cf129683fc46537e58c94bff607bf11e. Rows 118–122 have null predictions and no prediction files. Boundary 122 planned/attempted/executed/passed; valid, complete slice, pre/postflight true; full gate/configure/compile/relink/discovery/repair/benchmark/registration/activation/promotion false. Wall sum 700.32 s, peak RSS 106880 KiB (observations, no timing attribution).

Row82 exact receipt: ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable. Normalized bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5; **early refusal only**. Row113 M6CP3.VerifierUsesPhaseFrontChartBarriersAcrossCallRoutes normalized 7d2b3701e7864e1b834789adb2b5a5925829ce3349bf4809896e13da46d12453; retains the exact earlier whole a5:wedge-chart-owner findings on omitted hard-feature barrier, one graph 8 rows/16 edges. No weaker selected finding substituted.

## 2. Exact semantic delta and contract

Connector ancestry/compare from TB251 source 07ceb5695e6e805e33e50ee5700c614da8065b49 to CB293 pin shows exactly three semantic changes, +575/-27; documentation/bookkeeping excluded. The 39160-byte frozen diff SHA256 bcf91bf1a0ea1e4ee92af1c0defedb294ee8ec1dfef0c4a744a7f440e7822463 independently reversed in scratch and reapplied; Git blob identities derived from resulting bytes:

| Path | Exact prior blob | Exact postimage blob | Delta |
|---|---|---|---|
| include/directional/pipeline/RemeshPipeline.h | ae207321e45ffb32ed346c0fac3a29bc690285fb | ef5bf099ae77d15cd9237454ce63e926910ec8c0 | +14/-4 |
| src/pipeline/RemeshPipeline.cpp | 141e748c32155c808df033a9a620c1e5d5765fdb | 2838a37efe31430550e30abda348b6594f8303f9 | +93/-8 |
| tests/SurfaceCellTransitionQuotientTests.cpp | 2923c2774c1568c88140df6941c0d9094e2f5911 | cba653d25145928b672dcf7bb76de399209fff4b | +468/-15 |

Source→executor→entry head has no product/test/fixture/selector change; only harness, documentary and control bookkeeping. Exact immutable package source, not an unpinned live file, is the static oracle.

Canonical verify_records delegates with actual phaseFront.sourceTopologyRegions() and hardFeatureEdges(); diagnostic seam permits alternate authority only for reports, not verified-product publication. Canonical verified wrapper is constructed privately only after successful report. SourceTopologyRegions.h full typed comparison includes region ID/component, Euler, boundary loops, face/sheet inventories, boundary and isolation seams; row topology+region and matches_source_faces bind the actual row representation. This is not just a comparison of shape, cardinality or copied A5 labels. **BG-1 remains:** source V coordinate values are not authenticated by this check.

RemeshPipeline.cpp:8471–8545 uses actual phaseFront.cells() to construct a unique typed CellId→region map; duplicate/invalid actual owners are defensive checks (normal immutable constructor excludes them). The verifier compares both directions of the actual and submitted CellId domains and reports complete sorted omissions/foreign identities, then compares every occurrence with the actual owner. The earlier identity partition establishes four canonical corners and one owner per occurrence; domain equality justifies map lookup. Earlier A0/A5 identity/source/support/chart/region/component/selected-step partitions return their complete vector before the new check, which precedes A6. Neither an authentic tuple on the wrong CellId nor a coherent subset of a genuine A4 can pass. It does not infer from point/selected face, regenerate smaller A4, deduplicate the submitted domain, or trust a caller-supplied owner map.

## 3. Five new falsifiers — non-vacuity adjudicated

The exact compiled test postimage was inspected, including baseline producer assertions, unchanged identity/geometry/control records and exact full sorted finding vectors. GTest PASS establishes the frozen assertions ran; the counterfactual distinction below is derived from source, not a new mutant execution.

| Row / exact producer test suffix M6CP3. | Discriminating premise and expected refusal |
|---|---|
| 118 VerifierRejectsAuthenticA4ForeignRegionTuple | Actual hard-rail baseline; two distinct A4 cells with same-support quotient member, genuinely different owner tuple. Copy complete donor region/component/wedge/sheet/isolation tuple to victim, retain victim ID/point/support/cycle/dependents; exact a5:a4-cell-region. Independent donor component defect gets prior whole partition, not new finding. |
| 119 VerifierRejectsForeignA4CellId | Genuine square baseline, absent typed CellId 99; coherent extra cell with all four corners/sides and counts. New foreign identity only, not missing corner/invalid source: a5:a4-foreign-cell. |
| 120 VerifierRejectsWholeA4ComponentOmission | Genuine disconnected overlap, both components nonempty, vertex domains 0–3/4–7, two components/loops Euler2; assert closure of A5 relations, A6 members/paths/certificates, A7 supports/loops; erase whole component from copied downstream records, recompute counts/Euler1. Actual A4 unchanged; full ordered a5:a4-omitted-cell vector. A subset-only check would miss it. |
| 121 VerifierRejectsEmptyA5CellDomain | Nonempty immutable A4, empty copied A5/A6/A7 records and zero counts/no closedComplexView. Exact complete omitted-cell vector, not vacuous all-of success. |
| 122 VerifierRejectsSplitA4SourceAuthority | Genuine ordinary and split-isolation squares, equal V/F and typed actual-cell owner maps but distinct sheet/seam authority; exact a0:a4-source-authority. Genuine boundary edge (0,1) valid source but different actual feature set produces a0:a4-hard-feature-authority; earlier chart component control retains its whole partition. |

Raw SHA256 / normalized SHA256, row order:
- 118: 7e283654de6c865bd4e9766f8d2656755d28711a055d3359ef8f4638823cebe6 / d6c2d66812da8296fb93d422494878c75e6c18de2c8feb19055baa5f783c3909
- 119: 5f7e40c9962652bdd7f66002eac67ebd2827311811dbde7a532cf55186507735 / 7ceb628651decb41c0657c5f1c966677cb03ee608b41d03e22ad419b7f7c9a43
- 120: 39ee2b14bf1a4c02107e15b1d8cd52801338a84c0d19294ef8860fea8aa18992 / a7658cdbf94c82fdf7c6f1cff53515b8a3af75596fc9f321bbf6411d699f4a58
- 121: 6f44f3246883758d68b30671e4fec1342d05d694109f8fceb23b8f40d72534b3 / 5e4dcf25519497d625b5d72fbe7e87dcfda747ca65964f83f72f488d3d871912
- 122: ff241f347d257bcb6ba610e7da59b6a0740f783fb6823211e54269b455fcd9d0 / 9f8d131d872f8507e7c2804fd6dfd03de7fc9aafdde6f869dd995c3165d26f8f

Top-level reversed storage retains exact vectors. BF-1 is independently discharged **only** for actual A4 typed cell-domain/region ownership and bound A0 topology/region/sheet/feature authority. BF1-N1 definition clarification remains resolved. Defensive impossible actual-A4 duplicate/invalid owner branches are not claimed independently exercised by these tests. No new candidate, stable event or debt.

## 4. Separate BF-2a next definition, not implementation

The previously recorded BF-2 counterexample in [TB-REV-249-R1](Architecture_M6_CP3_TB_REV_249_R1_Adversarial_Review_20261209.md) survives the accepted BF-1 change. The verifier checks each authentic binding and deduplicates the *sheet projection*, not the actual typed face sequence. Repeating one authentic face binding in the same occurrence leaves region/chart/component, selected support, actual A4 cell-domain/owner and A6/A7 unchanged. Frozen R2 ordered contiguous cell-interior fan requires each face only once; the producer already refuses repeated faces. This is static reasoning, not a measured new RED.

Sole next: M6-CP3-DEFN-P13-A5-WEDGE-UNIQUENESS. Freeze exact per-occurrence typed SourceFaceTopologyKey uniqueness; distinguish identity from full tuple/row/chart/sheet, do not require global uniqueness across occurrences or a singleton wedge. Smallest frozen falsifier: copy the first genuine face binding in actual nonempty seam-free row103 baseline; retain all other fields; require exact deterministic duplicate-face finding and whole earlier partition precedence, including a different-occurrence earlier fault. Include a genuine producer-built positive with multiple distinct face keys, same chart/sheet permitted; verify baseline premises and top-level reversal/source-row permutation where applicable. Freeze exact patch, finding keys/ordering, selector and no-runtime CB/TB/REV separation; retain all 122 original selectors and actual TB252 normalized predictions. Stop rather than weaken or fabricate if real premises cannot be established or earlier partitions mask the new finding. Do not sort/deduplicate/repair wedge, reject multi-face wedges, rely on representative face, or fold BF-2b ordered fan/side anchors/seam inventory into this slice. BF-2b needs separate actual multi-binding omission/reversal/disconnected-fan witnesses. BG-1 separately binds actual source coordinates; unchanged genuine products with translated V and coherent copy must reject, regenerated translated positive remains separate.

## 5. Carried obligations and accounting

BE-1, BE-2a, BE-2b, BD-1 retain exact scoped acceptance; mixed-component later-binding runtime witness unproved. BF-2a (next), BF-2b (fan/side/seam), BG-1 (source geometry), BE-3a (A7 set projection), BE-3b (A6 equivalence authority then A7 projection), BE-4/BD-2/AX-2 (typed vertex and quad-cycle publication), BE-5/BD-4 (source-grid eligibility) retain separate owners. HF-1 scoped; HF-2/CA-6b interior rails and ISO-2 real multi-sheet reachability and seam inventory/occurrence consumption remain open; ISO-1 early decline only, no HF-2 prerequisite proof. BC-1/2/3, BD-3/5, BB/BA/AZ, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a, H/V, R5d, D7/D11, HH1/HH2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, quality REDs CH3 B OO4/RR3 YY4/YY5 AC2/SA3/UU1 O53/HH1 GG3 Vase O50 O41/switch and M7 retain prior owners and conditions. Nothing is implicitly discharged by this review.

Membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; TB213 RED; production accepted=false; route B open. CB293/TB252 accepted only scoped unregistered slice; no change to registered gate/accepted production package.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Section 1: exact 117 prefix SHA256 3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c, full selector e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e. |
| Decisive claims independently re-derived | Section 1–2: original archives, all 749 non-self checksums, 122/117 receipts, immutable inventories, frozen patch scratch reverse/forward, remote exact delta. |
| Non-vacuity checked | Section 3: all five actual premise/control/finding vectors; static counterfactual, no mutant/runtime. |
| Prior obligations discharged/carried | Section 5; BF-1 scoped discharge, BF1-N1 remains resolved; others explicitly separate. |
| Stable accounting | 67/17/50; debt1/deferred81; membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; TB213 RED; no registered acceptance change. |
| New candidates/obligations recorded | No new candidate; BF-2a existing static gap retained with bounded owner. |
| ORIENTATION currency line | Updated with TB-REV-252, 2026-12-10 UTC in closeout documentation. |
| ORIENTATION §3 / §4 / §7 / §8 | §3/7 reconciled to scoped BF-1 acceptance and BF-2a next; witness evidence in fixture reference; §8 unchanged, no newly discovered recurring defect instance. |
| CHANGELOG | Current review entry, prior history preserved. |
| ROADMAP | n/a: M6-CP3 still active and not closed, checked; no status movement. |
| Selector manifest | Current BF-1 slice accepted, unregistered; exact selector bytes unmodified. |
| LESSONS | n/a: existing 160/170/171 and review non-vacuity duties apply; no new reusable pattern. |
| Consolidation under CLEAN_UP_POLICY | Superseded TB250 execution report full text folded/indexed in D3 with exact source Git blob and repaired live citations; consumed TB-REV-252 assignment preserved there. Current TB251 comparator, CB293/TB252, definition, patch and selector retained. |
| Successor frozen | Section 4 and identical handoff/TODO next block: M6-CP3-DEFN-P13-A5-WEDGE-UNIQUENESS only. |
| Turn boundary held | Runtime-free, exact original source; connector compare and docs-only tree, no product/test/fixture/selector/build mutation. No temporary repository state or CI dispatch. |
| review_check.py boundary | Invoked against archived source; exit 1 because no .git rewrite-baseline ancestry (8b7299b43) or rewrite files in archive. Do not claim literal PASS. Connector ancestry/diff and durable-heading preservation on remote inputs substitute for unavailable local history; archive drift audit 0 errors, 2 navigation-size warnings. |
| STATUS lifecycle maintained | Entry beacon direct-written 2026-12-10T02:35:15Z, review remains IN_PROGRESS until documentation and final beacon confirmed. |
| Pushed to origin, branch in sync | Direct GitHub connector commit/tree/ref route; no local clone or git status -sb. Verify remote ref and changed paths before final STATUS; no claim of literal local push. |
