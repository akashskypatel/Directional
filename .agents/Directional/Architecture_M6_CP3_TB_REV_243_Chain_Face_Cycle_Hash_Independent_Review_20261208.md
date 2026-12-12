# TB-REV-243 — Independent chain face cycle hash review (2026-12-08 UTC)

## Situation

**ACCEPTED — S3a-2b-ii only.** 62/62 independently accepted; all normalized logs match. S3a-2b-ii only. S3b, default-path hashes, integrated caller and production remain open. Membership 1215; projected compiled API 1287, not registered. CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED; production `accepted=false`; route B open. No full gate, registration, promotion or insertion.

## Background

- [Execution](Architecture_M6_CP3_TB243_Chain_Face_Cycle_Hash_Execution_Report_20261208.md), [CB-284](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-244-folded-cb284-2026-12-08-utc), [frozen manifest](gates/Architecture_M6_CP3_CB284_TB243_Chain_Face_Cycle_Hash_Exact_Manifest.md), [prior review](Architecture_M6_CP3_TB_REV_242_Chain_Vertex_Identity_Independent_Review_20261208.md).
- Independent snapshot source/event `4a3b037a8d114590f81375cd1ce3b393a8392647`, run `48045913556`, job `147407138148`, artifact `16159664554`, ZIP `d99ba2d1011e2f646c8dde158b696144a7321e5dcd6bb32fc7aa5ba7e554d9e9`, source archive `d37ed27fe559ecdd4e4daf478f167de6a4ed6ceeb01c6836725eafe439a68b84`, 6341/6341 file checks. Source snapshot only.
- Compile source `4ce15643286d40c20bad9bbe7a80471ab0032fb4`, run `48034158599`, job `147366842285`, artifact `16155931880`, ZIP `58f14425e0d691715fb24ebd05b6d209b2859a78d589c96d72bf952ece5703e6`, manifest `417598bd4c6d28cfae8d7e5ce270cf80a5174abf582bad32beb6c05a565d557b`, archive `22e342c7464f36aaecd9d4040506d2d31faa52c743dc281cebe8579f79d7ba6c`. 25/25 checks and 443 product/test/benchmark/build paths match current snapshot. Three executable modes 100755; five empty source-status files, zero exits, GMP/GMPXX links, no runtime.
- Runtime run `48038053350`, job `147380071724`, source as above, executor `97b62bc1f95f1afb315ae2435c143ba13d29ee93`, event `0430f0f38eaa5b2aa2b06f29bdf4a239dc05c2a1`. Result `16158925072`, ZIP `1045cf4bf6b61873eaa4221184643ea4d202b9b125cb15fe49c602c3108fb955`, manifest `d645ea7e6d5eb21a642a3fad0f8d303ca10d6f9faf008f19cf17f4b5a18d561e`, 191/191 exact inventory. Harness `16158591750` ZIP `19c0531cda5d5f7810b18284e92821f8b199dcf1c2a0143e703076b94d959014`; wrapper `16158083004` ZIP `ce9ef658528aa456ada422187c04832ffcc1bd084ffc8a21374588c6fc88138c`; both match report. TB242 result `16146857356`, ZIP `8d9f81f764212c0df83dfd67132f407abdb829d80a80df7328bb07738604b237`, manifest `1e7a724d708114603faaa35abe53189ac76d6634e2a11be99af527833ffc7a8a`, 179/179 exact inventory.

## Assessment

### Evidence and boundary

Exact manifest SHA-256 `80cd5e8f779e9a985a92e87377f54b0b516c9176fa84379a3023f281a77c3d01`; TSV `832e0b422a873dee214737c2f8dced1b16101a3d36cba4cfc0e4772f1eb7663b`; header plus 58 rows exactly equal TB242 (`f673b33da4a68eb1c4013fea7b6576175c12b65f07f47bb6f67024916d46ffd6`). Frozen diff `b8c4a377e597d826a448e37dd9bc31e82bcf2d9120c87b1140a57c9cb53c928f`, 28000 bytes, +417/-19. Reverse and forward apply checks reproduce all five pre/post blobs. Separate read-only comparison of earlier raw logs, renamed row54 template for new rows, all literal predictions, each raw and normalized digest, exact binary and filter, process exit, single RUN/OK/PASS, absence of SKIP/FAIL, elapsed time, peak resident memory and harness ledger yields 62/62. 55 API, four producer and three completion tests. No project runtime or compile in this review. Immutable preflight/postflight PASS; no gate enlargement.

Total time 542.32 s; 491.65 s carried versus 580.57 s (-15.32%), four new 50.67 s. Maximum 47.07 s (row 5), peak 106404 KiB versus 106468 KiB. No 600 s STOP. No controlled causal performance verdict or new stable event.

### Source and non-vacuity

- AU-2: `src/geometry/AssembledQuadMeshGeometry.cpp:685–732` derives both hashes in a separate post-provenance writer, using emitted corner order and distinct stitch/authoritative arrays. It checks row counts, row binding, four corners, in-range vertex references, vertex row binding and both identity validity predicates. It copies mesh state before writing and returns only typed failure with locus on refusal. `src/geometry/RegionQuadMeshChain.cpp:240–260` orders S2, vertex provenance and face hashes, before publication; failure is at Mesh stage. The chosen post-provenance step preserves the accepted S2 writer contract; reordering S2 was unnecessary.
- Shared encoding `PureQuadCompletion.cpp:166–195` selects the least forward cyclic rotation; unsigned FNV-style fold uses offset 1469598103934665603 and prime 1099511628211. It does not canonicalize reversal. No shared encoding change. `SurfaceCellOwnership.h:34–100` includes typed collection lengths but not their actual values in the hash. Exact equality includes values. Therefore hash equality cannot certify typed authority.
- Row14 changes only the chain unset-hash pins to nonzero. Row29 keeps S2 zero pins. Row42 compares S2 and provenance records, keeps zero hashes at those steps, and compares chain nonhash fields and direct-writer hashes. Existing vertex provenance checks remain. These pins distinguish writer order from unrelated schema or provenance changes.
- Row59 checks all 5974 actual quads against an independently unrolled forward fold, with 5976 vertex rows, nonempty counts, row binding, four corners and both valid identities. Both hashes nonzero and equal the references. The reference shares identity comparison and validity semantics; it does not independently prove those semantics.
- Row60 checks the two actual corner cycles and hashes differ on all 5974 faces. Row61 changes one stored stitch hash, observes 5973/5974 matches, then rotates the corners (both hashes unchanged) and reverses them (both hashes change and equal the reference). The wrong-value witness tests the oracle, not a gate. The reversal and independent reference reject a no-op writer. No orientation agreement between producers is established.
- Row62 starts from valid mesh data, separately invalidates stitch and authoritative identity, checks first incident face and vertex refusal, and misnumbers quad7 to 8 to check InputMismatch. Static count, corner count, out-of-range and vertex binding checks exist; no exhaustive malformed-input coverage is claimed. AU-3 chain refusal accepted; the default-path invalid-identity issue remains.

### Carried obligations and accounting

CP2 header+491 rows SHA `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`; TB220 exact prefix of TB221. Rehashed independently; no membership or stable/debt changes. AN-4: retain TB221 row 1134 silence discrepancy, TB213 RED, historical STOP and production RED. AM-3 S1 pinned; AM-4 exact source resolved; AM-1 row13/14 scoped discharge; AM-2 S3 carry. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex and quad now pinned, integrated validation open; AI-4 unchanged. AJ-1/2/3/5 pinned; AJ-4 actual quad mapping scoped discharge. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity and :2898 direct witness open; AG-3/CA-4b deferred until aggregate caller; AG-4/5 census complete; B7 insertion open. CA-5a/6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V remain open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 remain open. Four residual production quality failures (reverse P95/max, field P95, size P95). AP-1 pinned gate invariants accepted; P1 competing failure precedence and region -2 witness assigned S3b. AP-2 valid=true is not completeness. AP-3 direct writer witnesses scoped discharge; AO-3 shared predicate limitation retained. AO-4/AP-4 sequence retained. Exact S1 tag/framing oracle remains required before promotion or encoding change. No full gate, insertion or production acceptance.

AS-2 and AT-2/3 scoped discharge only; retain general row-order P1/P2 and isolation-seam coverage. AT-4 S3b independently requires valid identities and recomputation against actual corners. AS-1a, AS-3, AS-4, AQ-3, AR-2/3 carry. CA-4b/65D sourcePatch honesty not resolved here. Chain face hashes now accepted on the pinned S3a-2b-ii scope only; other backend writers and gate completeness remain open. B8/B9/B10 remain delegated; no owner decisions taken. No new stable event; resource observation non-stable.


AU-2 and AU-3 chain part discharged on the pinned scope. AU-4 and AT-4 are S3b: compare exact typed identities against recomputation, as well as valid identities and both cycle hashes. AP-2 and P1: backend-scoped gate completeness, competing failures and region -2 witness. Do not impose completeness on other backends before their producers are corrected. AU-3 default path and AS-1a pre-aggregation hash witness remain open; AU-5 Certified-vs-D1 orientation convention remains open. No owner decision beyond the frozen writer choice. No new stable event or lesson. No change to selector membership.

## Recommendation — successor authority only; not started

Historical successor (superseded by AV-5):

    NEXT_TURN: M6-CP3-DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE
    Owner: runtime-free DEFN (S3b); freeze exact diff, manifest and test slice.
    Authority: Architecture_M6_CP3_TB_REV_243_Chain_Face_Cycle_Hash_Independent_Review_20261208.md; TB-REV-238 AP-2/P1; TB-REV-241 AT-4; TB-REV-242 AU-4.
    Do: CertifiedRegionAssembly completeness in both gates; valid identities, exact typed recomputation, both actual-corner hashes, typed refusals, P1 precedence and region -2.
    STOP: weakened gate/precedence, hash-only authority, other backend scope or insertion. No code/build/runtime.
    Then (each step CB/TB/REV): default-path hash (AS-1a, AU-3) -> CA-6b -> isolation-seam -> degraded producers -> Certified-vs-D1 (AU-5) -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch

## Review closeout

CP2/TB220/TB221 selector hashes re-derived; TB220 is an exact prefix of TB221. All five source pre/post blobs and 443 paths checked; scope and non-vacuity assessed above. Update currency, fixture witness reference, open priority, roadmap, tracker, TODO, handoff and CHANGELOG. Fold superseded CB283 record byte-identically, retain current CB284 and immutable manifests. Preserve durable headings. No source, test, fixture, build, selector or policy edits. No production credit. Final publication and cleanup are governed by STATUS. The snapshot lacks remote Git history; ancestry requires connector evidence. Initial direct policy reads preceded snapshot selection; exact snapshot corrected this procedure error. No successor work.


## Adversarial review (AV)

AV-0. TB-REV-243 is accepted as scoped to S3a-2b-ii, with 62/62 rows. Its limits stand: the hash cannot certify typed authority; orientation agreement between producers is not established; no exhaustive malformed-input coverage is claimed. The cost observation (-15.32% after +16.96%) confirms the AU-1 runner-variance reading.

AV-1 (architecture). Neither lineage gate has a chain caller. `validate_pure_quad_output_lineage` (`src/geometry/PureQuadCompletion.cpp:4392`) is called only at `src/geometry/PatchDescriptor.cpp:2898`. `validate_completed_output_lineage` (:4356-4390) is called only at `src/pipeline/RemeshPipeline.cpp:14488`. The chain's output has therefore never been checked by either existing gate (AI-3 "integrated validation open"). S3b-1's first witness must run both gates on the actual sphere chain output, before any new check is added. A RED on an existing check is a chain defect: it routes to a chain-fix DEFN, and the gate is not relaxed.

AV-2 (scope). The TB-REV-243 draft bundled completeness, exact typed recomputation, hashes, typed refusals, P1 and region -2 into one turn. S3b-1 (next) is gate-local: only checks computable from the mesh the gates already receive. For backend `CertifiedRegionAssembly` only (`PureQuadMesh.backend`, set at `src/geometry/AssembledQuadMeshGeometry.cpp:680`): every vertex has valid stitch and authoritative identities, and every face has both hashes nonzero and equal to a recomputation from the stored corner identities through the shared encoding. Completeness and P1/region -2 are carried in S3b-1 as witnesses (AV-4); there is no separate S3b-2 turn in the sequence.

AV-3 (correcting AU-4 placement). The gates receive only `sourceFaces`/F. They have no sourceAuthority, no chart graph and no AssembledQuadComplex (signatures at `include/directional/geometry/PureQuadCompletion.h:882` and :893-898). Recomputing identities with the same product functions in the same process, immediately after the writer, is a tautology and proves nothing new. Exact typed identity equality is meaningful only where a consumer receives a mesh it did not just produce, so it moves to the 65D integration boundary, which owns it. S3b-1 keeps the cheap, non-tautological hash-versus-stored-identity consistency check, which catches any later mutation of either field. Rejected: widening gate signatures now; it changes two gate contracts for a check with no consumer.

AV-4 (P1 and region -2 definitions). TB-REV-238 does not define "P1 competing failure precedence" or "region -2" precisely; AP-1/AP-2 only route them to S3b. S3b-1 must define both from the TB-REV-238 record and the code, and pin them. Working reading:
- precedence is the existing check order vertex → quad → paired → row → region/backend → duplicate (`PureQuadCompletion.cpp:4330-4386`), with the new checks placed after the existing ones;
- region -2 is a value that is neither -1 nor nonnegative and is rejected under both branches (:4370-4376).
The DEFN must confirm or correct this reading and record the decision.

AV-5 (decisions under the standing rule).
- Refusals keep the existing `std::string` reason contract (`PureQuadOutputLineageValidation`, `include/directional/geometry/PureQuadCompletion.h:331`), with new named reasons. Rejected: converting the gate to an enum, an unrelated contract change.
- Enforcement is backend-scoped. Default-path phase-front records still have zero hashes (`src/pipeline/RemeshPipeline.cpp:9221-9229`), and enforcing on all backends would reject them before they are repaired. Other backends stay unchanged; the default-path hash turn owns them.
- AU-4 moves to 65D.
- The chain-output-through-existing-gates witness comes first.

AV-6. Everything else is carried unchanged: AU-3, AU-5, AS-1a, CA-4b, CA-6b, isolation-seam residuals and the rest.

AV-7. The live block was shortened to fit the handoff cap; AV-1..AV-6 carry the full scope (incl. AS-1a with the default-path hash turn).

```text
NEXT_TURN: M6-CP3-DEFN-P13-CERTIFIED-LINEAGE-HASH-GATE
Owner: runtime-free DEFN (S3b-1); freeze diff/manifest/TSV.
Authority: TB-REV-243 record, Adversarial review (AV-1..AV-5).
Do: both lineage gates, CertifiedRegionAssembly only: valid identities; nonzero hashes equal to recomputation from stored corners; named string refusals. Witnesses: chain output passes both gates (RED -> chain DEFN), each refusal, P1/region -2 (AV-4).
STOP: weakened check/precedence, other-backend enforcement, signature change.
Then (each step CB/TB/REV): CB-285/TB-244 -> default-path hash (AU-3) -> CA-6b -> isolation-seam -> degraded producers -> Certified-vs-D1 (AU-5) -> 65D (AU-4) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```
AV-1 correction (DEFN-P13-CERTIFIED-LINEAGE-HASH-GATE verification): test row 14 already passed the chain output through validate_completed_output_lineage; AV-1 holds for src callers and the patch gate only.
