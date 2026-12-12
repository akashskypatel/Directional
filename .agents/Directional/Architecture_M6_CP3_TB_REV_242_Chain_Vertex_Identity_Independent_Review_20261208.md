# TB-REV-242 — Independent chain vertex identity review (2026-12-08 UTC)

## Situation

**ACCEPTED — S3a-2b-i only.** 58/58 independently accepted and normalized logs match; S3a-2b-i only. Face-cycle hashes unset; integrated caller and production open. Membership 1215/API1283 unregistered; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED; production `accepted=false`; route B open. No full gate, registration, promotion or insertion.

## Background

- [Frozen definition](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Identity_20261208.md), [CB283](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-243-folded-cb283-2026-12-08-utc), [execution](Architecture_M6_CP3_TB242_Chain_Vertex_Identity_Execution_Report_20261208.md), [exact manifest](gates/Architecture_M6_CP3_CB283_TB242_Chain_Vertex_Identity_Exact_Manifest.md), [prior review](Architecture_M6_CP3_TB_REV_241_Shared_Quad_Cycle_Encoding_Independent_Review_20261208.md).
- Independent snapshot source/event `950a121559a4dd1d0c9d2e68b0bc44fd9dcdff02`, run `48020173594`, job `147319222379`, artifact `16149642294`, ZIP `6d74152c7631c7a5bca37f9488ce5d910a45c19b90d0cc2db7f0b14375cb284c`, archive `d743bc17fa0935b46220316afa2f6cde6fa04bf469b89258321406772f340de2`; 6333/6333 checks. Source snapshot only.
- Compile source `b8d68017c9d05e31500ca29fb36420eaa0f70922`, run `48006549697`, job `147274279311`, candidate `16143052886`, ZIP `5f5aae1c33727951b13dda1d43b4f69eaae181f2537df63d8cb71dee1c513be1`, manifest `d27e0cc54b39f41f4558f09df096c3ebf1b2992b4e451cd59ce871b9ec565917`, 25/25 file hashes; source archive `290cb6179449465a7e823eadd0fe2b9b55e71853bade6cb7513a5bb22cfd7a3f`. Three executable modes and GMP/GMPXX evidence match; empty five source-status files, build/preflight exits 0. All 443 code/test/benchmark/build files match snapshot bytes.
- Runtime run `48013281296`, job `147296296431`, result `16146857356`, ZIP `8d9f81f764212c0df83dfd67132f407abdb829d80a80df7328bb07738604b237`, manifest `1e7a724d708114603faaa35abe53189ac76d6634e2a11be99af527833ffc7a8a`, 179 checks; preserved execution and closeout archives checked. Harness `16147033621` and wrapper `16147470696` match recorded ZIP digests. TB241 result `16135647899`, ZIP `b124f9bc2b8f8cd2e2f19254f4dbb73504e42b7e9cd5655d0bb8db2d16f74596` (155 checks); TB221 result `15834833236`, ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca` (2276 checks).

## Assessment

### Exact source and execution evidence

Frozen manifest SHA-256 `70b39ddcbb107956059588b7a6418afc27dff200cb87856e381735259bcbfb12`; diff `357f47e8b391e21e8e81ad012fe05d70e9608fee873d2f54ec9279dbdc491678` (+580/-17); reverse/forward apply reproduces the three pre/post blobs in the definition. TSV `f673b33da4a68eb1c4013fea7b6576175c12b65f07f47bb6f67024916d46ffd6`; header and first 50 rows exactly equal TB241 `27882bd14825e0529e38def5430e627e58e0ffe436c88d6589728b31570021e2`. All 58 identities unique and in order. A separate read-only Python comparison normalizes the earlier raw logs, substitutes the suite/test names for rows 51–53 (TB221 row1078) and 54–58 (TB241 row14), compares all eight literal prediction hashes, and checks every current raw digest, normalized digest, prediction bytes, command, filter, process exit, single RUN/OK/PASS, absence of SKIP/FAIL, elapsed time and peak resident memory. 58/58 match; 51 API, four producer and three completion. Immutable pre/postflight PASS; zero unexecuted; compile/configure/relink/repair/benchmark false. No project binary run in this review.

Total 580.57 s; 415.78 s for carried 50 versus 355.48 s (+16.96%), eight new 164.79 s. Maximum 54.45 s (row 5), peak 106468 KiB versus 103268 KiB before. No 600 s STOP. Runner variation not controlled: retain observation, no causal performance verdict or stable regression.

### Source and non-vacuity

- AS-2/AT-3 accepted in frozen scope. `AssembledQuadMeshGeometry.cpp:411–590` preserves closure before identity; lexicographic minimum `(region.index(), localVertex)` uses neither vector first position nor output row nor sourcePatch. `CertifiedQuadComplexAssembly.cpp:269–284` gives each allocated vertex an origin; audit at 105–125, invoked at 333, enforces one output owner per region-local vertex. Therefore distinct minimum pairs for certified vertices. Kind follows origin count; no semantic region-join claim. Closed typed topology-region and sheet lists feed stitch identity. The authoritative helper includes typed support, chart, region and sheet data, not stable_patch_owner. One shared chart-transition graph over the empty hard-feature set is bound to the same input and reused. Failure variant carries appended reason 4 and vertex locus; no partial publication. Prior closure failures precede identity. No change to cycle hashes, quad lineage or gate. Test point_complex now provides actual origins; prior refusal conditions remain before the identity step.
- AT-2: rows 51–53 use a nontrivial source-face permutation, transport field rows with the faces, pair nonempty regions by unique topology keys and boundary length, then compare exact disc-local points in corresponding order and both valid vertex identities by unique exact point on the sphere. No row-index pairing assumption. Positive counts, one-to-one maps and nonempty checks prevent empty success. Static proof of network and disc numbering (definition P1/P2) remains incomplete; no arbitrary permutation or multi-sheet claim. Isolation-seam definition owns multi-component/sheet witness.
- Row54 checks every actual identity, distinct stitch keys and independently derived minimum origins. Its authoritative-reference check shares the product canonical helper: this is a wiring oracle, not an independent proof of the helper. Row55 reverses origins, requires a multi-origin vertex; certified origins are unique, so the first key changes. Row56 applies and verifies a nontrivial output-row permutation, renumbers quad references and compares matched records. Row57 explicitly distinguishes first-origin, output-row and source-patch keys. Row58 removes only origins at vertex 100 and checks exact failure kind/locus, not a successful partial result. Rows 41/43–46 preserve/strengthen the former contract; row14 retains zero face-cycle hash pins. Acceptance is of a certified complex under the frozen contract, not an arbitrary malformed-input audit.

### Carried obligations and accounting

CP2 header+491 rows SHA `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`; TB220 exact prefix of TB221. Rehashed independently; no membership or stable/debt changes. AN-4: retain TB221 row 1134 silence discrepancy, TB213 RED, historical STOP and production RED. AM-3 S1 pinned; AM-4 exact source resolved; AM-1 row13/14 scoped discharge; AM-2 S3 carry. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex and quad now pinned, integrated validation open; AI-4 unchanged. AJ-1/2/3/5 pinned; AJ-4 actual quad mapping scoped discharge. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity and :2898 direct witness open; AG-3/CA-4b deferred until aggregate caller; AG-4/5 census complete; B7 insertion open. CA-5a/6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V remain open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 remain open. Four residual production quality failures (reverse P95/max, field P95, size P95). AP-1 pinned gate invariants accepted; P1 competing failure precedence and region -2 witness assigned S3b. AP-2 valid=true is not completeness. AP-3 direct writer witnesses scoped discharge; AO-3 shared predicate limitation retained. AO-4/AP-4 sequence retained. Exact S1 tag/framing oracle remains required before promotion or encoding change. No full gate, insertion or production acceptance.

AS-2 and AT-2/3 scoped discharge only; retain general row-order P1/P2 and isolation-seam coverage. AT-4 S3b independently requires valid identities and recomputation against actual corners. AS-1a, AS-3, AS-4, AQ-3, AR-2/3 carry. CA-4b/65D sourcePatch honesty not resolved here. Face hashes unset. B8/B9/B10 remain delegated; no owner decisions taken. No new stable event; resource observation non-stable.

## Recommendation — successor authority only; not started

Accept the exact pinned identity producer contract. Reject a new geometric key or preemptive renumbering because neither is supported by a failure. Reject general invariance, completeness or production claims. Keep the shared authoritative helper limitation explicit. Freeze the following next-turn scope, not its implementation or definition.

Historical successor (superseded by AU-6):

    NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-FACE-CYCLE-HASH
    Owner: runtime-free DEFN (S3a-2b-ii); freeze diff/manifest/TSV.
    Authority: Architecture_M6_CP3_TB_REV_242_Chain_Vertex_Identity_Independent_Review_20261208.md; CB283 identity contract; TB-REV-241 AT-5, AS-3/4.
    Do: derive both chain face-cycle hashes from actual certified corner identities with shared forward encoding. Independent forward reference; nonempty, row-aligned actual quads; discriminating wrong-hash, rotation and reversal witnesses. Change only row-14 unset-hash pins; retain identity witnesses.
    STOP: invalid identity, wrong or missing cycle hash, altered encoding, weakened guard, insertion. No production promotion.
    Then: CB/TB/REV -> S3b (P1, identity validity, recompute) -> default-path cycle hash (AS-1a) -> CA-6b -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch

Process limitations: initial direct policy/document reads preceded snapshot selection; corrected by verified snapshot. The local snapshot lacks Git history, so historical ancestry cannot be inferred from the local baseline. Cumulative tool ledger incomplete. The entry STATUS showed TB-EXEC-242 COMPLETE, so the canonical review receives the first start timestamp, not a fabricated resume timestamp. No successor work or project runtime occurred. Publication and cleanup remain subject to the final STATUS lifecycle.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | CP2, TB220, TB221 and TB241 prefixes match. |
| Decisive claims independently re-derived | Three pre/post blobs, 443 source paths, 58 raw/normalized/log/receipt comparisons. |
| Non-vacuity checked | Rows 51–58, as assessed above; shared-helper scope retained. |
| Prior obligations discharged/carried | AS-2/AT-2/3 scoped only; carried list above. |
| Stable accounting | 67/17/50; debt1/deferred81; membership 1215/API1283 unregistered. |
| New candidates/obligations recorded | Cost observation, no stable event; scope limitations recorded. |
| ORIENTATION currency line | TB-REV-242. |
| ORIENTATION §3 / §4 / §7 / §8 | Current review, witness reference, priority updated; no new defect pattern. |
| CHANGELOG | Review entry added. |
| ROADMAP | Current scope updated; no milestone move. |
| Selector manifest | No change or registration. |
| LESSONS | No new defect lesson. |
| Consolidation under CLEAN_UP_POLICY | CB282 superseded record folded verbatim, indexed with preimage and hash, live links resolved. |
| Successor frozen | M6-CP3-DEFN-P13-CHAIN-FACE-CYCLE-HASH; authority only above. |
| Turn boundary held | Review only; no product/test/fixture/build/selector mutation or binary execution. |
| review_check.py boundary | Product/test/fixture/build and selector checks PASS. Four local historical checks cannot pass without history; connector comparison independently confirms rewrite baseline 8b7299b43764a6ba3444e5bc774a2f1b65e99731 is ancestor (behind 0); all five durable headings preserved. Drift audit 0 errors, 3 authorized lifecycle warnings. Landing sizes pass. |
| `STATUS` lifecycle maintained | Entry 2026-12-08T08:28:00Z IN_PROGRESS; final beacon governs formal completion. |
| Pushed to origin, branch in sync | Publication requires verified dispatcher result, cleanup and final STATUS. This snapshot has no origin working tree. |


## Adversarial review (AU)

AU-0. TB-REV-242 is accepted as scoped to S3a-2b-i, with 58/58 rows. Its limits stand: row 54's authoritative reference shares the product helper; P1/P2 are sphere-only; the multi-component/sheet residual belongs to the isolation-seam turn.

AU-1 (cost census). The carried rows took +60.30 s. 61% of that (+36.75 s, rows 1–11) is in rows with no path to `assembled_mesh_source_provenance`; `build_region_quad_mesh` is its only src caller (`src/geometry/RegionQuadMeshChain.cpp:102`). Writer-reaching rows (12–14, 36–42) took +23.28 s, a similar percentage (+17.1% against +16.5%). The census does not attribute the increase to the identity writer; runner variance is the consistent explanation. TB-REV-242's "no causal verdict, no stable event" is confirmed. No cost obligation is opened.

AU-2 (design). In the chain, `assembled_mesh_quad_lineage` (`src/geometry/RegionQuadMeshChain.cpp:240`) writes face lineage before `assembled_mesh_source_provenance` (:246) publishes vertex identities. Nothing later writes the face hashes. The face-hash DEFN must therefore choose, and record under the standing rule, which writer computes the hashes after the identities exist. Candidates: a post-provenance step, or reordering so the lineage writer takes the published vertex lineage. Hashes must use the emitted corner order (`mesh.quads`, row-aligned; `src/geometry/AssembledQuadMeshGeometry.cpp:117-140, 655-660`). The S2 writer's accepted contract otherwise stays the same.

AU-3 (pre-existing defect). The default-path writers (`src/geometry/PureQuadCompletion.cpp:1776-1786, 3790-3808`) hash corner identities without checking `valid()`, so an invalid identity yields a plausible-looking hash. The chain face-hash writer must refuse, never hash, an invalid corner identity. The default-path fix goes to the default-path cycle-hash turn (with AS-1a). It is not a new stable event.

AU-4. `SurfaceCellCanonicalIdentity::hash()` (`include/directional/geometry/SurfaceCellOwnership.h:57-80`) folds only the sizes of the typed-authority collections, by design. A recomputed hash cannot detect corruption of typed-authority values. S3b must therefore require exact identity equality (`operator==`) between each stored corner identity and a recomputed one, in addition to recomputing and comparing the hashes. This extends AT-4.

AU-5. Chain quads have only consistent orientation (`src/geometry/CertifiedQuadComplexAssembly.cpp:289-316`, InconsistentOrientation), and the hash is forward-only. Whether the chain's orientation convention matches the default path's is unknown, so hashes of the same geometric quad could differ by reversal. Nothing compares hashes across producers today. The Certified-vs-D1 turn must pin the convention or compare orientation-aware. Recorded as an obligation.

AU-6 (realignment). The successor stays DEFN-P13-CHAIN-FACE-CYCLE-HASH, with its scope sharpened by AU-2 and AU-3. AU-4 is added to S3b, AU-3 to the default-path turn and AU-5 to Certified-vs-D1. No further split: the face-hash slice is one writer step plus its witnesses.

AU-7. Everything else is carried unchanged.

AU-8. The live block was shortened to fit the handoff cap; AU-2..AU-6 carry the full scope.

Decisions under the standing rule: AU-1 opens no cost obligation; AU-2 requires the writer choice in the DEFN; AU-3 refuse-not-hash; the AU-4/AU-5 assignments.

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-FACE-CYCLE-HASH
Owner: runtime-free DEFN (S3a-2b-ii); freeze diff/manifest/TSV.
Authority: TB-REV-242 record, Adversarial review (AU-2..AU-6); CB283 identity contract.
Do: write both chain face hashes after vertex identities exist (AU-2 writer choice), emitted corner order, shared forward encoding; refuse invalid corner identity (AU-3). Witnesses: independent reference, row-aligned quads, wrong-hash/rotation/reversal discriminators; flip only row-14 pins.
STOP: invalid identity hashed, encoding change, weakened guard, insertion.
Then (each step CB/TB/REV): CB-284/TB-243 -> S3b (P1, AU-4) -> default-path hash (AS-1a, AU-3) -> CA-6b -> isolation-seam -> degraded producers -> Certified-vs-D1 (AU-5) -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```
