# M6-CP3-TB-REV-237 — quad lineage schema independent review (2026-12-07 UTC)

## Situation

Accept S1 on the frozen slice only. No checkpoint, selector, product or timing promotion. No runtime or build in this review. The next authorized action is S2 DEFN only after formal closeout.

## Background — immutable authority

- [TB237 execution](Architecture_M6_CP3_TB237_Quad_Lineage_Schema_Slice_Execution_Report_20261207.md); source `20987919f41efe0ad2ce9ad28b3ee4a140141dfb`; package `16085846467`, ZIP SHA-256 `6ece66397562277ddd753da2e35f21ce74047d5026771be3c00c74fe1c4823c4`; 24/24 entries and exact inventory; manifest `6cc7388ede00683ed6d8a4d8a74e988d704c03ecea0b8e97687859019feb5688`. Compile run/job `47874703167` / `146823653051`; archived source SHA-256 `ecb7c09d99312a73bd3c561cfc38a695dc8afac71a3ec3fb01f619fa1db16aad`. Git archive identifies exact source. Five source status receipts empty. Both test targets have archived executable modes and static ELF dependency entries for libgmpxx and libgmp. `runtimeExecution=false` in compile boundary.
- Runtime run/job `47884532434` / `146858424808`; event `7127536110e463bdbe0f281e184e725084ce7132`, executor `b1721eaaecf2fd93e22817bbe7087ca845c402fd`; result `16089542446` ZIP `2e75d95a05152551698f69e82376f0b2ba0e0a11a0fc1182f487420f42634b5a`; manifest `2f485dd7c0795486acc3259d848f2ceb736c4911ff752f0d7e79e24ccc55d694` 57/57. Harness log `16088797768` ZIP `aae0bfad93b58868fe67b5408169253d942347f5fb3d071d66c813a2128a4116`; wrapper log `16089014060` ZIP `3ca248aac7e575378e2a7067012afa598295437e14ef22d8ad8d0e3abbca6ee7`. Wrapper exit 0 and exact harness SHA `20c883f3c410fffc681ab91b139a1f2cc0c36a9f4d2595f7ed1fb46340a9791d`. Harness stdout JSON independently equals all 18 ledger entries and boundary. No compile/configure/relink/repair/benchmark; preflight/postflight true. No new runtime.
- Comparator TB236 `16017406458`, ZIP `c305e122610de0223a9b00007a336cf72b9b1c2244dbf6983cea8e7273f745d9`, 45/45; silent template TB227 `15946492790`, ZIP `322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf`, 99/99. Both exact inventories verified. Snapshot `b20dbc12a8be27c69790a5e84f87348eb9e45cf7`, run/job `47887659865` / `146869277330`, artifact `16089887112` ZIP `5496384b818d54d9f2e24a7547a9e199d2193afe8dc79a53bc4376e38db8a967`, 6297/6297 verified; source archive `70bf5b33c1a17848bd6c56ace057b960636bc48b7e8cd4dfe4a7b49507962974`. Snapshot log `16090536262` verified. Current snapshot and candidate compare equal across 443 product, test, benchmark and build files.

## Assessment

### AN-1 — Frozen bytes and log re-derivation

Re-hash exact diff `2e2a465a63e0941e695d547abe42a2cce76c91233058b787419cadcf43af546f` and reverse-apply/forward-apply against the candidate source in scratch. All six pre/post Git blobs and SHA-256 match the [manifest](gates/Architecture_M6_CP3_CB278_TB237_Quad_Lineage_Schema_Exact_Manifest.md); +128/-0. No other intended source path changes. The [18-row case manifest](gates/Architecture_M6_CP3_CB278_TB237_Quad_Lineage_Schema_Slice_Case_Manifest.tsv) begins with the exact prior 14 rows. Independently parse each raw log and time receipt: one exact RUN/OK, one PASS, zero failed/skipped, exact binary/filter, process exit zero. 18 distinct identities. Raw and normalized SHA-256 match all ledger rows. Remove only the frozen gtest time values. Rows 1–14 equal TB236 normalized bytes, rows 15–18 match both the TB227 silent row and the independently stripped TB236 row 14, with test/suite name substitution. Rich template controls 14/13/4 reproduce. Stored predictions and four frozen new hashes agree. Sum 255.20 s, peak 101604 KiB; no timing attribution. Logs attest PASS, not the values of silent assertions.

### AN-2 — Schema and encoding contract

`PureQuadCompletion.h` appends backend value 6 and name; old integer values and names stay fixed. `region=-1` is the final member; positional initializers with omitted member get -1; `valid()` is unchanged. `PatchDescriptor.cpp` explicitly returns 1 for the new backend, equal to old fallback. No existing producer writes region or uses the new backend. R4 (`RemeshPipeline.cpp:2835` onward) mixes each original eight-word record unchanged if region is negative. For a set region it mixes `0x5245474E5155414C` then the nonnegative integer. The tag cannot be the sign-extended 32-bit next outputQuad or a realizable boundary-vertex count (vector of int; the tag exceeds maximum addressable element count on the target). This establishes stream separation, not collision-free hashing. R25 (`BenchmarkQuality.cpp:971,1338,1385`) appends the region only if nonnegative; the sorted face records carry their explicit length via append_record, and the outer component record is also length-framed. Unset-region records are byte-identical before hashing. No change to merge/remap, sourcePatch, validation, or producer ownership. Accept B11 option B+C and AM-4 tagged R4 / framed R25 for S1; no alternative untagged R4 because it lacks a record discriminator. No new field interpretation for sourcePatch.

### AN-3 — Non-vacuity and limits

- Row 15 reconstructs the previous completion word stream for three nondefault face records, including distinct operations/variants, boundary flag and a high-bit hash; nonempty vertex/boundary lists. It guards unset-region compatibility for this fixture. It shares hash primitives with the implementation and is not an independent proof of the hash algorithm.
- Row 16 asserts the default -1 and compares the same record with 0 and 1. This reaches the region path and detects omission of the region value, but does not independently pin the tag word or its placement. The static encoding check in AN-2 supplies that evidence for the current source. Carry exact stream oracle coverage as a non-stable test obligation if encoding changes or before production promotion.
- Row 17 checks integer/name pairs for all seven enum values, not only the new value. It establishes compatibility of the named enum cases on this package.
- Row 18 creates an eight-vertex two-face/two-component produced result with full vertex/face lineage counts; the only mutation is the first face region. A nonzero digest for region 0 and inequality against -1 and 1 prove pinned sensitivity. Region is not used by early validation; the shape, indexing and lineage count guards remain identical. It does not independently pin an old R25 digest value or the new framing word sequence; static inspection establishes old-record neutrality. Carry exact record-stream oracle coverage before production promotion. Neither new hash test is proof of general collision freedom, output ownership or actual chain geometry. No test weakened or changed in this review.
- Rows 1–14 maintain the earlier pinned assertions; row 14 still verifies 5976 reference vertex-lineage/provenance records, 5974 quads, empty quad lineage, paired=false and MissingOutputQuadLineage. S1 adds no writer. Preserve the AK-3 limitation: vertex reference fields do not cover every barycentric/provenance and identity attribute; refusal remains static-only. S2 must independently derive real region/localQuad identity, not pass the gate by filling arbitrary nonnegative fields. S3 is required for complete lineage because cycle hashes and chain vertex stitch/authoritative identities remain unset.

### AN-4 — Accounting and carried obligations

Re-hash CP2 header+491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 1127 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 1134 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`, exact TB220 prefix. Membership 1215; projected compiled API 1256 and one producer test, not registered. CP2 491/491; TB220 strict 1127/1127; TB221 prospective only; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. No new stable regression or produced-witness debt. Preserve TB221 row 1134 silence discrepancy, TB213 RED, historical STOP, all production RED evidence. AM-3 S1 accepted only; AM-4 resolved for exact source. AM-1 row 13 retarget pre-writer and row 14 actual writer expectations remain. AM-2 and S3 carry. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex portion only; AI-4 unchanged. AJ-1/2/3/5 pinned only; AJ-4 actual quad mapping open. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity; AG-3/CA-4b deferred until aggregate product caller; AG-4/5 census complete; B7 insertion open. CA-5a/CA-6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 and all standing obligations remain open. Four residual production quality failures remain (reverse P95/max, field P95, size P95). No production acceptance.

## Recommendation — exact successor, not started

Superseded by AO-4 (below): the NEXT_TURN in this section is not the successor.

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER
Owner: runtime-free S2 DEFN; freeze exact writer diff, manifest and test slice; no implementation/build/run.
Authority: Architecture_M6_CP3_TB_REV_237_Quad_Lineage_Schema_Independent_Review_20261207.md (AN-1..4); F3/AM, S1 manifest, AK-3/AL.
Do: derive outputQuad -> (region,q) from support order; sourcePatch=0 before vertex writer; 5974 real records (6x985 + 2x32), CertifiedRegionAssembly and independent per-quad oracle; preserve 5976 reference vertices; transactional refusal. Row 13 pre-writer, row 14 real writer (incl. AM nonfatal EXPECT); preserve all claims and S1 encoding. Predict both mapped flags, paired=false, gate valid=true on pinned sphere only; complete lineage requires S3.
Falsifiers: wrong row, missing/duplicate region/q, sourcePatch/backend misuse, changed vertex reference, lost gate-order/synthetic control, changed unset digest, fabricated identity/hash, partial refusal, lost inherited claim. R4 tag/R25 framing require exact encoding evidence.
STOP: ambiguous field/ownership semantics, unproven refusal, hashing unset identity as authority, weakened checks, insertion line/RemeshPipeline wiring, B8/B9/B10, CA-4b aggregate hoist, full gate, hidden TB213 RED, timing or promotion.
Then: CB/TB/REV -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3: stitch/authoritative identities, cycle hashes) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | AN-4; exact CP2/TB220/TB221 prefix. |
| Decisive claims independently re-derived | AN-1/2; six pre/post blobs, 443 source files, exact inventories, 18 raw logs, two templates. |
| Non-vacuity checked | AN-3; explicit limits on encoding witnesses and pinned scope. |
| Prior obligations discharged/carried | AN-4; S2/S3, AM, AI/AJ/AH/AG/CA/B/R5d retained. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491; TB220 1127/1127; membership 1215. |
| New candidates/obligations recorded | Non-stable exact encoding oracle coverage carry; no new stable event. |
| ORIENTATION currency | TB-REV-237, 2026-12-07. |
| ORIENTATION §3 / §4 / §7 / §8 | Update current review, witness reference and priority; no new defect pattern. |
| CHANGELOG | Review entry and execution adjudication. |
| ROADMAP | Update current position; no checkpoint change. |
| Selector manifest | n/a; no selector added or accepted. |
| LESSONS | Existing non-vacuity and receipt lessons 160/170/171 apply; no new general pattern. |
| Consolidation | CB-277 folded verbatim into D3, original filename/hash indexed; live links repaired. |
| Successor frozen | M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER; runtime-free DEFN only. |
| Turn boundary | No product, test, fixture, benchmark, build, selector or policy edit; no binary run. |
| review_check.py boundary | Product/build/selector checks pass; four historical rewrite checks fail because exact historical Git objects are absent. No full green. |
| STATUS lifecycle | Entry 2026-12-07T18:10:31Z, previous beacon EXEC complete; final beacon after apply and cleanup. |
| Push to origin | Confirm workflow result and cleanup before final beacon; no local remote-tracking history. |

Procedural deviations: initial policy/handoff/TODO/orientation connector reads occurred before explicit snapshot selection; output truncated. Subsequent inspection used verified snapshot. Timer began after initial Library read, not the first invocation. Tool-call ledger partial/unknown, not reconstructed. No connector safety rejection observed to date. Historical Git baseline absent from snapshot; no clone. Documentation audit result below. All procedural limits remain visible; do not infer full historical audit from snapshot checks.

Documentation drift audit: 0 errors; protected-change warnings for handoff, orientation and roadmap reflect the authorized review closeout sections (no policy edit). Orientation historical summaries compacted to linked owning records; handoff length warning remains, with successor instructions and durable context preserved. Four historical boundary checks unavailable; current product and selectors clean.


## Adversarial review (AO)

Static review at origin `5990fef17`. Every citation was re-checked against that tree. Correction: the benchmark face record and permutation check are in `src/bench/BenchmarkQuality.cpp`, not a bare `BenchmarkQuality.cpp`.

**AO-1 (S1 bytes and encoding: accepted; AN-1 and AN-2 stand).** TB-REV-237 accepted the S1 freeze without recording a contract gap. The schema added `region` with no behavioural consumer and no coupling to the backend. The only product readers are the two digests: `src/pipeline/RemeshPipeline.cpp:2852-2854` and `src/bench/BenchmarkQuality.cpp:1343`. `valid()` (`include/directional/geometry/PureQuadCompletion.h:329`) reads neither `region` nor the backend, so it accepts a `CertifiedRegionAssembly` record with `region == -1` and accepts `region >= 0` on any other backend. This is not a defect in the shipped bytes; it is an open contract gap.

**AO-2 (gate weakness; DESIGN :235 A8, :804 complete lineage).** `validate_completed_output_lineage` (`src/geometry/PureQuadCompletion.cpp:4323-4354`) checks only count and `valid()`. `validate_pure_quad_output_lineage` (`:4356`) adds only `sourcePatch == mesh.sourcePatch`. Neither checks `outputQuad == row`, uniqueness, or the region/backend coupling. All five writers set `outputQuad` to their index: `PureQuadCompletion.cpp:1752/1784`, `:3778-3785/3808`; `RemeshPipeline.cpp:9216/9222/9229`, `:11995/12003`, `:12043/12047`. The merge offset at `RemeshPipeline.cpp:18983` is conditional. The aggregate permutation check (`RemeshPipeline.cpp:17394-17399`) and the benchmark check (`src/bench/BenchmarkQuality.cpp:1059-1062`) require a permutation, but the chain has no aggregate caller, so nothing on the chain path checks it. Consequence: 5974 identical records `{0,0,CertifiedRegionAssembly,0}` pass the gate with `valid=true`, so S2's STOP ("must not pass the gate by filling arbitrary nonnegative fields") cannot be enforced today.
Decision (owner delegation): add a narrow gate-invariant slice before the S2 writer, so the writer first meets a gate that can falsify it. Rejected: (a) fold it into S2, which makes S2 monolithic with the writer and its checker in one diff; (b) defer it past S2 or S3, which accepts a writer under a gate that cannot catch arbitrary fields.

**AO-3 (S2 oracle must be origin-based).** The offset-sum formula `o = Σ_{r'<r} |supports[r'].disc.quads| + q` is the writer's own formula, so as an oracle it is a tautology. The oracle must instead: for each output quad `o` with record `(R, q)`, find the support with `region == R`, take `disc.quads[q]`, and check that each `mesh.quads[o][c]` has origin `{R, local[c]}` in `complex.vertices[].origins` (`include/directional/geometry/CertifiedQuadComplexAssembly.h:66-75`), in cyclic order. Every `(R, q)` pair must appear exactly once (5974 = 6×985 + 2×32). Falsifiers: swapped region blocks, a rotated quad, a reused q. The int-to-`NetworkRegionId` mapping (`SemanticId::index`, `include/directional/authority/AuthorityIds.h:209`; `NetworkRegionId`, `include/directional/geometry/RegionQuadSupport.h:84`) must be defined in one place; `supports[r].region == regions[r].id` is enforced at `src/geometry/CertifiedQuadComplexAssembly.cpp:161-162`. `sourcePatch = 0` changes the 5976 vertex-lineage `sourcePatch` values from -1 to 0. That is safe for row 14 and `tests/SurfaceCellTracingDisplayTests.cpp:6862`, which compare relatively, but it changes the unpinned completion digest; S2 must state this.

**AO-4 (realigned sequence; replaces the TB-REV-237 Then chain; AN-4 carried unchanged).** GATE-INVARIANTS DEFN → CB-279 → TB-EXEC-238 → TB-REV-238 → S2 writer DEFN → CB-280 → TB-EXEC-239 → TB-REV-239 → S3 vertex identity DEFN → CB/TB/REV → hard-feature scope (incl. CA-6b) → isolation-seam → degraded producers → Certified-vs-D1 → 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

**NEXT_TURN** (identical in this record, the handoff Mandatory block and TODO.md's first fence):

```text
NEXT_TURN: M6-CP3-DEFN-P13-QUAD-LINEAGE-GATE-INVARIANTS
Owner: runtime-free DEFN; freeze exact diff, manifest and test slice for record-level quad-lineage invariants in the completed-output gates; no implementation/build/run (-fsyntax-only allowed).
Authority: Architecture_M6_CP3_TB_REV_237_Quad_Lineage_Schema_Independent_Review_20261207.md (AO-1..AO-4); DESIGN A8 (:235), :804; writer census at 5990fef17.
Do: census every caller of validate_completed_output_lineage and validate_pure_quad_output_lineage, every valid() reader, and every writer reaching them; prove outputQuad == row for each gate input (merge offset RemeshPipeline.cpp:18983 conditional). Freeze checks: outputQuad == row; CertifiedRegionAssembly iff region >= 0; (region, operationLocalQuad) unique among CertifiedRegionAssembly records; one typed failure each, after existing vertex/quad-count/paired order. Place the coupling in valid() or the gates by census evidence. Witnesses: synthetic positive; one negative per invariant (permuted outputQuad, duplicate (region,q), CertifiedRegionAssembly with region -1, region on another backend); existing gate rows unchanged; row 14 still MissingOutputQuadLineage.
STOP: a caller whose input violates an invariant (choose the recommended design-conforming option and record it; never weaken), positional-initializer breakage, chain writer, sourcePatch change, RemeshPipeline wiring, enum or digest change, weakened tests.
Then: CB-279 -> TB-EXEC-238 -> TB-REV-238 -> DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER (S2: sourcePatch 0; 5974 records; region int<->NetworkRegionId in one place; origin-based (region,q) oracle, not offset sum; rows 13/14 retarget; gate valid=true under invariants) -> CB-280 -> TB-EXEC-239 -> TB-REV-239 -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
