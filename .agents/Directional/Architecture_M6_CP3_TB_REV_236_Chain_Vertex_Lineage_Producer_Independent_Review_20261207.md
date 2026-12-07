# M6-CP3-TB-REV-236 — independent chain vertex lineage producer review (2026-12-07 UTC)

## Situation

Accept the pinned vertex producer only. 14/14 pinned tests independently accepted; 13 inherited normalized logs and one same-suite template match. The pinned sphere chain produces 5976 vertex-lineage and provenance records against the frozen reference; 5974 quads have no quad lineage. The gate refuses `MissingOutputQuadLineage`; paired predicate false on real provenance. No integrated pipeline caller or acceptance. Entry beacon 2026-12-07T00:22:00Z; TB-EXEC-236 was COMPLETE and named this review. PR #8 open, draft, unmerged. No successor execution.

## Background — immutable authority

- Review snapshot `5d0273b4e3cc1e20d2e1d6937e35ef33a755d698`, run `47721979817`, job `146311538973`, artifact `16017273270`; ZIP SHA-256 `540198839df3b5090550c69a753009d5dae317b0f0e5252fec659c97b5107048`; source archive `166d613eb43f7043c4230e4060094fdd218d3c339da7beb8ca61e24de0bd8aa7`; 6289/6289 file checks. Candidate and snapshot: 443/443 path and byte matches in src, include, tests, benchmarks, cmake and CMakeLists.txt.
- Candidate `16016014126`, source `235a494582e4a41b65f69acdd9b7f68a41a3f0e1`, ZIP SHA-256 `0c453e97f83c837fa99d78cefc25296923e1e966fd69eab63d5139e14a2cba82`; manifest `9ebbbc8d3d7b79c35a81ce29302b8fdd0f0a4adc6604461d15c508b3e0a82735` (23/23 exact inventory). Archive SHA-256 `efd1783ae507e170105454696c8d67d5d26c4b018f3d4a1cf4c381087a6d6580`; tar PAX comment matches source; executable `6cc70f9d94659e34cd9b8f4ba9266567e67035030bf2d32e23bb89d7f07624d7`, archived mode 100755. Static ELF inspection: libgmpxx.so.4, libgmp.so.10. Five empty status files, preflight/build exit 0, compile-only boundary.
- [Execution](Architecture_M6_CP3_TB236_Chain_Vertex_Lineage_Producer_Slice_Execution_Report_20261207.md): run `47720314522`, job `146306387302`, event `7cda487cead9684443e8cc3f04d5d31fe1da2617`; result `16017406458`, ZIP `c305e122610de0223a9b00007a336cf72b9b1c2244dbf6983cea8e7273f745d9`, manifest `0a36c877710fc833f433d94bc4161f11b0fce6e05e3c5fa5f054fbe132b2b4ee` (45/45 exact inventory). Harness log `16017246798`, ZIP `5ac696ab1f96812a13ec2ae4428cc71b8e971991860c7d70a5b4a6e43a48bed5`; wrapper `16017965000`, ZIP `9fc97212cfe5b40c8f3ecbfc76f8dacb9c83b4625ed8541d93c18859dfc0f266`. Executor `760aa3426cfe2a0cc299250d7d71346183c81037`; harness SHA-256 `9d6977dabcc62682f284d92771cd965799bab1373986f016ababcf147c047168`. Schema, parse, runtime and mailbox pass; compile, apply and noop skipped. Preflight/postflight true, 14 planned/executed/passed, no configure/compile/relink/repair/benchmark, no unexecuted row.
- TB235 comparator `16012560252`, ZIP `454dbc47eae6712e4927826373cb7ecd0ed5da55aed9a8a556c39b344a718d43`; manifest `55e1f61d91d1ee9ecfc12c0eef90ede8bdc4549efe46eeeb8b96c7bc75416e70` (42/42 exact inventory). All five ZIP hashes checked. No execution in this review.

## Assessment

### AK-1 — frozen extraction and accepted prefix

[Definition](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Lineage_Producer_20261206.md); [exact manifest](gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Exact_Manifest.md) SHA-256 `89d68ed49c4b94c9d2ec6db94eaa5dfc9ade31701994c49ee1fc0e251ea3e949`. Diff `bc9e87887ceb0619615b68c516a0d5d3db441c56a0ec196e3190173278302b85`. Reversed the exact diff in a three-file scratch copy of candidate source; verified every pre-image Git blob and SHA-256; applied it again and verified every post-image. Reverse and forward applicability pass, +105/-10 on three paths. No other product change. TSV SHA-256 `9ddbf81fcd156d855ce45910a15db7282ad151b205c187480385443e1f46182a`; header and 13 rows byte-equal TB235 TSV `b0bfca1eb9f51ae5df3bf058b12b9d15c4ab572ed9a854091ffe8dd2acba5ff9`.

### AK-2 — independent runtime comparison

All 14 ledger identities, filters, binary names and GUARD/PASS expectations agree with the frozen TSV; each raw log contains one RUN, OK and PASS, exit zero. Re-hashed raw and normalized logs, independently normalized CRLF and GoogleTest elapsed fields only. Rows 1–13 equal the corresponding TB235 raw logs after normalization and match the recorded predictions byte for byte. From TB235 row 13 derive row 14 by changing the exact test name, with suite unchanged. Independent template controls 4, 11 and 12 also match TB235 logs. Resource records match the ledger; total elapsed 253.59 s, peak row resident memory 101516 KiB; all under 600 s. No timing attribution.

| Row | Observed normalized SHA-256 | Disposition |
|---|---|---|
| 12 | `3795e61b907c2d9c3c66dfd8570bcfe5407c52f143cd784f5e52b69fa728664d` | Inherited |
| 13 | `76ac26e1cfee6042e5acf1f430c75470a37a0d89ebb7772b307b9332e0e44905` | Inherited |
| 14 | `845ce34d4ba2845f6ee01d7c663e3470ce7ee8e3410ef2c616d497687edaa4d6` | Same-suite template |

### AK-3 — source authority, non-vacuity and limits

- `RegionQuadMeshChain.cpp:232–247` builds the mesh, checks separation, then calls the existing `assembled_mesh_source_provenance` with the complex, V, F and source authority. A refusal returns `run.failed(Stage::Mesh, ...)` before assigning the product mesh. Products are local and the failed result has no partial products. This refusal proof is static; no injected chain refusal runtime witness. Only two test call sites of `build_region_quad_mesh` exist; no RemeshPipeline caller or insertion line.
- `AssembledQuadMeshGeometry.cpp:423–535` is unchanged. The writer checks mesh correspondence and canonical support, binds the lowest containing source row to a common region and sheet, and fills source provenance and vertex lineage. The result copies mesh geometry and leaves quad lineage untouched. No separate writer, gate edit or fabricated quad lineage was added.
- Row 12 (`SurfaceCellTracingDisplayTests.cpp:7005`): retargeted by explicit ruling to `assembled_quad_mesh(chain->complex, run.mesh.V)` with a new `has_value` guard. Counts, empty arrays, both mapped flags false, paired false, invalid gate and `MissingOutputVertexLineage` assertions remain unchanged. It no longer checks `products.mesh`; row 14 owns that claim. The paired false on the pre-writer object is an early return due to empty provenance, not geometric evidence.
- Row 13: unchanged test re-applies the writer; vertex-only result rejects quad lineage, synthetic quad records pass. This control tests the gate, not a producer. No quad product credit.
- Row 14 (`:7082–7167`): direct chain product, 5976 complex/position/provenance/lineage records, 5974 quads, no quad lineage. The independent reference traverses exact point support and source rows; each containing row must have one owner; checks lowest face, output/local vertex index, SourceTriangle kind, valid record, exact support, weight zero outside support and one for vertex point, provenance face. Counts and each comparison are asserted; a removed writer, wrong row/support, nonuniform containing-row owner or always-accept gate fails. The completed-output gate maps vertices but not quads and refuses `MissingOutputQuadLineage`; paired false on real provenance. This meets the frozen reference, not full numerical equality: edge/interior in-support weights, all provenance fields (region, sheet, weights, position), stitch/authoritative identities and chart/sheet lists are not independently compared by this row. `valid()` alone is not an owner oracle. Do not interpret the reference as checking all these fields. The existing writer tests carry their own earlier independent evidence. The product vertex record leaves thin owner identities as specified; the quad slice must not use default identities as evidence. A new reaching negative control for product refusal and comprehensive owner validation remain open. No production success or full gate.

### AK-4 — accounting and carried obligations

Re-hashed CP2 prefix `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 1127 rows `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 1134 rows `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296` exact TB220 prefix. Membership 1215; projected 1253 (38 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. Keep TB221 row 1134 silence discrepancy and all production RED evidence.

AI-1 static equivalence and comment correction carry (paired rejection unconditional); AI-2 accepted pinned log equality; AI-3 vertex part discharged only for frozen reference, real quad producer and integrated ownership open; AI-4 accounting unchanged. AJ-1 accepted, AJ-2 split preserved, AJ-3 vertex writer/reference accepted on pinned scope with limitations above, AJ-4 quad identity mapping open (next DEFN), AJ-5 paired false on real pinned provenance now witnessed. AH-2/3 pinned only; AH-4 phase-front conditional. AG-2 negative reuse non-vacuity gap carried; AG-3/CA-4b deferred until aggregate product caller exists; AG-4/5 census complete, insertion line undecided (B7). CA-5a/CA-6a lifetime, CA-6b hard-feature scope, relation-owner refusal, mid-pass refusal, strict-validator graph count, AABB hit count H and production V open. B1, B3 production wiring, B4–B10, R5d production lineage, chain D7 QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B and bounded precision, Certified-vs-D1 and all other standing obligations remain open. No stable regression or accepted-green loss; no new stable candidate. AK-3 reference limitation and refusal carry are non-stable obligations, not new debt counts.

Procedural limitations: direct policy/handoff reads preceded explicit snapshot-mode gate; corrected by using exact snapshot for source and evidence. Full initial checklist and cumulative tool-call ledger cannot be attested. Snapshot lacks historical Git objects; historical rewrite/ledger checks cannot be claimed green locally. Compare current durable sections and append-only ledgers to the exact snapshot, preserve all required headings and confirm only authorized document changes. No product execution.

## Recommendation

Freeze the quad lineage definition only. Resolve the AJ-4 region/localQuad identity and existing `PureQuadFaceLineage` field contract before authorizing code. Do not use synthetic records or default identity hashes to claim ownership. No successor execution in this review.

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-PRODUCER
Owner: runtime-free DEFN only (quad slice); no implementation or execution.
Authority: Architecture_M6_CP3_TB_REV_236_Chain_Vertex_Lineage_Producer_Independent_Review_20261207.md (AK-1..AK-4); TB-REV-235 AJ-4; frozen vertex producer DEFN and exact CB277 manifest; chain assembly and PureQuadFaceLineage contracts.
Do: derive the output-quad to region/localQuad mapping from the actual assembly and independently check the sourcePatch, operationLocalQuad and backend semantics. Freeze one exact CB/TB/REV slice and independent per-quad oracle for 5974 real records on the pinned sphere; retain 5976 vertex records and all 14 inherited claims. Predict both mapped flags, paired result and completed-output gate verdict; specify refusal and identity/cycle-hash semantics, without hashing unset vertex identities as authority.
Falsifiers: wrong output row, duplicate or missing region/localQuad identity, unsupported sourcePatch/backend mapping, invalid or fabricated lineage/cycle identity, changed vertex reference or gate prediction, partial products on refusal, changed inherited claim. Resolve any conflict with a frozen row before authorizing a build.
STOP: ambiguous mapping or undefined identity fields; synthetic lineage as product proof, weakened checks, insertion line/RemeshPipeline wiring, B8/B9/B10, CA-4b aggregate hoist, full gate or hidden TB213 RED, timing or promotion.
Then: CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | AK-4; CP2, TB220 and TB221 hashes; exact prefix. |
| Decisive claims independently re-derived | AK-1/2; three pre/post blobs, 443 file matches, 110 inventory entries, 14 raw/normalized comparisons, three template controls. |
| Non-vacuity checked | AK-3; negative/positive controls, per-row reference and limitations. |
| Prior obligations discharged/carried | AK-4 lists AI/AJ/AH/AG/CA/B/R5d dispositions. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491, TB220 1127/1127; membership 1215/projected 1253. No promotion. |
| New candidates/obligations recorded | AK-3 non-stable scope/refusal carry; tracker updated. No stable event. |
| ORIENTATION currency line | TB-REV-236, 2026-12-07. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 latest review, §4 witness reference updated, §7 next quad owner and counts, §8 no new defect pattern. |
| CHANGELOG | Review entry added; execution marked reviewed. |
| ROADMAP | Currency updated; no checkpoint move. |
| Selector manifest | n/a, no selector added or accepted. |
| LESSONS | Existing non-vacuity/receipt lessons 160, 170, 171 cited; no new pattern. |
| Consolidation under CLEAN_UP_POLICY | CB-276 historical compile preserved verbatim in D3, indexed, original removed, live references repaired. |
| Successor frozen | `M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-PRODUCER`; exact bounded scope, falsifiers and stop rules above. |
| Turn boundary held | Runtime-free; no product/test/fixture/build/selector mutation. |
| review_check.py boundary | Product and selector checks pass; historical rewrite baseline unavailable (4 failed historical checks), not a full green. Current snapshot durable headings/ledger preservation independently verified. |
| `STATUS` lifecycle maintained | Entry IN_PROGRESS 2026-12-07T00:22:00Z; final direct beacon after verified push and cleanup. |
| Pushed to origin, branch in sync | Confirm via Drive apply workflow result and cleanup/branch authority before final beacon; no local remote Git tracking in source snapshot. |

## Adversarial review (AL)

Each citation below was checked against the source at HEAD (`include/directional/geometry/PureQuadCompletion.h`, `src/geometry/PureQuadCompletion.cpp`, `src/pipeline/RemeshPipeline.cpp`, `src/geometry/AssembledQuadMeshGeometry.cpp`).

- **AL-1 (accept AK-1, AK-2, AK-4; accept AK-3's limitation statement):** Accepted. One caveat: the row 14 log hash is a same-suite template, so the log shows only that the test passed, not the data. The evidence that the data is correct is the in-test assertions (direct chain product: 5976 complex, position and provenance records, 5974 quads, no quad lineage, with an independent reference traversal), not the log hash.

- **AL-2 (schema conflict, verified with two citation corrections):**
  - `PureQuadFaceLineage` is at `PureQuadCompletion.h:314–321`. Its fields are `outputQuad`, `sourcePatch`, `operation`, `operationLocalQuad`, `completionVariant`, `boundaryOnly` and the two cycle hashes. It has no region field. `valid()` (`:320`) requires `outputQuad >= 0 && sourcePatch >= 0 && operationLocalQuad >= 0`.
  - `PureQuadCompletionBackend` is at `:107–114` (`ClosedForm`, `TransitionTemplate`, `Pattern`, `BoundedCombinatorial`, `PoleTemplate`, `SourceGridRecovery`). There is no chain or assembly value.
  - The `sourcePatch` comment is at `RemeshPipeline.cpp:14822` (verified). `PureQuadMesh::sourcePatch` is at `PureQuadCompletion.h:372`.
  - `validate_pure_quad_output_lineage` is at `PureQuadCompletion.cpp:4356` (single line). Its quad check is `x.valid() && x.sourcePatch == mesh.sourcePatch` (verified).
  - Correction. The aggregate check at `RemeshPipeline.cpp:17271` (`lineage.sourcePatch != patch.sourcePatch`) applies to vertex lineage records, not to quad lineage. The aggregate path writes quad records only for their cycle hashes (`:17347`, `:17350`) and has no quad `sourcePatch` check. The quad `sourcePatch` readers verified so far are `valid()` (`:320`) and `validate_pure_quad_output_lineage` (`:4356`). The full census is the DEFN's job.
  - `validate_completed_output_lineage` is at `PureQuadCompletion.cpp:4323–4353` (verified). The pipeline gate calls it at `RemeshPipeline.cpp:14478` (verified). It checks only `valid()` on each record and the paired predicate. A non-negative fill of all three fields therefore flips the pinned-sphere gate to valid. That is a vacuous pass, not ownership evidence.
  - Correction. The emission citation is `AssembledQuadMeshGeometry.cpp:342` (`certify_region_quad_separation`), not `~:354–382`. The emission order is verified: `offset` starts at `:360`, the quad read is `mesh.quads[offset + q]` (about `:367`), and `offset += local.size()` runs at `:405`. Output quad index = cumulative offset + local q, per support, in order. The region/localQuad mapping is therefore derivable. The field semantics are not.

- **AL-3 (realignment, accepted):**
  - Split the quad slice in two. (a) A runtime-free field-semantics census DEFN, `M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-FIELD-SEMANTICS`. It lists every reader of each `PureQuadFaceLineage` field and of `mesh.sourcePatch`, decides how a chain output records its region/localQuad without redefining `sourcePatch` or fabricating a backend, and lists the options. If every option needs a public-struct or enum change, or changes a field's meaning, that is owner item **B11**: stop and list the options, decide nothing. It freezes no diff. (b) Only then the producer DEFN with the exact diff, then CB, TB-EXEC and TB-REV.
  - Falsifier added: a gate verdict of `valid` is not ownership evidence unless an independent per-quad oracle checks region/localQuad against the separation order, and the paired check runs on real data.
  - Carried rule: do not hash unset vertex identities (the stitch quad hashes read `stitchIdentity` and `authoritativeIdentity`, `PureQuadCompletion.cpp:3776–3808`).

NEXT_TURN (identical in this section, the handoff's single Mandatory block and the first fenced NEXT_TURN in TODO.md):

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-FIELD-SEMANTICS
Owner: runtime-free DEFN (static census); no diff, CB, build or execution.
Authority: TB-REV-236 record AK-1..AK-4 and adversarial AL-1..AL-3; TB-REV-235 AJ-4; PureQuadFaceLineage/PureQuadCompletionBackend contracts; certify_region_quad_separation emission order.
Do: census every product and diagnostic reader of each PureQuadFaceLineage field and of PureQuadMesh::sourcePatch (gate, aggregate identity, component merge, optimizer, stitch hashes); derive the chain output-quad -> (region, localQuad) mapping from assembly order; state, per field, the value a chain quad record could carry without redefining sourcePatch or fabricating a backend; enumerate options (e.g. existing fields only / new field / new backend value) with each reader's effect, and the gate verdict each predicts on the pinned sphere (V5976, Q5974).
Falsifiers: region stored in sourcePatch against an existing reader; an existing backend value used for the chain; a gate-valid prediction without an independent per-quad region/localQuad oracle; hashing unset vertex identities; a missed reader.
STOP: every viable option changes a public struct/enum or field meaning -> record owner item B11 with options, decide nothing; any diff, insertion line/RemeshPipeline wiring, B8/B9/B10, CA-4b, runtime.
Then: DEFN chain quad lineage producer (exact diff, per B11 if needed) -> CB -> TB-EXEC -> TB-REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
