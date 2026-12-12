# TB-REV-208R — immutable replay independent review (2026-12-01 UTC)

## Situation

Accept the immutable replay under the frozen YY1–YY3 rules. All 1093 tests passed in each execution. All 1093 merged raw logs match under N1 (GoogleTest elapsed-time suffix) and N2 (CRLF to LF) only. The original CE4 comparison against TB207 remains RED; grant no retrospective credit. Adopt TB208 as the prospective merged-log reference. Close UU3 on the frozen produced-output witness and replay scope, not on every internal stage, fixture or thread schedule.

## Background

Authority: [component equality definition](Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md), [TB208 independent review](Architecture_M6_CP3_TB_REV_208_Component_Output_Equality_Independent_Review_20261201.md), [adversarial review YY1–YY5](Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md), [immutable replay execution](Architecture_M6_CP3_TB208R_Immutable_Replay_Execution_Report_20261201.md). Review runtime-free. No build, execution of project binaries or change to code, test, selector, gate, harness or workflow. Review snapshot 4f8b1e51b8fed34a21570366111d82ae53e118be; snapshot run 46628842463, job 142577887915, artifact 15478636358, ZIP SHA-256 `af6f18eec9baf28ee785de7562fc971f04f6a617db634819848293c2c69bc6b5`; 6064/6064 snapshot checks. GitHub comparison from candidate to snapshot: ahead 48, behind 0, no product/test/fixture/build/selector/harness/workflow changes. PR #8 open, draft, unmerged.

## Assessment

### Independent identity and execution evidence

| Artifact | ID | ZIP SHA-256 | Manifest checks |
|---|---:|---|---:|
| TB208 candidate | 15460192167 | `1d5eb089dc8311c9f53e03a0027997451e9a54fbd24751b8c383c67dd7254234` | 28/28 |
| TB208 original result | 15462494323 | `ac814d5e1b29acccf71afb298bc2610614aa518275f2b649a0781d60a215ce5c` | 2194/2194 |
| TB208R result | 15471809702 | `b043d6bf39f723e34a51f4f59873a849b530b0ed1bca6ed8f8ee8e2f45c0541f` | 2194/2194 |
| TB207 predecessor result | 15443438599 | `1362ef7648d7ea2b41f3979fb6bfc7214f2e40b4d1d351a612707b66e41132c0` | 2190/2190 |

Candidate source `4a7fb228f9dad35fb8664744a540c802a561a9c0`; package manifest `8df838ebfbbc32a7bb5dd493f71c07dcce57f7c431096e1600a730c56f59f1b2`; source archive `ad751759d62036f2f17093913e2cfa0fb7f67c570c7c7680484cf44e8cbc3d82`. Five clean status records, exact GMP/GMPXX linkage, compile-only package. Original run 46595867886; replay run 46617182017, job 142537472752, attempt 1, success. Replay wrapper and harness logs 15472547917 and 15472194848 independently downloaded and hashed to `1f82126f7ff8642a19b47b4f6a1d2b027e2cab8d9dc18c6c3265b83f9ab9e965` and `9e8a4e46034e9b361d88807d4f008aa7922fc37267322b78fbf021f9c231a159`. Wrapper: event `f52b9eedf58fc20022cb500e4569f4f1daf1f870`, executor `c5cffa3857648975bedd6d76746af925cab593a0`, harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, exit 0; compile/relink/configure/benchmark false. All 1093 CASE lines match the replay ledger exactly.

Frozen gate TSV SHA-256 `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`; first 1091 rows byte-identical to `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`. 1093 unique row IDs, identities and binary/test pairs; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 deferred; exact membership 1174. Both ledgers match on all fields except raw hash; every raw hash independently verified, exit 0, one RUN and one PASS, zero skip; command/test/binary identity checked. Both boundary records have postflight true, all abnormal/missing/duplicate/control bad/RED counts zero. All five executables represented. Zero fragment tokens in both candidate runs. Original and replay manifest SHA-256 `ccc6582ff08b6f61332cbc3a990be336d8b7f077d3407a41957f7926d0ff87f4` and `b89da91c3320acab5e3d25ed5bdbff1f04864e4d86cec5becb8237b06d9b3904`.

### Strict comparisons and YY1

Independent Python comparison reads original and replay raw files without changing them. N1 applies only to GoogleTest elapsed-time suffix; N2 maps CRLF to LF. No record removal, sort, N3 or new normalization in the replay. Counts: 760 exact, 333 N1-only, zero N2-only, zero unequal. All four prior CE4 RED rows (645, 669, 686, 1006) are N1-only matches to TB208. Independently recomputed historical TB207 comparison with only 3782 complete `region_support_projection` records removed from TB207: 586 exact, 501 N1-only, four unequal, same four IDs. No gate waiver. The prior review's source-owned record reconstruction is forensic evidence, not a permitted normalization.

Source mechanism: `src/geometry/GlobalTopologyPlan.cpp` emitter 1867–1903 writes to `std::cerr`; CB-245 passes `diagnostics != nullptr` at 2589 in place of literal true. `std::cerr` is tied to `std::cout` and flushes it before writing. `std::clog` does not force the same flush. Driver merges stderr into stdout (137–144). Test witness lines written to stdout move relative to atlas diagnostics; historical rows 645 and 686 split a stdout record mid-line, while rows 669 and 1006 relocate complete stdout records. Identical package replay reproduces those positions; this meets YY1's frozen prediction. Deterministic on the measured replay, not proof of exclusive causation or universal schedule invariance. Optional environment-on causal experiment not executed or required. YY2 historical gate design error retained; YY3's immediate stream-evidence definition is superseded by accepted replay.

### Independent receipt equality

All ten groups extracted from the three archived raw-log sets by source record prefix, in original order, joined by LF without terminal LF, byte compared and hashed.

| Row | Lines | SHA-256 |
|---:|---:|---|
| 1045 | 8 | `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` |
| 1050 | 8 | `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` |
| 1056 | 1 | `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f` |
| 1067 | 1 | `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c` |
| 1072 | 1 | `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad` |
| 1083 | 10 | `9e2da4783993b1fae06c643289f4a5a48c18049be06093897851f1b104572845` |
| 1084 | 2 | `511d151913a9aa14563738aaf6321c8f9a06c5e1a5657e14bc7dc86dab07c592` |
| 1085 | 20 | `db1cc427c6e4d84c43c04103bf8954e2f64447fc5bac18ac196554765e72c5e3` |
| 1086 | 3 | `513c6c1a24e1c4b346718b4dce993cdd4d26f962a12fc4be7ed361c0fd56efcf` |
| 1087 | 10 | `469f9823772c0c8733d5fdcfb2de6297a357de28e9adf9503262dd8a024b288a` |

### CE1–CE3 and UU3 non-vacuity

- Row 1092: default fragment-diagnostic switch cleared/restored; marker captured through stderr buffer; both component plans required; token forbidden. The old unconditional emitter would fail the token assertion. Replay row PASS. No claim that other library diagnostics are silent.
- Row 1093: feature on component 0, final-validation counterfactual, Fail policy and no source-grid recovery. One versus two component workers; both must produce and reach final validation. `first_produced_run_difference` compares product, lineage, oracle and final-validation authority, direct floating fields bitwise; signed-zero and lineage mutations must be detected. Both runs PASS. Row 1091 allows matched rejection, so cannot independently close produced-output equality. Per-component internal stage products and `SourceTopologyRegions` are not exposed in this equality, and nested default equality need not be bitwise. The frozen YY1–YY3 decision explicitly closes UU3 on row 1093, row 1092 and accepted replay; these limits remain.
- Row 1087: six actual-positive, multiplication-overflow-safe slack assertions: 6207/984, 192/192, 14995/3346, 12010/3316, 8858/1336, 12547/2742. Maximum ratio 6.63024, less than 10. Pinned sphere only. No production memory budget proof.
- Stable accounting unchanged: 67 events / 17 categories / 50 recurrences, debt 1, deferred 81. No new accepted-green loss or regression candidate. CP2 491/491; last strict predecessor gate TB207 1091/1091; prospective replay reference TB208 1093/1093. No CP3/497/D0/H4/V5 promotion, quality-tier decision or performance claim. OO4/RR3 (two quad hits, six pair hits, one opposed normal) remain open.

## Recommendation

No successor entered. Owner Certified-vs-D1 decision remains pending; no exact canonical 65D successor ID exists in the live authority. `UNKNOWN — STOP` until the owner decision and exact successor are frozen. Carry AC2/SA3/UU1/HH2 summed admissions before dependent allocations, including scratch; option-off, 27-row timing, and independent evidence before flip. Stop on missing tier decision, unsafe allocation order, missing bound or missing independent evidence. YY4 separate stream capture at first authorized harness change; YY5 library diagnostics definition after 65D. O53/HH1, GG3, Vase, O50 and O41/switch remain later. Do not modify historical CE4 or weaken validators.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact gate c7a93fe1…5470 and TB207 prefix 6424dae4…312b; full hashes above. |
| Decisive claims independently re-derived | All artifact checks, raw hashes, row identity, 1093 CASE lines, both comparisons and ten receipt groups. |
| Non-vacuity checked | Rows 1092/1093 and 1087 scope and negative witnesses above. |
| Prior obligations discharged/carried | UU3/YY1 measured scope closed; YY2 RED retained; YY3 superseded; YY4/YY5, AC2/SA3/UU1/HH2, OO4/RR3, O53/HH1, GG3, Vase and tier carried. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491, last strict gate TB207 1091/1091; prospective TB208 reference 1093/1093. |
| New candidates/obligations recorded | None new; tracker records disposition and falsifiers. |
| ORIENTATION currency line | TB-REV-208R, 2026-12-01 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Updated current reference and priority; witness and recurring pattern dispositions updated in the durable orientation reference. |
| CHANGELOG | Added review entry. |
| ROADMAP | Updated acceptance scope without checkpoint move. |
| Selector manifest | Added prospective reference; no frozen bytes changed. |
| LESSONS | Existing TB131/TB143 prospective normalization rule; no new lesson. |
| Consolidation under CLEAN_UP_POLICY | No eligible current evidence removed: original RED, adversarial rules, replay execution and candidate build provenance remain distinct live authorities. Previously folded CB records remain indexed. |
| Successor frozen | UNKNOWN — STOP; owner tier and exact 65D ID pending; scope/stop conditions above. |
| Turn boundary held | Runtime-free; documentation only. |
| review_check.py boundary | Product/test/fixture/build and selector checks PASS; historical rewrite ancestor/source checks cannot pass in snapshot without Git history. Independent GitHub comparison and static drift audit supplement, not a claimed full checker PASS. |
| STATUS lifecycle maintained | Entry IN_PROGRESS; final direct beacon after verified repository closeout; Started 2026-12-01T10:39:20Z, no Resumed timestamp. |
| Pushed to origin, branch in sync | Connector/Drive apply and final branch verification required before COMPLETE; no local origin checkout. |
