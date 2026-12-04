# TB-REV-221 — Independent region-pair intersection review (2026-12-04 UTC)

## Situation

Accept the D7 predicate-level reaching negative and C1 chain-wiring witnesses on the frozen scope. All 1134 assertions pass, but do not credit TB221 as a clean literal frozen gate: row 1134's silence prediction is false. TB220 remains the last strict accepted gate; TB221 is a prospective reference. This is not an observed product regression. No rerun. No product, test, fixture, selector, harness, or workflow change. No checkpoint or production promotion.

## Background — exact authority

- Working branch `agent/surface_cell_quad/p5-recover-bridge-healing`. Verified snapshot event/source `02eb4fa2590bf16d15657cfa50bdd3312cec4d10`, run 47337480272, job 145056527119, artifact 15842233443, ZIP `35387171ede29c4d6d88816c22c423d311fe50ff681d12fec966ad6e93a7988d`, source archive `805f1d8fac1cfcdcf169daf6ec213d4c4eee15703f2bbe462cb40633e9ea4f19`, 6175/6175 checks.
- CB-262B source `ec0a453d4d223e4d0aaee49515ecf604ded43325`, run 47308141073, candidate 15827491883, ZIP `555c42bbf8aec22b10045817aa212698f0bc01bb4b22f0b8d2ceb764d661e11a`, 28/28 package checks, source tar `34f4d050169725bafad050e96bec71dd4d558a332cabd85938e59652a25ce0ec`; five empty source-status files, compile-only metadata, GMP/GMPXX linkage. All five frozen postimages match candidate and review snapshot. All 443 files in src, include, tests, benchmarks, cmake and CMakeLists.txt compare equal to the package source; the exact selector, manifest and harness also match.
- TB-EXEC-221 run 47312405763, event `6ef1bc48b066ea4dd1d14134783c1515f9505227`, runtime job 144971070452 success; validators, parse and mailbox success; compile/apply/noop skipped. Independently checked run artifact inventory. [Execution](Architecture_M6_CP3_TB221_Region_Pair_Intersection_Full_Gate_Execution_Report_20261204.md), [definition](Architecture_M6_CP3_DEFN_P13_Region_Pair_Intersection_20261204.md), [exact manifest](gates/Architecture_M6_CP3_CB262_CB262B_TB221_Region_Pair_Intersection_Exact_Manifest.md), SHA-256 `1dc105ecc9b92f810c0133cfc8fc235a432fe5827de502d81e463f2cc0b172f1`.

## Assessment — independent byte and cost checks

| Artifact | SHA-256 | Exact inventory/checks |
|---|---|---:|
| TB221 15834833236 | `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca` | 2276/2276 |
| TB220 15811638805 | `daedccc79c5312c9160c27aa57a194382dd870edfc7b5a61d5988427237cb5e1` | 2262/2262 |
| CB262B 15827491883 | `555c42bbf8aec22b10045817aa212698f0bc01bb4b22f0b8d2ceb764d661e11a` | 28/28 |

Independent offline verifier checked the archives, exact row identities, raw hashes, one RUN and OK/PASSED marker per row, exact selected filters, zero exit, membership, uniqueness, no skipped/failed rows, false mutation flags and immutable postflight. No project binary executed. Full TSV `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`; exact 1127-row prefix `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Membership 1134+81=1215. All inherited non-hash ledger fields equal. D8: 784 exact log matches, 343 N1/N2 matches, no unequal logs; includes edited 1103 and all behavior-risk rows. N1 removes only GoogleTest duration fields, N2 CRLF to LF. No sorting, dropped lines or additional normalization.

D9: summed time 4838.08 s versus 4692.81 s (+3.0956%), under 5162.09 s; max row 1119 232.88 s. All inherited rows within max(30 s, twice comparator); all new rows within 600 s. New rows 1128–1132 0.00 s at recorded precision, 1133 46.35 s and 1134 83.69 s. No missing verdict/exit 124. Host differences are uncontrolled: no causal performance attribution.

### Row 1133 receipt and charge

| Region | Quads | Vertex-sharing pairs | Box overlap pairs |
|---:|---:|---:|---:|
| 0 | 985 | 3745 | 33 |
| 1 | 985 | 3745 | 23 |
| 2 | 32 | 31 | 4 |
| 3 | 985 | 3745 | 30 |
| 4 | 32 | 31 | 4 |
| 5 | 985 | 3745 | 30 |
| 6 | 985 | 3745 | 37 |
| 7 | 985 | 3745 | 23 |

Eight ordered receipt lines, raw hash `aadbd6a54cf619cd980c0929545c4fc2bb03645c20419e640c9c8f6ba96b1cb1`. Sum 184 <=194. Work charge n(n+1)/2: disc 485605, grid 528, total 2914686. A short limit 485604 rejects the first disc's last pair (983,984). These are independently recomputed from the receipt and source charge rule, not an independent count from the raw mesh coordinates, which are not packaged as row-level receipts. Both row 1119 and 1120 retain accepted=false.

### Row 1134 — false output prediction

Exact raw log hash `d3bc60b064554e06057d9e3ddb1fb0f29d300a086f8e475dd0c85e581542c3bc`. The 334 non-GoogleTest lines (244 FieldTransportAtlas and 90 FieldAlignedCurveNetwork) have exact ordered diagnostic hash `cdd9197fa7caaa6e0b0ed5bb2a95a0b44a06510901b9454734712a21d40fc64a` including final LF. The extracted sequence is identical to row 1133 and inherited 1112 in both packages. This is forensic comparison, not gate normalization. The fixture accessor `prescribed_sphere_run()` at tests/SurfaceCellTracingDisplayTests.cpp:771 calls `run_fixture("sphere_prescribed")`; `sphere_chain_products()` at :6510 initializes it before :9581's short-limit chain build. Existing FieldTransportAtlas.cpp:643 and SurfaceCellTracing.cpp:5173 emit the lines. No certificate output is present. Cause: omitted shared fixture initialization in the prediction. Falsifier: any additional/differing product diagnostics, altered typed refusal, or inherited mismatch. TB209 is a prior instance; retain literal discrepancy without equating it to a product defect. D8's semantic rows and cost conditions pass; the extra manifest statement does not. Do not rewrite the frozen manifest, rerun TB221, or weaken any criterion. Next gate shall prospectively compare the entire raw row 1134 log under N1/N2, with assertions unchanged.

### Non-vacuity and limitations

- 1128: the strip reaches emitted-mesh separation after its own lift accepts, with exact placed positions, and rejects pair (0,7), region 0. Deleting the contact refusal or swapping the pair fails the test. This is not a chain-level reaching intersection.
- 1129: exact small gap passes, zero contact/crossing fail, point/edge contact and alternate diagonal split (including rotation) fail. An open contact rule, positive tolerance that consumes the small gap, box-only check or single diagonal misses an asserted case.
- 1130: shared vertex ID excludes a pair, identical positions with distinct IDs do not; different regions exclude a pair, same region rejects. Position-based merge or cross-region checks break the asserted outcomes. A8 is not replaced.
- 1131: three squares require six steps; limits 5,3,2 identify distinct pair/binding stops. Two regions pass at six per region. Skip/add a charged step or share the per-region budget and assertions fail.
- 1132: missing quad, wrong binding, non-finite emitted coordinate and tested collinear split yield typed input mismatches, not a false success or generic contact.
- 1133: positive default-chain mesh has eight regions and exact sharing counts; independently enumerates pair receipts; exact limit passes and short limit stops at final pair. Runtime supports H0 on the pinned sphere only, not general validity.
- 1134: first calls direct certificate at short limit and asserts WorkLimitExceeded, region 0. Then calls chain with short limit and asserts Mesh stage, no admission, reason string, same region, completed Schedules through Assembly and Rejected outcome. RegionQuadMeshChain.cpp after assembly forwards the limit and uses region_quad_separation_failure_reason_name with returned region. Removing the call or limit or changing stage/region/reason fails. A hard-coded work-limit reason could pass; 1103 pins reason names but not alternate chain reaching refusals. C1 accepted at its stated scope only; carry missing chain-level QuadsIntersect witness. This is static counterfactual analysis, not executed mutation testing.
- The certificate binds emitted quad IDs and exact double coordinates to ordered supports; one region only, no shared vertex ID, exact closed contact against both diagonal splits (16 triangle pairs), GMP rationals, per-region charge before candidate tests. It is not equivalent to an independent validator or a proof of shared-vertex winding. D11 remains: general input, vertex-star winding, scaling, cross-region A8, region-only degraded disposition. Do not alter the exact predicates or quality limits.

### Standing obligations

P1/P2/P3 TB218 stand; D5 pinned to TB220 sphere. CH1/CH2 pinned; CH4/CH5 property agreement, not predicate equivalence. QR5 owner packet, QR6 bounded validity; AF1/AF2 and AF3/BG2–BG5 pinned/slice 1; AF4 owner; AF5/R5(a–e) caller; R5d lineage; BG6 emitted-double limit; BG1 scaling; A8 cross-region; OO4/RR3 general validity/quality; DR3 hard feature/isolation; AC2/SA3/UU1/HH2 aggregate budgets and 27-row timing; UU3 frozen replay only; YY4 first authorized harness change; YY5 after 65D; TR5 chart authority cost; D11 general risk (including prior 268/2200 model degradation); O52 strips; O53/HH1, GG3, Vase, O50, O41/switch carried. B1 held, B2 unmeasured, J6 unexercised. Owner route B, Certified-vs-D1/AF4 and navigation/policy wording decisions pending; four production quality conjuncts still fail. Historical TB213 RED, TB209 STOP, CE4 RED unchanged. Stable 67 events/17 categories/50 recurrences, debt1/deferred81; CP2 491/491; no CP3/497/D0/H4/V5 or production promotion.

## Recommendation — next turn only after review closeout

`M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS`. Definition only: BG1/D11 scaling census and TR5 chart cost. Define independent measurement of region sizes, map and separation work/scratch, charge n(n+1)/2, and budget/refusal boundaries. At limit 2^30 the 46340-quad region charge fits but 46341 does not; this is arithmetic, not representative runtime. Freeze exact later CB-263 diff, TB222 selector/manifest and prospective ordered row 1134 log comparison against TB221 under N1/N2 only. Keep all 1134 identities, strict 1127 prefix, all 81 deferred, and row 1134 typed assertions. No unchanged TB221 rerun. STOP if ambiguous resource owner, missing independent cost witness, any weakening of certificate, admission, gate, quality/validator, budget, or proposed suppression/reordering of diagnostic records. Keep route-B decision parallel. Later sequence: CB-263, TB-EXEC-222, TB-REV-222, then existing handoff order only as review authorizes. Do not start this definition in TB-REV-221.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact hashes above; no frozen byte edits. |
| Decisive claims independently re-derived | Inventory, hashes, five postimages, source comparison, all 1134 ledgers and membership, inherited logs, cost, 8 receipts and 334 diagnostics. Raw geometry unavailable for independent full spatial count. |
| Non-vacuity checked | Seven rows, predicate/wiring counterfactuals and residual limitation above. |
| Prior obligations discharged/carried | D7/C1 pinned evidence; other obligations named above. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491, strict TB220 1127/1127; no stable loss. |
| New candidates/obligations recorded | Tracker adjudicates false prediction; prospective correction and missing reaching witness retained. |
| ORIENTATION currency line | TB-REV-221 dated 2026-12-04. |
| ORIENTATION §3 / §4 / §7 / §8 | §3/§7 updated; §4/§8 in referenced fixture/pattern record. |
| CHANGELOG | Review entry prepared. |
| ROADMAP | Currency only; no checkpoint move. |
| Selector manifest | TB221 prospective reference indexed; no selector mutation. |
| LESSONS | Existing TB209 fixture-output precedent; preserve literal verdict, trace fixture accessors. |
| Consolidation under CLEAN_UP_POLICY | No frozen evidence deleted; current CB-262/CB-262B build and slice reports remain D7 evidence. Replaced superseded live next-turn block. |
| Successor frozen | Region-map scaling census definition, prospective output expectation and STOP rules above. |
| Turn boundary held | Runtime-free, documents only. |
| review_check.py boundary | Local boundary and selector hashes PASS; four historical rewrite checks fail because the snapshot lacks Git history. Independent GitHub comparison confirms rewrite commit 8b7299b43764a6ba3444e5bc774a2f1b65e99731 is the merge base, zero behind. All protected headings from that exact rewrite base are retained. Drift audit 0 errors, 4 warnings (three authorized protected-doc edits, one handoff size warning). |
| STATUS lifecycle maintained | Entry beacon committed. Final direct beacon only after verified apply/cleanup. |
| Pushed to origin, branch in sync | Prepared patch from exact snapshot, verify remote application and cleanup before final beacon; snapshot is not clone, literal origin sync command unavailable. |
