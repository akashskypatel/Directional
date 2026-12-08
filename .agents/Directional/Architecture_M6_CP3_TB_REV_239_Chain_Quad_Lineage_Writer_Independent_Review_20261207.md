# M6-CP3-TB-REV-239 — independent chain quad lineage writer review (2026-12-07 UTC)

## Situation

40/40 frozen cases independently accepted; all 40 normalized logs match. S2 writer accepted on the pinned sphere and synthetic witnesses only: 5974 certified-region quad records, 5976 unchanged reference vertex records, exact row and region/local-quad ownership, transactional typed refusal. Both gates pass on the pinned product, but vertex identities and cycle hashes remain incomplete. No integrated caller, full gate, production acceptance, registration or promotion. Membership 1215; projected compiled API 1268, not registered. CP2 491/491; TB220 strict 1127/1127; TB221 prospective only; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No product, test, fixture, selector, benchmark, build or workflow edit. No successor work started.

## Background — immutable authority

- [Execution](Architecture_M6_CP3_TB239_Chain_Quad_Lineage_Writer_Execution_Report_20261207.md), [CB-280](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-240-folded-cb280-2026-12-08-utc), [manifest](gates/Architecture_M6_CP3_CB280_TB239_Chain_Quad_Lineage_Writer_Exact_Manifest.md). Semantic source `a1d497b194e48fc7ce99352ef713dbddc0139c73`, package `16112373691`, ZIP SHA-256 `99ef873a4cb06f73ac3ca82c5c7bcda4edd14f4caf598bbb061febf09e087be1`. 25/25 package hashes; source tar `2180214cdf87256e640c538555a315797d2a5045fb9d390d18b32f883060c958`, archive comment exact. Three executable modes 100755; five empty source status files; GMP/GMPXX linkage; compile/preflight exit 0; compile runtime false.
- Independent snapshot `1cf325146e13e9e5ba19dec214a89677fe93ef23`, run `47945809343`, job `147070942364`, artifact `16115422960`, ZIP SHA-256 `293b44157d5e006989ad7a261019f41ba3b0918ccf87c08862f8269e7dc31558`, tar `27db8d93e9ba56e8981f5b6ee127b9f2c2c650b8def12766519e03e00083dafb`; 6312/6312 internal hashes. All 443 archived source files match snapshot (175 src,156 include,69 tests,30 benchmarks,12 cmake and CMakeLists.txt). Remote compare confirms no product/build/test change between semantic source and snapshot.
- Runtime run `47942610682`, job `147060062302` success, event `c3a99408daca2793cf874abda8037ee0eba68c1f`; mailbox `m6-cp3-tb239-runtime` on `workflow-mailbox` pins source and event. Executor `e26f2a7915e5d1ca9ef152edd849d8ab6012dc78`; harness SHA-256 `1ad5487f9b80f5b60feae98bf90417c9cae17e6774bba793b6a3439805614559`. Result `16116200358`, ZIP SHA-256 `4c3e46c5c2cb7829ceb0569486de9912983f29ed768692420c98fcb38e71fbdf`; 125/125 hashes. Other workloads skipped. No executable run during review.

## Assessment

### 1. Exact source and execution

Frozen diff SHA-256 `f779dc40558967a159e1095e40973e450d86bf13b8b1ad0a626899fa5610052b`, manifest `8b322457bb089ed25ac6119635cc9df2075610bfbf80922fef7ec2b1026574cd`, TSV `03286eebe1822d8accf5b8e9c2f2b56280754b7767e45ea1bbf94fdafad235bf`. Reverse and reapply in a scratch copy independently reproduces all five pre and five post Git blob IDs in the manifest. Exact diff +419/-19. Header plus rows 1–28 match TB238 TSV `8b5b89072277a0992426e7f3f7895dc4f4525791017d4d45bbc8786fc0a3291b` byte for byte.

Independent comparator ZIPs: TB238 `16101434598`, SHA-256 `bc0f96b6466d0e7837f50124200ad1128871522fedbd9106f69ce634da3252cd` (164 hashes); TB221 `15834833236`, SHA-256 `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca` (2276 hashes). Normalize only elapsed milliseconds and CRLF. Reconstruct predictions from prior raw logs: 28 inherited TB238, seven renamed TB238 row 19 templates, five TB221 rows 1097/1102/1106/1108/1134. 40 unique identities; each binary/test/filter matches TSV, exit 0, exactly one named OK and one PASSED. All 40 raw and normalized SHA-256 values match ledger; independent normalized bytes equal prediction files. Pre/postflight true; compile/configure/relink/repair/benchmark false; no unexecuted row. Sum wall 386.59 s; max row 55.42 s; peak RSS 102228 KiB. Not a timing gate. No accepted-green loss on this scope.

### 2. Writer and witness review

`AssembledQuadMeshGeometry.cpp:535-625` checks counts, four in-range vertex indices, exact support region mapping and unique region IDs, and each ordered quad corner's certified complex vertex origin. It builds local records first and returns a typed refusal before publishing any partial mesh. Successful output sets sourcePatch=0, backend CertifiedRegionAssembly, outputQuad=row and operationLocalQuad=q with the region ID. Cycle hashes stay zero; no claim of completeness. `RegionQuadMeshChain.cpp:232-249` certifies separation, calls the writer, then calls the vertex provenance writer. Gate and digest code unchanged. The chain is not yet integrated into RemeshPipeline.

Row 13 reads a genuine pre-writer mesh to preserve vertex-then-quad gate refusal; row 14 proves 5976 unchanged reference vertex records, 5974 quad records (6×985 + 2×32), exact ordered corner origins, unique (region, q) and all row/backend/sourcePatch fields. Both mapped flags true, paired=false, both extracted gate results valid. The origin oracle shares the writer predicate but not offset arithmetic; row 29 independently pins literal positive records. Rows 30–34 reach the writer and refuse swapped support order, rotated quad, repeated region (with adjusted origins), unknown region (with same local IDs) and count mismatch. Row 35 pins region encoding round-trip including out-of-range rejection. Five prior sphere guards preserve composition, exact budget, source positions, ownership and separation refusal. No direct isolated witness for malformed corner count or out-of-range mesh index; static checks exist and these are not new scoped runtime claims. No direct reuse-path witness at PatchDescriptor.cpp:2898. The actual changed completion digest is not pinned; no equality claim for it. S3a and S3b remain required before lineage completeness can be asserted.

### 3. Accounting and carried obligations

Independent SHA-256: CP2 header+491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`; TB220 exact prefix of TB221. No membership, stable or debt movement. AN-4: retain TB221 row 1134 silence discrepancy, TB213 RED, historical STOP and production RED. AM-3 S1 pinned; AM-4 exact source resolved; AM-1 row13/14 scoped discharge; AM-2 S3 carry. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex and quad now pinned, integrated validation open; AI-4 unchanged. AJ-1/2/3/5 pinned; AJ-4 actual quad mapping scoped discharge. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity and :2898 direct witness open; AG-3/CA-4b deferred until aggregate caller; AG-4/5 census complete; B7 insertion open. CA-5a/6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V remain open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 remain open. Four residual production quality failures (reverse P95/max, field P95, size P95). AP-1 pinned gate invariants accepted; P1 competing failure precedence and region -2 witness assigned S3b. AP-2 valid=true is not completeness. AP-3 direct writer witnesses scoped discharge; AO-3 shared predicate limitation retained. AO-4/AP-4 sequence retained. Exact S1 tag/framing oracle remains required before promotion or encoding change. No full gate, insertion or production acceptance.

## Recommendation — successor authority only; not started

Use the S3a/S3b split fixed by AP-2/AP-4. Reject combining completeness with default-path repair: existing phase-front and recovery zero hashes would be rejected before their producer is fixed. Do not accept zero/fabricated hashes as identity evidence. The following is the bounded next definition task, not implementation authority.

Superseded by Adversarial review (AQ); see NEXT_TURN there.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | §§1,3: TB238/TB239 and CP2/TB220/TB221 exact prefix. |
| Decisive claims independently re-derived | Exact source inventory, ten pre/post blob IDs, 40 raw/normalized logs and outcomes, source and witness checks. |
| Non-vacuity checked | §2: direct synthetic positive and five refusal cases, independent literal mapping and region round-trip, sphere shared-predicate caveat. |
| Prior obligations discharged/carried | §3, no new stable event or full gate. |
| Stable accounting | 67/17/50, debt1/deferred81, membership1215; projected API1268 unregistered. |
| New candidates/obligations recorded | No new observed regression; existing P1 routed to S3b, all carry listed. |
| ORIENTATION currency line | TB-REV-239 2026-12-07. |
| ORIENTATION §3 / §4 / §7 / §8 | Scoped acceptance, fixture reference update and S3a priority; no new defect pattern. |
| CHANGELOG | Current review entry; historical CB279 link remapped. |
| ROADMAP | Current position, no checkpoint transition. |
| Selector manifest | n/a, no registration or promotion. |
| LESSONS | Existing lessons 160/170/171 apply; no new pattern. |
| Consolidation | CB-279 verbatim folded into D3, exact filename/hash and live links preserved. |
| Successor frozen | `M6-CP3-DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER` only; falsifiers and STOP above. No DEFN work started. |
| Turn boundary held | No runtime or product/test/selector mutation. |
| review_check.py boundary | Product/build/selector checks PASS against synthetic snapshot base; four historical rewrite checks FAIL because baseline Git object 8b7299b43 is absent. Full historical ledger audit unavailable; current CHANGELOG append/link remap and unchanged LESSONS inspected. |
| STATUS lifecycle maintained | Entry 23:34:45Z after EXEC complete; final beacon only after transport/cleanup. |
| Pushed to origin, branch in sync | Verify exact remote commit and cleanup before final beacon; snapshot has no remote-tracking history. |

Procedural limitations: initial direct policy/handoff reads preceded snapshot selection; exact verified snapshot then supplied source authority. Full start-checklist and cumulative tool-call count cannot be attested; relevant named Library skills not located. Snapshot marker cleanup requested after snapshot acquisition rather than at creation. Initial connector argument and synthetic local Git ownership errors corrected. No weakening of product, test or acceptance criteria.

Documentation drift audit: 0 errors; four warnings (orientation 24317 B, and authorized review maintenance of handoff, orientation and roadmap). Other durable headings and protected policy/selector files preserved. No workflow or product changes.


## Adversarial review (AQ)

Static review at origin `05e685ad5`. Citations checked against source.

**AQ-0 Accepted.** Confirmed: the five post blobs at HEAD (29f4672a, 7817eb7b, 3fb5d1ff, c1fa5834, 0818db58), and only those files changed in `src`, `include` and `tests` since `1f777ef76`. The refusal helper uses `ASSERT_NE(nullptr, failure)` and then checks reason, region and quad (`tests/SurfaceCellTracingDisplayTests.cpp:11642-11652`); row 29 checks literal records. CB-279 is folded verbatim into D3 (`.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md`, heading at :10351; sha `e33697ac…`), with no dangling links. The 40/40 acceptance stands.

**AQ-1 Split S3a (design).** The recommended S3a conflicts with the existing typed authority.
- `PureQuadVertexLineage` already carries `stitchIdentity` and `authoritativeIdentity` (`include/directional/geometry/PureQuadCompletion.h:292`, `:297`), derived by `canonical_lineage_stitch_identity` (`:771`; `src/geometry/PureQuadCompletion.cpp:2842`), `typed_lineage_stitch_identity` (`cpp:2819`) and `canonical_authoritative_identity` (`h:778`; `cpp:3265`). The aggregate rebuild uses them (`src/pipeline/RemeshPipeline.cpp:17287`, `:17295`, `:17384`).
- `typed_lineage_stitch_identity` returns invalid unless `sourceTopologyRegions`, `sourceIsolationSheets`, `sourceCharts` and `sourceSupport` are present (`PureQuadCompletion.cpp:2828`). The chain vertex writer `assembled_mesh_source_provenance` (`src/geometry/AssembledQuadMeshGeometry.cpp:423-530`) sets only `sourcePoint`, `sourcePatch` and `sourceSupport` (`:525-528`). The gap is typed authority on chain vertex lineage, not a new identity encoding.
- The cycle encoding exists once as `pure_quad_detail::canonical_quad_cycle` and `stitch_cycle_hash` (`PureQuadCompletion.cpp:148`, `:169`), and again as `canonical_aggregate_quad_cycle` and `aggregate_stitch_cycle_hash` (`RemeshPipeline.cpp:17195`, `:17213`).
- **Correction to AQ-1 as dispatched.** "Every caller passes reversed=false" holds for the cited sites (`PureQuadCompletion.cpp:1777-1783`, `:3802-3807`), not for all callers. `:2993-2994` computes forward and reversed and takes the minimum. S3a-2 must reuse the encoding including that rule and must not add a third copy.
- Decision (owner delegation, single typed authority): split into S3a-1 (typed authority for chain vertex lineage) and S3a-2 (identities and cycle hashes through the existing derivations). Rejected: one combined S3a (two falsifier sets, larger CB); a new identity encoding (duplicate authority, contrary to `h:765-768`).

**AQ-2 Design hazard.** `stable_patch_owner` returns `patch.sourcePatch` when it is >= 0 (`PureQuadCompletion.cpp:2588`). The chain sets `sourcePatch=0` on the mesh and every record, so 0 is a fabricated owner. `typed_lineage_stitch_identity` keys interior vertices on `{patchOwner, localVertex}` and boundary vertices on `{localVertex}` (`:2832-2834`); applied unchanged, it yields row-index identities and would collide with real patch-0 identities after merge. S3a-2 must derive identities that are invariant under output-row permutation, come from certified origin or typed authority, and never use the fabricated `sourcePatch`. The honesty of `sourcePatch=0` goes to CA-4b and 65D.

**AQ-3 Test.** Row 14 pins `canonicalStitchCycleHash == 0U` and `canonicalAuthoritativeCycleHash == 0U` (`tests/SurfaceCellTracingDisplayTests.cpp:7182-7183`) and asserts no identity validity. S3a-2 replaces those pins with valid-identity and exact-hash assertions recomputed through the shared encoding. Every other row-14 assertion stays. S3a-1 does not touch them.

**AQ-4 Carry.** Everything else in TB-REV-239 §3 is unchanged, including P1 to S3b and the `:2898` reuse witness.

**NEXT_TURN** (identical in this section, the handoff Mandatory block and TODO.md's first fence):

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY
Owner: runtime-free DEFN (S3a-1); -fsyntax-only allowed. Freeze an exact diff, manifest and TSV for CB-281; do not implement.
Authority: TB-REV-239 record, Adversarial review (AQ-1..AQ-4); TB-REV-238 AP-2/AP-4; DESIGN single typed authority.
Do: specify how the chain vertex lineage writer (assembled_mesh_source_provenance) publishes sourceTopologyRegions, sourceIsolationSheets and sourceCharts for each chain vertex, taken from the chain's existing owner-validated per-vertex authority (no new authority source), with a typed transactional refusal when any of them is missing or ambiguous. Keep the S2 quad records, sourceSupport, sourcePoint, vertex count and order unchanged. Do not set stitchIdentity, authoritativeIdentity or cycle hashes (S3a-2). Witnesses: per-vertex equality with the chain's validated chart sets on the pinned sphere; synthetic refusal with no partial write; all 40 TB239 rows carried.
Falsifiers: authority from position, row or hash; a new encoding or second authority path; changed S2 or vertex reference fields; row-14 hash pins altered; a weakened or lost guard.
STOP: authority ownership unresolved -> choose the recommended design-conforming option and record it; no gate, enum, digest or RemeshPipeline change; no identity or cycle-hash work.
Then: CB-281/TB-EXEC-240/TB-REV-240 -> DEFN-P13-CHAIN-VERTEX-IDENTITY-AND-CYCLE-HASH (S3a-2; reuse the existing derivations and encoding; no sourcePatch key) -> CB/TB/REV -> DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b incl. P1) -> CB/TB/REV -> DEFN-P13-DEFAULT-PATH-CYCLE-HASH -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 delegated; CA-4b and sourcePatch honesty if aggregate caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
