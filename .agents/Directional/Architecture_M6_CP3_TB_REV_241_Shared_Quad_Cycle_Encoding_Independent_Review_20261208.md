# TB-REV-241 — Independent shared quad cycle encoding review (2026-12-08 UTC)

## Situation

**ACCEPTED — S3a-2a only.** 50/50 independently accepted; 50/50 normalized logs match. S3a-2a shared forward encoding only. The chain identities and hashes stay unset; pre-aggregation per-patch hash witness open. No full gate, integrated caller, registration, production acceptance or promotion. Membership 1215; projected compiled API 1275, not registered. CP2 491/491; TB220 strict 1127/1127; TB221 prospective only; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open.

## Background

- [Frozen definition](Architecture_M6_CP3_DEFN_P13_Shared_Quad_Cycle_Encoding_20261208.md), [CB282](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-242-folded-cb282-2026-12-08-utc), [execution](Architecture_M6_CP3_TB241_Shared_Quad_Cycle_Encoding_Execution_Report_20261208.md), [manifest](gates/Architecture_M6_CP3_CB282_TB241_Shared_Quad_Cycle_Encoding_Exact_Manifest.md), [prior review](Architecture_M6_CP3_TB_REV_240_Chain_Vertex_Typed_Authority_Independent_Review_20261208.md).
- Independent source snapshot run `47992758860`, job `147228816546`, artifact `16137692128`, ZIP `e1e3ef7d1f904afd3bc687c37674b0fac512e9a223f37d18a1d8aae1a700a2b3`, archive `93a24f8cd02bdf6f695693288b69d88f349c83c4001de005c9652027b9798838`; event/source `906c596dccf26d91b22047335dfa3a1b4b516d25`, 6326/6326 file hashes pass. This is document authority. Snapshot runtimeExecution=false.
- Compile authority `b8ad8a3c37945c9e0198778493e87ad9ccc22b5d`, run `47980848320`, job `147189681596`, candidate `16131864508`, ZIP `c930d2378a520192714a519aeaeb941af78f3ffe41956c8aa4d2d0e4e2bd959c`; manifest `d29c68a013fd4432bec15a0563545beb817b3637fc366b36c79fa9c6ac050fbd`, 25/25 exact files. Archive `d410b9b5091d83672357adaf15689dbe29ccaaadd7aa4864c9b6dea5ee697be7`, Git archive comment matches. Three mode-100755 executables, GNU multiple precision (GMP/GMPXX) build linkage, empty status and compile-only boundary. All 443 files in src/include/tests/benchmarks/cmake plus root CMakeLists match the current snapshot by path and bytes.
- Runtime run `47986965797`, job `147209893520`, result `16135647899`, ZIP `b124f9bc2b8f8cd2e2f19254f4dbb73504e42b7e9cd5655d0bb8db2d16f74596`; manifest `03df752902ab2abb1b0dccaf27a97096c45b614ae6822df4200678780eab1ced`, 155/155 exact files. Prior result `16123684390` ZIP `206daebf3bc1389eab07f4c7d77386f206cae16437595a953eba176992f684be`, manifest `734c5b225b4b6f6b53f4afdb6f9aab8ae66969a7b99c02c31b4bee7c26f79606`, 143/143 exact files.

## Assessment

### 1. Exact evidence and continuity

Manifest SHA-256 `a5d5ad308211908fbd345ad19f708af999f604f9134b9b3bd30794eb792e6ee6`; exact diff `db389930619af11bc2b870a7ea47cdcad7eb5bbffc6e2a0cae149728df1c7baa` (+278/-50). Reverse and forward apply checks pass on the five candidate files; all pre blobs (`1c07b56f6`, `deb653aff`, `bf9d6d1a9`, `9e50b8829`, `f0daa9864`) and post blobs (`775835fa2`, `bcd1f5692`, `649343f5`, `36752adb`, `e3ad8c72`) match. The forward result equals candidate bytes. Slice TSV `27882bd14825e0529e38def5430e627e58e0ffe436c88d6589728b31570021e2` (11504 B); its header and first 46 rows exactly equal the TB240 TSV `bf7ce044ab5091ad2d93bf279cd405aaae81cd95f395b62833bb3df7678ecd11` (10537 B). No lost/duplicate identity.

Recompute normalized bytes from all 46 earlier raw receipts; match all inherited predictions. Derive rows 47–49 from prior row 30 and row 50 from prior row 28 with the exact manifest name substitution. Independently compare every current raw and normalized SHA, predicted bytes, selected identity, process executable/filter, one RUN/OK/PASS, no skip/failure, exit 0, wall and resident memory against the receipts. All 50 pass and match (43 API, four producer, three completion). Sum wall 355.48 s, maximum one process 46.83 s, peak 103268 KiB; receipts, not a performance comparison. No compile, relink, repair, benchmark or test execution during review. No unexecuted slice row.

### 2. Source and witness adjudication

AS-1 discharged on S3a-2a. `PureQuadCompletion.cpp:141–184` retains the file-local canonical rotation, identity comparison, hash and reversal helper. The sole exposed entry in `PureQuadCompletion.h:583` is `canonical_stitch_cycle_hash`. It composes `stitch_cycle_hash(canonical_quad_cycle(cycle,false).values)`. The removed aggregate implementation and the retained function enumerate the same four forward arrays in the same order, use the same strict lexicographic comparison, and keep the first minimum. Equal rotations have equal values; source indices never enter the hash. Both old/new fold kind then canonical.hash() with identical offset, prime and unsigned 64-bit wrap. The offset 1469598103934665603 is deliberately retained, not corrected to standard FNV-1a. All four stored writers now call the shared entry for both fields: per-patch `PureQuadCompletion.cpp:1782–1784`, stitch `:3803–3806`, aggregate patch and output `RemeshPipeline.cpp:17326–17329,17405–17408`. No aggregate duplicate remains. Reversal comparison/diagnostic calls at `:2994–2995,3022–3024` remain unchanged. The digest reader `RemeshPipeline.cpp:2848–2849` and benchmark record `src/bench/BenchmarkQuality.cpp:1338–1340` remain unchanged. No change to gates, enums, chain, identity derivation, digest format or selector. The hash is not an equality or collision-free identity proof: canonical.hash() shares typed collection cardinalities, not their individual values. Exact identity comparison remains authoritative.

Rows 47–49: derive forward minimum `(1,5)(4,9)(2,3)(2,7)` and reverse minimum `(1,5)(2,7)(2,3)(4,9)` independently using unsigned 64-bit modulo and multiplier 1099511628211. The literals are `0x0d7e0cf525b8285e` and `0x42d339d97d5ff7b6`; all four forward rotations match the first. The literal and independent hand-unrolled reference discriminate offset, order and reversal changes. The reversal comparison is not circular because both values have independent literal pins. The four added witnesses preserve earlier test bodies.

Row 50 (`tests/SurfaceCellsPhase10Tests.cpp:6883–6991`): the test-local reference uses rotation, lexicographic comparison and FNV folding rather than product encoding; it shares typed comparison and canonical.hash(), so it does not independently prove those authorities. The disconnected aggregation fixture asserts successful production, source topology authority, nonempty patch quads, valid corner indices, row-aligned lineage, nonempty output and successful nonempty restitch. It independently recomputes both hash fields for every published patch, output and restitched quad. The publication path in `RemeshPipeline.cpp:19202` onward retains the records after aggregate hash creation; the stitch path after `:3808` does not overwrite them. A wrong stored forward hash at any of those three observed writer boundaries fails. **Correction:** the frozen definition's final Review verification paragraph states that restitched output is not checked. This is false: lines 6970–6991 assert nonempty restitched output and compare both fields. Section E correctly states the actual contract. The frozen definition is retained unchanged; this correction supersedes that historical verification sentence.

**Residual AS-1a (non-stable review obligation):** the original per-patch writer before aggregation overwrites its values is not independently observed. Rows 24–26 exercise completion, not an independent hash oracle. Static identity of the old/new expression establishes the refactor scope; row 15 pins one digest case and does not prove every digest path. Accept AS-1 as specified, not an all-writer runtime proof. Owner: default-path cycle-hash slice before all-writer acceptance. Falsifier: capture the original completion patch before aggregate rewrite, require nonempty actual quad/lineage and compute both hashes from its actual corner identities with an independent forward reference; a deliberately wrong original hash must fail even if the aggregate later overwrites it. Do not use the shared product entry as oracle, relax an assertion or infer a witness from row50. No new observed regression event.

### 3. Accounting and carried obligations

CP2 header+491 rows SHA `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`; TB220 exact prefix of TB221. No membership or stable/debt changes. AN-4: retain TB221 row 1134 silence discrepancy, TB213 RED, historical STOP and production RED. AM-3 S1 pinned; AM-4 exact source resolved; AM-1 row13/14 scoped discharge; AM-2 S3 carry. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex and quad now pinned, integrated validation open; AI-4 unchanged. AJ-1/2/3/5 pinned; AJ-4 actual quad mapping scoped discharge. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity and :2898 direct witness open; AG-3/CA-4b deferred until aggregate caller; AG-4/5 census complete; B7 insertion open. CA-5a/6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V remain open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 remain open. Four residual production quality failures (reverse P95/max, field P95, size P95). AP-1 pinned gate invariants accepted; P1 competing failure precedence and region -2 witness assigned S3b. AP-2 valid=true is not completeness. AP-3 direct writer witnesses scoped discharge; AO-3 shared predicate limitation retained. AO-4/AP-4 sequence retained. Exact S1 tag/framing oracle remains required before promotion or encoding change. No full gate, insertion or production acceptance.

AQ-1 S3a-1 accepted on pinned scope; AQ-2/AQ-3 remain open. AR-2/3 test description limits are non-stable review obligations, not new runtime regression events. Preserve actual full field/representation equality and mid-pass authority refusal obligations if their stronger claims are made. S3a-2a is now accepted on its scoped encoding contract; S3a-2b, S3b, default-path cycle-hash and production promotion remain open.

AS-2: min-origin certified key remains the next definition; not `origins[0]`, output row or sourcePatch. Require origin-order and output-row permutation invariance and distinct identities, and an adversarial discriminator for those incorrect keys. AS-3: S3b must immediately follow S3a-2b and recompute and compare from corner identities. AS-4: all prior obligations above, including AQ-2/AQ-3 zero pins (rows 14/41) and AR-2/AR-3 limitations, remain. B8/B9/B10 delegated to owner-authorized design decisions; no new decisions on those items here. No scope or accounting change.

## Recommendation — successor authority only; not started

Accept the single forward entry and retire the duplicate, as proven; reject reopening the refactor, exposing reversed canonicalization to writers, or counting an overwritten field as a runtime witness. Freeze only the next turn authority; do not author the next definition during this review.

Historical successor (superseded by AT-5):

    NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-VERTEX-IDENTITY-AND-CYCLE-HASH
    Owner: runtime-free DEFN (S3a-2b); freeze exact diff, manifest and TSV.
    Authority: Architecture_M6_CP3_TB_REV_241_Shared_Quad_Cycle_Encoding_Independent_Review_20261208.md; TB-REV-240 AS-2/3/4, AQ-2/3; accepted S3a-2a.
    Do: define canonical minimum certified origin key, actual chain identities and both forward cycle hashes; preserve S3a-1 fields. Require origin-order/output-row invariance, distinct vertex keys and a discriminator for first-origin/row-index keys. Change zero/unset pins only here.
    STOP: collision or unproved identity authority, changed existing encoding, weakened guards, unrelated gate or pipeline insertion.
    Then: CB/TB/REV -> S3b (incl. P1, recompute and compare) -> CB/TB/REV -> default-path cycle hash (pre-aggregation witness) -> CB/TB/REV -> hard-feature scope (CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.

Live successor (Adversarial review AT):

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-VERTEX-IDENTITY
Owner: runtime-free DEFN (S3a-2b-i); freeze diff/manifest/TSV.
Authority: TB-REV-241 record, Adversarial review (AT-1..AT-5); TB-REV-240 AS-2.
Do: chain vertex stitchIdentity from min (region, localVertex) origin (AT-3 kind rule), then canonical_authoritative_identity; never origins[0], row or sourcePatch. Tests: valid, distinct, origin/output-row/source-row permutation invariant (AT-2), wrong-key discriminator; flip only unset-identity pins; hashes unset.
STOP: collision, invalid identity, region-order dependence (producer fix, record), encoding change, weakened guard, insertion.
Then: CB/TB/REV -> DEFN-P13-CHAIN-FACE-CYCLE-HASH (row-14 pin) -> CB/TB/REV -> S3b (P1, identity validity, recompute) -> CB/TB/REV -> default-path cycle hash (AS-1a) -> CB/TB/REV -> CA-6b -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

Process limitations:initial direct policy/document reads preceded snapshot selection; corrected by exact snapshot. External turn-based skill root request returned 404; repository policies and available library skills used. Initial compile artifact inventory comparison needed removal of leading `./` from archive paths; corrected comparison passed. Full cumulative tool ledger unavailable. No runtime was executed to resolve these limitations.

Publication evidence: verified Drive apply run 47994141380, job 147233492096, result 16138980347 (SHA-256 `c7722e1f7cc84450b581bff3a4b109572c84c07f24a72b93f828788c543e30ce`), log 16137613952 (SHA-256 `5bce42e04e71ab334b10ec7a7bca352247cfcdfaa61dd623e5ad130a16d962e5`); exact 83,164-byte patch SHA-256 `c1a06e34aa965e650a81bab1d43859713d88a9b3986491cd0281f7f1ebbb8af9`. The first review patch pushed successfully, the owner-side connector retired the exact Drive staging file, and cleanup run 47994333085, job 147234036373, completed successfully. The first table combined required duties; this correction restores each policy row explicitly. The final STATUS write is the formal closeout authority.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact TB240 46-row prefix `bf7ce044ab5091ad2d93bf279cd405aaae81cd95f395b62833bb3df7678ecd11`; TB241 50-row TSV `27882bd14825e0529e38def5430e627e58e0ffe436c88d6589728b31570021e2`. Independently re-hashed CP2 491-row prefix `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`, TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` and TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`; exact TB220 prefix of TB221. |
| Decisive claims independently re-derived | Sections 1–2: all receipts, frozen blob pre/post, literal hashes, static equivalence and exact writer paths. |
| Non-vacuity checked | Rows 47–49 discriminate rotation, encoding and reversal. Row 50 asserts actual nonempty patch/output/restitch and independently checks both fields. AS-1a remains open. |
| Prior obligations discharged/carried | Section 3 and AS-1/2/3/4 dispositions; AQ-2/3, AR-2/3 and all named prior obligations retained. |
| Stable accounting | 67/17/50; debt 1/deferred 81; CP2 491/491, TB220 strict 1127/1127, TB221 prospective. TB241 candidate 16131864508 and 50-row TSV scoped only; membership 1215/API1275 projected, unregistered; TB213 RED retained. |
| New candidates/obligations recorded | AS-1a non-stable witness obligation, regression tracker updated. No new stable regression. |
| ORIENTATION currency line | TB-REV-241, 2026-12-08 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 updated; §4 fixture reference updated; §8 unchanged because no new defect pattern. |
| CHANGELOG | TB-REV-241 entry added. |
| ROADMAP | Date and current scope updated; no milestone change. |
| Selector manifest | n/a; no selector acceptance registration or change in membership. |
| LESSONS | Existing 160/170/171; no new lesson. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB281 folded verbatim with exact filename, hash and verdict; live references repaired. Current CB282/TB241 and frozen definitions retained. |
| Successor frozen | `M6-CP3-DEFN-P13-CHAIN-VERTEX-IDENTITY-AND-CYCLE-HASH`; falsifiers in Recommendation, AS-2, prior review. Not started. |
| Turn boundary held | Runtime-free; no product, test, fixture, benchmark, build or selector mutation. |
| review_check.py boundary | Product/test/fixture/build and selector checks pass. Four historical rewrite ancestry/source checks fail locally (snapshot lacks Git history). Independent connector compare proves rewrite commit 8b7299b43764a6ba3444e5bc774a2f1b65e99731 is ancestor (behind 0); all five historical durable headings independently retrieved and retained. Drift audit 0 errors, 3 authorized maintenance warnings; all landing size limits pass. |
| `STATUS` lifecycle maintained | Entry IN_PROGRESS on TB-REV-241, started 2026-12-08T05:13:44Z, no resume timestamp; final COMPLETE only after verified push/cleanup, successor as above. The actual root STATUS records end timestamp and exact final state. |
| Pushed to origin, branch in sync | First patch push and exact changed-path comparison verified. Source snapshot has no origin working tree; local `git status -sb` cannot prove remote synchronization. Verify corrective patch push and branch comparison through dispatcher result and connector before final beacon. |

## Adversarial review (AT)

AT-0. TB-REV-241 is accepted as scoped to S3a-2a. Its correction stands: row 50 does check the restitched output, so the frozen DEFN's verification sentence ("the restitched output is not checked") was wrong. That error was the Review agent's, and the correction is acknowledged. AS-1a (the pre-aggregation per-patch witness) is accepted and moves to the default-path cycle-hash slice.

AT-1 (corrects AQ-2). `canonical_authoritative_identity` (`src/geometry/PureQuadCompletion.cpp:3266-3288`) never reads `sourcePatch` or `stable_patch_owner`. It returns invalid unless `stitchIdentity` is valid (:3284), and its typed key includes regions, sheets, charts and support (`canonical_typed_authority_identity`, :2794-2817). The collision risk from the fabricated `sourcePatch = 0` applies only to keys built with `stable_patch_owner` (`canonical_lineage_stitch_identity`); the chain must never use that function. The chain writer never sets `stitchIdentity` (`src/geometry/AssembledQuadMeshGeometry.cpp`, no hits), so every chain vertex's authoritative identity is currently invalid. AQ-2's sourcePatch honesty question stays with CA-4b and 65D.

AT-2 (determinism; new). The AS-2 key uses `NetworkRegionId`. Region ids are the rank after `std::sort` of drafts by their boundary arc vector (`src/geometry/GlobalTopologyPlan.cpp:1100-1114`; sort at :1111, id assignment :1623-1628). No evidence yet shows this is invariant under source-face row permutation. If it is not, chain identities, cycle hashes and the digest would depend on row order, violating DESIGN §10.1. The identity DEFN must include a source-face row-permutation witness. If identities depend on row order, the fix goes to the region producer as a recorded decision; the key must not be patched to hide it.

AT-3 (origin uniqueness; established). Each `(region, localVertex)` is an origin of exactly one `AssembledVertex` (`src/geometry/CertifiedQuadComplexAssembly.cpp:269-284`), and `audit_assembled_vertex_origins` (:105-125, called at :333) refuses violations, so distinct min-origin keys follow. Nothing branches semantically on `kind`; it is used only in equality, ordering, the hash and names (`include/directional/geometry/SurfaceCellOwnership.h:391-442`). Rule: `kind = ArrangementBoundaryNode` exactly when the vertex has more than one origin, matching the default path's sharedBoundary meaning; otherwise `GeneratedPatchInterior`. The DEFN must document this.

AT-4 (no product validation). No product code validates identities or cycle hashes. The completion closure (`PureQuadCompletion.cpp:1357-1410`) reads neither; the only readers of the hashes are the digest and the benchmark. S3b must therefore require every chain vertex's stitch and authoritative identities to be valid, in addition to recomputing and comparing the hashes.

AT-5 (realignment). S3a-2b splits into two independently testable turns, so each pin moves in exactly one turn:
- S3a-2b-i, DEFN-P13-CHAIN-VERTEX-IDENTITY: vertex identities only; flips only the unset-identity pins.
- S3a-2b-ii, DEFN-P13-CHAIN-FACE-CYCLE-HASH: both face hashes; flips the row-14 zero-hash pin.
- S3b follows immediately after S3a-2b-ii, as AS-3 requires.
Rejected: one combined turn, because the AT-2 determinism risk needs its own review.

AT-6. Everything else is carried unchanged: AS-1a, AS-3, AS-4, AQ-3, AR-2/AR-3, CA-4b, CA-6b, P1 and the rest.

AT-7 (decision). Decisions under the standing rule: the AT-5 split; the AT-2 STOP route (fix the producer, do not mask it in the key); the AT-3 kind rule. The successor block was shortened by the coordinator to fit the handoff limit. Rejected: (a) dropping the stale counters in Current immutable authority (lossy); (b) dropping the "Current evidence" pointer (lossy); (c) condensing DURABLE handoff prose (protected). The full successor detail is AT-0..AT-6 in this section. The first AT closeout wrongly replaced the reviewer's Recommendation text; the original Recommendation paragraphs and the historical successor block have been restored.
