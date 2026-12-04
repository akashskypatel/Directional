# M6-CP3-TB-REV-224 — independent region support charge census review (2026-12-04 UTC)

## Situation

**Accept D5 and D7 on the frozen 23-row slice only.** No STOP. All 23 tests pass; 15 inherited logs match and eight new templates and receipts match. D6 is a decision for the next definition turn, not this review. The product support charge is still undefined. TB220 1127/1127 remains the last strict accepted gate; TB221 1134 assertions remains prospective only because its frozen row 1134 silence prediction is false. Membership 1215 = 1134 gated + 81 deferred; next full registration 1231. CP2 491/491, stable 67 events / 17 categories / 50 recurrences, debt1/deferred81. Production `accepted=false`; no promotion.

## Background

Authority: [execution](Architecture_M6_CP3_TB224_Region_Support_Charge_Census_Slice_Execution_Report_20261204.md), [definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Bit_Cost_Admission_20261204.md), [manifest](gates/Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Exact_Manifest.md), [prior review](Architecture_M6_CP3_TB_REV_223_Region_Map_Bit_Cost_Admission_Independent_Review_20261204.md). Repository `akashskypatel/Directional`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`, PR #8 draft, open and unmerged. Entry read showed TB-EXEC-224 COMPLETE with this Review as successor. Entry beacon commit `389dbe679866fa63e7a467662a3ede65644dcdfa`; snapshot `4ba123ff38d10f91a791c093109a32d1577f6346`, run `47435585705`, job `145399876999`, artifact `15893887120`, ZIP `b3e10a9d43fc9916cf460d825b37c01bad2a37bc3ba54dbf29d386525664242b`, source archive `d279ed36077056657b7172df520c17f7c7b271959fd15ee501920216e1b0d6b7`; 6199/6199 hashes verified. Candidate source `775cb10c32955815449282e84a1fc28ece5d90ac` is the merge base of the snapshot; 21 commits ahead, zero behind, 11 paths differ, all documents or control/harness files. No product, test, fixture, selector, build or benchmark drift.

| Immutable authority | ID | SHA-256 of ZIP | Checks |
|---|---:|---|---:|
| CB-265 candidate | 15891611730 | cdd225a46d18d0b5f711ff50cb1725c2f415b21e2d6fd4279589afcd999c4ef6 | 28/28 |
| TB224 result | 15892879673 | ff90057317ced3e8e89aa9bc3852e7ce614f0567907fc12b14d1bff4a2d77aab | 57/57 |
| TB223 comparator | 15872548102 | 28a1f3358317c7faa35e9c178c52c706b8846c6ef18ed050a56a0ef6992ff488 | 39/39 |
| TB221 full comparator | 15834833236 | 3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca | 2276/2276 |
| TB224 harness log | 15894405713 | 859eab0fbee8a54ce369a63b741b07aa1c68a0f86aee7b3bfa3122d51a48b0a7 | digest |
| TB224 wrapper log | 15893961244 | edc3954127e09264c0583c055ae29e61ed4a1b907505faf296e222650b1ca017 | digest |

Build run `47428641679`, job `145375901422`; manifest `c1ff4cd2a6751f697f22bce78da012591ae3e6876d7164b011f3c1e5b093dcd4`; source archive `f4da74a8de04665493fbc7ec511ba73d69f0d0115851d753d6dbc2a541f43354`. Six archived executable modes 755, two static libraries, GNU Multiple Precision (GMP/GMPXX) link, clean source, `runtimeExecution=false`. Exact test-only CB265 diff SHA `19a536de244cbd20f2dcf7b106994dcfde7685c33ada589bb483917b038874dc`; candidate and snapshot test blob `a021aed5fe5ae087515cbd857c5063c87e4609d5`, SHA `dda21bc1fcfae1e4f433716e0c697df05600dfa9bd7b81b43060b068e5d4126e`. Reversed the frozen diff in a temporary copy, verified pre-blob `2f2c46f5ba54acf072b63ce8b85bd7b353ebca4a` and SHA `a9ea0f0a89c24eb567e4e258a8c0cdc51c3df532809f8e39f9a3c0829739cfc3`, reapplied and compared exact bytes. No binary ran.

Execution event `44ad027cd418583ab64f70b41e8882d7a0d0b3f2`, run `47432362580`, job `145389012237`, executor `91f6727dd3066fbe0231bca9c9797a32b0202c6c`; harness `eb3f2758d52b4b599ac9f61714a36708a626c27b10844d2dc8301604eb838181`. Isolated mailbox records source/event, result and log digests, and success. Wrapper exit 0. Preflight/postflight PASS; 23 planned/executed/PASS, no unexecuted, configure, compile, relink, repair or benchmark.

## Assessment

### D7: independent byte and receipt checks

Recomputed six frozen file SHA-256 values from snapshot. Definition `e9fbb72f7281ecc3d436fd71a17deac86f3033542fdb639e50d6a3c60bd39f1f`, exact manifest `72ec199e68bc295afa8754123d45125626e8195ce8cc9225d80fc5dc41fec843`; slice TSV `115f0b8d9a5e94342955447b30aa032ceaf0643ff9fc63e18975a5036f1166c7` has exact TB223 TSV prefix `9463082e7bd0563e9b69d9ea1342221d0b1446e0d6fbf5d27539658bba2b1b87`. Separate local Python script re-derived raw and normalized hashes, matching row/test/binary/identity, one RUN and OK and PASS per selected test, process exit 0 and filter in each resource log. Rows 1–5, 8, 11 raw exact; remaining eight inherited logs match only N1/N2 (GoogleTest timing fields and CRLF). Rows 16–23 each have 347 lines, one receipt at zero-based index 340; after its removal, every byte matches the independently derived TB223 row 15 template with only suite/test name substitution and N1/N2. Every hash matches frozen manifest. No sorting or discarded diagnostics.

Independently read TB221 row 1050 shared-image edge/vertex counts 131,131,64,130,64,131,130,131. All eight D7 receipt relations hold: Q, T, pair products, disc limbs, map limb bounds, area/location/box/lift/certificate bounds; lift pairs >= Q + shared count, lift <= boxed <= total pairs, boxed location <= location, total equals phase sum. Extracted receipt files equal corresponding raw line. Resource records match ledger: summed wall 212.80 s; max census 18.37 s (row 22), no census >60 s. Inherited row 7 61.98 s is not a census cost-model miss. No RED, abnormal, timeout, log-shape or relation STOP. Times are information, not general resource proof.

| Region | Q | T | Pairs | Boxed | Lift | Map limbs | Disc limbs | Source limbs | Area | Location | Lift work | Cert | Total | Box tests | Boxed location |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 1052 | 194 | 204088 | 4101 | 1190 | 24 | 2 | 28 | 696154 | 1508303511 | 7477173 | 37624063 | 1554100901 | 16904785 | 38106722 |
| 1 | 1052 | 200 | 210400 | 5666 | 1210 | 14 | 2 | 18 | 195081 | 434359081 | 3105196 | 16762437 | 454421795 | 9243650 | 12761844 |
| 2 | 66 | 84 | 5544 | 541 | 148 | 6 | 2 | 4 | 17133 | 2483181 | 53794 | 179941 | 2734049 | 173351 | 208389 |
| 3 | 1052 | 188 | 197776 | 3999 | 1192 | 20 | 2 | 24 | 480528 | 1042024109 | 6040499 | 30002631 | 1078547767 | 15070100 | 27025837 |
| 4 | 66 | 84 | 5544 | 352 | 134 | 2 | 2 | 4 | 6120 | 1032389 | 46652 | 180980 | 1266141 | 114115 | 63023 |
| 5 | 1052 | 194 | 204088 | 4828 | 1193 | 26 | 2 | 30 | 771545 | 1651943849 | 8504146 | 41990703 | 1703210243 | 17589418 | 47016736 |
| 6 | 1052 | 194 | 204088 | 3583 | 1193 | 24 | 2 | 28 | 704660 | 1539917681 | 7256545 | 37348699 | 1585227585 | 16212005 | 36409257 |
| 7 | 1052 | 198 | 208296 | 5766 | 1209 | 14 | 2 | 18 | 195723 | 438151594 | 3120451 | 16684950 | 458152718 | 9298429 | 13632210 |

### D5: source arithmetic and non-vacuity

Reviewed `tests/SurfaceCellTracingDisplayTests.cpp:7430–7770`, `src/geometry/RegionQuadSupport.cpp:38–120,207–270,321–372`, `src/geometry/AssembledQuadMeshGeometry.cpp:18–67`, `include/directional/authority/ExactSourcePath.h:44–107`, `FieldTransportAtlas.h:509–619`, `ENumberGMP.h:105–161`. `ChargedArithmetic` uses limb counts and the registered sum/product work unit, plus reductions on already reduced numerators and denominators. Area = 7 operations per triangle plus reduced edge 1−t; location = 3 × 7 operations per pair, even when excluded by box; lift = 3 quotients, 2 reductions each, 9 products and 9 sums reduced, and three reduced canonical-coordinate sums. The product certificate uses exact source evaluation (reduced weights per axis, product and sum; edge 1−t), nearest-double differences and ordered comparisons, face-row normal and its three sums, then 20 corner operations. Replay follows these D1 operations. Box construction uses 8 ordered comparisons per triangle and each closed-box test short-circuits in the specified order; all lifts must be boxed. Equality, sign, constant comparisons and non-map/disc unit steps are excluded by the frozen definition, not proved free. Conversions, allocation and internal GMP time are not measured by this work-unit model.

Non-vacuous evidence: each test locates support through the real producer and asserts the support count; every lifted point must equal the product's point and every repeated location must agree; a false point or box exclusion of an actual lift fails. Each evaluated corner must bit-match the actual evaluator, all replayed certificate signs must be positive, and the product certificate must accept. These checks reach all eight regions, with positive lift counts and nonzero costs. Deleting a charge call without altering the value can still pass the replay; no mutation or general proof of charge completeness is claimed. The D1 source review finds no missing operation within its declared charge scope; a future producer must include checked arithmetic and the independent sphere limit/8 pin. The product currently retains unit-count work limits. The census does not itself install or prove bit-cost admission. No general production size inference, D6 arithmetic decision or limit amendment is made here.

### Standing obligations

TB-REV-223 standing obligations are carried with their recorded owners: AR1 prospective row1134 log retained, AR2 narrow slice complete, AR3/BG1 map pinned and support census now measured but product charge open (DEFN re-entry), AR4/TR5 and AR5/D5b production region sizes to dispatch caller, AR6 turn split held. D2 result-size correction to map D5b/AS-3 remains binding; conclusions stand. AR-A solver growth non-discriminating, AR-B general HH2 checked arithmetic, AR-C charge open, AR-D owner DESIGN/precision decision, AR-E numbering and production sizes, AR-F exact result, AR-G priority updated. D7/C1 pinned; chain-level QuadsIntersect reaching witness and D11 vertex-star/general input open. P1/P2/P3 TB218, D5 TB220, CH1/CH2 pinned; CH4/CH5 property agreement only; QR5 owner packet, QR6 bounded validity; AF1/AF2 and AF3/BG2–BG5 pinned/slice 1, AF4 owner; AF5/R5(a–e) caller and R5d lineage; BG6 emitted-double limit; A8 cross-region; OO4/RR3 general validity/quality; DR3 hard feature/isolation; AC2/SA3/UU1/HH2 aggregate budgets and 27-row timing; UU3 frozen replay; YY4 first authorized harness change; YY5 after 65D; D11 general risk (268/2200 model degradation), O52 strips; O53/HH1, GG3, Vase, O50, O41/switch carried in prior sequence. B1 held, B2 unmeasured, J6 unexercised. Owner route B, bounded-precision map positions, Certified-vs-D1/AF4 and navigation/policy wording pending. Four production quality failures remain. Historical TB213 RED, TB209 STOP, CE4 RED unchanged. Replay retire/keep decision to re-entry DEFN; preserve all sixteen additions for next full gate (6 census + 2 map + 8 support). No stable regression: no accepted-green loss and no new product mutation.

## Recommendation

Freeze only the next definition turn. Do not select branch (a), (b) or STOP in this Review.

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION
Owner: definition author; runtime-free; documents only; re-entry on reviewed receipts.
Authority: Architecture_M6_CP3_TB_REV_224_Region_Support_Charge_Census_Independent_Review_20261204.md; Architecture_M6_CP3_DEFN_P13_Region_Support_Bit_Cost_Admission_20261204.md D1–D8; gates/Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Exact_Manifest.md; immutable TB224 result 15892879673.
Do: apply D6 exactly to the eight reviewed receipts, with separate support and certificate budgets at unchanged 2^30 and 8x margin; account for remaining U_r steps. Freeze only the authorized next exact diff and its falsifiers, checked arithmetic, unchanged support/positions/certificate/refusal reasons, limit/8 sphere pin, typed refusal witness, log/TSV manifest and independent CB/TB/REV split; if branch (b), freeze location reduction alone in slice 1 with the specified box comparison order, then charge in slice 2 after review. Decide whether to retire or retain the eight replay tests. Carry D5b production region sizes and the known replay omission risk; do not infer a general bound from the sphere.
STOP: D6 STOP or any unsupported operand/cost bound, unchecked admission, changed semantic result or certificate, weakened validator/limit or DESIGN/policy change without owner approval. If D6 STOP, present the frozen owner options; do not guess or increase limit.
Do not: build, execute tests, apply product changes, promote CP3/497/D0/H4/V5 or start a successor.
Then: its CB/TB/REV (-> slice 2 CB/TB/REV if split) -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner, in parallel: route B; bounded-precision map positions.
```

Procedural limitations: initial repository handoff/orientation reads preceded the verified snapshot; timer initialized after initial instruction retrieval; cleanup manifest recorded at cleanup, not marker creation; full start checklist and cumulative tool-call ledger cannot be attested. Source archives have no Git history; local exact snapshot/diff/selector and protected-heading checks plus connector commit comparison support scope, but the historical rewrite-baseline and ledger script checks cannot be claimed PASS. No acceptance criteria relaxed.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB220 strict TSV `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` equals TB221 full prefix; prospective full TSV `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`; frozen slice prefix byte-equal as above. No new selector. |
| Decisive claims independently re-derived | All raw logs, frozen templates, D7 bounds and sum, shared counts from TB221, file hashes and resource records. |
| Non-vacuity checked | D5 reaching support/equality/positive sign assertions; charge omission gap explicitly carried. |
| Prior obligations discharged/carried | Standing obligations above; D6 remains successor work. |
| Stable accounting | 67/17/50, debt1/deferred81; CP2 491/491; TB220 package 15811638805 1127/1127 strict; TB221 prospective; no promotion. |
| New candidates/obligations recorded | No new regression; BG1/AR-C support checked admission and replay limit carried with falsifiers in tracker. |
| ORIENTATION currency line | TB-REV-224, 2026-12-04. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 updated; §4 unchanged (no product witness change); §7 superseded priority replaced; §8 no new defect pattern. |
| CHANGELOG | Entry added; historical entry preserved. |
| ROADMAP | Updated current review, no checkpoint move. |
| Selector manifest | n/a, no selector added or accepted. |
| LESSONS | Existing lessons 160, 170, 171 apply; no new pattern. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB264 compile record folded with full text into `M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md`; live references repaired. Current CB265 and TB224 authority retained. History-dependent retired-file inventory unverified. |
| Successor frozen | `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION`, D6 and STOPs above. |
| Turn boundary held | Runtime-free, no product/test/fixture/selector/benchmark/build mutation. |
| review_check.py boundary | Local verified snapshot byte-level check; historical rewrite baseline absent, not a full PASS. |
| STATUS lifecycle maintained | Entry IN_PROGRESS beacon, Started 2026-12-04T22:09:34Z, blank Resumed; final beacon after confirmed durable push and cleanup only. |
| Pushed to origin, branch in sync | Verify dispatcher result and compare exact remote head; snapshot has no original history, cannot attest local `git status -sb` against origin. |

## Adversarial review continuation (2026-12-04 UTC)

Accepted: the 23-row slice, the eight receipts, and the D5/D7 checks. The successor below replaces the earlier NEXT_TURN in this record.

- **AT-1 (D6 is mechanical and is decided here).** The earlier successor left D6 open, but D6 is arithmetic on reviewed receipts. Margin to 2^30, with U_r = 6,000 + T + pairs:
  - **Branch (a)** (area + location + lift + U_r) gives 0.7×, 2.5×, 418×, 1.0×, 979×, 0.6×, 0.7×, 2.4× for regions 0–7. Regions 0, 3, 5 and 6 fail, and 0, 5 and 6 would be refused outright, as TB-REV-223 AS-1 predicted.
  - **Branch (b)** (area + boxTests + boxedLocation + lift + U_r) gives 16.9×, 42.1×, 2313×, 22.0×, 4445×, 14.5×, 17.7×, 40.6×, a minimum of 14.5× (region 5).
  - The certificate gives at least 25.6×.
  - **D6 selects branch (b).** Slice 1 is the closed-box location filter. Slice 2 is the size-aware charge.
- **AT-2 (narrowing).** The earlier successor bundled the D6 decision, slice 1, slice 2's design and the replay-test decision into one DEFN. Slice 1 now gets its own DEFN. The size-aware charge (support and certificate) and the retire-or-keep decision on the replay tests move to the slice-2 DEFN, after slice 1 is reviewed.
- **AT-3 (slice 1 contract).** The filter skips only pairs whose point lies outside the triangle image's closed box. Such a point has a negative barycentric, so the current code already discards those pairs. Supports, certificates and refusal reasons therefore stay identical, and the census measured that every lift pair is boxed. Only unit work counts change, which needs declared re-pins.
- **AT-4 (carried scale risk).** Location stays O(Q·T) box tests. On the sphere that is ≤2.1×10^5 per region; at the map's admission boundary (n≈169) it is larger. The DISPATCH-COMPONENT-CALLER census (D5b) must include support pair counts at production sizes.
- **Carried, unchanged.** The replay-omission risk (backstop: the slice-2 sphere pin at limit/8), D5b, the D2 inequality correction, membership 1215 (→1231 at the next full gate), TB220 as the last strict gate, stable 67/17/50, debt1/deferred81, CP2 491/491, production `accepted=false`. Owner items: route B, bounded-precision map positions, Certified-vs-D1/AF4, navigation/policy wording.

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-SUPPORT-LOCATION-WORK
Owner: definition author; runtime-free; documents only.
Authority: TB-REV-224 record (adversarial AT-1..AT-4: D6 = branch b); support DEFN D1-D8; TB224 result 15892879673.
Do: freeze slice 1 only: the closed-box location filter in locate_region_quad_vertices (census comparison order) under today's unit charge; supports, certificates and refusal reasons identical; declared unit re-pins; witnesses: sphere supports unchanged, shared-edge/vertex point still located, a box-excluded pair today's code also discards. One exact product+test diff, slice TSV, manifest, predicted logs, >=10x cap margin.
STOP: any support/certificate/refusal-reason change; filter drops a pair the current code keeps; DESIGN/policy edit.
Do not: add size-aware charges; touch certify_region_quad_lift, RegionSquareMap, limits, callers, A8, TR5; retire replay tests.
Then: CB-266 -> TB-EXEC-225-SUPPORT-LOCATION-SLICE -> TB-REV-225 -> DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION slice 2 (size-aware support+certificate charge, limit/8 sphere pin, replay-test decision) -> remaining chain: TODO.md Turn sequence (QUAD-LINEAGE ... O41/switch).
```
