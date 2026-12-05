# TB-REV-227 — Region support arithmetic charge independent review (2026-12-05 UTC)

## Situation

Accept D1–D8 for the frozen 32-row slice 2b only. No full-gate acceptance, production promotion, change to a selector, or new stable regression. Slice 2c certificate charge remains open.

## Background

- Branch `agent/surface_cell_quad/p5-recover-bridge-healing`; PR #8 open, draft, unmerged. Prior STATUS TB-EXEC-227 COMPLETE authorizes this review. First entry `2026-12-05T18:31:08Z` (no prior review start); entry commit `181350eeb71ffaa239b31c85204986a187e3e233`.
- Snapshot `318fb2955cc02fb0b1a2388a30244bdba0b8930d`, run `47554268844`, job `145780838181`, artifact `15946744364`, ZIP SHA-256 `41521c0c6b7b194e276f7da28cf06573f3b931f32ccd175188cc21e032f2e5f7`; source tar SHA-256 `61c69051642ccbbbf2741907cf19b754851f7983de1fb1c84401ad2baac4b197`; 6221/6221 inventory entries verified. Runtime-free snapshot.
- [CB-268](Architecture_M6_CP3_CB268_P13_Region_Support_Charge_Code_Build_Record_20261205.md), source `0b8d2fe6639bf9dcf82a1a7fb16645f0bc1dbc5c`, candidate `15915406645`, ZIP `3d19edf216807bfecf46ebbacf1b3e7a3371c6436d5213b0b145c5f31e575711`, source archive `8bf07b84b7400fd90682bd54b2c8327f9d9e32025f592bf2be48d2eda894a04f`. 28/28 package checks, eight targets (six executable modes, two libraries), GMP and GMPXX link evidence, compile and preflight exit 0, five empty source-status records; `runtimeExecution=false`. Connector ancestry comparison 27 ahead/0 behind; no product path changed. Independently compared 443 product/build/test source files to the snapshot, all equal. Exact diff `a5d7a41ccb965ec376f38857035829e067f0b317509ce0b4fd16c61831320bae` (+305/-40, three paths); reverse application independently recovers all three pinned preimage SHA-256 values. Postimage hashes and blobs match the exact manifest.
- [Reconciled definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Charge_20261205.md) `726b04ce243268ac27f108957273712aef9919c72c9d6425f5572d1787187865`; [manifest](gates/Architecture_M6_CP3_CB268_TB227_Region_Support_Charge_Exact_Manifest.md) `b714fb0a6f598fad72c1fe8e2f5d7c4b0184beed870d45b5c6c953dca3546d81`; 32-row TSV `90b5c685725a5b45c8803a820baa22fb54ae3bd83806e38dce8542e70053d39e`; first 26 rows byte-identical to TB226 TSV `3b9218543523e02d65b0af3f68ba6d80a3fac075fa1f6360199721730f9afea6`. All unique row IDs and test identities, GUARD/PASS, compiled API test executable. The TB220 1127-row strict TSV `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` is the byte prefix of TB221 1134-row TSV `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`.
- [TB227 execution](Architecture_M6_CP3_TB227_Region_Support_Charge_Slice_Execution_Report_20261205.md): result `15946492790`, ZIP `322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf`, 99/99 checks. Run `47552416393`, runtime job `145775019850` successful; compile and drive_apply skipped. Reference TB226 `15911850124`, ZIP `144fab045885426d5a81e7eb0c6c67b11423c76cbe1d05bbed76073ba54decc6`, 81/81 checks; TB221 `15834833236`, ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`, 2276/2276 checks. Independent result verification used the actual stored logs and case manifests, not only the summary.

## Assessment

| Contract | Decision and independent evidence |
|---|---|
| D1 arithmetic model | PASS on pinned scope. Compared the product operation sequence with replay: charged signed-area products/differences, edge-corner complement and reductions, eight box-order comparisons per triangle, short-circuit pair comparisons, three location determinants and lift quotient/product/sum and canonical rational reductions. The model counts declared semantic arithmetic, not actual CPU instructions, transient allocation or every internal GMP operation. |
| D2 remaining unit steps | PASS. Schedule-side checks and boundary enumeration/index/search steps remain units; per-triangle and per-pair unit charges are replaced by arithmetic charges. The test's independent `support_unit_steps` counts schedule walk sides, unique breakpoints, index and comparison steps. |
| D3 replay equality | PASS. Independently summed the four receipt fields below, matched the hard-coded array, inspected actual assertions and observed row 31 PASS for all eight regions. For each region, S+Σ−1 refuses the last quad vertex; S+Σ refuses in boundary validation. Thus the completed location charge equals Σ on the pinned fixture. Total W=Σ+S+B accepts and equals default support; W−1 refuses with no vertex. |
| D4 checked arithmetic | Static PASS; runtime overflow gap retained. `WorkBudget::spend` checks remaining amount; `ArithmeticWork` checks limb sum, increment and product before charging. No wrap or partial successful spend on a refused charge. Typed failure includes quad vertex in location and none outside it. Reduction charge precedes use of reduced result; auxiliary exact operations for operand sizing are not a bound on CPU cost. The overflow path has no executable witness; do not assert a general bound from the balanced-factor 2^32-limb illustration. |
| D5 witnesses | PASS. Row 27's declared changed location boundary is independently predicted by region 0 Σ, and discriminates last vertex vs boundary at adjacent budgets. Row 28 retains schedule refusal. The other chain budgets are resource or separation budgets; no additional support unit-count re-pin identified in the inspected call sites. Row 31 is non-vacuous at exact and one-short budgets; row 32 independently requests limit/8 for eight regions and compares actual support variants with defaults. |
| D6 support invariance | PASS on sphere and selected uniform-weight witnesses. Rows 29–30 retain logs and assertions; no general Hadamard/operand-size guarantee inferred from these rows. Margin is work-model margin, not time or memory. |
| D7 slice | PASS. Every row contains its expected unique RUN/OK/PASS, no failure/skip, exit 0. Independently compared ordered logs to TB226 1–26 and TB221 1060/1051/1116/1085, using only frozen N1 elapsed-time fields and N2 CRLF normalization. Five raw equal, 25 normalized equal, two template equal. Sum wall time 371.88 s, max 23.95 s (row 31), below 600 s cap. No performance promotion. |
| D8 boundaries | PASS. Exact diff affects only support implementation/header and the declared tests. RegionSquareMap, support limit value, callers, certificate producer, resource admission and replay test code unchanged. No runtime or source mutation during review. |

### Receipt derivation

Σ = area + boxTests + boxedLocation + lift, separate from certificate charge. S and B are schedule and boundary units. Values derived from retained reference receipts; replay logs remained equal in TB227.

| Region | Σ support arithmetic | Certificate replay (not yet charged by product) | Pairs | Boxed-location pairs |
|---:|---:|---:|---:|---:|
| 0 | 63184834 | 37624063 | 204088 | 4101 |
| 1 | 25305771 | 16762437 | 210400 | 5666 |
| 2 | 452667 | 179941 | 5544 | 541 |
| 3 | 48616964 | 30002631 | 197776 | 3999 |
| 4 | 229910 | 180980 | 5544 | 352 |
| 5 | 73881845 | 41990703 | 204088 | 4828 |
| 6 | 60582467 | 37348699 | 204088 | 3583 |
| 7 | 26246813 | 16684950 | 208296 | 5766 |

Largest Σ is 73,881,845. With the prior definition's 6,000 remaining schedule/boundary unit estimate, the bound is 73,887,845 (60,329,883 below 134,217,728; about 14.53 times below default). The 6,000 estimate is inherited, not independently measured here; the all-eight row 32 actual budget witness establishes the 8× margin without that estimate. The exact total S+Σ+B is checked in row 31 but S and B are not separately printed in the receipt. Certificate counts are replay only. No extrapolation to production sizes.

### Template correction and STOPs

The original preflight stopped at 0/32, with two incorrect predicted hashes. This is an authoring defect in unpromoted authority, not a product failure or accepted-green loss. Independently constructed both normalized 346-line templates from actual TB226 row 15, replacing the full identity then the suite name. Derived SHA-256 row 31 `745f34a4abcce00ba9362d094ce53a71698c0f11f6f6b11abe9b2ad5fda93324`; row 32 `a38b89c1b3c448c9e5e98683f81b4fed8acd4ed4034ec5ac386a1b58319baa18`. These agree with the corrected frozen predictions and observed logs, not the invalid original pins. No relaxation of normalizer, test, selection or product; correction occurred before execution. All frozen STOPs absent: 31/32 green; 1–30 verdicts/logs equal; budget refusal type and site assertions pass. Do not rerun TB221 or retrospectively accept its row 1134 silence prediction.

### Standing obligations

AV-1 discharged on pinned scope by receipt equality and actual location/total budget witnesses; keep replay tests as independent oracles. AV-2 discharged for slice 2b's declared row 27 re-pin and inspected remaining pins; do not infer broader coverage. AV-3 carried: four production quality failures, route B and dispatch caller; slice 2c is the last authorized resource slice before QUAD-LINEAGE. BG1/AR-C support charge accepted on pinned scope, certificate charge remains; SL1 remains discharged, D2 limb inequality retained, HH2 aggregate checks and overflow witness gap open. AT-4 O(Q*T), D5b production free-vertex/region/pair sizes and operand sizes remain with caller definition; owner bounded precision remains open. Carry AR1 prospective full row 1134 diagnostics and 1236 versus 1240 next full registration discrepancy (manifest counts two new tests; previous TODO counted six slice rows). Membership 1215, 81 deferred; no registration this turn. Carry D7 chain QuadsIntersect, general input D11, TR5, R5d, A8, OO4/RR3, DR3, AC2/SA3/UU1/HH2, UU3, YY4/YY5, O52/O53/HH1, GG3, Vase, O50, O41/switch, B1/B2/J6; owner route B/QR5, bounded precision, Certified-vs-D1/AF4 and navigation/policy wording. No new stable event. CP2 491/491; stable 67/17/50, debt1/deferred81; TB220 1127/1127 strict; TB221 prospective only. Production `accepted=false`, chain switch off. No CP3/497/D0/H4/V5 promotion.

## Recommendation

Freeze only `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` re-entry, slice 2c, as bounded in TODO and handoff. Derive complete certificate charge and remaining units, checked typed refusal at exact/one-short budgets, unchanged results and independent margin, exact later diff and narrow manifest before runtime. STOP on missing/replay mismatch, unchecked charge, inadequate margin, changed certificate/support/refusal, inherited log change or need to alter policy, DESIGN, limits or validators. No product change, test, build or successor work during this review.

Procedure gaps: initial handoff/policy reads and timer setup preceded snapshot verification; cleanup manifest not published before snapshot trigger. Synthetic local Git required safe.directory correction. No runtime or product boundary relaxed. Complete start-checklist and cumulative tool ledger cannot be attested.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB226 26-row byte prefix `3b9218543523e02d65b0af3f68ba6d80a3fac075fa1f6360199721730f9afea6`; TB220 strict 1127-row TSV `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` remains byte prefix of TB221. No selector promotion. |
| Decisive claims independently re-derived | All 32 logs, template hashes, eight receipt sums and exact-source/diff/package checks. |
| Non-vacuity checked | Adjacent budget and phase-specific refusal, all-eight equality at limit/8, preserved comparator logs. |
| Prior obligations discharged/carried | AV-1/2 pinned discharge, AV-3 and other obligations as above. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491; TB220 1127/1127 strict; membership 1215. |
| New candidates/obligations recorded | No stable loss; non-stable template authoring error resolved; certificate/overflow and count discrepancy carried in tracker. |
| ORIENTATION currency line | TB-REV-227, 2026-12-05. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 updated slice; §7 replaces stale priority and arithmetic warning; §4 no representative fixture state change; §8 no new defect pattern. |
| CHANGELOG | New review entry. |
| ROADMAP | Slice updated, no checkpoint movement. |
| Selector manifest | n/a: no selector added/accepted and no registration or full-gate promotion. |
| LESSONS | Existing independent-oracle and immutable-prediction rules; no new general lesson. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB267 compile record folded with exact text, name, digest and preimage; current links repaired. Retain immediate comparator reports and normative exact manifests. |
| Successor frozen | One definition re-entry for slice 2c; exact ID and STOPs in TODO/handoff. |
| Turn boundary held | Runtime-free review; no product/test/fixture/build/selector edits. |
| review_check.py boundary | Exit 1 only for four unavailable historical-object checks; all code/selector checks pass. Independent connector comparison confirms rewrite baseline `8b7299b43764a6ba3444e5bc774a2f1b65e99731` ancestor (10302 ahead, 0 behind); all original durable headings retained (4 handoff, 1 orientation, 0 tracker). Drift audit 0 errors/5 warnings: two pre-existing document size warnings and three protected updates required by review policy and authorized by user. |
| STATUS lifecycle maintained | Entry IN_PROGRESS with start 2026-12-05T18:31:08Z, no resume. Final direct beacon only after verified remote closeout. |
| Pushed to origin, branch in sync | Prepared patch requires remote verification before COMPLETE beacon. Snapshot is not a remote-tracking checkout; no local git status claim against origin. |

## Adversarial review continuation (2026-12-05 UTC)

Accepted: D1–D8, slice 2b on the pinned sphere scope, AV-1/AV-2 discharge, and the template correction. The successor below replaces the earlier NEXT_TURN in this record.

- **AW-1 (membership: Review's error, now corrected).** The 1240 projection came from my closeout instruction for slice 2b. It counted rows 27–30 as new, but they are existing gate tests (TB221 rows 1060/1051/1116/1085). Only rows 31 and 32 are new, so the correct next full-gate membership is 1215 + 21 = 1236: 19 prospective additions through slice 2a, plus the two new slice 2b tests. TB-REV-227's 1236 is right. No selector changes.
- **AW-2 (slice 2c must meet AV-1).** The certificate's product charge must equal the eight replay certificate receipts exactly, region for region. Those receipts are already published by TB226 rows 16–23 (region 0: 37,624,063; maximum 41,990,703 < 2^27). The replay tests stay as the oracle. Any expected log built from a template must be independently recomputed from the source log before it is frozen; the TB227 pin error came from skipping that.
- **AW-3 (scope).** Slice 2c touches only `certify_region_quad_lift`, and the certificate keeps its own budget. Combining it with the support budget, or changing the limits, requires the owner.
- **Carried, unchanged.** All TB-REV-227 standing obligations: the overflow-witness gap, HH2, AT-4, D5b, AR1 and the owner items. Slice 2c is the last resource slice before QUAD-LINEAGE.

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-CERTIFICATE-BIT-COST-ADMISSION
Owner: definition author; runtime-free; documents only; slice 2c.
Authority: TB-REV-227 record (adversarial AW-1..AW-3); support charge DEFN; TB227 result 15946492790; TB226 replay certificate receipts rows 16-23.
Do: freeze checked size-aware charge for certify_region_quad_lift only. Product charge must equal each region's replay certificate receipt; exact-budget/one-short typed refusal; limit/8 witness; declared re-pins; certificates unchanged. Recompute every template log from its source before freezing. Exact diff, TSV, manifest, predictions, >=10x cap margin.
STOP: product/replay mismatch; unchecked arithmetic; certificate or refusal change; DESIGN/policy edit.
Do not: support/map, limits, callers, budget merging.
Then: CB-269 -> TB-EXEC-228 -> TB-REV-228 -> DEFN-P13-QUAD-LINEAGE (R5d) -> TODO.md Turn sequence (... O41/switch).
```
