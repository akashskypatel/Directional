# M6-CP3-TB-REV-220 — independent balanced-embedding residual review (2026-12-04 UTC)

## Situation

Accept the 1127/1127 frozen test gate and the pinned sphere measurement, not production. D5's registered interior-field falsifier does not trigger. D6/D8 show no STOP. Four calibrated numeric quality conjuncts still fail; CH3 route B and the owner decision hold. Do not start the successor, change the acceptance policy, or promote CP3/497/D0/H4/V5.

## Background and independent evidence

Authority: [frozen D1–D11](Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md), [exact manifest](gates/Architecture_M6_CP3_CB260_CB261_TB219_TB220_Four_Sided_Disc_Balanced_Embedding_Exact_Manifest.md), [TB220 execution](Architecture_M6_CP3_TB220_Four_Sided_Disc_Balanced_Embedding_Execution_Report_20261204.md), [TB218 comparator](Architecture_M6_CP3_TB218_Four_Sided_Disc_Embedding_Shape_Census_Execution_Report_20261203.md). CB261 candidate `15806165605`, source `104ea1ced84912d345d8c091f9342b336b1fde25`; TB220 result `15811638805`, run `47262459626`, job `144805151868`; TB218 result `15780961441`. Snapshot `a69d44fdd1e708a53bfa7a15c749ee14f7a545fa` (run 47277215753, artifact 15813998193) verified 6164 files. Remote compare: 27 commits ahead, zero behind the package source; no changed product/test/fixture/build paths. All seven frozen CB260/261 postimage blob and SHA-256 values match the snapshot.

| Independent check | Result |
|---|---|
| TB220 ZIP / internal manifest | `daedccc79c5312c9160c27aa57a194382dd870edfc7b5a61d5988427237cb5e1` / `03c03fc08cf6d7370ec7935972f152ea46bfbd9ed63b013c38e273233edc949d`; 2262/2262 files, exact inventory |
| TB218 ZIP / internal manifest | `54681eb8e7d77eeb898b4e60e4646f01cfde366b0ea061c3c9e1d30c6dc4d5ab` / `6277f54660b60628b78e736334add65b0c7121e07eec8d75de164003b4962014`; 2258/2258 files |
| TB220 harness log ZIP | `007fb9b8158c20ea2faa8a280a0ca2b0f9795ba0ccfecb93b298e2adb588948b`; matches workflow mailbox |
| TSVs | TB218 `cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3`, TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; header plus 1124 unchanged rows `92ce3a178bb61960ba4e74425517d68dd97e56952ae200b29919e731e769c45a`; only frozen row 1125 identity/name replacement plus two new rows |
| D6 and membership | All 1127 row registrations, log SHA-256, unique identities, one selected RUN/OK/PASS, owning binary, time command and exit 0 independently checked. 785 raw-equal + 326 GoogleTest timing/line-ending-only = 1111 required equal logs; no other inherited metadata change. 1208 = 1127 gated + 81 deferred; only authorized rename and two additions. |
| Immutable execution | Recorded execution boundary postflight PASS, zero red/abnormal/missing/skipped/duplicate/control_bad/unexpected_pass; no configure/compile/relink/benchmark. Package was not re-executed by Review. |
| D8 | 4692.81 s vs 5398.83 s; cap 5938.7 s; largest row 1119 230.25 s < 600 s. No inherited row exceeds max(30 s, 2× comparator). Rows 1125/1126/1127: 76.70/0.00/15.39 s. This is a gate-cost check, not a controlled performance comparison. |

Independent static Python audit of archived bytes and the frozen manifest, not a Directional execution. See review evidence preserved with the turn. Exact arithmetic: six balanced discs, each 958 pentagon + 27 triangle quads = 985; two grids 32 each. Computed all eight rotations/spokes (all six hg=hu=hv=3), 50 block dimensions, support counts, 5974 faces, 11948 edges, 5976 vertices, chi=2. Row 1067 matches valences 3:14, 4:5956, 5:6, origins 1:5520, 2:444, 3:12. Row 1050 six 985/1052/132 and grids 32/66/66. Row 1063 log equal and test asserts new counts. Rows 1119/1120 all 64 receipt fields identical, 53766 forward samples, 1344 reverse samples, 8 singularities, unchanged target size 0.037180947090814431. Reverse triangle count 11948 is the two-per-quad test premise, not an extra printed measurement. Row 1121 23896 field edge occurrences = 924 seam + 22972 interior. Row 1122 all 5974 chart-resolved; 8865 forward samples per pentagon disc, 288 per grid. Row 1123 all 10 worst normalized reverse values recompute from distance/target size. Row 1124 has 258 lines; row 1125 has 363 (360 block/hub + 3 aggregate), all three per-quad aggregates exactly equal corresponding 1121 lines. Per-block square metrics support predicted directions; pooled minimum 35.89796° and P5 78.82209° agree within 0.01°. Rows 1126/1127 pass actual constructed-count and admission/certificate assertions; the latter requires 32768 even inputs, 256 grids, 19688 embeddings, zero mismatches. This bounded sweep proves neither general quality nor production validity. D6 behaviour-risk rows 1085, 1110, 1112, 1115, 1116 PASS. Uniform negative control 1116 explicitly prints first refusal region 0, quad 70, lifted-quad-not-positive, and a census hit region 7 local quad 945 face 5934 lifted-quad-self-intersecting. The first refusal need not be the census hit; no synthetic control pass. 1086 positive-weight control has no hits. Its old comment naming regions 1/7 as most compressed is stale as a ranking claim; flag only, do not edit frozen test source.

## Assessment — D5 and residual attribution

P50 = median; P95 = 95th percentile. The registered 15° falsifier concerns **interior** edge-occurrence median, not the production 7.5° all-edge median. Row 1121 interior P50: pooled 25.202458° → 7.505535°; regions 0,1,3,5,6,7 respectively 7.407437°, 7.356374°, 7.814855°, 7.793599°, 7.296978°, 7.498200°. All seven checks meet 15°. Grid controls 2 and 4 are 7.02313° and their complete field/forward rank lines repeat byte-for-byte. Square min angle 5.65984° → 35.89796°, P5 23.50225° → 78.82209°; bulk minimum 45°, P5 78.96063°. H-field-construction stands for this pinned sphere; H-map is not reinstated by the falsifier. The combined spoke and hub5 changes do not isolate their separate effects and do not prove the map is distortion-free. The angle, aspect and warpage threshold failures clear. Preserve the distinction between pooled corner-angle P5/P95 (gate) and per-quad min/max-angle P5/P95 (shape receipt).

| Production quality conjunct | TB218 | TB220 | Limit | Result |
|---|---:|---:|---:|---|
| Quad-to-source P95 | 0.047898 | 0.050368 | ≤0.15 | PASS, directional increase |
| Quad-to-source max | 1.246599 | 0.440989 | ≤0.50 | PASS |
| Source-to-output P95 | 1.124234 | 0.359406 | ≤0.15 | FAIL |
| Source-to-output max | 1.310749 | 0.550421 | ≤0.50 | FAIL |
| Normal P95 ° | 10.214274 | 9.252243 | ≤15 | PASS |
| Field median ° | 24.757160 | 7.352292 | ≤7.5 | PASS |
| Field P95 ° | 43.298026 | 18.956738 | ≤15 | FAIL |
| Size P5 | 0.690588 | 0.825697 | ≥0.50 | PASS |
| Size P95 | 1.802831 | 2.121311 | ≤2 | FAIL |
| Angle P5 ° | 26.073374 | 63.008452 | ≥35 | PASS |
| Angle P95 ° | 154.515354 | 117.564922 | ≤145 | PASS |
| Warpage P95 ° | 27.354353 | 8.241133 | ≤30 | PASS |
| Warpage max ° | 132.443619 | 47.372090 | ≤60 | PASS |
| Aspect P95 | 8.027002 | 2.654854 | ≤4 | PASS |
| Aspect P99 | 12.464172 | 4.279253 | ≤8 | PASS |
| Scaled Jacobian min | 0.001636 | 0.133673 | >0 | PASS |
| Scaled Jacobian P5 | 0.299311 | 0.813639 | ≥0.20 | PASS |

Conjunction from `SurfaceMeshOptimizer.cpp:2933–2952`; 13/17 numeric conjuncts pass (previously 7/17). All measured strict/structural validity flags pass on this fixture. `accepted=false` is correct. Field P95 remains 18.956738°, interior P95 19.286076°; do not reclassify as an H-map proof. Worst field occurrence region 0 local 955, interior. Reverse P95/max fail despite improvement; top six entries are repeated incidences of the same source vertex sample at source faces 98/100/101/163/164/165, nearest region 0 local 931 seam; next entries region 6 local 15 seam. All ten forward worst occurrences are seam, including unchanged grid regions 2/4. These locate residual geometry near seams and field tails in interiors, not proof of sole cause; pair ownership and map scaling still require independent reaching witnesses. All charts resolved and one scope 0/0; the equality with/without chart authority on this pinned case is not a general certificate. No authority falsifier demonstrated. Size P95 misses the predicted decrease (+17.67%, despite P99 12.033→3.152 and max 15.078→4.612); worst high ratio on unchanged grid region 2 local 15, worst low ratio region 0 local 958 irregular. Changed sample distribution and unchanged strip quality are plausible contributors, not established root cause. Forward P95 rises +5.16% but remains under 0.15; its maximum improves. D5 did not register a forward P95 decrease as a hard bound, so this observation is a directional miss, not a D8 STOP. No accepted-green test loss. Do not adjust thresholds or replace exact source support to improve quality statistics.

D11 retained: model box ≤10 has 268/2200 pentagon-triangle inputs worse in square minimum angle (124 fallback hub5-only and 144 balanced); box minimum unchanged 13.13°, mid-size 0/150 worse is a sample, not proof. Row 1127 checks validity and admission, not this quality regression. Re-evaluate at degraded-region-producer and 65D definitions before a production caller. Keep the actual product domain and resource limits unchanged.

## Recommendation — QR5 residual-only owner decision

CH3 route B stays. QR5 original option (i), general field-aware in-producer placement, remains withdrawn; the construction correction has materially improved field median without changing the map. Owner choices:

1. Retain the existing full calibrated pre-optimizer gate (recommended until the owner defines a different contract). Keep `accepted=false` and the chain off; define a focused residual-quality investigation only with owner authority. For future evidence require improvement of both reverse-distance ranks, field P95 and size P95 against the unchanged thresholds, preserving all current PASS conjuncts, injectivity, exact seam support, and negative controls. Separate seam geometry and field tails; no assumption that a new map or optimizer fixes them. Falsify a proposed residual cause when its predicted ranks/loci do not change on a frozen comparator.
2. Consider a validity-only pre-gate followed by the optimizer. This requires explicit DESIGN/policy authorization and a new definition. Optimizer reach is unmeasured and no untangling guarantee exists. It must preserve certificates and all final calibrated acceptance limits; no counterfactual run in this review.
3. Consider explicitly defined D1/degraded eligibility only under owner Certified-vs-D1 authority. No inferred D1 from test PASS or strict validity. Require separately frozen disposition and quality obligations; four numeric failures remain, so no current basis to certify the pinned mesh as D0.

Owner route-B decision is the next conditional gate in D11 sequence; there is no canonical owner-decision turn ID in the frozen record. After the decision, the sole conditional definition is `M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION` (slice 2, definition only). Define the non-adjacent intra-region emitted-geometry pair owner, allowed contact, typed refusal, exact predicates, bounded work, independent positive and reaching negative witnesses. STOP on ambiguous contact/ownership, an unproved emitted-representation equivalence, vacuous negatives, or any attempted weakening of A8 cross-region authority. This is a description of the already scheduled scope, not a new definition. Do not start it here. 65D and quality-stage definitions held. Owner decision not made by Review.

Prior obligations: P1/P2/P3 TB218 stand on comparator; D5 field falsifier discharged only on TB220 sphere. CH1/CH2 pinned; CH4/CH5 measured property agreement, not predicate equivalence; QR5 residual packet issued, QR6 bounded validity scope remains after owner gate. AF1/AF2 and AF3/BG2–BG5 pinned/slice 1 only; AF4 owner, AF5/R5(a–e) caller, R5d lineage, BG6 emitted-double limit, BG1 scaling, A8 cross-region pairs, OO4/RR3 general validity/quality, DR3 hard feature/isolation, AC2/SA3/UU1/HH2 aggregate budgets and 27-row timing, UU3 frozen replay only, YY4 at first authorized harness change, YY5 after 65D, TR5 chart authority cost, D11 general risk, O52 strips, O53/HH1, GG3, Vase, O50, O41/switch carried. B1 held, B2 unmeasured, J6 unexercised. Owner Certified-vs-D1, AF4 confirmation, ORIENTATION move and REVIEW_TURN_POLICY §3.1 wording pending; The navigation size warnings were due to duplicated review history, not missing authority. Historical TB213 RED, TB209 STOP, CE4 RED unchanged. Stable 67 events/17 categories/50 recurrences; debt1/deferred81; CP2 491/491. No promotion.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | See TSV hashes and exact frozen row 1125 replacement above. No selector bytes edited. |
| Decisive claims independently re-derived | Archive inventories, identities, comparisons, cost, 7 source postimages, layout arithmetic, receipt ranks/counts and production conjunction, reverse normalization, three aggregate joins. Individual raw geometry samples not available for independent recomputation of all percentiles; test receipts and source definitions checked. |
| Non-vacuity checked | 1116 bound hit and first refusal; 1126 concrete cases incl. fallback; 1127 exact certificate and admission mismatch, nonzero domain and grid counts. |
| Prior obligations discharged/carried | Named above. |
| Stable accounting | 67/17/50, debt1/deferred81; CP2 491/491; pinned 1127 gate only. |
| New candidates/obligations recorded | Residual QR5; size and forward directional misses non-stable; D11 retained. |
| ORIENTATION currency line | Updated to TB-REV-220 in this patch. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 current; no witness transition (§4) or new recurring pattern (§8). |
| CHANGELOG | Review entry prepared. |
| ROADMAP | Currency/current scope only; no checkpoint move. |
| Selector manifest | TB220 registration/acceptance entry; no frozen file mutation. |
| LESSONS | Existing Evidence, acceptance, and scope: **Separate historical baselines, candidates, regressions, and accepted gates**; no new general pattern. |
| Consolidation under CLEAN_UP_POLICY | Superseded TB219 continuation folded, with byte hash and exact text. Retain the narrow-slice report and compile records as frozen D7 evidence. Remove duplicated historical review summaries from ROADMAP and the repeated TB220 summary from the handoff. All linked local review records remain; the historical TB198 URL is retained in CHANGELOG and the consolidated index. |
| Successor frozen | Owner decision required first, no assigned turn ID; conditional pair-definition scope and STOP above. No successor work. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/harness changes. |
| review_check.py boundary | Local command executed: product/test/selector boundary and selector hashes PASS. Local history checks FAIL because the verified snapshot has no historical Git objects. Independent GitHub comparison verifies rewrite baseline `8b7299b43764a6ba3444e5bc774a2f1b65e99731` is the merge base and ancestor of the resumed branch (zero commits behind). The protected heading inventory from that exact baseline matches the prepared documents. Semantic-source ancestry and no code drift also verified. Initial document drift audit: 0 errors, 2 size warnings; duplicate navigation summaries removed without changing their evidence owners. |
| STATUS lifecycle maintained | Entry and resume beacons committed. The original start timestamp is preserved. Publish the final beacon only after all documentation and cleanup. Root STATUS is the lifecycle authority. |
| Pushed to origin, branch in sync | Original documentation application run `47279111419` succeeded; exact 12 changed paths verified, staged Drive object retired. Cleanup run `47280259403`, job `144863993943`, result `15815291428` and log `15815450755` verified by SHA-256. Both temporary paths removed, all ten durable workflows retained, no PR comments deleted. GitHub comparison confirms remote branch ancestry and only expected cleanup/beacon changes since the applied review. The local snapshot is not a remote clone; literal `git status -sb` origin synchronization is not available. Final documentation push is checked remotely before the direct final beacon. |

## Review continuation — sequencing (2026-12-04)

- Owner did not decide route B; it stays pending and owner-only. Review does not choose route B, QR5 or Certified-vs-D1.
- Pair-intersection validity is required under all three route-B options (keep gate; validity pre-gate + optimizer; D1), and positive-weight row 1086 has zero hits, so its definition does not depend on the route and changes no threshold or acceptance policy. It is therefore NEXT; the residual-quality investigation waits for the owner.
- Owner-packet hypothesis H-density (unverified, not a root cause): size ratio is quad edge / effective edge target, every quad edge (SurfaceMeshOptimizer.cpp:2722-2758; gate at :2939). The inscribed source sphere (benchmarks/fixtures/milestone-g/sphere_prescribed.obj, 98 vertices, radius 1, area 12.12246) gives A/t^2 ≈ 8769 at t = 0.0371809, against 5974 emitted quads (7270 at TB218). That suggests under-density raises size P95 (1.80→2.12) while the spread narrows (P99 12.03→3.15). Whether the target field varies over the sphere is unverified. A residual census must falsify this from receipts (median size ratio, per-region quad count against region area/t²) before any construction change.
- Reverse-distance residual is localized (top six entries: one source vertex sample near region 0 local 931, a seam); the field residual is a P95 tail (worst region 0 local 955, interior). Both are carried to the owner packet.
