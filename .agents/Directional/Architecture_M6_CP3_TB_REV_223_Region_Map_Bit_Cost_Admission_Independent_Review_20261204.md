# M6-CP3-TB-REV-223 — independent map bit-cost admission review (2026-12-04 UTC)

## Situation

**Accept D6–D8 on the frozen slice only.** All 15 selected processes pass and all complete predicted logs match. No STOP. This is not a full-gate, checkpoint or production acceptance. TB220 remains the last strict accepted gate (1127/1127). TB221 (1134 assertions) remains prospective comparator only; its row 1134 silence prediction remains false. Membership 1215 = 1134 gated + 81 deferred. Next full registration 1223; no selector mutation. CP2 491/491, stable 67 events / 17 categories / 50 recurrences, debt1/deferred81; production `accepted=false`.

## Background

Authority: [execution](Architecture_M6_CP3_TB223_Region_Map_Bit_Cost_Admission_Slice_Execution_Report_20261204.md), [definition](Architecture_M6_CP3_DEFN_P13_Region_Map_Bit_Cost_Admission_20261204.md), [manifest](gates/Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Exact_Manifest.md), [prior review](Architecture_M6_CP3_TB_REV_222_Region_Map_Scaling_Census_Independent_Review_20261204.md). Repository `akashskypatel/Directional`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`, draft PR #8. Entry head e68830b02cb8e5b95354338c5a1b711d01d17863; snapshot 703c08aee9460ca84ae6d2d1cef4db32d1e712b6, run 47398045321, job 145268920270, artifact 15873408034, ZIP 78fb85de0cf4a2f78788882258c850b1ff54e66727ea4fa2edb0c7e37cfd2009; all 6192 snapshot files verified. No local product binary execution.

| Immutable authority | ID | SHA-256 of ZIP | Verified inventory |
|---|---:|---|---:|
| CB-264 candidate | 15869922273 | a232805910c7426828164c080ca5e12c2faac958e270ec9ef0866174d7e46a54 | 28/28 |
| TB223 result | 15872548102 | 28a1f3358317c7faa35e9c178c52c706b8846c6ef18ed050a56a0ef6992ff488 | 39/39 |
| TB222 result | 15855043626 | 0874e97921b1d641a8246a5cf409a31d57d29927c1fb18ae8e479b3730e47a63 | 35/35 |
| TB221 full result | 15834833236 | 3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca | 2276/2276 |
| TB223 harness log | 15872072847 | 62a7881bc36bc8a4092a466e723efb41a3eb67dd95cb7242bc50d12eb7a28ecb | wrapper agrees |
| TB223 wrapper log | 15871903206 | 64434be3ad3a6ee7ed04363301ee1760736f4d0862e5d809e3559236183c0a96 | success |

Candidate source d9121a9f5dcdc8867827c7f007b9e2b6616f965f, source archive SHA 6757258aa2b59eae0267b7e5fca5c24004d028df779663ee314a86abf8023552; clean source records; six archived executable modes 755; GMP/GMPXX linkage; compile-only metadata. Independently hashed all three CB-264 postimages in candidate source and current snapshot; each equals manifest. Execution event a57ecc1710267a22d204a81b5e3dbf530e548df9, run 47394592363, job 145257001154, executor 7c7d4a5f31b4bf822c581ac0f2baf1c591b3940a; harness SHA 933eb6bcd54bdd67165c5585a29fa59a59d15a24727f479948d2cbc3cd9cf835 independently verified. Isolated mailbox on `workflow-mailbox` confirms event, source, success and result/log ZIP hashes. Wrapper exit 0, preflight/postflight PASS, no rebuild, repair, relink or benchmark; 15 planned, 15 executed, 15 PASS, none unexecuted.

## Assessment

### Independent comparisons and STOP adjudication

Read all raw logs and re-derived the complete predicted byte streams using a separate line-wise normalization script. N1 removes elapsed digits only from the three GoogleTest timing fields; N2 maps CRLF to LF. Each result row has one matching RUN and PASS, exit 0, matching identity/binary and raw hash. All 15 normalized hashes match the frozen manifest; rows 1–5 are raw byte equal. Rows 6–7 equal TB222 after N1/N2. Rows 8–13 differ from TB222 only by the declared charge and elapsed fields; six complete receipts exact. Row 14 equals TB222 row 8 with the receipt removed and test name replaced (12 lines); row 15 equals TB221 row 1042 with test name replaced (346 lines including 334 unchanged fixture diagnostics). No STOP for RED, abnormal, timeout, log, receipt or refusal discrepancy. Resource times are informational (row 14 1.35 s; row 15 9.07 s), not gates.

| Census order / side | Old charge | New exact admitted charge | Free vertices | Total solution bits |
|---|---:|---:|---:|---:|
| row 4 | 398 | 59690 | 9 | 12079 |
| row 6 | 2883 | 1674978 | 25 | 93943 |
| row 9 | 23112 | 46418764 | 64 | 613538 |
| hash 4 | 434 | 64031 | 9 | 12079 |
| hash 6 | 3416 | 2073330 | 25 | 93943 |
| hash 9 | 27429 | 90948797 | 64 | 613538 |

D6: PASS. `map_sphere_regions` loops over the triangulations and passes the specified work limit to the real map. The new test asserts eight results, each a built map, and exact equality to the default-limit maps. The eight pinned sphere regions each fit 134217728 units (2^27). This proves the specified margin on this fixture, not a general bound on intermediate size; the empirical 1.97 ratio remains a model premise. D7: PASS. The source tests actually run the map at W and W−1, assert a certified map, expected free count and typed `WorkLimitExceeded` at W−1. Thus the printed work is a pinned exact admission boundary, not an independent instrumented counter. The six bit receipts match in every other field; max numerator 339/943/2401, max denominator 340/944/2402, min denominator 334/935/2392. Deleting the size-aware spends would fail the W−1 assertions. Row 14 separately checks side 14 row order (169 free vertices) at default 2^30 and asserts typed refusal, not a generic failure. The hash-order side 12 refusal (121 free vertices) and modeled total charges 1782037562/1533013560 remain predictions, not executed witnesses. D8: PASS on the registered comparisons; no extrapolation to all full-gate rows.

Static audit: exact candidate `RegionSquareMap.cpp` lines 17–77, 112–127, 380–442 charges before quotient, product, difference in elimination, back substitution and orientation certificate. Splitting exact `a-f*b` preserves the admitted result. Header limit unchanged at 2^30. Input-derived operations and boundary checks retain the limits in D3; no claim that all wall time is bounded by the measured conversion factor. `operation_charge` multiplies two `size_t` limb-derived factors without an explicit overflow check: no demonstrated overflow under the pinned limit or fixture; carry general checked arithmetic (HH2) before unbounded/general caller acceptance. No threshold, precision, or source numbering invariance change. RegionQuadSupport still charges solve-grown operands by operation count (AR-C); size-aware charge belongs to that producer, not a global relaxation. No new stable event.

### Standing obligations

AR1 prospective full row 1134 comparison satisfied in the slice; TB221 historical silence failure preserved. AR2 narrow slice complete; AR3/BG1 map size-aware admission accepted only on pinned scope; downstream support owner and general checked arithmetic remain open; AR4/TR5 and AR5 real production region sizes carried to dispatch-caller definition; AR6 turn split held. D7/C1 pinned; chain-level QuadsIntersect reaching witness and D11 vertex-star/general input open. P1/P2/P3 TB218, D5 TB220, CH1/CH2 pinned; CH4/CH5 property agreement only; QR5 owner packet, QR6 bounded validity; AF1/AF2 and AF3/BG2–BG5 pinned/slice 1; AF4 owner; AF5/R5(a–e) caller and R5d lineage; BG6 emitted-double limit; A8 cross-region; OO4/RR3 general validity/quality; DR3 hard feature/isolation; AC2/SA3/UU1/HH2 aggregate budgets and 27-row timing; UU3 frozen replay; YY4 first authorized harness change; YY5 after 65D; D11 general risk (268/2200 model degradation), O52 strips; O53/HH1, GG3, Vase, O50, O41/switch carried. B1 held, B2 unmeasured, J6 unexercised. Owner route B, Certified-vs-D1/AF4 and navigation/policy wording pending. Four production quality failures remain. Historical TB213 RED, TB209 STOP, CE4 RED unchanged. CP2 491/491; TB220 1127/1127 last strict accepted gate; TB221 prospective comparator only; stable 67/17/50, debt1/deferred81. No CP3/497/D0/H4/V5 or production promotion.

AR-A: final-coordinate growth does not distinguish exact solvers (prior ruling retained); AR-B map slice addressed, general HH2 remains; AR-C support charge next; AR-D owner DESIGN amendment pending; AR-E numbering-dependent charge permitted, production size still unknown; AR-F exact arithmetic preserves admitted positions; AR-G stale current priority corrected. D5b: dispatch definition must census actual production sizes against the modeled refusal boundary, with owner precision/limit decision if exceeded. Next full gate must register 6 census + 2 new rows, preserve prospective row 1134 full log, and retain TB220 strict prefix. No new selector or validation weakening. All historic STOP/RED records retained.

## Recommendation

Freeze only the successor definition turn, without starting its work.

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION
Owner: definition author; runtime-free; no product change.
Authority: Architecture_M6_CP3_TB_REV_223_Region_Map_Bit_Cost_Admission_Independent_Review_20261204.md; CB-264 definition D1–D5b; TB-REV-222 AR-C; DESIGN §10.2.
Do: freeze a bounded size-aware RegionQuadSupport charge with exact positions and existing certificates unchanged; identify every size-growing exact operation, prove checked admission, predict typed refusal and non-vacuous reaching witnesses, freeze exact diff/log comparisons and a separate CB/TB/REV sequence. Preserve the eight map rows for the next full gate.
STOP: unsupported bound or unchecked charge, changed positions/support/certificate semantics, unpinned refusal or comparison, or weakened validation/budget. No caller, TR5, production size or tier change.
Then: its CB/TB/REV -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner, in parallel: route B; bounded-precision map positions.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB220 full TSV 06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f = first 1127 rows + header of TB221 TSV 080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296. TB222 13-row TSV 54a050789aed4d1dea71a81ac3ce1342ce42fc63812408d92e2dfec36fe7d365 = prefix of TB223 TSV 9463082e7bd0563e9b69d9ea1342221d0b1446e0d6fbf5d27539658bba2b1b87. |
| Decisive claims independently re-derived | 15 complete log hashes, six receipt fields, 1215-member partition, all three candidate postimages, exact definition/diff/manifest/harness digests. |
| Non-vacuity checked | Eight maps and six W/W−1 boundaries plus default refusal; source assertions inspected. |
| Prior obligations discharged/carried | Standing obligations above. |
| Stable accounting | 67/17/50, debt1/deferred81, strict TB220 result 15811638805, CP2 491/491. |
| New candidates/obligations recorded | General checked charge arithmetic carried under HH2; no observed new stable event. |
| ORIENTATION currency line | TB-REV-223, 2026-12-04. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 updated; §4 no witness state change outside new slice; §8 no established new recurring pattern. |
| CHANGELOG | Added independent review entry; historical execution evidence retained. |
| ROADMAP | Current slice summary updated; no checkpoint move. |
| Selector manifest | No gate registration or acceptance change; untouched. |
| LESSONS | Existing comparison and evidence rules; no new general lesson. |
| Consolidation under CLEAN_UP_POLICY | CB-263 superseded compile record folded verbatim into D3 and indexed; comparator runtime and frozen definition/manifest/diff retained. |
| Successor frozen | M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION; falsifiers/STOP above; no successor work. |
| Turn boundary held | Runtime-free review; no product/test/fixture/build/selector mutation. |
| review_check.py boundary | Local reconstructed snapshot check: code and selector checks pass; historical rewrite baseline unavailable in snapshot, so full history-dependent check cannot pass. Current preimage durable headings checked separately; none lost. Document drift audit: 0 errors; protected-document warnings apply to required policy-authorized living record updates. |
| STATUS lifecycle maintained | Entry beacon committed for TB-REV-223; final beacon only after durable documentation push and cleanup; no successor execution. |
| Pushed to origin, branch in sync | Remote apply and verification required at closeout; local snapshot has no origin history. |

Procedural gaps: early handoff/orientation reads before snapshot selection; timer initialized after initial instruction retrieval; cleanup manifest recorded at cleanup rather than at marker creation; exact tool ledger incomplete. No evidence relaxation. Historical snapshot does not carry Git history; full rewrite-baseline audit and retired-file history inventory cannot be independently established locally.

## Adversarial review continuation (2026-12-04 UTC)

Accepted: the 15-row slice and D6–D8 on their frozen scope. The committed blobs of RegionSquareMap.h/.cpp and the tests file equal the frozen CB-264 post-blobs. The successor below replaces the earlier NEXT_TURN in this record.

- **AS-1 (the successor as framed would refuse the sphere; model only).** Location (`RegionQuadSupport.cpp:233–283`) tests every quad vertex against every triangle with three exact orientations on map positions. For regions 0/5/6 that is 1,052 × 194 ≈ 2.0×10^5 pairs (TB220 disc vertices; TB221 triangle receipts). TB221 map solutions reach 790 denominator bits (≈26 limbs per coordinate; map DEFN D6). At those sizes the map's size-aware unit charges about 1.3×10^4 per pair, or about 2.7×10^9 per region, which is above 2^30, before the disc operand's size is counted. A direct size-aware support charge at the unchanged limit would therefore refuse the sphere. The earlier NEXT_TURN required no sphere margin and gave no rule for the limit value. Disc-position operand sizes are unmeasured.
- **AS-2 (scope).** Map-derived operand growth continues into the barycentric lift (lines 252–258) and `certify_region_quad_lift` (`evaluate_exact_source_point`), each charged one unit. Assembly comparisons are linear in operand size. The successor censuses all of these.
- **AS-3 (correction to the HH2 carry).** `operation_charge` cannot overflow under the default limit. A result has at most |u|+|v|+1 ≤ (1+|u|)(1+|v|) limbs, so an operand's limb count is bounded by its input limbs plus the work already charged (< 2^30), and the product stays below 2^62. Overflow would need a caller limit of at least 2^31 and operands of at least 2^31 limbs (16 GiB). It is not a reachable defect. Checked arithmetic is still required for the support charge, whose operands come from a separate budget.
- **Realignment.** First derive the sphere's support charge from executed facts. If any region falls below an 8× margin, a semantics-preserving reduction of location work comes first as its own slice. The size-aware charge follows as slice 2, frozen after slice 1's review. Raising the limit is the owner's decision.
- **Carried, unchanged.** All standing obligations above, D5b, membership 1215 (→1223 at the next full gate), TB220 1127/1127 as the last strict gate, stable 67/17/50, debt1/deferred81, CP2 491/491, production `accepted=false`. Owner items: route B, bounded-precision map positions, Certified-vs-D1/AF4, navigation/policy wording.

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION
Owner: definition author; runtime-free; documents only.
Authority: TB-REV-223 record (adversarial AS-1..AS-3, Realignment); map bit-cost DEFN D1-D6/D5b; DESIGN §10.2.
Do: census every exact operation in RegionQuadSupport.cpp on map- or disc-derived operands (sizes from executed TB220/TB221 receipts); derive each sphere region's size-aware charge at the unchanged kRegionQuadSupportWorkLimit. If all keep >=8x margin, freeze the charge as one exact diff (checked arithmetic, supports unchanged, sphere pin at limit/8, refusal witness, declared re-pins). Otherwise freeze only slice 1, a semantics-preserving location-work reduction, and define the charge as slice 2. Slice TSV, manifest, predicted logs, >=10x cap margin.
STOP: operand size not in executed logs (test-only receipt census instead); no reduction reaches 8x (owner: limit); any support, position, certificate or refusal-reason change; DESIGN/policy edit.
Do not: touch RegionSquareMap, the map limit, separation, assembly, optimizer, validators, thresholds, A8, TR5 or callers.
Then: its CB -> TB-EXEC slice -> TB-REV (-> slice 2 CB/TB/REV if split) -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner, in parallel: route B; bounded-precision map positions.
```
