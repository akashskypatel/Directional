# M6-CP3-TB-REV-238 — independent quad lineage gate invariants review (2026-12-07 UTC)

## Situation

Accept the frozen record-invariant slice only. 53/53 selected tests independently verified; all normalized logs match. Both completed-output lineage gates enforce row identity, exact backend/region agreement and unique certified (region, local quad) pairs. Scope only: no writer, integrated caller, production acceptance, full gate, or promotion. Membership 1215; projected compiled API 1261, not registered. CP2 491/491; TB220 strict 1127/1127; TB221 prospective only; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. Reuse path, CA-4b, S2/S3 and precedence-coverage carry remain open. Review is runtime-free; no product, test, fixture, selector, benchmark, workflow or build changes. No successor work started.

## Background — immutable authority

- [Execution](Architecture_M6_CP3_TB238_Quad_Lineage_Gate_Invariants_Execution_Report_20261207.md); [compile record](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-239-folded-cb279-2026-12-07-utc); [exact manifest](gates/Architecture_M6_CP3_CB279_TB238_Quad_Lineage_Gate_Invariants_Exact_Manifest.md). Candidate 16099306742, semantic source `81d05f860f41f20756c2e336fe9387b9079720c2`, ZIP SHA-256 `791f7c77e3bd0fb25ec381793d5d66c3a1133f6392ea2775df3269405ca9c499`, exact 25-entry manifest `ecabc68708ec7515360b068d4d654afd57ba7972083f67e5c86af12d22640db4`. Archived source SHA-256 `49dbf99b1a6195c2d5357d8dead9aee3603c84b7075846fafdc3c660c85c49c5`, tar comment equals source SHA. Compile-only three targets, archive modes 100755, GMP/GMPXX link evidence, five empty source status records. No executable run in this review.
- Runtime run `47916535081` job `146968145466` success; compile, noop, drive apply skipped. Event `d097ffa809078c8070bdbe547e7917dfed406672`; authoritative mailbox `m6-cp3-tb238-runtime` on `workflow-mailbox` matches event/source. Result `16101434598`, ZIP `bc0f96b6466d0e7837f50124200ad1128871522fedbd9106f69ce634da3252cd`, exact 164-entry manifest `ff0474b2a25efb316e5eaecdeed814a3128fc2b6748b36d0daaf216a76e8f69c`. Harness log `16101519738`, ZIP `88537d0c6c9692e8bf80ea2954e0d857f4a643242e014443c8d3fe0f58b0c214`. Executor `7a8fd4250c09c9b4e41154b4195718ab566602a9`; harness SHA `ee106bb137b938f0728cebe025307a73035e9dd6b0a7be9e78c92efcfe395f37`.
- Independent snapshot `94ff524da822c3bdf7a5650e77c8f9f85ce5c447`, run 47924873062, job 146997542511, artifact 16104734773, ZIP `bc0f5fab30564f4d194cb03fcf214b798aba4696eb7cdd93ee75f0df7d243ea1`; 6305/6305 file hashes verified. Source equality: 175 src, 156 include, 69 tests, 30 benchmarks, 12 cmake and CMakeLists.txt = 443 files. Frozen manifest, slice, prior slice, full TB221 TSV and diff hashes match both source archive and snapshot.

## Assessment

### 1. Source and exact execution

Reversed the frozen diff in the archived source copy, verified all three pre/post full Git blob hashes, then restored the diff. Header `f8280ad51fc68bc6e44355ffa2bc7fb0d34718eb` -> `1c07b56f6f7ede8e93e3288f07b051102e1646e7`; implementation `cfbd3653f383029d5dc5a861c1a3a35a98647b36` -> `deb653aff4c480679bfcf1ec3a2049369d03dbca`; test `ef5559e4387542456ea8a8c1720005070c934e61` -> `dead214bcfcad2bf994852c950efaf34b553622b`. Frozen diff `7c8d8e89a58e70aaadd1ce672145d85c6dbc0ebd7bc4a6b047427106e64a80ff` (+137/-3); manifest `68ce67cd66d537c43fa9fe3104665b5add215a802df4fe7908e29dc1d28165d5`, slice `8b5b89072277a0992426e7f3f7895dc4f4525791017d4d45bbc8786fc0a3291b`; first 18 rows byte-identical to TB237 TSV `ecab2f826be131687c969d680c8092f9efc84a9656cc33ea8f3d9760aec339ef`.

Reopened comparator ZIPs TB237 16089542446 (57 entries), TB221 15834833236 (2276), TB227 15946492790 (99); exact ZIP/manifest/file inventories match. Independent line-by-line normalization removes only gtest elapsed fields and CRLF. Re-derived each expected log from prior raw bytes, not from the TB238 prediction files: 18 TB237 inherited; 8 renamed TB227 silent templates (19–26); 2 TB221 direct rows (280,169); 25 TB221 completion guards selected by suite and binary. All 53 unique identities and binary/filter commands match, exactly one RUN/OK/PASSED record each, no fail or skip, exit 0. All raw SHA-256 and normalized SHA-256 match ledger; expected and stored predicted bytes equal; no missing or extra cases. Resource records match: summed per-process wall 254.90 s, maximum 47.01 s, peak RSS 101644 KiB (not a production or timing gate). Boundary pre/postflight true, compile/configure/relink/repair/benchmark false, unexecuted empty. 53/53 PASS and match; no STOP or premise miss. The 25 guards are not a reuse-path witness.

### 2. Invariants and non-vacuity

`PureQuadCompletion.cpp:4323-4390`: one shared file-local helper checks every row index first, then exact region/backend coupling (CertifiedRegionAssembly requires nonnegative region; all other backends require exactly -1), then a set of `(region, operationLocalQuad)` for certified rows. Both gates preserve existing missing-vertex, missing-quad and paired precedence; the pure gate additionally preserves sourcePatch equality and optional paired rejection. `valid()` remains unchanged. Record failures set `valid=false` with the specified typed reason; mapped flags retain their former count/validity meaning. No digest or writer change. AO-1/AO-2 gate gap discharged for these inputs only.

`SurfaceCellTracingDisplayTests.cpp:11477-11559`: row 19 allows repeated q across regions and a Pattern backend; 20 swaps outputQuad labels (still a permutation), 21 changes region to duplicate (0,0), 22 omits the certified region, 23 adds a region to Pattern. Both gates check exact failure and false validity, not only status. Empty vertices/source faces isolate this contract, not geometry. Row 20 tail removes one record and proves count precedes row failure. Rows 24–26 preserve paired boundary reject/diagnostic and count refusal; 12–14 preserve the vertex then quad refusal/control. Rows 27–28 preserve the pinned phase-front and disconnected aggregation regressions. No direct witness for other-backend negative sentinel other than -1, pairwise precedence among record checks, or simultaneous vertex/paired plus record error. The frozen DEFN's claim that every negative fails on misordering is false; correct that sentence in place while retaining normative precedence. **TB-REV-238-P1** non-stable coverage carry: require conflicting invalid fields and exact reason order (row, coupling, duplicate) plus prior vertex/count/paired precedence and region -2 refusal when the next authorized gate-test change occurs. Do not edit tests in Review. Static source verifies the required order now; this gap does not contradict the frozen observed results. No weakening or invented runtime proof.

### 3. Writer census and limits

Phase-front `RemeshPipeline.cpp:9216-9229` writes one lineage per output row; stitch `PureQuadCompletion.cpp:3775-3808` resets outputQuad from the destination size; per-patch owner `:1740-1786` reconstructs row-aligned records; source-grid recovery `RemeshPipeline.cpp:11995-12050` writes current output index. All current noncertified writers preserve region=-1. `PatchDescriptor.cpp:2898` reuse route remains unproved at runtime; RED reuse tests are not accepted green and 25 passing guards do not demonstrate reachability. Keep its direct witness open. The aggregate merge adds the face offset to nonnegative outputQuad (`RemeshPipeline.cpp:18968-18990`); region identifiers are local to each component. Do not infer global certified `(region,q)` uniqueness from row 28; CA-4b needs component-qualified identity if a certified aggregate caller exists. No certified chain writer or integrated pipeline acceptance follows from these tests. AO-3 origin oracle and AO-4 sequence carry forward.

### 4. Accounting and obligations

Re-hash CP2 header+491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`, TB220 1127 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`, TB221 1134 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`, exact TB220 prefix. Membership 1215; 1261 projected API, not registered. Stable 67/17/50, debt1/deferred81. CP2 491/491 and TB220 strict 1127/1127 remain; no new stable regression or produced-witness debt. AN-4 carried (as applicable, pinned acceptances remain bounded): Preserve TB221 row 1134 silence discrepancy, TB213 RED, historical STOP, all production RED evidence. AM-3 S1 accepted only; AM-4 resolved for exact source. AM-1 row 13 retarget pre-writer and row 14 actual writer expectations remain. AM-2 and S3 carry. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex portion only; AI-4 unchanged. AJ-1/2/3/5 pinned only; AJ-4 actual quad mapping open. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity; AG-3/CA-4b deferred until aggregate product caller; AG-4/5 census complete; B7 insertion open. CA-5a/CA-6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 and all standing obligations remain open. Four residual production quality failures remain (reverse P95/max, field P95, size P95). No production acceptance.

## Recommendation — exact successor, not started

Superseded by AP-4 (below): the NEXT_TURN in this section is not the successor.

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER
Owner: runtime-free S2 DEFN only; freeze writer diff, exact manifest and test slice; no implementation, build or runtime.
Authority: Architecture_M6_CP3_TB_REV_238_Quad_Lineage_Gate_Invariants_Independent_Review_20261207.md; TB-REV-237 AO-3/AN-4; DESIGN A8 and completed lineage; frozen S1 and gate-invariants contracts.
Do: define one region int <-> NetworkRegionId mapping; sourcePatch=0 before vertex writer; derive 5974 real face records (6x985 + 2x32), CertifiedRegionAssembly; check each quad's cyclic corners against the named support disc and certified complex vertex origins, not the writer's offset sum. Prove exact-once (region,q), preserve 5976 reference vertices, transactional refusal. Retarget rows 13/14 without weakening pre-writer and real-writer claims. Predict both mapped flags true, paired=false and gate valid=true on pinned sphere only; complete lineage still requires S3. State the changed unpinned completion digest, preserve S1 encoding and carry the reuse, CA-4b and precedence witness gaps.
Falsifiers: wrong row, missing or duplicate region/q, swapped region blocks, rotated quad, reused q, sourcePatch/backend misuse, changed vertex reference, lost gate-order/synthetic control, fabricated identity/hash, partial refusal or lost inherited claim. R4 tag/R25 framing require exact encoding evidence.
STOP: ambiguous ownership semantics, unproved refusal, weakening gate/tests, hashing unset identity as authority, insertion/RemeshPipeline wiring, B8/B9/B10, CA-4b aggregate hoist, full gate, hidden TB213 RED, timing or promotion.
Then: CB-280 -> TB-EXEC-239 -> TB-REV-239 -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | §4 CP2/TB220/TB221; frozen prefix equality. |
| Decisive claims independently re-derived | §§1–3; exact inventories, 443 source files, six blobs, 53 logs/commands/resources. |
| Non-vacuity checked | §2; coverage correction and exact residual. |
| Prior obligations discharged/carried | §§2–4; AO-1/2 gate gap discharged, AO-3/4 and AN-4 carried. |
| Stable accounting | 67/17/50, debt1/deferred81; CP2 491/491; TB220 1127/1127; membership1215. |
| New candidates/obligations recorded | TB-REV-238-P1 non-stable coverage carry; tracker and DEFN correction. |
| ORIENTATION currency line | TB-REV-238 2026-12-07. |
| ORIENTATION §3 / §4 / §7 / §8 | Current receipt, witness reference, priorities; no new general defect pattern. |
| CHANGELOG | One current review entry. |
| ROADMAP | Update current position, no checkpoint transition. |
| Selector manifest | n/a, no registration or promotion. |
| LESSONS | Existing lessons 160/170/171 apply; no new pattern. |
| Consolidation | CB-278 verbatim folded into D3 with exact original filename/hash and live links repaired. |
| Successor frozen | M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER; above falsifiers and STOP; DEFN not started. |
| Turn boundary held | No runtime or product/test/selector mutation. |
| review_check.py boundary | Product/build/selector checks PASS against synthetic snapshot base; four historical rewrite checks FAIL because required baseline Git object 8b7299b43 is absent. Ledger audit also cannot verify its three historical baseline checks; current CHANGELOG append and unchanged LESSONS inspected. |
| STATUS lifecycle maintained | Entry 21:35:41Z after EXEC complete; final beacon only after transport/cleanup. |
| Pushed to origin, branch in sync | Confirm exact remote commit and cleanup before final beacon. Snapshot has no remote-tracking history; local git status -sb cannot prove origin sync. |

Documentation drift audit: 0 errors, five warnings (handoff 16086 B, orientation 24157 B; protected-change warnings for handoff, orientation and roadmap under authorized review closeout). No policy/selector changes. Procedural limitations: initial direct document reads preceded explicit snapshot mode; later exact snapshot used. Timer began after first Library read. Full start checklist and cumulative tool ledger not attested. Initial connector argument and local synthetic Git ownership/hash-prefix errors corrected; no product execution or safety rejection at evidence review. Historical Git baseline absent from downloaded snapshot, no clone; do not infer full historical audit. Current snapshot-derived patch verifies touched paths and preservation.


## Adversarial review (AP)

Static review at origin `7a10ab83c`. Citations re-checked against source. Corrections: `rebuild_aggregate_output_identity_caches` is defined at `src/pipeline/RemeshPipeline.cpp:17235` and called at `:19233` (earlier cited as `:17247`/`:19245`, which are a return line and a counter read). The vertex `valid()` is `include/directional/geometry/PureQuadCompletion.h:311-317`.

**AP-1 (accept TB-REV-238 on its pinned scope).** 53/53 PASS and the census holds. The DEFN misordering sentence was corrected in place (`Architecture_M6_CP3_DEFN_P13_Quad_Lineage_Gate_Invariants_20261207.md:176`). TB-REV-238-P1 (coverage carry for precedence and region -2) has no owner turn: "next authorized gate-test change" would never arrive, because S2 changes no gate tests. P1 is routed into S3b below.

**AP-2 (valid=true does not mean complete lineage; DESIGN :804, A8 :235).**
- No gate reads cycle hashes or vertex identities (`src/geometry/PureQuadCompletion.cpp:4323-4354` and `:4356`; none in `:4300-4370`). `PureQuadVertexLineage::valid()` (`PureQuadCompletion.h:311-317`) checks only the output index and the source point or feature interval. Presence checks exist only inside ownership and stitch (`PureQuadCompletion.cpp:1718-1720`, `:3283`, `:3607-3609`).
- The phase-front writer (`src/pipeline/RemeshPipeline.cpp:9216-9229`) and source-grid recovery (`:11995-12050`) ship both cycle hashes as 0 into the gate at `:14488`. Recomputation happens only on the component path (`rebuild_aggregate_output_identity_caches`, `RemeshPipeline.cpp:17235`, called at `:19233`).
- Only per-patch ownership (`PureQuadCompletion.cpp:1770-1782`) and stitch (`:3795-3807`) compute them.
- Consequence: completion acceptance on the default pipeline path already certifies lineage whose cycle hashes are zero. This predates this work, and the S2 chain would inherit it.
- Decision (owner delegation): (a) S3 splits. **S3a** is the chain identity and cycle-hash producer. **S3b** is backend-scoped completeness in the gates: `CertifiedRegionAssembly` records must carry cycle hashes equal to a recomputation from the corner vertex identities, with typed failures, plus the P1 precedence and region -2 witnesses. (b) A later slice, **DEFN-P13-DEFAULT-PATH-CYCLE-HASH**, censuses and repairs the phase-front and source-grid zero hashes; only then can completeness be required for every backend.
- Rejected: requiring nonzero hashes for all backends now (rejects the default phase-front and source-grid paths before they are repaired); leaving the gate as is (`valid=true` keeps certifying incomplete lineage).

**AP-3 (the S2 writer must be testable on its own).** `build_region_quad_mesh` (`src/geometry/RegionQuadMeshChain.cpp:102-105`) keeps `supports` and `complex` as locals (`:206`). The vertex writer `assembled_mesh_source_provenance` (`src/geometry/AssembledQuadMeshGeometry.cpp:423`, called at `RegionQuadMeshChain.cpp:240`) does not receive the supports. S2 must therefore define the quad-lineage writer as a function of supports and complex (and mesh if needed), called in the chain Mesh stage between `:232` and `:240`. Synthetic supports must exercise its refusal and each falsifier (swapped region blocks, rotated quad, reused q, unknown region id, count mismatch) at runtime. Writer refusal must not again be static-only, as at REV-236 AK-3. The sphere oracle uses `complex.vertices[].origins` (AO-3).

**AP-4 (realigned sequence).** S2 DEFN → CB-280 → TB-EXEC-239 → TB-REV-239 → S3a identity DEFN → CB/TB/REV → S3b completeness-gate DEFN → CB/TB/REV → DEFAULT-PATH-CYCLE-HASH DEFN → CB/TB/REV → hard-feature scope (incl. CA-6b) → isolation-seam → degraded producers → Certified-vs-D1 → 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch. Carried unchanged: everything in TB-REV-238 §4, plus the `:2898` reuse witness and CA-4b.

The full S3b and default-path scopes are in AP-2 and AP-3.

**NEXT_TURN** (identical in this section, the handoff Mandatory block and TODO.md's first fence):

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER
Owner: runtime-free S2 DEFN only; freeze writer diff, exact manifest and test slice; no implementation, build or runtime.
Authority: Architecture_M6_CP3_TB_REV_238_Quad_Lineage_Gate_Invariants_Independent_Review_20261207.md (AP-1..AP-4); TB-REV-237 AO-3/AN-4; DESIGN A8 (:235), :804; frozen S1 and gate-invariants contracts.
Do: one region int <-> NetworkRegionId mapping; quad-lineage writer as a function of (supports, complex[, mesh]) called in the chain Mesh stage (RegionQuadMeshChain.cpp :232-:240); sourcePatch=0 before the vertex writer; 5974 CertifiedRegionAssembly records (6x985 + 2x32), outputQuad == row; transactional refusal. Sphere oracle from supports[].disc.quads and complex.vertices[].origins, never the offset sum; exact-once (region,q); 5976 reference vertices preserved. Synthetic-support runtime witnesses: positive, refusal, swapped blocks, rotated quad, reused q, unknown region, count mismatch. Retarget rows 13 (pre-writer) and 14 (real writer: both mapped, paired=false, gate valid=true) without weakening. State the changed unpinned digest; cycle hashes stay 0.
Falsifiers: also changed vertex reference, fabricated identity/hash, lost inherited claim or gate-order control, changed unset-region digest.
STOP: ambiguous ownership, static-only refusal, weakened gate/tests, RemeshPipeline wiring, B8/B9/B10, CA-4b hoist, full gate, hidden TB213 RED, timing or promotion; at decision points choose the recommended design-conforming option and record it.
Then: CB-280 -> TB-EXEC-239 -> TB-REV-239 -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3a) -> CB/TB/REV -> DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b incl. P1) -> CB/TB/REV -> DEFN-P13-DEFAULT-PATH-CYCLE-HASH -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 delegated; CA-4b if aggregate caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
