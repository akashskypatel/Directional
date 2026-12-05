# M6-CP3-TB-REV-196 — independent four-sided disc review (2026-11-28 UTC)

## Situation

Accept the 1019-row test gate and the isolated UC4 combinatorial construction on its stated domain. Do not accept geometric embedding, region construction in production, or an unrestricted allocation contract. DD5 remains open for embedding and integration. The owner can override UC2 (minimal irregular vertices). No runtime, rebuild, implementation, V5 or checkpoint promotion.

## Background — exact authority

| Artifact | ID | ZIP SHA-256 | Manifest checks |
|---|---:|---|---:|
| CB-221 candidate | 15263941488 | `218cc0cfc5ff0df5971f06e13b81fc4d389195122d5d2625f71857f0e79d63eb` | 28/28 |
| TB195 comparator | 15259492817 | `f2fb104ac182cc24f1f8d6f68116eeb0fcb6d0e95f166c73d6a322aadd8f2a4b` | 2038/2038 |
| TB196 result | 15265246492 | `ed16ec508923a3edd8448a040cc2b48cd5e5eaf7f8fd43ace40c775f23749a14` | 2046/2046 |

Candidate and executor source `eb55a07a728037b3942dbe20871c37233e0364d2`. Compile run `46146537510`; execution run `46148326661`. Both exact workflow mailbox records identify the source and the result digests above. Candidate root manifest `2375616cdd9e220400d5cba7c146cfc13651f727c82f9e7942fd109328ad4adc`; candidate source archive `d403b59a91e9025c0a664ee994c448979079543d38568ab803102eae25cf6f54`. TB195 source `e55f01b9ac86e2dc0159771a45521cb6f35049be`, candidate `15257943465`, run `46134852307`. The [TB196 execution report](Architecture_M6_CP3_TB196_Four_Sided_Disc_Execution_Report_20261128.md), [CB-221 record](Architecture_M6_CP3_CB221_P13_Four_Sided_Disc_Quadrangulation_Code_Build_Record_20261128.md), [frozen manifest](gates/Architecture_M6_CP3_CB221_TB196_Four_Sided_Disc_Exact_Manifest.md), [UC1–UC5 definition](Architecture_M6_CP3_DEFN_P13_A4_Unequal_Side_Construction_20261128.md) and [GG1–GG4](Architecture_M6_CP3_TB_REV_195_Adversarial_Review_20261128.md) govern this review.

Verified current documentation snapshot `89cfde0246734fc50fc3d43a411b226a84197b20`, run `46156929855`, job `141015602859`, result `15267219945`, ZIP `9b8b601445d128409826c8fc711a3f6b2df9d189820a1b216580d1067bb38408`, source archive `dcfa00ce052ba914410778027eda6dfe6bb9ca18950505f26d43e5a07165e728`, 5924/5924 manifest entries. PR #8 is open, draft, unmerged, working head matches the snapshot. The comparison from CB-221 to resume head `6c070e23488cde13ae29c377ccf27c32995fbc74` is ahead 18, behind 0; only documentation/control files change. The snapshot marker is the only next commit before the review patch. Static source review uses the exact candidate archive. The initial attempt used that archive and did not complete the mandatory current-snapshot sequence; this continuation obtained and verified the current snapshot. This is a procedural miss, not a product regression.

## Assessment — independent evidence

### Package, selector and execution verification

All three ZIP digests and all internal file checks match; manifest file sets equal the complete extracted file sets, excluding each manifest itself. All six archived executables have executable mode bits. Candidate metadata records eight compiled targets, GMP/GMPXX linkage and `runtimeExecution=false`; all five source-status files are empty. Harness `tools/m6_cp3_targeted_artifact_harness.sh` hashes to `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Reversed and reapplied the frozen 29628-byte CB-221 diff `2da0eb50a18f0dd38c730a8bc06f07706123c58235670553dfe4670f06a905cd` in a scratch copy. Both existing preimages, three absent paths, and all five postimages match the manifest. Source and test changes are exactly the two CMake additions and the new header, implementation and test. No production caller exists.

Recomputed the header plus each raw manifest prefix, without rewriting line endings:

| Rows | SHA-256 |
|---:|---|
| 491 | `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038` |
| 993 | `82581dd14064efe3729923cfd94333ef70113b0bb84e6bb8eabfb2ec61cce436` |
| 1008 | `ca16b66da3cb52e77a3540c79f9357e3e9e59b211bae872f87d58f60c4434081` |
| 1010 | `c9f6325eee41ebead3d516d3bfcbef3141c9dee8c7051cef1e08ad146f60e9f5` |
| 1013 | `b910f2a96626660f46042c34360a8062c7546f35fb1980432d038ba8f41d2fc2` |
| 1015 | `34a4e86406f043739c56eec6bc104615bee05fc08960be2dc6ae4a303b43b821` |
| 1019 | `6c8be9c29548a346d97bcd2fb82f1b30cdc6c72f18e4da1806c02865cb29833b` |

The 1015 prefix equals the complete independently retained TB195 manifest. Deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 rows. Joined ordered case manifests and ledgers, exact binary/test membership, raw log hashes, and resource command/exit records for both archives. All rows select exactly one RUN/OK/PASSED with exit 0. TB196 1009 GUARD + 10 POSITIVE = 1019; 1019 gated + 81 deferred = 1100. TB195 1015 + 81 = 1096. No duplicate, missing, skipped, RED, abnormal or unexpected outcomes. Postflight true; configure, compile, relink and benchmark false. All non-log-hash ledger fields match on rows 1–1015. Of 1015 raw pairs, 797 are identical; 218 match after replacing GoogleTest elapsed-time fields only (N1); no CRLF or record-order normalization needed. Row858 is N1-only: previous `cdab60c113fdfa7ef6521b950b414c213f6d4285b8bc88268dc528a4cb646568`, current `e3d26a46a095a64f34b93f1d7129d61e0b61c8c4df434b6c10a08b4df082d7bf`. TB196 root manifest `254a088e2fb9088956e07f5ff14c93fc689af26bb8386249a9237fd57be523fb`; ledger `9736b3fa0552fba198f63c66f19253cc159b5c58790a30ff337d9dca7eb8d728`; membership `24c9957adf3b36451bac7196172b16bb344044a63bcc9ccfcaf3f6d9dbec5427`; boundary `70a2f03addc65b882f8d8df4d92cd52dd2f1991aee651fa407ac2ea5bb8a3657`.

### UC1–UC4 — combinatorial domain and proof

UC1's census separates this construction from the legacy grid, boundary-only pattern and fixed transition template. The new function has no production call site; it is not a geometric embedding. UC2 selects the minimum number of irregular interior vertices; it remains a reviewer default, not an owner decision. Preserve the D10 deferral.

For a disc with boundary length b, V−E+F=1 and 4F=2E−b. Four corners have valence 2 and other boundary vertices valence 3; their total valence is 3b−4. Thus the interior sum of (4−valence) is zero. One irregular interior vertex alone is impossible. With none, unit-square development of the simply connected flat disc has four right-angle corners and straight sides; the oriented rectangular boundary closes only with equal opposite lengths. The flat disc develops onto the rectangle with degree one. The grid uses no irregular interior vertex. Unequal counts therefore need at least two; the admitted pentagon–triangle family uses one valence-3 and one valence-5 hub. UC3's adjacent unit-side impossibility follows because the single incident quad at their common corner consumes the other two corners' only possible boundary edges, forcing the remaining sides to be unit. If the two opposite sides have length one, the same single-quad strip argument propagates until both long sides end together, forcing equality. This does not prove all other even-total inputs fillable.

Independently derive the pentagon–triangle conditions from positive block dimensions. Let g1,g2,g3,g4,g5 be positive pentagon spokes, hg,hu,hv positive triangle spokes, and require hu+hv=g1+g4 on the glued side. Boundary walk counts are A=g1+g3, B=g2+g4, C=g3+g5+hg+hv, D=hu+hg+g5+g2. Then S=g5+hg=(C+D−A−B)/2 must be at least 2. With x=g1 and y=g4, the gluing/side equations require hv=x+(B−A+C−D)/2 and hu=y+(A−B+D−C)/2. Their maximal values occur at x=A−1 and y=B−1. Both are at least 1 iff A+B≥|C−D|+4; also A,B≥2. Even total makes each half-integral expression integral. Choose g5=1 and hg=S−1. These conditions are necessary and sufficient for this layout; no claim for other layout families. Rotations enumerate choices of glued side. Reflection exchanges A/B and C/D and does not add a domain condition. In code, positive hu/hv imply the two glue split indices are strictly interior; shared chains are traversed oppositely. The fans at hub3 and hub5 have three and five quarter sectors. At all ordinary vertices the block sectors sum to four inside or two along the boundary. At the two glued ends, two corner sectors combine to flatten each end. Four unglued corners remain. Each block is a rectangular disc, the two fan discs meet along a full interval, and their union is a disc. `finish` restores the input cyclic side indexing without altering the quad orientation. The source predicate and construction parameters implement these equations.

Independent small-domain enumeration: enumerate g1..g4 in 1..9 with A,B≤10, hu in 1..g1+g4−1 and hv=g1+g4−hu, then positive g5,hg≤9 with C,D≤10. Form the four counts from the original side equations, add their four rotations to a set, and compare membership with the implementation predicate for every tuple in [1,10]^4. Results: 5000 odd, 2700 even outside, 100 grids, 2200 unequal in domain; 0 per-tuple disagreements. The set is disjoint from the grid class. This is a separate static integer calculation, not execution of Directional or a new test gate. Sphere representatives (30,35,35,32) odd/odd and (31,35,35,31) even/even both admit rotation 3; (1,32,1,32) is a grid. Those are the three symmetry classes in the independently accepted eight-disc corner schedule. GG4 is discharged for this combinatorial slice.

### Guard non-vacuity and carried corrective obligations

All four new rows passed on `directional_surface_cell_completion_tests`:

| Row | Independent inspection |
|---:|---|
| 1016 | Runs all 10000 small tuples. Odd inputs require OddBoundary. Every produced disc is structurally checked. Counts require 5000 even, 100 grids, 2300 fills, no defects. Reject-all, fill-all and malformed products fail. HH1 below limits per-tuple runtime classification evidence. |
| 1017 | Requires a produced disc for each of three real sphere count schedules in all rotations and reflections, checks topology and exact irregular count, and compares repeat results. Wrong parity support, boundary order/length, orientation or pole count fails. Does not require identical interior connectivity under symmetry; only valid filling of each oriented input. |
| 1018 | Checks typed OutsideConstructionDomain on three UC3 counterexamples, odd, zero and over-side-cap cases, and the exact failure name. An indiscriminate failure type fails. No aggregate allocation-limit test. |
| 1019 | Requires a disc on four distinct inputs and exact equality of repeated results including IDs, quads, sides and irregular vertices. No randomized order/process or production claim. |

`tests/FourSidedDiscQuadrangulationTests.cpp:33–154` is a separate structural checker. It checks side offsets and boundary length, four distinct in-range vertices per quad, exact oriented edge incidence, one boundary cycle equal to unpaired edges, Euler characteristic 1, connected vertex fans (path on boundary, cycle inside), global connectivity, boundary valence and interior valence/irregular receipt. These conditions rule out disconnected, nonmanifold and wrongly oriented combinatorial outputs in the tested set. It does not validate a geometric embedding, because no positions exist. Its own adversarial tamper suite was not executed. No production caller can inherit acceptance from these isolated tests.

**HH1 — runtime domain oracle gap (non-stable).** Row1016 tests aggregate fill/grid counts and structural validity but accepts OutsideConstructionDomain for any even input refused by the producer. Balanced acceptance/rejection swaps can leave totals unchanged. Static enumeration and the derivation above independently prove the current predicate for the small box, so accept the isolated gate as frozen, not a general per-tuple runtime proof. Before production, schedule a construction-test CB/TB to compare each tuple against a separate positive-block enumeration (or another independent domain proof), preserving all structural checks. Falsifier: any individual misclassification, even when aggregate totals match. Do not adjust the expected domain to match the producer.

**HH2 — aggregate resource and representability gap (non-stable).** `FourSidedDiscQuadrangulation.h` sets side cap 2^16 and claims every vertex count fits size_t. `QuadDiscBuilder::block` allocates `(w+1)*(h+1)` and appends w*h quads with no total allocation budget. On a 64-bit platform the accepted all-65536 grid has 4294967296 quads and 4295098369 vertices: 128 GiB quad storage alone plus 34360786952 bytes temporary index grid, not counting allocation overhead. On a 32-bit platform the size product cannot fit size_t; CMake's architecture helper distinguishes x32. This is a static counterexample to the unconditional bound comment, not an observed crash or accepted-green loss. The API is not noexcept; the frozen small-domain evidence does not promise resource success at the side cap. Before any unbounded or production caller, require checked size arithmetic and an explicit total vertex/quad/storage budget with a typed refusal, or a justified supported-platform constraint plus resource bound. The embedding definition must schedule that separate CB/TB; it cannot imply that the present side cap is a safe allocation bound. Falsifier: overflow, unbounded allocation or process failure rather than the required resource refusal. No large allocation was attempted. Do not alter A3 counts to fit a resource budget. No code or tests changed in this review.

### Prior obligations and disposition

GG1 and CR1–CR4 remain accepted on the pinned corner witness. GG2 combinatorial slice discharged; injective embedding and sphere wiring remain distinct. GG3 Mandatory and Cut corner rules remain open before Vase; GG4 both parity classes and equal strip verified above. FF1 prediction errors remain adjudicated, not new defects; FF2 D7 numerical oracle remains carried separately, nonblocking for construction, FF3 O52 remains quality (M7/O23), FF4/DD5 combinatorial slice accepted but DD5 remains open. O51 pinned trace ownership and row971 measured contract accepted. O50 remains open for 65D. B1 legacy fallback held; B2/V5 resource cause unmeasured; no performance inference from selected test receipts. J6 not exercised; O42/O43, S4/S6/S7/W6, chain switch, parameter deletion → V3b → R1 → O48 and CB-207D remain held. Stable 67/17/50, debt1/deferred81, CP2 491/491 unchanged. HH1/HH2 are new non-stable obligations, not accepted-green loss or an increase in the stable count. No CP3/497/D0/H4/V5 or production promotion.

## Recommendation — exactly one successor, not started

`M6-CP3-DEFN-P13-A4-DISC-EMBEDDING`. Definition only, under DESIGN §4.9 and A4D2: specify a local injective embedding contract for the accepted combinatorial disc on its certified region, with exact A3 boundary occurrence/count binding, correct source support, orientation, disk and index preservation, checked theorem premises, deterministic results and typed refusal. Check whether the intended embedding theorem applies to the actual boundary constraints; do not infer injectivity from combinatorial validity. Carry HH1 and HH2; the definition must schedule the resource-safety correction before an unbounded or production caller. Freeze one separate bounded CB successor and its falsifiers only when the normative premises are established. STOP on inconsistent/missing source authority, any changed boundary occurrence/count, unmet theorem premise, invalid orientation/topology/index, cross-sheet placement or a choice requiring owner approval. Preserve UC2 override. Do not execute the embedding definition, implementation, compile, runtime, sphere wiring, rail/cut extension, Vase row, sliver deletion, B1 repair, dispatch/veto change or promotion in TB-REV-196.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Seven full prefix hashes above; 1015 exact comparator, CP2 and deferred bytes unchanged. |
| Decisive claims independently re-derived | Three immutable packages, exact source diff reverse/reapply and five hashes, manifest and membership joins, 1015 raw comparisons, positive-block domain enumeration and mathematical proof. |
| Non-vacuity checked | All four guards reviewed; structural, parity, symmetry, typed negatives, deterministic equality; HH1 notes missing per-input runtime oracle, HH2 notes untested resource bound. |
| Prior obligations discharged/carried | GG1–GG4, FF1–FF4, O51/O52/O50, D7, B1/B2, J6 and held work in Assessment. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491; 1019 test gate and isolated UC4 only. |
| New candidates/obligations recorded | HH1 and HH2, non-stable, tracker and TODO include owners, root causes, falsifiers and prohibited changes. |
| ORIENTATION currency line | TB-REV-196, 2026-11-28 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Gate, witness, successor and unresolved items updated; §8 existing test-oracle/resource patterns apply, no new generic pattern. |
| CHANGELOG | One review entry. |
| ROADMAP | Test-gate acceptance and next definition updated; no checkpoint transition. |
| Selector manifest | Additive acceptance entry; no frozen selector/gate bytes changed. |
| LESSONS | Existing Evidence, acceptance, and scope — Gate membership is the proof boundary; Witnesses, tests, and independent oracles — Partition and relation assertions must check structure; no duplicate lesson. |
| Consolidation under CLEAN_UP_POLICY | CB220 build and TB195 execution records folded in full into Vol D3 with original names, source and hashes, and repaired live relative links. Retain TB195 comparator and independent corner/adversarial review authority; retain all current CB221/TB196 reports, definitions and selectors. |
| Successor frozen | M6-CP3-DEFN-P13-A4-DISC-EMBEDDING; falsifiers and stop rules above; no successor execution. |
| Turn boundary held | Runtime-free; no product, test, fixture, benchmark, build, selector or gate mutation. |
| review_check.py boundary | Local snapshot-only Git lacks the historical rewrite commit and its three durable blobs; four historical-object failures expected and reported, not a PASS. Verified exact source comparison, no code/selector changes, preserved durable headings against the verified current snapshot. Documentation audit: 0 errors, 6 heuristic warnings (three navigation size budgets and three explicitly authorized navigation edits). |
| STATUS lifecycle maintained | Entry was IN_PROGRESS, started 2026-11-28T13:59:05Z; latest resume 2026-11-28T14:51:37Z. Final direct write only after confirmed durable push and cleanup. Root STATUS governs formal closeout. |
| Pushed to origin, branch in sync | Require dispatcher applied-commit receipt and remote branch comparison before final STATUS. Local snapshot has no origin-tracking ref; do not treat a local synthetic Git status as remote sync proof. |
