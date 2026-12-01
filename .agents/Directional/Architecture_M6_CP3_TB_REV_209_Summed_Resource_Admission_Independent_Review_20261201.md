# TB-REV-209 — Independent summed resource admission review (2026-12-01 UTC)

## Situation

The 1098 tests passed, but the frozen gate did not pass. Retain TB209's literal STOP — candidate evidence mismatch. The evidence confirms the output prediction was false; it also shows a test-authority gap. No gate credit, no new stable event and no promotion. Next is the bounded definition in this record, only after this review closes.

## Background

- PR #8 draft/open. Entry source `db8c512bc408613eaaf89aee854fc41e584dde0e`; exact snapshot source `e571e4dbc27c005749483ea83121a9c8dcd2e6d2`, run 46670756565, job 142725163124, artifact 15499903092; ZIP `2a665cbd8fd0783a229428cc588fec2f4150775371d6a81ce046c982cd2a4120`, 6078/6078 manifest entries verified.
- CB248 package 15490553524, source `45c2b77d1a11a916c6b29f6d8729efd5154ff329`; CB249 package 15492822742, source `550f4b533fed55f6440ab89c538f627e14d115f6`. Both 28/28 package manifest checks, zero build exit, empty final source status and runtimeExecution=false. All seven frozen postimage hashes and blob prefixes (three plus four), both exact diff hashes and the six final touched files match the packaged source/snapshot as applicable. Emitters `src/authority/FieldTransportAtlas.cpp` and `src/geometry/SurfaceCellTracing.cpp` are byte-identical across both packages and the snapshot.
- TB209 run 46662329497, job 142695270222, result 15501335286, event `7ff4dd9ff76b6b6cc8d2340591feace6b3cd079c`. Executor and semantic source CB249; harness SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Authority: [execution report](Architecture_M6_CP3_TB209_Summed_Resource_Admission_Execution_Report_20261201.md), [frozen manifest](gates/Architecture_M6_CP3_CB248_CB249_TB209_Summed_Resource_Admission_Exact_Manifest.md), [definition](Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_20261201.md).

## Assessment — independent byte checks

| Result artifact | ZIP SHA-256 | Manifest | Rows | Membership |
|---|---|---:|---:|---:|
| 15501335286 | `314e9816c119ac7ba24dfc3e110818a2fb0d19ed0ccb31e6b274f793183aabb6` | 2204/2204 | 1098 PASS | 1179 |
| 15462494323 (TB208) | `ac814d5e1b29acccf71afb298bc2610614aa518275f2b649a0781d60a215ce5c` | 2194/2194 | 1093 PASS | 1174 |
| 15471809702 (TB208R) | `b043d6bf39f723e34a51f4f59873a849b530b0ed1bca6ed8f8ee8e2f45c0541f` | 2194/2194 | 1093 PASS | 1174 |

Independent Python byte checks verified exact file inventories, all ledger identities, unique binary/test pairs, one RUN and one OK/PASSED per row, exact raw hashes and resource commands, exit zero, exact gated/deferred membership, and false mutation flags. No project binaries were executed in this review. Gate SHA-256 `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`; 1093-row byte prefix `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`; deferred `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`. Membership 1098+81=1179. Candidate ledger `4078ee961271dcfb3ebd7ff80802513f174d1c08b7bacd3d23e425d12d9194a7`; membership `9015e1720843dca0eb29436ec9216e1f4a549f397534e40f66145522ef4eaf47`.

| Comparison | Exact | N1-only | N2-only | Unequal |
|---|---:|---:|---:|---:|
| TB209 / TB208 | 766 | 327 | 0 | 0 |
| TB209 / TB208R | 784 | 309 | 0 | 0 |
| TB208 / TB208R | 760 | 333 | 0 | 0 |

N1 removes only GoogleTest elapsed-time fields; N2 maps CRLF to LF. No N3 tolerance, record sorting or removal. Inherited non-log-hash ledger fields equal. All ten receipts (rows 1045/1050/1056/1067/1072/1083–1087) byte-identical across all three artifacts; record counts respectively 8/8/1/1/1/10/2/20/3/10. Zero region_support_projection records. No new CE4 discrepancy; historical CE4 remains RED.

### False silence prediction (not a product regression)

Each new raw log contains the same 334 ordered non-GoogleTest records: 244 FieldTransportAtlas.partition, 30 slideProposal, 30 committedSlide, 12 slideCoincidence, 12 slideContactArrival, 6 entryCoincidence. Exact SHA-256 of the ordered diagnostic lines joined by LF without a final LF: `45fde38184c29e6bab32a098f53ce89d71b9fe6a7ce09ab4fb034adfc5e0ce7a`. The exact sequence is present in 70 inherited rows in EACH reference and the candidate, including rows 644, 858, 1045, 1050, 1083 and 1087. This extraction is forensic classification, not permitted normalization. Preserve whole raw logs.

| Row | Raw bytes | Raw SHA-256 |
|---|---:|---|
| 1094 | 42948 | `715e98d952bc0202e5de7bae50a2a533c74bba402d8b977871cb0f848d0539b8` |
| 1095 | 42876 | `53eda18539a96215e404087cb2148b90a00442ae2c7f347ee3da80e4e1cd1973` |
| 1096 | 42885 | `6a2816ff532f4359bb35b0fcb8f16974d9239a9490038a7c2b7e179962091ac2` |
| 1097 | 42853 | `d43fc1632e77a05616284b462af40d8dc0f56871813092c97da932486b7d0304` |
| 1098 | 42865 | `c1f2950a5938c46146f7664ece54c3516d226b1a47e3f7d3ba75f2888c0743d2` |

The five tests use the shared prescribed-sphere fixture through `sphere_region_inputs`/`sphere_fill_fragments` in SurfaceCellTracingDisplayTests.cpp. The unchanged atlas and trace producers emit these records; they are not new diagnostics from either CB. The exact manifest's silence prediction is contradicted. Correct the prospective contract, not the old outcome. LESSONS.md: trace shared fixture accessors before freezing affected rows; preserve the literal verdict when a prediction is false (line 405 in the review snapshot).

### Test authority and non-vacuity

- Row 1094: positive in-order admissions check independently summed stage demands and scratch, including stages/counts; not a vacuous success.
- Row 1095 (test lines 5747–5787): checks typed reasons and stages, and resource totals after fragment and triangulation budget refusals. The aggregate budget refusal checks only count=2, not the resource total. Both out-of-order refusals lack post-refusal total and count checks. A mutation that changes the admitted resources on aggregate refusal but preserves the reason and count can pass this test. SR1 requires unchanged admitted total; the original falsifier requires detection. Static current product code at QuadAssemblyResourceAdmission.cpp:425–437 returns before state assignment in both refusal branches. This is a test-authority defect, not evidence of a current product failure.
- Row 1096: positive disc vertex count and exact two-rational-per-vertex difference with remaining resource counters equal. Flag sensitivity is meaningful on this sphere.
- Row 1097: checks domains, triangulations, maps, supports, seams, complex, mesh topology and coordinate bits, and admitted sum. No separately asserted schedule, side or disc equality; accept only the enumerated SR2 equality scope as measured, not universal equality of every intermediate product. Definition must reconcile the manifest's broader wording before further acceptance.
- Row 1098: three short budgets and typed stage/refusal plus exact `completed` prefix. This detects wrong refusals and stages recorded as complete before refusal. It does not observe an allocation that occurs before its completion record. The current source order in RegionQuadMeshChain.cpp:84/88, 97/101, 116/120 places admission before the corresponding dependent producer call. Keep this static proof separate from runtime evidence. No allocation-wide or production-budget claim; preflight scratch allocations, schedules, corner sides, seams and mesh conversion remain open.

### Standing obligations

No accepted-green loss: 67 events / 17 categories / 50 recurrences; witness debt 1; 81 deferred. CP2 accepted 491/491; TB207 last strict predecessor 1091/1091, TB208 prospective reference 1093/1093. UU3 remains closed only on its frozen 1092/1093 + replay scope; YY1 pinned measured replay; YY4 per-stream capture at next authorized harness edit, YY5 library diagnostics after 65D. HH2/AC2/SA3/UU1 remain open for production sum including preflight/scratch/seam/mesh bounds. WW2 quadratic demand unchanged. OO3 pinned sphere topology only; OO4/RR3 still open (two quad hits, six pair hits, one opposed normal, regions 1 and 7). O53/HH1, GG3, O50, O41/switch, Vase and B1 remain carried; O51 pinned, O52 quality, B2 unmeasured, J6 not exercised. TB199-KK2, PP1/RR2/RR1, NN3a/NN4a, SS1 retain their pinned prior dispositions. Owner Certified-vs-D1 decision remains pending. No dispatch/veto/phi/validator/budget/tier changes and no CP3/497/D0/H4/V5 promotion.

## Recommendation — successor

Exactly one next turn: `M6-CP3-DEFN-P13-SUMMED-ADMISSION-WITNESS-CORRECTION`. Runtime-free definition only. Do not start it until final review closeout. Freeze the smallest exact test-only correction for later compile-only CB: row 1095 shall compare the entire admitted resource value and stage count with the exact expected pre-refusal state on every tested refusal, including both out-of-order cases and aggregate short budget. Preserve all existing assertions and identities. Any changed resource field/count, wrong stage/reason or admitted out-of-order request must fail. Review row 1097's product scope against SR2 and retain all existing exact comparisons; if the manifest promises a product not compared, freeze a direct comparison rather than weaken the requirement. Clarify row 1098: preserve typed refusal and complete-prefix assertions; distinguish static source order from measured allocation. Do not invent allocation instrumentation or alter product code for this witness correction. HH2 remains a later prerequisite.

Freeze a prospective gate on the corrected package with the same 1098 identities, same deferred 81, unchanged harness, zero fragment records, identical ten receipts, all 1093 inherited logs equal against both TB208 references under N1/N2 only, no N3. For each of 1094–1098 require the same full ordered log as TB209 under N1/N2 only, including the exact 334-record sequence and no extra output. If stronger assertions change GoogleTest success framing, define the exact expected change before CB, not after execution. STOP on any mismatch, nonzero exit, authority/hash mismatch or product/harness drift. No replay-only waiver: that would leave the refusal witness gap intact. No automatic rerun of an unchanged deterministic mismatch. Freeze exact diff/paths, compile-only CB and full artifact-only TB then independent review; no implementation in this review or in the definition. Dispatch-option-off-caller remains conditional on acceptance of the corrected gate. No owner decision is assumed.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 1093-row prefix c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470; full 2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c. |
| Decisive claims independently re-derived | Artifact inventories, full ledgers, comparisons, receipts, diagnostic sequence, source postimages, tests, and source order above. |
| Non-vacuity checked | Five witnesses assessed individually above; row 1095 gap retained; row 1098 proof scope limited. |
| Prior obligations discharged/carried | Standing obligations section; no new discharge. |
| Stable accounting | 67/17/50, debt1/deferred81; CP2 491/491; TB207 last strict accepted gate; TB208 prospective reference. |
| New candidates/obligations recorded | Non-stable prediction and test-authority defects in tracker; no accepted-green loss. |
| ORIENTATION currency line | Updated for TB-REV-209, 2026-12-01 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3/§7 updated; §4 n/a no fixture/witness promotion; §8 updated in reference file. |
| CHANGELOG | Review entry added. |
| ROADMAP | Checked; no milestone/checkpoint change, no edit required. |
| Selector manifest | Candidate registration appended; no accepted selector changed. |
| LESSONS | Existing lesson cited; no new lesson. |
| Consolidation under CLEAN_UP_POLICY | No currently authoritative input removed; both comparator references, exact diffs and execution report remain live. Broader consolidation not performed. |
| Successor frozen | One definition, above; falsifiers and exclusions stated. |
| Turn boundary held | Runtime-free; documentation-only change set. |
| review_check.py boundary | Local scratch check: history-dependent rewrite-baseline verification unavailable in archive-only snapshot; exact preimage diff and independent durable-heading comparison supplement but do not replace it. |
| STATUS lifecycle maintained | Entry beacon committed for REV-209; final beacon separately after application and cleanup. |
| Pushed to origin, branch in sync | Pending verified Drive application and final branch authority check; no local git remote in snapshot. |
