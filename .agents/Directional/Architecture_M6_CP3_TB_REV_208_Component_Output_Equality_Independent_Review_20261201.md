# M6-CP3-TB-REV-208 — independent component output equality review (2026-12-01 UTC)

## Situation

TB208 ran 1093/1093 passing tests. The frozen CE4 inherited-output gate is RED. The four unequal records contain the same recorded values and the same ordered remainder after a source-guided forensic reconstruction. That reconstruction is not an allowed gate normalization. No promotion or new stable regression event. Last accepted gate remains TB-REV-207 (1091/1091); CP2 491/491; stable events/categories/recurrences 67/17/50; produced-witness debt 1; deferred 81. UU3 remains open.

## Background — independently checked authority

[CE1–CE4 definition](Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md), [exact manifest](gates/Architecture_M6_CP3_CB245_CB246_CB247_TB208_Component_Output_Equality_Exact_Manifest.md), [execution](Architecture_M6_CP3_TB208_Component_Output_Equality_Execution_Report_20261201.md), [accepted TB207](Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md).

| Item | Observed evidence |
|---|---|
| Candidate | 15460192167, source `4a7fb228f9dad35fb8664744a540c802a561a9c0`, ZIP SHA-256 `1d5eb089dc8311c9f53e03a0027997451e9a54fbd24751b8c383c67dd7254234`; 28/28 checks, compile-only, GMP/GMPXX links, five empty status files. |
| Candidate runtime result | 15462494323, run 46595867886, job 142464954743, event `434825869a746164be1bf9dfcd23e2b7eeb04fa9`, ZIP `ac814d5e1b29acccf71afb298bc2610614aa518275f2b649a0781d60a215ce5c`; 2194/2194 checks. Runtime succeeded; compile/drive/noop skipped. |
| Baseline | 15443438599, ZIP `1362ef7648d7ea2b41f3979fb6bfc7214f2e40b4d1d351a612707b66e41132c0`; 2190/2190 checks. |
| Harness | Log 15462449353, ZIP `0dc1d848bf250a7e54f087feced162cacb933231e7f879bfe1cc54ce206ae58e`; harness file SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` matches executor record. |
| Review snapshot | source `1f38a48a1aca7694416fd1ef0b0a411ca0471546`, run 46604974167, artifact 15465717065, ZIP `f58605af5dfda15347cc228cfe77523ff582ce50535e13d2bb7bcc7e11ca2598`; 6064/6064 checks; 439 files in src/include/tests/benchmarks/cmake and root CMakeLists.txt byte-identical to packaged candidate. |
| Selector | TB208 `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`; header + first 1091 rows byte-identical to TB207 `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`. 1093 unique row identities and binary/test pairs, 1174 total members including 81 deferred. |

All 1093 ledger rows match the selector and ordered CASE records, raw-log hashes, exact single-test selection, RUN/OK/one PASS, exit zero, no skip, resource command and exit. All 1091 inherited non-log-hash ledger fields match. Boundary: planned/executed/passed 1093, all failure/control counters zero, postflight true; compile/configure/relink/benchmark false. No project binary executed or built in this review.

## Assessment

### CE4 — independently reproduce the RED and localize the difference

Using the complete field sequence in `GlobalTopologyPlan.cpp:1867–1903`, removed 3782 complete `region_support_projection` records from baseline only. No fragment tokens remain in the baseline and none occurs in the candidate. Normalize elapsed time only in GoogleTest result/framing lines (N1); CRLF to LF only (N2). Result: 586 exact, 501 N1, zero N2-only, four unequal. Preserve the RED under the original rule. No multiset or sorting waiver.

Independent forensic check: compare the ordered record groups below and all remaining lines in original order after N1/N2 and the permitted baseline removal. Do not use the reconstruction as a gate comparator. Each record and remainder is byte-identical across sides, not just equal in aggregate length or byte counts. Line numbers below are 1-based after baseline removal.

| Row | Source-owned record reconstruction | Equal record bytes |
|---|---|---:|
| 645 | Baseline line 373; candidate split line 342 at `FieldTransportAtlas.partition`, join the prefix to line 373 without an inserted newline. Preserve the diagnostic suffix at line 342. | 2948 |
| 669 | Four `m4CpScaleS1;` records; baseline 38/149/594/1079; candidate 1076–1079. Compare those four in order, then all other lines in order. | 146 / 1634 / 1358 / 2370 |
| 686 | Both sides: split line 39 at `FieldTransportAtlas.partition`, join its prefix to line 373; preserve diagnostic suffix. | 9267 |
| 1006 | Ten `SlideEntryActivationReach recipe=` records in order; baseline 825/936/1381/1502/2258–2262/2383; candidate 2374–2383. Other records retain their order. | 3401 total |

Root cause of the observed inequality: the driver merges standard error into standard output (`tools/m6_cp3_local_gate_driver.py:137–144`). `FieldAlignedCurveNetworkTests.cpp` writes the named witness records to `std::cout` (actual graph oracle :15335–15365; scale census :17035/:17138; slide receipt :24111); `FieldTransportAtlas.cpp:643` and tracing diagnostics write to `std::clog`. The exact reconstruction is consistent with independently buffered streams being joined at different positions. It establishes equality of the reconstructed recorded values, not an assertion about all unprinted product state, and does not establish the precise scheduling event or buffer flush cause. Classify these four rows as a non-stable evidence-capture defect, not a demonstrated change in product data. No accepted-green loss. The previous ungated fragment write (XX1) is separate and no longer observed. Timing observations are uncontrolled runner evidence, not a product speedup.

### CE1 — default diagnostic gate (XX1)

Source: `GlobalTopologyPlan.cpp:2539/2589`, support values computed before the conditional emission :2225–2245; emitter :1867–1903 formats and writes only. The candidate passes `diagnostics != nullptr`, not literal true. Row 1092 clears/restores the switch, checks its captured marker, asserts two component plans and checks absence of the token (`SurfaceCellsPhase10Tests.cpp:12027`). Earlier row 1084 proves nonempty region counts on the pinned feature pair (1 and 2). The old ungated path would emit records; this is a static counterfactual, not a new executed mutation. The candidate has no token in 1093 raw logs. Accept default-off evidence on this fixture; the test does not establish enabled-mode coverage or eliminate all diagnostic interleaving.

### CE2 — produced serial/parallel witness (XX2)

Row 1093 uses the final-validation counterfactual, hard feature on component 0, Fail policy and source-grid recovery off (`SurfaceCellsPhase10Tests.cpp:12080–12117`). It runs one versus two component workers, not two identical settings. `RemeshPipeline.cpp:17542–17548,17749–17777,19463–19472` routes to sequential versus asynchronous component processing. Both outcomes must be produced and both reach final validation. The comparison checks all direct RemeshProduct matrix fields (floating matrices by bit pattern), provenance, vertex and quad lineage, final validation flags/topology/issues and captured final authority fields. The passing signed-zero and lineage mutations prove sensitivity to those two fields; self-equality and nonempty vertex/lineage assertions also ran. No matched-rejection shortcut remains in row 1093. Row 1091 is unchanged and remains weaker.

Limits: per-component stage products are not exposed by this entry; `SourceTopologyRegions` through `sourceAuthority` is not captured; nested defaulted equality can equate signed zero. The test does not prove all nested fields bitwise, every fixture, every thread schedule or production geometry. These are explicit coverage limits in CE2, not grounds to modify the test retrospectively. Carry full stage/source authority evidence if required for UU3; do not label the test a universal determinism proof.

### CE3 — six capacity slack assertions (XX3)

Row 1087 `SurfaceCellTracingDisplayTests.cpp:4886–4901` uses actual > 0, actual <= max/10, demand <= 10*actual for each of six ratios, in addition to the existing lower bounds. Independently read the two admission records: 6207/984, 192/192, 14995/3346, 12010/3316, 8858/1336, 12547/2742. All six pass (largest 6.63024). The receipt and all eight region records are unchanged. This discharges the missing assertion on the pinned sphere only; not a byte-memory guarantee or a general admission proof.

### Ten receipt groups

Extracted by source record prefix in both raw logs, joined with LF without a terminal LF, compared bytes and re-hashed. All ten hashes match the execution report. Rows/counts: 1045/8, 1050/8, 1056/1, 1067/1, 1072/1, 1083/10, 1084/2, 1085/20, 1086/3, 1087/10. Preserve the sphere quality findings (OO4/RR3: two quad hits, six inter-face pair hits, one opposed normal, regions 1 and 7).

## Recommendation — exactly one next definition after formal review closeout

`M6-CP3-DEFN-P13-STREAM-OUTPUT-EVIDENCE` (runtime-free, tier-neutral). Define prospective evidence capture that separates stdout from stderr at the process boundary, retains both immutable streams and per-stream order, and compares them independently under N1/N2 only, with the exact predeclared baseline fragment-record removal and zero candidate fragment tokens. Do not edit the historical CE4 criterion or change TB208 RED. Freeze the harness-only correction and subsequent immutable-artifact execution plan using both exact packages (TB207 15439687740 and TB208 15460192167), subject to their availability/hash verification. Preserve the exact 1091-row inherited prefix, 1093 candidate rows, 81 deferred, ten exact receipts, one process per row, and all prior boundary checks. State how the old merged baseline and new capture relate; they cannot serve as interchangeable comparators. A new accepted gate requires independent raw evidence, not relabeling TB208. Capture exit code, stream hashes, exact filter, coverage and resource log without losing bytes; do not reorder lines within either stream or ignore unrelated diagnostic text. Falsifiers: changed, missing, duplicated or reordered same-stream bytes must be rejected; missing/merged/misattributed stream, incomplete baseline record removal, any candidate fragment token, or selector/receipt/ledger mismatch is STOP. Freeze independent negative controls before any implementation. If per-stream inequality remains, classify the exact record and stop; no further normalization. If a package is unavailable, stop and define new immutable authority before execution. Retain CE2 coverage limits and decide separately whether more stage equality evidence is needed before closing UU3; do not mix product changes into the capture experiment.

XX1 pinned default-off and XX2 non-vacuous published-product test and XX3 slack assertion evidenced, not gate-accepted. XX4/XX5, SA3/AC2/UU1/HH2 combined admission including preflight scratch and 27-row timing remain with 65D (option-off first; no flip until UU3 disposition). WW2 positive-weight phi and owner Certified-vs-D1 remain open, not decided. OO3 pinned topology accepted; OO4/RR3, O50, O53/HH1, GG3, Vase, O41/switch, B1 held, B2 unmeasured, J6 unexercised, O52 quality and D7 optional independent oracle carry unchanged. O51 and TB199-KK2 pinned dispositions, PP1/RR2/RR1, NN3a/NN4a and SS1 unchanged on prior scopes. No production, V5/CP3/497/D0/H4 promotion. No product/test/selector/fixture/workflow changes in this review. Do not start the next definition in this turn.

## Closeout (prepared; remote commit and formal closure pending)

| Duty | Answer |
|---|---|
| Primary evidence and selector | Independently checked as above. |
| Non-vacuity and normalization | Exact four-row reconstruction, ten receipts, CE1–CE3 static/runtime evidence; CE4 RED retained. |
| Regression and lessons | UU3 evidence-capture cause added; stable counters unchanged. Existing TB131/TB143 prospective normalization lesson applies. |
| ORIENTATION / handoff / TODO / CHANGELOG / tracker / roadmap / selector index / reference | Prepared updates; no selector bytes changed. |
| Consolidation | Current candidate and accepted baseline reports, frozen CE1–CE4 definition and exact manifest are still needed. No deletion of current authority; broader historical consolidation not completed. |
| Boundary and audit | Snapshot-derived Git baseline; exact source history is not present locally, so historical ancestry checks cannot pass here. Do not claim full boundary audit. |
| Successor | Defined above; not begun. |
| Repository write / cleanup / STATUS | Pending patch application, workflow cleanup, full audit and final lifecycle status. |

Review operation note: initial handoff and policy reads preceded the mandatory snapshot-mode decision; corrected by using one verified snapshot for the review. Tool-call ledger is incomplete, not reconstructed. No semantic effect or new gate credit from those operations.
