# TB-REV-225 — Region support location work independent review (2026-12-05 UTC)

## Situation

`M6-CP3-TB-REV-225`: **ACCEPTED for the frozen location slice only**. D2–D5 hold. No frozen STOP. New non-stable resource-accounting finding SL1; no full-gate, production, or checkpoint acceptance. No successor work started.

## Background — independent evidence

Authority: [location definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Location_Work_20261204.md), [exact manifest](gates/Architecture_M6_CP3_CB266_TB225_Region_Support_Location_Work_Exact_Manifest.md), [execution](Architecture_M6_CP3_TB225_Region_Support_Location_Work_Slice_Execution_Report_20261205.md), [build](Architecture_M6_CP3_CB266_P13_Region_Support_Location_Work_Code_Build_Record_20261204.md), [TB-REV-224](Architecture_M6_CP3_TB_REV_224_Region_Support_Charge_Census_Independent_Review_20261204.md), [support charge definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Bit_Cost_Admission_20261204.md).

- Branch `agent/surface_cell_quad/p5-recover-bridge-healing`, draft PR #8. Entry beacon commit `b1a7ba24a93086a3bdb03904da5d4f61074a8f5e`; predecessor TB-EXEC-225 COMPLETE. Started `2026-12-05T00:36:57Z`, no prior resume beacon. Source inspection snapshot `71738bbb724ec24fabc23ada348eff2028f9688f`, run `47455762899`, job `145468759623`, artifact `15904815180`; ZIP SHA-256 `36dd5561203db0275d84572c2766b4fb799677f3c3c4d4ef0f14f920c133c1a3`, source archive `fb1eb399fefc060e43262b89748f69cb1989f58a88117528ed2b27fb9f4f5dc2`, 6206/6206 checks. No runtime.
- Candidate `15900793828` from compile-only semantic source `7a21318f975b7524660b24438383fdfecd67a7e1`; ZIP `b0ec61063831c9b62d56332991f15d19ab1cd9a1ed66865ef4fd580ef4de2293`; 28/28 checks, manifest `dd0ed59631dc9c9a199f96de2992899874deca7472431ffed9975aa32191c615`, source archive `74c28909afb483009e5fb27ec98f1bdbbe28f8aa71e8996fa56c661a50f3a909`, six executable modes, eight target names, GNU MP and GMPXX linkage, clean status files, `runtimeExecution=false`. Source is an ancestor of the snapshot (GitHub comparison 19 ahead, 0 behind), no product/test/build paths changed. Independently compared 443 regular archived files under src/include/tests/benchmarks/cmake and root CMakeLists with snapshot; all equal. Three frozen postimage SHA-256 and full Git blob hashes match. The exact frozen diff is 8557 bytes, SHA-256 `89a9a48ffcd1553585a0c7e53a66face455d268f8a59263dd26fa7a606eab0b5`; reviewed every changed hunk.
- TB225 run `47453903449`, job `145462579396`, event `8088a3f5e01d894fb63e747c830844ca3d745c58`; executor `c66c72f2b6b060ff7066cece264febf09cbe0862`, harness SHA-256 `69f0900540ee97fb9681ff80c45b96b9bf43d5e4883e82330f5615d6fc97e29b`. Result `15903679124` ZIP `c211a47984f0210bf37cc2a2eac19a6bd2abf017ae7c205118e1a3f212a02a25` (78/78 checks), harness log `15903629271` ZIP `7732a03f0745cc9dba77147e855490d153704c18c3ae943f0b804f5f0f67fc65`, wrapper log `15903956825` ZIP `909ec5906d4d499dac1d2bc79e0754132841d065526ed4d0e47c951d4a42084d`. Orphan mailbox `m6-cp3-tb225-support-location-slice` matches exact event, source, run, successful result and all three digests. Wrapper exit 0. Preflight and postflight true; all compile/configure/relink/repair/benchmark flags false. Comparator `15892879673`, ZIP `ff90057317ced3e8e89aa9bc3852e7ce614f0567907fc12b14d1bff4a2d77aab` (57/57 checks).
- Definition SHA-256 `e716931de9948360f56f2c0790650a8293dfe9906f99d52c8e300968bb9a3692`, manifest `1c0ce4dfd28dc4fe9c8e316ba1b8ac1559c5538efd6d0ef84586bd579c5198c5`, current TSV `214863dc09c57b8d3f3cdfb90de212ea7b5ae99501fe9b737580b05078950e5e`; prefix TB224 `115f0b8d9a5e94342955447b30aa032ceaf0643ff9fc63e18975a5036f1166c7` is byte-identical. Full gate TB220 TSV `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` is the byte-equal 1127-row prefix of TB221 TSV `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296` (1134 rows). No selector registration here.

Correction: the execution report omitted five characters (`cd9a1`) in the candidate ZIP SHA-256. Corrected the report, not the manifest or evidence. The actual downloaded ZIP, CB-266 record and execution harness use the correct 64-character hash. The transcription error is not an immutable input mismatch.

## Assessment

### D2–D5 and STOP conditions

D2: the source computes exact positive triangle area before location; for any point held by that triangle the three orientation weights are nonnegative, sum to the positive area and reproduce the point as a convex combination. Each coordinate is therefore within the closed image box. A skipped pair must have had a negative weight and the old path already skipped it. Min/max starts at corner 0 and visits corners 1 and 2 in the specified order; comparisons are strict. No valid edge or vertex point is dropped. All kept pairs, ambiguity checks and strictly-inside counts occur in the original order. Boundary checking and lift certificate still read the same source point list. This proves the semantic equivalence for the reviewed filter; it is not a new proof of all source validity or resource admission.

D3: the pair `work.spend()` precedes the box test; the triangle and other unit steps are untouched. Thus the unit work and refusal locus remain equal. Separate bit-cost admission remains absent. The filter adds exact comparisons and retained numbers, so lower wall time or storage is not guaranteed by the unit-count proof.

D4: rows 16–23 replay unfiltered support and compare product points, lifted points and certificate conditions on all eight sphere regions. Row 24 independently enumerates excluded pairs, checks a negative orientation and requires a nonzero exclusion count. It is a geometric implication witness, not an assertion that removing the optimization fails. Row 25 calls the actual support producer, independently finds held points on image box boundaries and requires a nonzero count and equality through all holding images. An open box excludes square corner (0,0) from all holding images and would cause a missing location; no mutation test was executed. Existing witnesses outside this slice were not rerun.

D5: independently parsed each frozen TSV row, matched identity, binary, test, expected result, exit and one RUN/OK/PASSED entry, and rehashed each raw and normalized log. Normalization maps CRLF to LF and replaces only elapsed fields on GoogleTest OK and elapsed-total lines. Independently rebuilt templates 24–25 from TB224 row 15 with suite/test names substituted; both have 346 lines and equal the frozen predicted hashes. Compared all 25 stored predictions to independently constructed bytes after normalization. Counts: 25/25 PASS, 6/23 inherited raw equal, 17/23 N1/N2 equal, 2/2 new templates equal, 8/8 exact receipt lines unchanged. Total 208.91 s, max row 22 19.20 s, new rows 16.01/17.63 s. Timings are information only. No frozen STOP triggered. No full gate run or accepted-green loss.

### D6 carried charge projection

Recomputed `U=6000+T+pairs` and `area+boxTests+boxedLocation+lift+U` from the eight byte-equal receipt lines. Certificate charge is separate. This confirms prior D6 branch b; it is a model on the sphere, not installed admission or a general bound.

| Region | Support upper charge | Certificate charge | Pairs |
|---:|---:|---:|---:|
| 0 | 63395116 | 37624063 | 204088 |
| 1 | 25522371 | 16762437 | 210400 |
| 2 | 464295 | 179941 | 5544 |
| 3 | 48820928 | 30002631 | 197776 |
| 4 | 241538 | 180980 | 5544 |
| 5 | 74092127 | 41990703 | 204088 |
| 6 | 60792749 | 37348699 | 204088 |
| 7 | 26461307 | 16684950 | 208296 |

Both maxima are below 2^27 = 134217728 (8× margin to separate default limits 2^30). Keep the limit/8 sphere pin and an independent typed over-limit refusal, checked arithmetic and replay decision. The D2 correction in the support definition remains binding: sums/differences can require up to `2(|u|+|v|)+1` limbs; the earlier `|u|+|v|+1` bound is false. The charge bound holds for the stated nonzero-operand conditions; zero case remains separate.

### SL1 — exact-number storage undercount (new, non-stable)

`include/directional/geometry/QuadAssemblyResourceAdmission.h:30–36` defines exactNumbers as exact rationals held at once. `src/geometry/RegionQuadSupport.cpp:207–239` retains one area, nine corner weights, and four box bounds per triangle in `mapped`. `src/geometry/QuadAssemblyResourceAdmission.cpp:121–127` still computes `3Q+10T` (Q = disc vertex count; T = image triangle count), instead of `3Q+14T`. Both local support preallocation admission and the aggregate demand call this helper (support source :170 and resource source :186). The helper therefore undercounts four per triangle; region 0 (Q=1052,T=194) charges 5096 where the same accounting convention requires 5872, a difference of 776. This is a storage contract defect, not a geometric failure. The existing `QuadAssemblyResourceAdmission.RefusesOverBudgetAggregatesAndStages` test obtains its budget from the same helper; its one-short check cannot distinguish the wrong formula from the correct one. No failing runtime test was observed or run by Review; classify non-stable, not a new stable recurrence. No independent test in the frozen slice checks this count.

Owner: next support bit-cost DEFN slice 2. Freeze correction of shared checked count and its comment; verify an independent exact-number count, budget equal to correct demand succeeds, one exact number short refuses at support, aggregate admission uses corrected demand, checked overflow refuses before allocation. Keep other counts, geometry, limits and acceptance tests. No code/test changes in this Review. This finding qualifies the slice verdict: accept D2–D5, do not claim resource-admission correctness or promote the candidate/full gate. A later charge-definition must distinguish new intended admission refusal from unintended geometry/refusal changes. No arbitrary new limit or fixture exception.

### Standing obligations

BG1 and AR-C size-blind support and certificate charge remain open (slice 2); AT-4 O(Q*T) box comparisons and D5b production region/free-vertex/pair sizes and operand size to dispatch-caller; replay omission risk to independent limit/8 pin and explicit keep/retire decision. D2 inequality correction retained. AR1 prospective row1134 complete diagnostic log; no TB221 rerun. All 18 additions remain prospective (6 map census + 2 map + 8 support census + 2 box witnesses). Membership 1215 now, 1233 at next full registration before any new rows. HH2 checked aggregate arithmetic remains open. No new evidence on D7 chain-level QuadsIntersect witness, D11 vertex-star/general inputs, TR5 caller, R5d lineage, A8 cross-region, OO4/RR3, DR3 hard features/isolation, AC2/SA3/UU1/HH2 aggregate/timing, UU3, YY4/YY5, O52/O53/HH1, GG3, Vase, O50, O41/switch, B1/B2/J6. All owners and constraints in TB-REV-224 and the tracker remain in force; no prior obligation retired except slice 1. Owner route B/QR5, bounded-precision map positions, Certified-vs-D1/AF4 and navigation/policy wording pending. Four production quality failures remain; production `accepted=false`. Last strict TB220 1127/1127, TB221 prospective only, CP2 491/491, stable 67/17/50, debt1/deferred81; historical TB213 RED, TB209 STOP, CE4 RED unchanged. No CP3/497/D0/H4/V5 promotion.

## Recommendation

Next only `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` slice 2. Use the exact next-turn contract in TODO and the handoff. Freeze checked support/certificate charge and SL1, independent sphere margin and typed refusal, replay disposition, diff/manifest and STOPs. A failed projection or unresolved bound requires STOP, not higher limits or weaker tests. No successor started.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB224 slice prefix `115f0b8d9a5e94342955447b30aa032ceaf0643ff9fc63e18975a5036f1166c7`; TB220 strict full gate `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` byte prefix of TB221; no new full selector. |
| Decisive claims independently re-derived | 25 rows/logs, two templates, eight receipts, D6 arithmetic, source postimages, D2–D4 and SL1 static inspection. |
| Non-vacuity checked | Closed-boundary witness reaches producer and checks points; outside-pair witness tests implication only; SL1 one-short existing oracle shares undercount. |
| Prior obligations discharged/carried | Slice 1 D2–D5 discharged within scope; prior review standing obligations carried above. |
| Stable accounting | 67/17/50, debt1/deferred81; TB220 strict 1127/1127, CP2 491/491, membership 1215. No stable loss. |
| New candidates/obligations recorded | SL1 in tracker and successor; no observed stable regression. |
| ORIENTATION currency line | TB-REV-225 2026-12-05. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 slice accepted; §7 SL1 and current successor; §4 no witness-state change beyond reviewed additions; §8 SL1 is one new non-stable finding, not yet a recurring pattern. |
| CHANGELOG | Appended new review entry (newest first), corrected old candidate digest in execution report. |
| ROADMAP | Updated current status; no checkpoint change. |
| Selector manifest | n/a, no full-gate registration or selector edit. |
| LESSONS | Existing independent-oracle and checked-resource rules apply; no new general lesson required. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB-265 build record folded into volume D3, full text, digest and exact preimage indexed; live links repaired. Retain TB224 receipts/review, current CB266, TB225, frozen definitions and manifests. |
| Successor frozen | Exactly one support bit-cost DEFN slice 2; handoff/TODO agree; no execution. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/build changes. |
| review_check.py boundary | Local snapshot has no historical Git objects; check's history-specific clauses cannot pass locally. Independent connector comparison confirms rewrite baseline `8b7299b43764a6ba3444e5bc774a2f1b65e99731` ancestor; original durable headings re-read (4 handoff, 1 orientation, 0 tracker) and preserved. Local protected paths and selectors unchanged; command exit 1 only for four missing-history checks. |
| STATUS lifecycle maintained | Entry direct-written IN_PROGRESS; final direct beacon is separate, after verified apply and cleanup. |
| Pushed to origin, branch in sync | Patch workflow validates exact base, paths, diff and pushes; final connector read confirms head. Local snapshot is not a remote tracking checkout; cannot assert `git status -sb` against origin. |

Procedure disclosures: initial document/policy reads preceded the verified snapshot and cleanup manifest was not installed before the snapshot trigger. Complete initial checklist and cumulative tool ledger cannot be attested. Local Git safe-directory error was corrected before preparing the patch. No code or runtime boundary relaxation. No project policy modified.

Documentation drift audit: exit 0, no errors; two size warnings (handoff and ORIENTATION), three protected-document-change warnings for handoff, ORIENTATION and ROADMAP (review policy mandates these edits, user authorized repository documentation mutation). No protected heading removed.

## Adversarial review continuation (2026-12-05 UTC)

Accepted: D2–D5, the 25-row slice, the D6 projection (support at most 74.1M, certificate at most 42.0M, both under 2^27) and SL1. SL1 is also a miss in the CB-266 review, which accepted the box members without checking `region_quad_support_resources` (`QuadAssemblyResourceAdmission.cpp:121–127`). The successor below replaces the earlier NEXT_TURN in this record.

- **AU-1 (monolithic successor).** The earlier NEXT_TURN bundled four independent changes into one DEFN: SL1 storage, the support size-aware charge, the certificate charge (a separate function with its own budget), and the replay decision. They are split into three slices, each with its own DEFN, CB, TB and REV:
  - **2a, box storage:** SL1;
  - **2b, support charge:** area, location, box tests and lift, plus the limit/8 sphere pin and the replay decision;
  - **2c, certificate charge:** `certify_region_quad_lift`.
- **AU-2 (fix SL1 at the root).** The four box bounds are copies of map coordinates. Two fixes are valid. The DEFN must compare them and pick one:
  - count them (10T → 14T), or
  - make the box hold no new exact numbers, for example by referring to existing positions, so the count is already right.
  Either way: supports, unit charges and refusal reasons stay unchanged; the witness uses an independent exact-number count, with an exact budget that succeeds and a budget one short that refuses; aggregate admission is covered.
- **AU-3 (sequencing).** Slice 2a goes first, because 2b's storage witnesses depend on the corrected count.
- **Carried, unchanged.** Everything in the TB-REV-225 standing obligations; D6 branch (b); AT-4; D5b; the replay-omission risk; membership 1215 (→1233 at the next full gate); owner items.

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-SUPPORT-BOX-STORAGE
Owner: definition author; runtime-free; documents only.
Authority: TB-REV-225 record (SL1; adversarial AU-1..AU-3).
Do: freeze slice 2a only: correct support exact-number storage for the image boxes (count 10T->14T, or boxes holding no new exact numbers; compare and choose). Supports, unit charges and refusal reasons unchanged. Witnesses: independent exact-number count, exact budget passes, one short refuses (local and aggregate). One exact diff, slice TSV, manifest, predicted logs, >=10x cap margin.
STOP: any support, charge or refusal change beyond the declared storage count; DESIGN/policy edit.
Do not: size-aware charges, certificate, RegionSquareMap, limits, callers.
Then: CB-267 -> TB-EXEC-226 slice -> TB-REV-226 -> DEFN slice 2b (support charge, limit/8 pin, replay decision) -> CB/TB/REV -> DEFN slice 2c (certificate charge) -> CB/TB/REV -> TODO.md Turn sequence (QUAD-LINEAGE ... O41/switch).
```
