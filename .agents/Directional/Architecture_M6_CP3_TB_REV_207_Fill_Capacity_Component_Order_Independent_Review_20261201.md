# M6-CP3-TB-REV-207 — independent fill capacity and component order review (2026-12-01 UTC)

## Situation

Accept the frozen 1091/1091 gate only. AC1 pinned capacity/refusals/sum pass. AC3 selected equality passes but does not close UU3. No production or tier promotion; CP3 stays open. PR #8 open, draft, unmerged. No project binary ran. No successor started.

## Background

| Authority | Exact evidence |
|---|---|
| Candidate | Source `9883777f6a61e6457c7aa5cb0777442207d3f269`; artifact 15439687740; ZIP `7ca8ca4ff2025490dd132d7b397b6fb8f77c35e4599ede293794bdb6808295d8`; manifest `5996c6033ed9f98972a5a7b4b82f947ae9e3133bc6a0476eb920508ead1d2bbc`; 28/28 checks. Source archive `c238eeeb1a95e6a2d999bb9817fe8d59b2f49bd1636c561ddd23ae300db86bb8`. Five empty source-status records, GMP/GMPXX linkage, preflight/build exit 0, runtimeExecution=false. |
| TB207 | Run 46551817415, runtime job 142317058557, attempt 1; schema/parse/runtime/mailbox success, compile/drive/noop skipped. Event `f369a5ba4eb4af7a746c36face3e0945a5224eba`; request `6b0b2da9498d3bb44acbf717b5e08b9885c93c09c2342b7050a1b27f64189e2e`. Result 15443438599, ZIP `1362ef7648d7ea2b41f3979fb6bfc7214f2e40b4d1d351a612707b66e41132c0`; manifest `2beebcfbdda22153a37d317c985108397482caa1b1be6e3628c0206360b6854e`, 2190/2190 checks. |
| Comparator | TB206 result 15409955915; ZIP `b65cea89624419647ccfe64e7fe92d4e853db7ca82acb7d7d5285bbc894f3443`; manifest `d341101d18941a44f408b4038cca56e028a9baf40a3c1cc859554b84e1295362`, 2186/2186 checks. |
| Logs | Harness 15443323822 ZIP `d8cf825452de18f3bd76db69d58d46fdd3ecc371abf4877dde2f50417e2efbc9`; wrapper 15444371318 ZIP `f13650f82c916c2bdda3bace751eab0c7212e00aab8506ffcb79de71a2ce0030`. Wrapper verifies source/executor and `.agents/Directional/tools/m6_cp3_targeted_artifact_harness.sh` SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, exit 0. |
| Review snapshot | `a06defe13373d9791976aa6bb9aac116c0d37323`, run 46561190583, job 142348880717, artifact 15445528336, ZIP `f9b6c08ea93d1bb85e88751f632334741f727b4028985068e95a48a8165b6850`, 6052/6052 checks. Candidate ancestor, 23 ahead/0 behind; only 10 docs/control paths. All 440 archived code/test/build/benchmark files match; four exact CB243/244 postimage SHA-256 values match the frozen manifest. |

## Assessment

Independent archive analysis verifies ordered CASE, ledger and gate identity, 1091 unique rows and pairs, one selected and one passed test, zero exits, resource command/filter, raw log hashes; exact membership 1091 + 81 = 1172. Boundary JSON agrees with wrapper; compile/relink/configure/benchmark false, postflight true. Gate SHA-256 `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`; exact byte prefix (header + 1089 rows) `d4c9f764c5b58bff8e01713a7b7a6eaa35c332f84f4c69739b847afe4803ae4d`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`. Rows 1087–1089 keep identities but change test bodies; only 1–1086 are inherited evidence.

All 1086 inherited non-log-hash ledger fields match. Raw log comparison: 623 exact, 459 N1 (GoogleTest elapsed time only), zero N2 (newline framing), four N3 (164,172,176,179), zero material. N3 removes only complete `M3_CP4AB_FRAGMENT_DIAG record=region_support_projection` records for multiset comparison; remaining bytes retain order after elapsed-time normalization. Both sides contain 3706 records. Worker emission at GlobalTopologyPlan.cpp:1879–1900 is a plausible cause, not proved exclusive. Nine independently extracted groups, no terminal LF:

| Row | Lines | SHA-256 |
|---|---:|---|
| 1045 | 8 | 65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e |
| 1050 | 8 | 763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f |
| 1056 | 1 | de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f |
| 1067 | 1 | 7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c |
| 1072 | 1 | f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad |
| 1083 | 10 | 9e2da4783993b1fae06c643289f4a5a48c18049be06093897851f1b104572845 |
| 1084 | 2 | 511d151913a9aa14563738aaf6321c8f9a06c5e1a5657e14bc7dc86dab07c592 |
| 1085 | 20 | db1cc427c6e4d84c43c04103bf8954e2f64447fc5bac18ac196554765e72c5e3 |
| 1086 | 3 | 513c6c1a24e1c4b346718b4dce993cdd4d26f962a12fc4be7ed361c0fd56efcf |

### AC1 / WW1: pinned resource capacity

Row 1087: independent eight-region sums are 984 ring vertices, 1236 fill vertices, 1336 fill triangles, 1120 boundary vertices and 960 breakpoint IDs; 1236+1120+960=3316 triangulation vertex records. Stage demand/actual/ratio: fragments 6207/984/6.30793, 192/192/1, 14995/3346/4.48147; triangulation 12010/3316/3.62183, 8858/1336/6.63024, 12547/2742/4.57586. All ≤10. The exact-number totals are measured receipts; raw log does not enumerate source point types. No Vase measurement.

QuadAssemblyResourceAdmission.cpp:195–267: F=192, P=116, E=5P+3F=1156, D=2E=2312, maximum face points=3+2·2+3·2=13, maximum face darts=2·(2+3+6)=22. Exact term 15·13+6·2312+8·116=14995. Vertex terms 5·13+9·22+2312+6·116+12·192=5575, remaining W+2L+R=632 inferred from receipt, not separately recorded. Fragment construction (RegionFillFragments.cpp:300–399) uses one accepted region per bounded ring, with per-face local working storage; published rings persist. Triangulation (RegionFillTriangulation.cpp:160–382; resource cpp:273–386): insert each new breakpoint into one ring; T0=ears+b, splits at most floor(3T0/2), each split removes one interior boundary-to-boundary edge and inserts a non-boundary midpoint. Bound vertices=ring+b+splits, triangles=T0+2·splits. Results sum plus per-category max per-region scratch. Per-region ear/fragment/rational/side shape terms not all logged; no independent reconstruction of every triangulation coefficient total from receipts. Logical counts, not bytes, GMP limb sizes, allocator capacity or proof of arbitrary peak storage. No evidence of a new bound violation in pinned scope.

Tests/SurfaceCellTracingDisplayTests.cpp:4809–5008: row 1087 constructs inputs before invoking admission, checks all six demands against actual nonzero outputs. Row 1088 exact demand admits, each category one below refuses, max/4 path pieces causes checked overflow, missing/reordered schedules refuse. Row 1090 checks analogous triangulation budget, max/2 breakpoints overflow, missing/reordered domains. Both zero quad demand. Row 1089 asserts all three demands and checked nested add_resources sum admit under unchanged default budget (2^24 vertices/quads/triangles; 2^26 exact numbers). No sum-exceeding product-path witness or aggregate total in receipt. No admission call wired into product. AC1 pinned WW1 slack target discharged; WW1 general/Vase capacity unmeasured. SA2 conservative embedding retained. AC2/SA3/UU1/HH2 open: three stages against one budget before dependent allocation. The shape census itself allocates pieceFaces/edgePoints (copies exact endpoints) before budget check (cpp:195–238) and triangulation shapes reserves per-region records (cpp:273–313). Define bounded/charged scratch or pre-check before constructing it; do not mislabel shape allocation as a proved preallocation guarantee. Falsifier: an over-budget or overflowing input allocates dependent records or escapes typed failure. WW2 dense square-map capacity is not addressed by this change.

### AC3 / WW3 / UU3: proof gap, not a demonstrated mismatch

Row 1091 PASS. Tests/SurfaceCellsPhase10Tests.cpp:11814–11963 uses same two-component mesh, fixed raw field, recovery disabled, fail-closed fallback, workers 1/2. RemeshPipeline.cpp:19542–19632 stores serial/async results by index and consumes them in order. Both aggregation callbacks and plans are required. Region IDs/boundaries are compared in order; earlier row1084 independently proves nonempty region counts 1 and 2 on same fixture. Row1091 has no nonempty region/patch assertions, compares arc/rail counts rather than full authority, and only compares selected component fields. It allows matched rejections: no assertion that either merged result is produced. In the produced branch it compares numeric matrices, provenance and lineage scalars, but not stitch-identity structures; it excludes other semantic stage products (RemeshPipeline.h:2107–2123). Numeric matrix equality does not distinguish signed zero; squared-distance NaN is treated specially. On rejection only four fields compare. Raw row1091 contains plan diagnostics and GoogleTest PASS, no branch/reach receipt for nonempty successful merged mesh. Prior positive and tamper witnesses support producer reach on related inputs, not this serial/parallel success claim. No evidence of actual output mismatch; do not infer the rejection branch ran. Accept frozen gate, not the overbroad AC3 closure claim. Correct AC3 and exact-manifest prose; preserve frozen selector/diff bytes. UU3 remains open until required successful, complete semantic equality with negative sensitivity evidence. N3 is permitted diagnostic-only recurrence in the inherited comparison, not proof of determinism or a stable semantic regression.

### Resource observations

Recomputed inherited wall 2300.07→2777.52 s (+20.76%); total 2335.74→2840.15 (+21.60%); peak process RSS 91252→91244 KiB row899. Uncontrolled hosted runners and unwired helper: non-stable, no demonstrated causal regression. Stable 67 events/17 categories/50 recurrences; debt1/deferred81. CP2 491/491. No accepted-green loss.

## Recommendation

NEXT_TURN: M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY
Owner: Review/DEFN only, runtime-free, tier-neutral; no successor work in TB-REV-207.
Authority: Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md, finding UU3/WW3; AC3 correction in Architecture_M6_CP3_DEFN_P13_Admission_Capacity_Component_Order_20261130.md.
Define: freeze a tests-only exact diff and independent artifact-only gate. Require both serial and parallel runs to produce nonempty meshes and both components to reach the required nonempty semantic stage products; assert requested/used worker counts 1/2, compare complete ordered output including stitch identity values and semantically consumed stage products, exclude timing/diagnostic emission, and publish exact reach/coverage receipts. Compare typed rejection fields separately on a valid negative witness if retained. Prove the comparison detects a changed omitted identity. No new producer code, no fixture-specific bypass, no removal of guards; stop if positive reach fails, a semantic difference occurs, a field remains unclassified or a receipt/selector identity differs. Preserve 1091-row gate prefix and RR4 uniqueness; freeze CB/TB-EXEC/TB-REV separately.
Then: owner Certified-vs-D1 (any time; Certified: positive φ weights + WW2 DEFN; D1: name misses and WW2 in 65D) -> DEFN 65D (AC2/SA3/UU1/HH2: admit three stages against one budget before dependent allocations, account for admission scratch, option-off, 27-row timing, flip only after UU3 independently closes) -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: decide tier, wire admission, raise budget, change product/fixture/selector/harness/workflow bytes, alter φ weights/solver, dispatch/veto, A3 counts/breakpoints, corner ownership, slivers, B1/fallback or validators, or promote CP3/497/D0/H4/V5.

Carry OO4/RR3, O53/HH1, GG3 chained spans/boundary-phase budget, O50, O52, B1 held, B2 unmeasured, J6 not exercised, D7 optional oracle; PP1/RR2/RR1, NN3a/NN4a, SS1, O51 and TB199-KK2 retain pinned dispositions. Owner quality-tier decision remains pending. Freeze the above one tier-neutral DEFN because current evidence cannot discharge UU3; no implementation or definition work started. No production or checkpoint promotion.

Procedure limitations: library startup file absent; exact Drive fallback used. Initial policy/document reads preceded snapshot decision; corrected to exact snapshot. Initial connector argument error corrected. Full cumulative tool ledger and every startup checklist item are not independently attested. No unrelated changes.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Full and prefix hashes above; CP2 491 unchanged. |
| Decisive claims independently re-derived | 1091 rows, 1172 membership, source/postimages, 1086 comparisons, nine receipts, logical sums/ratios and timing. |
| Non-vacuity checked | Both plans required; successful output and complete identity comparison not required; UU3 carried. Pinned AC1 refusal/sum tests meaningful. |
| Prior obligations discharged/carried | WW1 pinned slack discharged, AC2/SA3/UU1/HH2 and UU3/WW3 carried; WW2 tier-specific; others in Recommendation. |
| Stable accounting | 67/17/50, debt1/deferred81; CP2 491/491; accepted candidate/result/gate above. |
| New candidates/obligations recorded | UU3 witness-authority gap and admission scratch; tracker updated, non-stable timing and N3. |
| ORIENTATION currency line | TB-REV-207, 2026-12-01 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Updated gate, witness scope, priority and recurring defect; stale current prerequisite replaced. |
| CHANGELOG | Single review entry. |
| ROADMAP | Updated current gate, no checkpoint transition. |
| Selector manifest | Acceptance appended; frozen selectors unchanged. |
| LESSONS | No new general lesson; policy §2 non-vacuity already applies. |
| Consolidation under CLEAN_UP_POLICY | Folded CB242 build record verbatim in D3, indexed and live links repaired; current build pair, current execution and comparator retained. No deletion of selectors or normative definitions. |
| Successor frozen | `M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY`; falsifiers in Recommendation; no successor started. |
| Turn boundary held | Runtime-free, documentation only; no product/test/fixture/selector/harness/workflow change. |
| review_check.py boundary | Unmodified checker exit 1: four history predicates unavailable in snapshot-only scratch; no product/test/fixture/build mutation, no selector mutation, numbered selector hash checks PASS. Drift audit: pre-existing ORIENTATION size error; authorized navigation updates and size warnings recorded; no unrelated broad rewrite. |
| STATUS lifecycle maintained | Original entry 2026-12-01T02:26:50Z; previous beacon TB-EXEC-207 COMPLETE, entered TB-REV-207 IN_PROGRESS; final direct beacon follows verified apply/cleanup. |
| Pushed to origin, branch in sync | Web connector/verified patch workflow required; no local authenticated checkout or git status -sb origin-sync claim. |
