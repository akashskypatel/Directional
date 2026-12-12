# TB-REV-226 — Region support box storage, independent review (2026-12-05 UTC)

## Situation

`M6-CP3-TB-REV-226`: D2–D4 PASS; accept slice 2a only. SL1 (four uncharged exact box numbers per image triangle) is corrected. No stable regression, full-gate acceptance or production promotion. This is a runtime-free review, not a new execution.

## Background

- [Frozen definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Box_Storage_20261205.md), SHA-256 `e671cac4b1ae5060b23992e98c6799ab043780ac413daf75101fb8b98ba0c997`; [CB-267 build](Architecture_M6_CP3_CB267_P13_Region_Support_Box_Storage_Code_Build_Record_20261205.md); [TB226 execution](Architecture_M6_CP3_TB226_Region_Support_Box_Storage_Slice_Execution_Report_20261205.md); [TB-REV-225](Architecture_M6_CP3_TB_REV_225_Region_Support_Location_Work_Independent_Review_20261205.md), including AU-1..AU-3.
- Branch `agent/surface_cell_quad/p5-recover-bridge-healing`, PR #8; entry STATUS `e93f8a013063d07399395f76ea8bd42509ef1a70`; start `2026-12-05T03:03:00Z`. Prior beacon TB-EXEC-226 COMPLETE, authorized this review.
- Snapshot `0cfa173c38167490aa44dbc4d2cea0cc156d18fb`, run `47471173086`, job `145519891396`, artifact `15911292903`, ZIP SHA-256 `2c7799d1d956abd2745068beceed1d43fcd88760c80eb67ea57865ba8e93dbd9`, source archive `f0f592993b98e877b2285669e9ba1b4763210e90d95122db8c44b305a02769c2`; 6213/6213 inventory checks. Mailbox result and job terminal success; runtimeExecution=false.
- Candidate `15909514673`, source `b261f19c76dafebc2cba76564979364e730568d1`, ZIP `996b8c8bdce25bf04c6ab3cf3578faa0410200d41826e93561d283e124e107f1`, archive `eb3b146c0f808875231f9066b15ae25fe59c48be6b118e1e089de8f72a34de2b`, manifest `ad4c893b2a2c49416055bcf45b83ea26adc5c9582b5cd6b08bfc4d47f81b4c24`; 28/28 checks; six executable modes, eight targets, GMP/GMPXX, five empty source-status records. Candidate is ancestor of snapshot (19 ahead, 0 behind); connector comparison shows only documentation, harness and control changes. Independently compared 450 candidate regular source/build/test files with the snapshot, byte-equal. No binary execution.
- Frozen exact diff SHA-256 `99f7ffbddb4eb2539ae42af0f33892d7587f54f627b95d2c06df717527a28746`, two paths +54/-12. Postimage `src/geometry/RegionQuadSupport.cpp` SHA-256 `9b3d0ec7b75690e03e745f8ee0f4039d573a35aac678dea7e4aa8175dfbffd4f`, blob `a5d2db902b194007f1dc30f1f066b4d844544e5f`; `tests/SurfaceCellTracingDisplayTests.cpp` SHA-256 `8797213eb5e05fed0645f4b27a5a8137f5b25300551076b8a782970645941747`, blob `ec62411a58d9b830931b3390833d79357bf99c78`. Verified package and current source postimages.
- Exact manifest SHA-256 `edc96e92c53af67d71f21d003cf226acb15b19999a7161a500ba79fd106224ee`; 26-row TSV `3b9218543523e02d65b0af3f68ba6d80a3fac075fa1f6360199721730f9afea6`; TB225 TSV `214863dc09c57b8d3f3cdfb90de212ea7b5ae99501fe9b737580b05078950e5e` is the byte prefix. TB225 result `15903679124`, ZIP `c211a47984f0210bf37cc2a2eac19a6bd2abf017ae7c205118e1a3f212a02a25`, 78/78 checks.
- TB226 result `15911850124`, ZIP `144fab045885426d5a81e7eb0c6c67b11423c76cbe1d05bbed76073ba54decc6`, 81/81 checks. Runtime event `230010919bc6ea63012f64515ab4d2ee646d09fb`, run `47469604913`, job `145514819643`, executor `b2fd319d85c299c4ee20cb83c6d3d08f67667e30`; harness SHA-256 `f19d852482519bcf4a474e7aaededa3ba219c159dd630f325b079ed0e84daa00`, blob `bc906c00555d2905bc5d052437877145f92b8ba6`, independently verified. Harness log `15911795228`, ZIP `19f73390898053909117d62ec65480325b28a32e42024d352118ef089455220c`; wrapper `15910593282`, ZIP `c5fa29b693528a16a4a87c6a213195c7edc957c844e726e180d19a1bde85c84c`. Both verified; runtime job and wrapper success; compile/drive_apply skipped.

## Assessment

| Contract | Independent decision |
|---|---|
| D2 storage and behavior | PASS. `MappedTriangle` (`RegionQuadSupport.cpp:210–243`) holds one area, three barycentric triples and four `std::size_t` indices. The exact positions are immutable and live throughout the call. Map size equals source vertex count; indices are checked before use. Each bound starts at corner 0 and uses the same strict comparisons in the same order. Ties select the same value; closed-boundary inclusion, visiting order, lift and refusals do not change. Work is still spent once per triangle and once per pair, before the box rejection. No retained extra exact box numbers. |
| D3 independent count | PASS. `SurfaceCellTracingDisplayTests.cpp:4709–4739` computes 3 per source point plus 1+3×3 per image without the helper. Region 0 has Q=1052 source points, T=194 triangles; 3Q+10T=3156+1940=5096. Old count omitted 4T=776; old image storage demand would be 5872. The charge reserves three exact-number slots per point (a vertex/edge/face variant can hold fewer); it is not a measured byte bound or transient arithmetic bound. |
| D3 local refusal | PASS. Row 26 requires the exact demand and equality with default-budget support. It lowers only exactNumbers by one and requires the owning `ResourceBudgetExceeded` reason. The one-short test would fail if the exact-number gate accepted 5095. The test cannot inspect the anonymous struct; the static member audit is necessary to detect an uncharged copy added while the helper stays fixed. |
| D3 aggregate | PASS on static contract, not a new runtime aggregate witness. `QuadAssemblyResourceAdmission.cpp:121–127, 140–145, 181–187` uses checked 3Q+10T, adds the same demand in aggregate admission and retains the exact budget comparison. No demand changes, no re-pins. Existing staged/aggregate tests are unchanged; they are not run by this slice. |
| D4 frozen evidence | PASS. Independent script reads the comparator and current raw logs, recomputes their SHA-256, and compares each row to the frozen pin. N1 replaces only GoogleTest elapsed fields; N2 replaces CRLF with LF. Six raw equal, 19 N1/N2 equal; row 26 equals the template derived by replacing only suite and test names in TB225 row 15 (346 lines). Normalized row 26 SHA-256 `1c924552d62e92f05feb2212fd66b3c0caa93f6afb67c98de18c605fb8ef45f4`. All 26 runs have exactly one expected RUN/OK/PASS, no failure or skip, exit 0. Total 191.34 s, maximum 17.53 s (row 21), new row 9.87 s (predicted ≤36 s). All <600 s. Preflight/postflight and checksum evidence pass. |
| STOP | None triggered. No RED, ABNORMAL, timeout, inherited log mismatch or template mismatch. No product change outside the frozen diff; no rebuild, repair, test, benchmark or product execution in this review. |

The SL1 root cause was redundant exact copies held in an image-box record but omitted from both local and aggregate storage demand. CB-267 removes the copies rather than increasing the helper's count. The isolated storage obligation is discharged. This does not establish a general bound on arbitrary-precision memory, operand cost, production scale or overall mesh validity. The existing independent-oracle residual (static member inspection) remains a review duty if storage representation changes.

### Standing obligations

Carry all TB-REV-225 obligations except SL1 storage. BG1/AR-C size-aware support and certificate charge, AT-4 O(Q*T), D5b production region/free-vertex/pair sizes and operand size, limit/8 independent pin and replay keep/retire decision, D2 corrected limb inequality `2(|u|+|v|)+1`, HH2 checked aggregate resource bounds remain open. D6 branch (b) stays selected; earlier projections (support 74,092,127, certificate 41,990,703, both under 2^27) are not measured new bounds. AR1 prospective row 1134 full diagnostic log; no TB221 rerun. All 19 additions remain prospective (6 map census + 2 map + 8 support census + 2 box + 1 storage); membership 1215 now, 1234 at next full registration. CP2 491/491, stable 67/17/50, debt1/deferred81, last strict TB220 1127/1127, TB221 prospective only. Preserve TB-REV-225's other product, test and owner obligations (D7 chain-level QuadsIntersect, D11, TR5, R5d, A8, OO4/RR3, DR3, AC2/SA3/UU1/HH2, UU3, YY4/YY5, O52/O53/HH1, GG3, Vase, O50, O41/switch, B1/B2/J6; route B/QR5, bounded precision, Certified-vs-D1/AF4 and navigation/policy wording). Four production quality failures remain; production `accepted=false`. No CP3/497/D0/H4/V5 promotion.

## Recommendation

Next only `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION`, slice 2b, as bounded in TODO and the handoff. Freeze checked size-aware area/box/location/lift charge, independent limit/8 pin, typed refusal, replay disposition and the exact diff, manifest and predictions. Unresolved or failed bounds require STOP, not weaker validation or arbitrary larger limits. Slice 2c certificate charge is separate. No successor work started.

Procedure gaps: initial policy/handoff reads preceded verified snapshot, cleanup manifest was not created before snapshot trigger, and the timer was started after initial retrieval. Complete initial checklist and cumulative tool ledger cannot be attested. The local Git safe-directory error was corrected. The library ZIP materialization failed; exact connector artifact bytes were obtained instead. Documentation drift audit: 0 errors, 5 warnings (handoff and ORIENTATION size, 3 protected-document edits required by review policy and authorized by user). No policy, product or runtime boundary was relaxed.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB225 slice prefix `214863dc09c57b8d3f3cdfb90de212ea7b5ae99501fe9b737580b05078950e5e`; strict TB220 full TSV `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` remains the byte prefix of TB221. No new full selector. |
| Decisive claims independently re-derived | D2 member/index/behavior audit, D3 arithmetic and local/aggregate call path, 26 frozen rows, log hashes and template, immutable package and postflight. |
| Non-vacuity checked | Exact budget and exactNumbers-only one-short typed refusal; test cannot see anonymous struct, static check is required. Aggregate evidence static, not a new runtime witness. |
| Prior obligations discharged/carried | SL1 only discharged. All standing obligations above carried. |
| Stable accounting | 67/17/50, debt1/deferred81; TB220 strict 1127/1127, CP2 491/491, membership 1215. No stable loss. |
| New candidates/obligations recorded | None; tracker records SL1 disposition and carried BG1. |
| ORIENTATION currency line | TB-REV-226, 2026-12-05. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 accepted slice; §7 SL1 discharged, priority and membership updated; §4 no representative fixture-state change; §8 no new recurring pattern. |
| CHANGELOG | New review entry, newest first. |
| ROADMAP | Current status updated; no checkpoint change. |
| Selector manifest | n/a, no selector or full registration change. |
| LESSONS | Existing independent-oracle and checked-resource rules apply; no new general lesson. |
| Consolidation under CLEAN_UP_POLICY | CB-266 compile record folded into volume D3 with exact preimage, full text and digest; navigation links repaired. Retain current CB267, TB226, prior receipts/review and frozen definitions/manifests. |
| Successor frozen | Exactly one slice 2b definition; TODO and handoff agree, STOPs stated there. |
| Turn boundary held | Runtime-free; documentation only, no product/test/fixture/selector/build changes. |
| review_check.py boundary | Local snapshot lacks historical Git objects; history-specific checks cannot pass locally. Exit 1 for four missing-history checks only. Local protected paths and selectors unchanged; independent connector comparison proves rewrite baseline `8b7299b43764a6ba3444e5bc774a2f1b65e99731` ancestor (10259 ahead, 0 behind), and original durable headings re-read and preserved (4 handoff, 1 orientation, 0 tracker). |
| `STATUS` lifecycle maintained | Entry direct-written IN_PROGRESS, start 2026-12-05T03:03:00Z, no resume. Final beacon separate after verified push and cleanup. |
| Pushed to origin, branch in sync | Prepared patch requires remote verification before final COMPLETE beacon. Local snapshot is not a remote tracking checkout; no `git status -sb` claim against origin. |

## Adversarial review continuation (2026-12-05 UTC)

Accepted: D2–D4, the 26-row slice and SL1's discharge at its root cause. The successor keeps slice 2b but tightens its witnesses, and replaces the earlier NEXT_TURN in this record.

- **AV-1 (the sphere margin is evidence only if the product reproduces the census).** The 14.5× margin comes from the census replay. That replay charges `FieldExactRational` and `ENumber` re-reductions (hidden gcds) as well as the arithmetic operations. Slice 2b's product charge must therefore equal the replay's area + boxTests + boxedLocation + lift (+U_r as defined) for every sphere region, byte for byte. That makes the eight replay tests an independent oracle, which settles the replay decision as keep. If it doesn't match, STOP: the margin is unproven.
- **AV-2 (re-pins).** Every unit-count support pin changes, for example `ABudgetSpentPartwayThroughLocationIsRefused` and the chain budget tests. Each must be re-pinned as a declared redefinition with W/W−1 discrimination.
- **AV-3 (trajectory, owner).** Since TB220, every turn has hardened resource admission on the sphere. None has moved the four failing quality checks or brought a second fixture into the chain. Those are blocked on owner route B and the dispatch caller, which is why slice 2c is the last resource slice before QUAD-LINEAGE.
- **Carried, unchanged.** All TB-REV-226 standing obligations, and membership 1215 (→1234 at the next full gate).

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION
Owner: definition author; runtime-free; documents only.
Authority: TB-REV-226 record (adversarial AV-1..AV-3); support DEFN D1-D8 (D6 branch b); TB226 result 15911850124.
Do: freeze slice 2b only: checked size-aware support charge (area, box, location, lift, incl. the reductions the census charges). Product charge must equal each sphere region's replay receipt sum (replay tests kept as oracle); limit/8 sphere pin; typed over-limit witness; declared W/W-1 re-pins; supports unchanged. Exact diff, TSV, manifest, predicted logs, >=10x cap margin.
STOP: product/replay charge mismatch; unchecked arithmetic; support or refusal-reason change; DESIGN/policy edit.
Do not: certificate charge (2c), RegionSquareMap, limits, callers.
Then: CB-268 -> TB-EXEC-227 -> TB-REV-227 -> DEFN slice 2c (certificate charge) -> CB/TB/REV -> TODO.md Turn sequence (QUAD-LINEAGE ... O41/switch).
```
