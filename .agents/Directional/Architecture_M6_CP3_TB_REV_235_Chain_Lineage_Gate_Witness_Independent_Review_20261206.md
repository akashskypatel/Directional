# M6-CP3-TB-REV-235 — independent completed-output lineage gate witness review (2026-12-06 UTC)

## Situation

**Accept the pinned witness only.** 13/13 pinned tests independently accepted; 11 inherited normalized logs and two cross-suite templates match. The product chain mesh has no vertex or quad lineage; the test-only vertex writer exposes the quad-lineage failure; synthetic quad records pass the gate. This is a gate witness, not a production producer or pipeline run. No build, test, benchmark, selector registration or product change in this review. Entry beacon 2026-12-06T22:24:04Z; prior execution COMPLETE named this review as successor. PR #8 open, draft, unmerged. No successor work.

## Background — primary authority

- Review snapshot `66a2f046be01bc3c10ba2f047f7305d3c0a30bdc`, run `47709923539`, job `146273024307`, artifact `16011774423`, ZIP SHA-256 `e1d9d7b0fd75ab4641cf60ad717aaf369434d06a86d38f00665925171e43a046`; source archive `393e307048b22eaf733eff64c693a97ef07aafda8c5bd7bc3d06f3cc824e024d`; 6282/6282 checks passed. The source snapshot is the entry plus its snapshot trigger. Comparison from candidate source to snapshot: 18 commits ahead, zero behind; no product, test, fixture or build changes. Independently checked 452/452 relevant source files (path and SHA-256) against candidate archive.
- Candidate `16009983722`, exact source `929a43c0f9c2188d9883f8e0279be79815d5ddaf`, ZIP `191f508fa7a065ee269c3183d728f6de93805c976c05e67c584f06d8d74adf1c`, manifest `26cb2805cb89d9a146f36a6885dfb468ad6a6a88d792f43a9ae8ea141c783558`; 23/23 checks and exact inventory. Source archive `d5411a241f64fc894584cfff24e5c25ba0ae50b160271196153b35580a6c5ca9`; executable `6f9e41d6337b2f08686b784dcc67991b653c0b399dce8ba7467a974c3635e691`, mode 100755; static ELF dependency inspection confirms GMP and GMPXX. Five source status files empty; compile-only receipt. See [CB-276](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-236-folded-cb276-2026-12-07-utc).
- [Execution](Architecture_M6_CP3_TB235_Chain_Lineage_Gate_Witness_Slice_Execution_Report_20261206.md): run `47707959566`, job `146266905465`, event `53e35220caf5c0a917acd273e4680d6f04b888c7`; mailbox `m6-cp3-tb235-runtime` on `workflow-mailbox`; result `16012560252`, ZIP `454dbc47eae6712e4927826373cb7ecd0ed5da55aed9a8a556c39b344a718d43`, manifest `55e1f61d91d1ee9ecfc12c0eef90ede8bdc4549efe46eeeb8b96c7bc75416e70`, 42/42 checks. Harness log `16012430816`, ZIP `a5af7c70f389d2cab016ae47dffaab35fd56bfdc798dd5096c6e6b0c8ddd951f`; wrapper log `16012001662`, ZIP `ea8de36b7dd8d5d94de9348c18cfafb0df397deee2311938f1e8131f3ca2f71e`. Executor `1b7ddd43f9e6b551eff6820133ec5095d7b77791`; harness SHA-256 `66cf5a12b2f205eb2142a966e6121902621a96fa2b11557ee069899ab76f6020` matches snapshot. Schema, parse, runtime and mailbox jobs pass; compile, apply and noop jobs skipped. Boundary receipt: preflight/postflight true, 13 planned/executed/passed, no configure/compile/relink/repair/benchmark. No runtime here.
- Comparator `16004502812`, ZIP `fbda25a0ec39ab0dd30811f1ca0f78e9ddaa7c630771574ae18bce62117deefe`, manifest `8cb7e0c9f1ab8329d5691c2a62d43ff5f874feaec3e0ab57c18b75017dfc9d14`; 36/36 checks and exact inventory. All receipts reopened from primary archives, not copied from execution report.

## Assessment

### AI-1 — exact frozen extraction and scope

[Definition](Architecture_M6_CP3_DEFN_P13_Chain_Lineage_Gate_Witness_20261206.md); manifest SHA-256 `b9afe182320877cf37faab25650a3342b62326f8a6463d95fb7563c278ba6a14`; diff `a7f04e8656058b1cf54093d7404ecc8733135e4cf63465bbebcc8f67cb4fcad7`. Reversed the exact diff in a four-file scratch copy of candidate source and checked all four pre-image Git blobs and SHA-256 values, then applied it again and checked all four post-images. Reverse and forward applicability pass; +118/-27 over four paths. No product edit in this review.

`PureQuadCompletion.cpp:4323–4353` computes size equality and per-record `valid()` for vertices, then quads, then evaluates the paired-source-triangle-boundary predicate on the same mesh and source faces as the removed block. Acceptance is both mapped flags and not paired; failure order is vertex, quad, paired. `RemeshPipeline.cpp:14477–14481` passes the exact prior operands, and uses the returned result at :14482, :14730 and :14792. The gate also needs a positive completed-quad count. The final diagnostic can prefer an earlier rejection detail. This is a static equivalence proof, not a full-gate run. The similarly named `validate_pure_quad_output_lineage` additionally checks patch equality and makes paired rejection optional; it is not interchangeable. The pre-existing comment immediately before the call says paired rejection is only a proof-fixture gate, but the code evaluates it unconditionally. Carry a comment correction when an authorized code turn touches this surface; no semantic change.

### AI-2 — independently re-derived runtime equality

All 13 filters and selected test names match the frozen TSV and each log has one RUN, OK and PASS with exit 0. Independently normalize CRLF and GoogleTest elapsed fields only; reproduce row 1–11 from the comparator's raw logs. Derive both new expected logs from comparator row 11 by changing the exact test identity and suite heading; independently reproduce existing template controls 4, 8 and 9. The new templates have no retained same-suite control, but the actual logs now match without extra normalization. TSV SHA-256 `b0bfca1eb9f51ae5df3bf058b12b9d15c4ab572ed9a854091ffe8dd2acba5ff9`; header + first 11 rows byte-equal prior TSV `b77bc5bc6f429cf78b17e8dbf7df76e485c5569b62a0d4322188f79d6fb69805`.

| Row | Observed normalized SHA-256 | Disposition |
|---|---|---|
| 12 | `3795e61b907c2d9c3c66dfd8570bcfe5407c52f143cd784f5e52b69fa728664d` | Cross-suite template match |
| 13 | `76ac26e1cfee6042e5acf1f430c75470a37a0d89ebb7772b307b9332e0e44905` | Cross-suite template match |

Raw-log hashes, normalized hashes and elapsed/resource records agree with the 13-row ledger. Total recorded elapsed 178.94 s; peak row resident memory 95892 KiB; all rows under 600 s. These are execution observations, not a performance attribution.

### AI-3 — non-vacuity and residual lineage producer

| Witness | Observation from exact test and passing log | What the assertion rejects |
|---|---|---|
| Row 12 (`SurfaceCellTracingDisplayTests.cpp:7005`) | Actual chain builder product: 5976 vertex rows, 5974 quads, zero vertex and quad lineage. Both mapped flags false, paired false, gate false, `MissingOutputVertexLineage`. | Changed counts, always-accept gate, ignored missing vertex lineage, wrong failure priority. |
| Row 13 (:7031), vertex-only | Test-only `assembled_mesh_source_provenance` succeeds; 5976 vertex records, no quad lineage. Vertex mapped true, quad mapped false, gate false, `MissingOutputQuadLineage`. | Always-reject vertex check, missing quad check, wrong reason. |
| Row 13, positive | Appends `{q, 0, Pattern, q}` for each of 5974 quads. Both mapped flags true, paired false, gate true, empty failure. | Always-reject gate, unconditional failure or wrong success reason. |

`RegionQuadMeshChain.cpp` delegates mesh construction to `assembled_quad_mesh`; `AssembledQuadMeshGeometry.cpp:116–139` writes IDs, positions and quads, not lineage. The provenance writer (:423 onward, vertex records :518–529) has no product call site; the test invokes it. The initial paired predicate is false because provenance size is wrong; that is not proof of non-paired geometry. The positive control tests structural completeness only; it does not prove correct source patch, operation-local identity, unique output indices or source ownership. No new paired-true or invalid-record mutation control in this slice. Do not infer integrated pipeline reachability: the phase-front branch can supply a different aggregate mesh at run time. AH-2/3 are witnessed on this pinned fixture; AH-4 remains conditional. The actual vertex and quad lineage producer is open; B7 insertion decision and independent validation remain with the flip. Do not promote based on a synthetic control.

### AI-4 — accounting and carried obligations

CP2 prefix SHA-256 `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 1127 rows `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 1134 rows `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296` contains the exact TB220 prefix. No full-gate rerun. Membership 1215; projected 1252 (37 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. Preserve TB221 row 1134 log-silence discrepancy and all existing production RED evidence.

AG-2 negative reuse non-vacuity gap carried; AG-3/CA-4b deferred until an aggregate product caller exists. AG-4/5 S2 consumer census complete, insertion line not chosen. CA-5a/CA-6a lifetime, CA-6b hard-feature scope, relation-owner refusal, mid-pass refusal, strict-validator graph count, AABB hit count H and production validator V remain open. B1, B3 production wiring, B4–B10, R5d production lineage, chain D7 QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B and bounded precision, Certified-vs-D1, and all other tracker obligations remain open. No new stable regression or loss of accepted green evidence in this slice. AI-3 is an open non-stable producer obligation, not a new stable event.

Procedural limits: some direct policy/handoff reads preceded the explicit snapshot-mode gate; full start-checklist and complete cumulative tool ledger cannot be attested. The timer started after initial reads; earlier request time governs. Local ledger parsing and normalization errors were corrected before comparisons; local Git ownership required an explicit safe-directory entry. Snapshot contains no remote Git history, so historical rewrite-base checks cannot be run locally; see boundary results below. No effect on product code, tests, or primary receipts.

## Recommendation — exactly one authorized successor

The preceding handoff authorizes a chain vertex+quad lineage producer definition; freeze its descriptive canonical ID below. Do not execute it in this review. The definition must not weaken the existing gate or treat the synthetic records as real evidence.

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-VERTEX-QUAD-LINEAGE-PRODUCER
Owner: runtime-free definition only; see Architecture_M6_CP3_TB_REV_235_Chain_Lineage_Gate_Witness_Independent_Review_20261206.md and the chain mesh provenance and dispatch component caller S2 definitions.
Do: derive the real chain vertex and quad lineage producer from existing certified ownership, source support, region and operation-local identities; define complete, unique, correct row-to-owner correspondence and refusal reasons. Derive pinned positive and negative witnesses from actual producer data, not synthetic records. Freeze one exact bounded CB/TB/REV slice only if the proof and authority are sufficient; otherwise record the unresolved definition.
Falsifiers: missing, duplicate, wrong-row, wrong-owner or invalid source/feature lineage; non-authoritative operation-local identity; partial output on refusal; a synthetic or paired-only result accepted as producer proof; changed existing gate semantics or an unproved inherited selector change.
STOP: no product change or runtime in DEFN; no insertion-line choice or wiring (65D/B7); no aggregate hoist (AG-3/CA-4b deferred until a product caller exists), owner B8/B9/B10 decision, hard-feature scope expansion, weakened checks, timing claim, tier/selector promotion or hidden TB213 RED.
Then: CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | CP2, TB220 and TB221 exact hashes and prefix above; no selector edit. |
| Decisive claims independently re-derived | Source archive, four pre/post blobs, artifact manifests, log comparisons, test and call-site predicates above. |
| Non-vacuity checked | AI-3; negative and positive controls, limitations carried. |
| Prior obligations discharged/carried | AI-3/4; AH-2/3 pinned only, AH-4 and AG/CA/B/R5d carried. |
| Stable accounting | Membership 1215; projected 1252 (37 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. |
| New candidates/obligations recorded | AI-3 open producer obligation; tracker updated; no new stable event. |
| ORIENTATION currency line | TB-REV-235, 2026-12-06 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §§3/7 updated; §4 unchanged (no production witness); §8 unchanged (no new recurring defect). |
| CHANGELOG | Review entry added and prior pending review amended. |
| ROADMAP | Current scope and deferred hoist corrected. |
| Selector manifest | Unchanged: no registration or full gate. |
| LESSONS | No new lesson required; existing frozen-evidence and non-vacuity policies govern. |
| Consolidation under CLEAN_UP_POLICY | CB-275 preserved in D3 consolidated record, original removed, live citations repaired. |
| Successor frozen | `M6-CP3-DEFN-P13-CHAIN-VERTEX-QUAD-LINEAGE-PRODUCER`; falsifiers and STOP above. |
| Turn boundary held | Runtime-free; no product, test, fixture, selector or build mutation. |
| review_check.py boundary | Code and selector checks PASS; historical rewrite baseline 8b7299b43 is absent in the snapshot, so four history checks FAIL. Independently compared all durable headings with exact snapshot; all preserved. Documentation drift audit: zero errors; size/protected-change warnings only (review landing-file edits authorized). |
| `STATUS` lifecycle maintained | Entry recorded; final beacon only after remote application and cleanup. |
| Pushed to origin, branch in sync | Remote workflow applies the verified patch to the working branch; verify exact applied paths, cleanup, and final beacon before reporting completion. Local synthetic snapshot has no origin. |

## Adversarial review (AJ)

Each claim below was checked against the code at HEAD (`src/geometry/AssembledQuadMeshGeometry.cpp`, `include/directional/geometry/AssembledQuadMeshGeometry.h`, `src/geometry/RegionQuadMeshChain.cpp`, `include/directional/geometry/RegionQuadMeshChain.h`, `include/directional/geometry/PureQuadCompletion.h`, `src/geometry/PureQuadCompletion.cpp`).

- **AJ-1 (accept):** AI-1..AI-4 are accepted. The CB-276 extraction equivalence and its 13/13 rows stand. The AI-1 comment-correction carry stands: `RemeshPipeline.cpp:14474–14476` says paired rejection is only a proof-fixture gate, and `validate_completed_output_lineage` (`PureQuadCompletion.cpp:4323–4353`) evaluates it unconditionally.

- **AJ-2 (split, accept):** The frozen producer DEFN (`M6-CP3-DEFN-P13-CHAIN-VERTEX-QUAD-LINEAGE-PRODUCER`) does bundle vertex lineage, quad lineage, refusal semantics and both witnesses in one definition. The slices have different sources: vertex records come from the existing writer (AJ-3); quad records come from a separate identity (AJ-4). The split is accepted, and the NEXT_TURN below is the vertex slice.

- **AJ-3 (vertex slice, verified with corrections):**
  - Writer. `assembled_mesh_source_provenance` (`AssembledQuadMeshGeometry.cpp:423`; vertex records `:518–529`) has no product call site. A search of `src` and `include` finds only its definition and header. Its callers are in `tests/SurfaceCellTracingDisplayTests.cpp`. The chain's product call at `RegionQuadMeshChain.cpp:232` is `assembled_quad_mesh` only.
  - Inputs. The writer takes `(mesh, complex, sourceVertices, sourceFaces, sourceAuthority)`. `build_region_quad_mesh` (`RegionQuadMeshChain.cpp:102–104`) has all five in scope: `mesh` and `complex` are `products.mesh` and `products.complex` (`RegionQuadMeshChain.h:58–59`), and `sourceVertices`, `sourceFaces` and `sourceAuthority` are its own arguments. Nothing is missing for the writer's inputs. The product path does not hold `SourceTopologyRegions` as a product member, but it does not need one, because it is an argument.
  - Refusal. The writer returns `std::variant<PureQuadMesh, AssembledMeshProvenanceFailure>`, so a refusal yields no partial mesh. The "no partial output" assertion can be met by construction.
  - Records written. The vertex records set `outputVertex`, `kind`, `sourcePoint`, `sourcePatch`, `localVertex` and `sourceSupport` (`:521–529`). They do not set `stitchIdentity`, `authoritativeIdentity`, `sourceTopologyRegions`, `sourceCharts` or `sourceIsolationSheets`. `PureQuadVertexLineage::valid()` (`PureQuadCompletion.h:282–320`) checks only `outputVertex` and `sourcePoint`, which is why row 13 passes the vertex predicate. This is a correction to the framing "vertex lineage": the records are valid under the gate but thin under the owner model.
  - Consequence for quads. The stitch's quad cycle hashes read `stitchIdentity` and `authoritativeIdentity` (`PureQuadCompletion.cpp:3776–3808`). A quad producer built on these records would hash default identities. The vertex slice must either set these fields or record that they remain unset and that the quad slice must not depend on them.
  - Identity oracle. The chain has no independent per-row provenance field. Its only chain-side truth is `complex.vertices[v].point`, plus `supports` and `sourceAuthority`. "Source point equal to chain provenance per row" therefore needs an oracle derived from `ExactSourcePoint` and `SourceTopologyRegions`, not from the writer. This is a correction to the AJ-3 wording.
  - Row 13 is structural (AI-3). The identity assertion is new and must be defined in the DEFN.

- **AJ-4 (quad slice, corrections):**
  - Region-local identity. The TB220 citation exists: the execution report (`Architecture_M6_CP3_TB220_Four_Sided_Disc_Balanced_Embedding_Execution_Report_20261204.md`, `:36`, row 1116) prints `hit region=7 localQuad=945 face=5934 lifted-quad-self-intersecting quad=0`. That is a region-local quad identity printed by the chain-side region quad diagnostics. It shows that a region/localQuad identity exists. It does not show that the identity maps onto `PureQuadFaceLineage` fields: `sourcePatch` and `operationLocalQuad` carry no region field. The quad DEFN must derive that mapping from code. The TB215 line (`region=7 localQuad=269`, `:35`) is a different lift-census record and is not this chain.
  - Withdrawn: my earlier statement that the TB220 report does not contain `region=7 localQuad=945` was wrong. The citation is at `:36`, and I misread the grep output that showed it.
  - The type is `PureQuadFaceLineage` (`PureQuadCompletion.h`), not `PureQuadQuadLineage`. Its `valid()` requires `outputQuad >= 0 && sourcePatch >= 0 && operationLocalQuad >= 0`. It has no region field.
  - The stitch writes quad lineage by copying the per-patch `quadLineage[localQuad]` entry, setting `outputQuad` and the two cycle hashes (`PureQuadCompletion.cpp:3776–3808`). The chain has no `PureQuadPatch`, so a chain quad producer must create `PureQuadFaceLineage` records itself; it cannot reuse the stitch path. The cycle hashes depend on the vertex identities noted in AJ-3.

- **AJ-5 (paired predicate, verified):** `output_is_only_paired_source_triangle_boundaries` (`PureQuadCompletion.cpp:4314`) reads `mesh.vertexProvenance`. It returns `false` early when `vertexProvenance.size() != vertices.size()` or when `quads` is empty. Before the writer is wired the vertex provenance is empty, so the early return applies. That is why the paired flag is false on the chain path today, and it is not evidence about the geometry (AI-3). Once the writer is wired, the predicate evaluates on real provenance and its outcome on the chain mesh is unpredicted. The vertex slice must predict and assert it, as AJ-5 says.

NEXT_TURN (identical in this section, the handoff Mandatory block and the first fenced NEXT_TURN in TODO.md):

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-VERTEX-LINEAGE-PRODUCER
Owner: runtime-free DEFN only (vertex slice; AJ-2 split); no product change or execution.
Authority: TB_REV_235 record incl. AI-1..AI-4 and AJ-1..AJ-5; Chain_Lineage_Gate_Witness DEFN; Chain_Mesh_Provenance DEFN; S2 DEFN AH-1..AH-4.
Do: reuse the existing assembled_mesh_source_provenance writer on the chain product path (RegionQuadMeshChain); establish its inputs exist in chain products or record what is missing; freeze one exact CB/TB/REV slice (product wiring + tests) whose product-path witness on the pinned sphere asserts: 5976 valid vertex lineage records with source point equal to chain provenance per row; gate reason moves MissingOutputVertexLineage -> MissingOutputQuadLineage; paired predicate outcome predicted and asserted; refusal leaves no partial output.
Falsifiers: wrong-row/owner vertex lineage; gate reason unlike prediction; paired outcome unlike prediction; existing gate or accepted rows changed.
STOP: quad lineage (next slice), new writer duplicating the existing one, insertion line/wiring into RemeshPipeline (65D/B7), owner B8/B9/B10, aggregate hoist (CA-4b), weakened checks, timing claim, tier/selector promotion, hidden TB213 RED.
Then: CB/TB/REV -> DEFN chain quad lineage producer (region/localQuad identity) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
