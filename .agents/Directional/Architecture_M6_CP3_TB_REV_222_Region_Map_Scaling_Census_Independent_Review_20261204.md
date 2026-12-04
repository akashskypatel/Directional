# M6-CP3-TB-REV-222 — independent region map scaling census review (2026-12-04 UTC)

## Situation

Accept the 13-row slice on its frozen scope only. D6 selects EXACT-SOLVE. No full gate, production, or checkpoint acceptance follows. This review runs no compiled binary, test, benchmark, or build.

## Background

Authority: [DEFN D4–D7](Architecture_M6_CP3_DEFN_P13_Region_Map_Scaling_Census_20261204.md), [manifest](gates/Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Exact_Manifest.md), [execution](Architecture_M6_CP3_TB222_Region_Map_Scaling_Census_Slice_Execution_Report_20261204.md), [CB-263](Architecture_M6_CP3_CB263_P13_Region_Map_Scaling_Census_Code_Build_Record_20261204.md). Review snapshot `855cf90bda427d3a56fb730c6010decb4bb07918`, artifact `15858423507`, run `47371444222`, job `145175254403`, ZIP `ee959c84fa934d531df1376b840d4d2bf38b55592f56fded515fe8793aac5b60`; 6184/6184 snapshot checks. PR #8 stays draft/open.

| Immutable evidence | SHA-256 of archive | Independently verified |
|---|---|---|
| CB-263 candidate 15854196850 | `73f9225e6060f7e3692156c1cf9f1e7e8f299bec47c08f8f0803bf75335db1c6` | 28/28 manifest entries; source PAX comment `53b30bb01cb940d6c41dbc55f176f34c0c76c536`; five clean status files, eight GMP/GMPXX targets, runtimeExecution=false |
| TB222 result 15855043626 | `0874e97921b1d641a8246a5cf409a31d57d29927c1fb18ae8e479b3730e47a63` | 35/35 manifest entries; ordered identities, 13 PASS/exit 0, raw SHA-256, all six receipts |
| TB221 comparator 15834833236 | `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca` | 2276/2276 manifest entries; all seven inherited full logs and membership |
| Harness log 15856361494 | `bd82090fef341487a3b6109473301dfa9b0c83f4502535521445e986514ebf62` | ZIP hash |
| Wrapper log 15855043635 | `523b7517b5cb99b01c14a97fa530681ee53fc9c097e2cb1d44291e35c0e7cb9a` | ZIP hash; runtime run 47364201435/job 145149846661, exit 0 |

Candidate archive regular files in src/include/tests/benchmarks/cmake/CMakeLists.txt: 443/443 match review snapshot bytes. Test postimage SHA-256 `334f373d0b6a62fcf9d26d2f62326d9bea9fae16b038b6de6e10aedc72b3eae7` equals frozen manifest. Frozen diff SHA-256 `536595594a5993275fbf3c9a7f061831e4940f6fa8e321679ccb03dd8f4f8f74`. Runtime preflight/postflight true, no unexecuted rows; compile/configure/relink/repair/benchmark false.

## Assessment

### Frozen scope and D6 preconditions

- TB220 strict 1127-row TSV SHA-256 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; the TB221 TSV begins with its exact bytes, header included. TB221 1134-row TSV SHA-256 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`. TB222 13-row TSV SHA-256 `54a050789aed4d1dea71a81ac3ce1342ce42fc63812408d92e2dfec36fe7d365`. 1215 membership records: 1134 gated identities and 81 deferred; gated set equals TB221 ordered selector identity set (binary/test). No membership registration in this review.
- Rows 1–7 match TB221 rows 1128–1134, including frozen raw and normalized hashes. Rows 1–5 exact; 6–7 differ only in the GoogleTest elapsed fields allowed by N1; N2 permits CRLF to LF. No N3. Row 7 keeps all 334 existing diagnostics. This confirms the prospective comparison, not retroactive acceptance of TB221's false silence prediction.
- Rows 8–13 each contain exactly 12 GoogleTest lines and one receipt immediately after RUN. Removed only the receipt for the shape check, substituted the new test and suite in the frozen single-test template, applied N1/N2, and compared all remaining bytes. Each extracted receipt and raw log receipt equals the exact manifest D4 line. All rows under 600 s; no STOP. The six assertions at exact W and W−1 distinguish a wrong charge and wrong refusal; exact-map certification and free-count assertions distinguish an invalid image and size. Bit receipts are comparison evidence, not C++ assertions. No mutation run was performed.

### Measured census

| Order | m | n | triangles | exact W | max numerator bits | max denominator bits | min denominator bits | total bits |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| row | 4 | 9 | 32 | 398 | 339 | 340 | 334 | 12079 |
| row | 6 | 25 | 72 | 2883 | 943 | 944 | 935 | 93943 |
| row | 9 | 64 | 162 | 23112 | 2401 | 2402 | 2392 | 613538 |
| hash | 4 | 9 | 32 | 434 | 339 | 340 | 334 | 12079 |
| hash | 6 | 25 | 72 | 3416 | 943 | 944 | 935 | 93943 |
| hash | 9 | 64 | 162 | 27429 | 2401 | 2402 | 2392 | 613538 |

Independent least-squares slope of log(max denominator bits) on log(n) over all three points: β=0.99670400436 for each order. α=log(W64/W25)/log(64/25). q=n_ref/64 from frozen D2 model; G=q^(2β), R=q^(α+2β), projected bits=2402*q^β.

| Order | β | α | q | G | R | Projected bits at n_ref |
|---|---:|---:|---:|---:|---:|---:|
| row | 0.996704 | 2.214366 | 85.5625 | 7109.341 | 135086836.27 | 202529.21 |
| hash | 0.996704 | 2.216079 | 47.265625 | 2177.972 | 11193799.70 | 112098.32 |

Both β values exceed 0.10: **EXACT-SOLVE** under the pre-registered rule. These projections are not observed costs, measured intermediate bit maxima, or evidence of production size. The definition's D2 refusal sizes are modeled, not executed. Static inspection of `RegionSquareMap.cpp` confirms work charged by operation count and input-index elimination order. Equal aggregate output bit counts do not establish identical per-vertex positions or permutation-invariant resource refusal. The exact-solve definition must resolve intermediate-size/resource ownership and account for numbering-dependent charge (D2b); no budget/precision/validator change authorized by this review. No accepted-green loss; BG1 is now supported by measured final-coordinate growth, not a stable new event.

### Standing obligations

AR1 prospective full row 1134 comparison satisfied in the slice; TB221 historical silence failure preserved. AR2 narrow slice complete; AR3/BG1 census complete, exact-solve owner/bounds open; AR4/TR5 and AR5 real production region sizes carried to dispatch-caller definition; AR6 turn split held. D7/C1 pinned; chain-level QuadsIntersect reaching witness and D11 vertex-star/general input open. P1/P2/P3 TB218, D5 TB220, CH1/CH2 pinned; CH4/CH5 property agreement only; QR5 owner packet, QR6 bounded validity; AF1/AF2 and AF3/BG2–BG5 pinned/slice 1; AF4 owner; AF5/R5(a–e) caller and R5d lineage; BG6 emitted-double limit; A8 cross-region; OO4/RR3 general validity/quality; DR3 hard feature/isolation; AC2/SA3/UU1/HH2 aggregate budgets and 27-row timing; UU3 frozen replay; YY4 first authorized harness change; YY5 after 65D; D11 general risk (268/2200 model degradation), O52 strips; O53/HH1, GG3, Vase, O50, O41/switch carried. B1 held, B2 unmeasured, J6 unexercised. Owner route B, Certified-vs-D1/AF4 and navigation/policy wording pending. Four production quality failures remain. Historical TB213 RED, TB209 STOP, CE4 RED unchanged. CP2 491/491; TB220 1127/1127 last strict accepted gate; TB221 prospective comparator only; stable 67/17/50, debt1/deferred81. No CP3/497/D0/H4/V5 or production promotion.

## Recommendation — next turn only after formal closeout

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-MAP-EXACT-SOLVE
Owner: definition author; runtime-free; no product or test change.
Authority: Architecture_M6_CP3_TB_REV_222_Region_Map_Scaling_Census_Independent_Review_20261204.md; Architecture_M6_CP3_DEFN_P13_Region_Map_Scaling_Census_20261204.md D2b/D6; TB222 result 15855043626; TB-REV-214 BG1.
Do: name the owner of exact-arithmetic bit-size cost; define deterministic resource admission and refusal, including intermediate operands and allocation, not only final coordinate bits. Compare exact-solve alternatives and numbering/order-dependent fill and cost; preserve exact certified positions and typed refusal, all existing semantic guarantees and budget boundaries. Freeze a bounded implementation diff and independent positive/negative and permutation witnesses before any CB. Derive falsifiable cost/bit bounds under the measured n=9/25/64 evidence; distinguish measured values from the D6 model. Preserve TB220 strict prefix, TB221 full row 1134 comparison and six census rows for the next full gate (1215 -> 1221 only at registration).
STOP: no defensible bit-cost owner/bound, unsupported projection treated as measured cost, lost exact solution or certificate, changed semantics under source numbering without explicit contract, or any weakening of validation/admission/budget/quality. No TR5, production caller, product edit, test run, or full-gate promotion in this DEFN.
Then: DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner route-B decision pending in parallel; subsequent CB/TB/REV for exact-solve require frozen definition authority.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact TB220/TB221/13-row hashes and prefix above; no selector edit. |
| Decisive claims independently re-derived | Archive checks, candidate source compare, 13 ordered rows, seven inherited logs, six receipt/shape checks, membership and D6 calculation. |
| Non-vacuity checked | Exact W and W−1 typed failure plus certified map/free count; independent receipt/shape check. No mutation run. |
| Prior obligations discharged/carried | Enumerated in Standing obligations. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491, TB220 1127/1127 strict, TB221 prospective, membership 1215. |
| New candidates/obligations recorded | BG1 measured scaling and D2b charge order retained; no new stable event. |
| ORIENTATION currency line | TB-REV-222 2026-12-04. |
| ORIENTATION §3 / §4 / §7 / §8 | §3/§7 updated; §4 no production witness change; §8 no new defect pattern. |
| CHANGELOG | Entry prepared. |
| ROADMAP | Currency only, no checkpoint move. |
| Selector manifest | n/a: no selector added or accepted; next full gate registration remains pending. |
| LESSONS | Existing RA-271 comparison discipline and AR1 fixture-accessor lesson; no new general lesson. |
| Consolidation under CLEAN_UP_POLICY | Replace stale live next-turn blocks; retain the frozen census definition, CB-263 build, TB222 slice, and TB221 comparator and its adjudication as current evidence. No evidence file deleted. |
| Successor frozen | `M6-CP3-DEFN-P13-REGION-MAP-EXACT-SOLVE`; bounds and STOP conditions above. |
| Turn boundary held | Runtime-free, documents only. |
| review_check.py boundary | 44 checks PASS; four historical rewrite checks FAIL because the verified source snapshot has no original Git history. All protected headings in the exact snapshot preimages retained; predecessor TB-REV-221 independently verified historical ancestry and headings. Drift audit: zero errors, three protected-change warnings (mandatory review updates). Historical ancestry is not independently reverified in this review. |
| STATUS lifecycle maintained | Entry beacon committed; final direct beacon after verified apply/cleanup. |
| Pushed to origin, branch in sync | Patch prepared from verified snapshot; remote apply and cleanup verification required before final beacon. Snapshot is not a clone, literal origin sync command unavailable. |
