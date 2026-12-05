# M6-CP3-TB-REV-204 — Independent sphere quality census and region-draft review (2026-11-30 UTC)

## Situation

Independent runtime-free review of TB204. **Independent verdict: ACCEPTED for the frozen test gate only.** The root STATUS beacon governs formal turn closeout. No product, test, fixture, selector, harness, workflow, or build source change. No production acceptance, tier decision, or checkpoint promotion.

## Background — authority

PR #8 is open, draft, unmerged. Semantic source and executor `86011e0db824c1a9646bfcfa154dff3fde466842`; candidate 15360482361, ZIP SHA-256 `b529693af05c92c1892297f3aae1ba7f463b9e82489d65c8b095b879e83c7259` (28/28 internal checks). Execution run 46388780957, job 141745965375, result 15364252863, ZIP `01bc2aabeb71dd5352a8bf5ab35d7e5b2f456501303501f7af2b348c7e17712e` (2176/2176 checks). Comparator TB203R result 15352096042, ZIP `908f7815dc7946de4523c3fa31d4362e807afcd15641bbe44b998aa8d979c085` (2172/2172 checks). Snapshot `ffd99dcb2b734332f8fc5d45319d7da8aed6ce15`, artifact 15368319069; 6026/6026 source file checks. Candidate and snapshot src/include/tests/benchmarks match byte for byte. Candidate test postimages match frozen CB-238 and CB-239. No binary run in this review.

Gate SHA-256 `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`; accepted prefix `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`; deferred `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. See [definition](Architecture_M6_CP3_DEFN_P13_Sphere_Quality_Census_20261130.md) and [execution](Architecture_M6_CP3_TB204_Sphere_Quality_Census_Execution_Report_20261130.md).

## Assessment

### Gate and receipt continuity

- 1084 unique rows, identities and binary/test pairs. Exact membership 1165 = 1084 gated + 81 deferred; no overlap. All 1084 rows match harness case lines, each selects and passes one test with exit zero, and all raw log hashes match the ledger. Harness postflight true; zero RED, skipped, missing, duplicate, abnormal, unexpected pass or control errors. CP2 491/491.
- All 1082 inherited rows equal: 625 exact, 455 N1 (elapsed time only), zero N2, two N3 (172 and 174). Each N3 row has 3640 complete projection records; ordered non-record content and sorted record multiplicities match. Synthetic controls reject a missing, duplicate or altered record and altered non-record text. No unexplained semantic difference.
- Receipt groups 1045 (8), 1050 (8), 1056 (1), 1067 (1), 1072 (1) byte-identical. LF-joined without terminal LF SHA-256 respectively: `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e`, `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f`, `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f`, `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c`, `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad`.

### QC1 / UU2 — pinned validator census

Row 1083 raw SHA-256 `5b569f563261152d8e72cdcad9b89a849c5cf004a1c5d6052e6dd202b48f896f`. All 7270 quads examined. Of 26,422,815 unordered face pairs, 29,074 share a vertex, 26,384,004 have disjoint expanded boxes, and 9737 receive the validator call; total exact. Zero unprunable faces. Two quad hits: 2367 (region 1), 6338 (region 7). Six pair hits: 2337/2397, 2338/2397 (region 1); 6154/6269, 6264/6269, 6266/6271, 6270/6271 (region 7). Opposed normal 6338 (region 7). Eleven distinct implicated faces. Three whole-validator reports are a lower bound, not eight independent mesh defects.

Static check: `tests/SurfaceCellTracingDisplayTests.cpp:4779–4985` uses the public validator with copied coordinates and original corner order; one-face and two-face cases preserve quad and fan-triangle predicates (`MeshValidator.h:92–226,285–452`). The two-face result subtracts the second quad's own issue count; no first-pair early return can suppress another pair. Shared-vertex exclusion is the validator's rule. Pruning requires every fan triangle's doubled area ≥ 0.001 times squared longest edge, and expanded boxes disjoint with margin 1e-6 times max(1, extent), versus validator tolerance 1e-9. This bounds the predicate's near-boundary allowance on the guarded pinned fixture with a large rounding margin. The receipt proves enumeration accounting, not an independent unpruned intersection computation: raw coordinates for every tested/pruned pair are not in the archive. Do not generalize to arbitrary ill-conditioned coordinates, adjacent folds, or a complete physical intersection oracle. Whole-mesh non-vacuity assertions catch omission of its reported faces and an insufficient total; they do not independently prove all other hits. The source loop, pair construction, and pruning are separate review evidence. QC1 and UU2 accepted within that exact scope. OO3 pinned topology V7272/E14540/F7270, Euler 2, valences 3:14/4:7252/5:6 unchanged. OO4/RR3 geometric quality remains open.

### QC2 / UU3 — narrow determinism witness

Row 1084 entire raw output matches the execution report; SHA-256 `cd7e447626dd9929ff1db5e849ab5a31a0e165348e72e221d555ba493d4e884a`, 18 projection records. Component 0: 1 region, permutation 1, ID order coincides 1. Component 1: 2 regions, permutation 2, ID order coincides 0. Source `tests/SurfaceCellsPhase10Tests.cpp:11550–11790` requires both components to reach nonempty plan boundaries; repeat same input in-process checks ID order and exact canonical cycles, permutation must move most rows, and checks per-component multiset of canonical cycles (including multiplicity and orientation). The order receipt is not an assertion. The actual noncoinciding order makes the distinction substantive. This passes the frozen QC2 scope, not all DESIGN §2.1 item 8. The two N3 rows remain cross-process record-order differences. `RemeshPipeline.cpp:17758–17777` launches component work asynchronously; `GlobalTopologyPlan.cpp:1879` emits diagnostic lines inside the worker. This provides a plausible order-drift mechanism, not exclusive causal proof or a general semantic-determinism test. UU3 remains open before the 65D flip; falsifier is changed canonical boundary multisets or fixed-input semantic identity under repeated processes/thread schedules. Do not treat order-normalization as a product determinism oracle.

### Quality and performance

DESIGN §2.1 item 10 remains unproved. D0 Certified requires all ten requirements; D1 QualityRelaxed requires items 1–9 and named measured quality misses. Neither tier is granted by these diagnostic tests. The owner must decide whether the pinned sphere route must demonstrate Certified quality before 65D, or whether evaluation of D1 is allowed subject to all structural certificates. No cause of the defects established; no validator weakening. Inherited wall 1362.32 to 1786.87 s (+31.16%); total 1818.39 s, new rows 31.52 s; peak RSS 91128 to 91340 KiB (row899). Uncontrolled hosted runners: timing is a non-stable observation, not a regression or causal claim.

## Recommendation

Owner decision required before any new turn: Certified (D0) before production activation, or permit evaluation of QualityRelaxed (D1) only after independent verification of DESIGN §2.1 items 1–9 and measurement of each item-10 miss. If required, freeze a quality-mechanism definition under the exact certificate (RR3); otherwise freeze 65D (UU1/HH2 staged admission and `embeds`, 27-row timing; option-off then flip). No canonical successor ID is frozen until the owner decides. Subsequent obligations remain O53/HH1, GG3, Vase, O50 and O41/switch.

Carry UU1/HH2: staged fill admission from plan data, aggregate admission before any dependent allocation, actual `embeds` flag (or explicit conservative upper bound), 27-row timing before flip. HH1/O53 domain oracle; GG3 chained span and boundary-phase budget; O50 duplicate removal, O52 quality, B1 held, B2 unmeasured, J6 not exercised; D7 optional independent oracle. PP1/RR2/RR1 pinned guards, NN3a/NN4a and SS1 isolated multiplication guard remain accepted on prior scopes only. Stable 67 events / 17 categories / 50 recurrences, debt 1, deferred 81. No new stable event. No new production or checkpoint acceptance. No change to A3 counts, breakpoints, corner ownership, slivers, dispatch, veto, or validators.

## Boundary audit receipt (2026-11-30 UTC)

- GitHub comparison: rewrite baseline `8b7299b43764a6ba3444e5bc774a2f1b65e99731` is the exact merge base of current review head `08cc51704a3aad64d69f3aa4692cd562c3c5a9f4` (ahead 9219, behind 0). This verifies the commit and ancestry predicates of the checker against real repository history, not a synthetic local commit. Historical comparison file list is capped at 300 and is not used for product drift claims.
- The exact baseline/current blobs were opened and the checker's protected-heading rule was independently evaluated: handoff 4/4 (baseline `ad73c549ab9764e9391025bca4cab0cdcd5010fc`, current `a0447e7bcd23ece85df06766d8269a78093941ca`); orientation 1/1 (baseline `36c0683642ec035da3b4f1f2543fcea083b01b5a`, current `ab8714d5f18015a32163077d732720f3cf10184d`); tracker 0/0 marked headings, file present (baseline `afa8d7dc1b47f92b3a0340bfab5e46fcf1285b85`, current `d1e71135bc67e0e99403d354003d2a36955e4ec5`). All protected heading strings unchanged in final patch. This closes the four history-dependent evidence gaps without asserting that the local checker returned zero.
- Exact candidate source `86011e0db824c1a9646bfcfa154dff3fde466842` is the merge base of review head (ahead 29, behind 0); complete 13-file comparison contains only documentation, STATUS and control-plane changes. Exact original review snapshot `ffd99dcb2b734332f8fc5d45319d7da8aed6ce15` is an ancestor (ahead 6, behind 0); complete 11-file comparison likewise contains no product, test, fixture, build, workflow, harness or selector change. All 54 byte-frozen selector files in the verified local snapshot remain unchanged. All eight closeout document preimage Git blob hashes match the exact review head.
- Static document drift audit initially reported orientation bloat (49086 bytes, over 48000 error threshold; pre-review 47775). Corrected current status and replaced duplicate historical summaries with retained TB169/TB148 review links. Final local audit against the verified document preimages: 0 errors, 4 warnings (exit 0); orientation 47936 bytes, remaining size warning above heuristic 24000-byte target; three landing-page change warnings reviewed as authorized in-place updates. Landing-page protected changes are the mandatory in-place review updates, not changes to policy or durable headings. No protected files or normative records removed.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Both exact hashes above; CP2 491/491. |
| Decisive claims independently re-derived | All ledger/raw cases, membership, receipts, N1–N3, census arithmetic, source loops, row1084 full output. |
| Non-vacuity checked | QC1 known-hit assertions and separate source scope; QC2 both plans and nonempty boundaries, significant permutation; negative N3 controls. |
| Prior obligations discharged/carried | QC1/UU2 pinned scope; QC2 narrow scope; UU3 general proof, UU1/HH2 and OO4/RR3 carried, others above. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491; 1084/1084 accepted for the frozen test gate only; candidate 15360482361; result 15364252863. |
| New candidates/obligations recorded | No stable event; UU3 candidate emission mechanism and owner tier gate in tracker. |
| ORIENTATION currency line | Updated for M6-CP3-TB-REV-204, 2026-11-30 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Updated §3 to current accepted gate, §4 pinned witness, §7 owner decision, §8 order-drift caution. Duplicate TB169/TB148 historical summaries replaced with links to their retained primary reviews; no primary record deleted. |
| CHANGELOG | Amended the single review entry; prior history unchanged. |
| ROADMAP | No milestone transition; current evidence updated. |
| Selector manifest | Updated acceptance entry, no selector mutation. |
| LESSONS | n/a: no new general lesson established. |
| Consolidation under CLEAN_UP_POLICY | No per-turn file removed: current definition, compile/execution, comparator and review remain evidence dependencies. Historical navigation duplicate summaries replaced with links to the existing primary reviews. No new folded file or deleted authority. |
| Successor frozen | UNKNOWN — STOP for owner decision (see Recommendation and QC3 of the frozen definition). No implementation turn authorized before that decision; no successor started. |
| Turn boundary held | Runtime-free; only documents modified. |
| review_check.py boundary | The unmodified script was run and returned 1: four history-dependent checks could not access Git objects in the source archive. All four underlying predicates independently verified via exact GitHub compare and historical blob reads (see Boundary audit receipt below). Product and selector mutation checks passed locally. No checker change and no claim of script exit 0. |
| `STATUS` lifecycle maintained | Entry 2026-11-30T10:26:13Z; resume beacon 2026-11-30T10:49:25Z. Final direct STATUS write follows documentation and cleanup; no successor started. |
| Pushed to origin, branch in sync | ChatGPT Web connector/Drive workflow is the remote write path, not a local authenticated checkout. Previous review patch applied in run 46401965135, commit 3ad6a7db0dc5bd73c63052fa7278ef544fa4a836; cleanup run 46402271412. Exact remote preimages verified at 08cc5170; final remote application and branch comparison precede final STATUS. No local git status -sb origin-sync claim. |
