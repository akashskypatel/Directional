# M6-CP3 DEFN-P13-QUAD-LINEAGE-SCHEMA (2026-12-07 UTC)

Slice S1 of AM-3. Authority: [Field_Semantics DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Quad_Lineage_Field_Semantics_20261207.md) §F2, §F3 (F3a R4/R25/R14/R15/R27, F3d-1..4) and AM-1..AM-4; DESIGN complete-lineage (`:804`) and A8 (`:235`); frozen CB-277 manifest (rows 1–14). Base `8af2f8df1` (= `72c61cc6c` plus STATUS). Runtime-free: no build or run. The only local check was `-fsyntax-only` in a scratch worktree.

**Outcome.** The exact diff, manifest and TSV are frozen (CB-278 / TB-EXEC-237):
- Diff `Architecture_M6_CP3_CB278_P13_Quad_Lineage_Schema_Exact.diff`, `2e2a465a…546f`, 10330 B, additions only.
- Manifest `gates/…CB278_TB237_Quad_Lineage_Schema_Exact_Manifest.md`, `3280eb38…b075`.
- TSV `gates/…CB278_TB237_Quad_Lineage_Schema_Slice_Case_Manifest.tsv`, `ecab2f82…39ef`: rows 1–14 byte-equal plus rows 15–18.

## A Contract

| Site | Change | Proof that existing outputs are unchanged |
|---|---|---|
| `PureQuadCompletion.h` enum | `CertifiedRegionAssembly = 6` appended after `SourceGridRecovery = 5` | Values 0–5 keep their integers. AM-1 found no count-sized arrays. |
| `pure_quad_completion_backend_name` | case → `"certified-region-assembly"` | Existing cases unchanged; R27 (conflict text) now names the value instead of `"unknown"`. |
| `PureQuadFaceLineage` | `int region = -1;` after `canonicalAuthoritativeCycleHash`, last member (F3d-1) | The five positional initializers (`RemeshPipeline.cpp:11993`, `:12037`; tests `:7061`, Phase18 `:1076`, `:1109`) give at most 4 values, so region defaults to -1. `valid()` unchanged. |
| `hash_completion` (R4) | after the 8 record words: `if (region >= 0) { tag; region }` | For region -1, the word stream is identical to the stream before the diff. |
| Benchmark face record (R25) | `if (region >= 0) faceRecord.push_back(region)` after the 5 lineage words | For region -1, the record is byte-equal. |
| `completion_variant_count` (`PatchDescriptor.cpp:923`) | `CertifiedRegionAssembly` joins the `return 1` group | Same value the function already returned after the switch. The case only removes the new `-Wswitch` warning. |

There is no chain writer, no `sourcePatch` change and no merge or remap change. R11, R13 and R17 copy the record whole (F3d-3).

## B Decisions (owner delegation 2026-12-07)

1. **Name: `CertifiedRegionAssembly` / `"certified-region-assembly"`.** It names what produces the quads: one certified quad complex (`CertifiedQuadComplexAssembly.h`) assembled from per-region quad meshes. This matches F3 option C's wording, "certified region assembly".
   - Rejected: `RegionQuadMeshChain`. That is a type name, not an operation.
   - Rejected: `Assembly`. Too broad: the aggregate path also assembles.
   - Rejected: `CertifiedRegionQuads`. It names the data, not the operation.
2. **AM-4, R4 hash: tagged.** `hash_completion` has no per-record length framing; only the record count is mixed. An untagged optional word would let a record's region stand where the next record's `outputQuad` or the boundary-vertex count would be. The tag `0x5245474E5155414C` is a function-local `constexpr` in `hash_completion`. Its high word is neither 0 nor all ones, so it equals neither a sign-extended `int` nor a count below 2^32. The stream therefore parses uniquely.
   - Rejected: no tag. The ambiguity above remains.
   - Rejected: always hashing a presence flag. It changes every existing digest, a falsifier.
3. **AM-4, R25 record: untagged.** The face record is already length-framed: `append_record` prefixes its size. The tail is 5 or 6 words and parses uniquely.
   - Rejected: a tag. It adds a word that carries no information.
   - Rejected: a shared public tag constant. It would widen the API for one benchmark word.
4. **No new API.** `hash_completion` is already public (`RemeshPipeline.h:1769`). The benchmark record is reached through the public `benchmark_output_semantic_hash`, using the existing `semantic_two_component_result` fixture.
   - Rejected: extracting the face lineage record into a public function. Considered and withdrawn, because the public digest already witnesses it.
5. **`completion_variant_count` gets a case** with the same return value. Leaving it out would add a compiler warning for a reachable enum value. F3 said no case is needed for behaviour; that remains true.
6. **Witness placement.**
   - Rows 15–17 are in `AssembledQuadMeshProvenance`, the lineage suite of the compiled API binary that runs rows 1–14.
   - Row 18 is in `SurfaceCellTransitionQuotient` next to the `SemanticDigestDetects*` rows. That file is in the only default target linking `BenchmarkQuality.cpp`.

## C Witnesses

**(a) The existing digest is unchanged: row 15, `CompletionDigestOfFaceLineageWithoutRegionIsUnchanged`.**

*Census.* No accepted row pins a completion digest or a benchmark record value. Every use of `hash_completion` and the semantic digest in a test is relational:
- `SurfaceCellsPhase10Tests.cpp:6554`: baseline equals tampered.
- `SurfaceCellTransitionQuotientTests.cpp:7984/8020/8494/9114`: invariance checks with EQ.
- `:9857-9927`: `SemanticDigest*` with EQ/NE.
- `SurfaceCellPipelinePhase20Tests.cpp:741` and `MilestoneGP27Tests.cpp`: historical target, not default.

There are no 64-bit digest literals in `tests/`. So the witness is frozen from current behaviour.

*Design.*
- `face_lineage_digest_mesh()` builds a mesh with:
  - three face lineage records of varied operation, variant, boundary flag and cycle hashes (one a high-bit hash);
  - non-default `sourcePatch`, vertices, boundary vertices, backend and centre-fan flag.
- The test recomputes the digest with the public primitives (`structural_hash_seed`, `hash_combine_*`, `hash_vector`, `hash_matrix`), word for word in the order `hash_completion` uses at `72c61cc6c` (`RemeshPipeline.cpp:2744-2851`). Each face record is exactly its eight fields.
- It asserts that the reference equals `hash_completion(mesh)`. A premise ASSERT pins the empty sections that the reference writes as `0U` counts.

*How the expected value is derivable before the diff.* The reference is the pre-diff algorithm, readable at origin. The test uses no symbol the diff adds, so it compiles and passes unchanged against origin.

*Non-vacuity.* Any change to the stream for region -1 records makes it fail:
- unconditional region hashing;
- an always-mixed tag or flag;
- a reordered field.

*Limit.* It pins the record word stream, not the primitive implementations, which both sides share.

For R25 there is no runtime pin. Neutrality is shown statically: the only edit is inside `if (lineage.region >= 0)`, and every existing producer leaves region -1 (positional initializers above; no writer sets it). This is recorded as a residual.

**(b) Region set versus unset.**
- Row 16, `CompletionDigestSeparatesFaceLineageRegions` (R4):
  - asserts that a default record has `region == -1`;
  - setting region 0 on record 1 changes the digest;
  - region 0 and region 1 differ, so the payload is hashed and not just the tag.
- Row 18, `SemanticDigestDetectsFaceLineageRegion` (R25): the same three checks on `benchmark_output_semantic_hash`, with `ASSERT_NE(0U, …)` so that a refused result cannot pass vacuously.

**(c) Name: row 17, `CertifiedRegionAssemblyBackendIsAppendedWithItsName`.** For all seven values it asserts the integer 0–6 in order and the exact name string. It falsifies reordering, an insertion before 6, and a missing name case, which would print "unknown".

## D Accepted-row impact

- Rows 1–14 do not read `region` or the new value. The chain still writes no quad lineage (S2).
- Their sources are unchanged, except that the test file gains code appended after row 14's tests. Their predictions stay at TB236's observed values.
- Accepted relational rows that compare two region -1 meshes keep their relation, because both sides' streams are unchanged.

## E Falsifiers

Any one of these refutes the slice:
- a change to any existing digest or record;
- `region` not last;
- enum values reordered or renumbered;
- a chain writer, or a `sourcePatch` or merge change;
- a weakened or removed assertion;
- row 15 compiled against a symbol the diff adds.

## F STOP conditions (CB/TB)

- A blob or sha mismatch.
- An edit beyond the diff.
- A compile failure: report it, do not fix it.
- Row 15, 16, 17 or 18 FAIL.
- Rows 1–14 outside their observed normalized hashes.
- More than 600 s on a row.

A PASS with a different hash on row 18 alone is reported as a framing-premise miss (see the manifest).

## G Residuals

- **R25 neutrality** has a static proof only. A runtime pin would need a reference copy of `benchmark_output_semantic_hash`, which is about 400 lines, so it was not added.
- **Row 18's prediction** rests on the producer binary sharing the compiled API binary's gtest framing.
- **AM-2 stands.** Region-tagged records do not make chain lineage complete. Cycle hashes and vertex identities come in S3.
- **Membership** is projected from 1253 to 1256 for the compiled API binary, plus 1 for the producer binary. Nothing is registered.

## H Adversarial self-review

- **Could the tag collide with a legitimate word?** After a record, the next word is the next record's sign-extended `outputQuad`, or the `size_t` count that opens `hash_vector(boundaryVertices)`. Neither can have high word `0x5245474E`.
- **Could row 15 pass after an incorrect diff?** Only if the diff left the region -1 stream unchanged, which is exactly the requirement.
- **Could row 16 pass if region were ignored?** No. Region 0 versus unset must differ, and 0 versus 1 must differ.
- **Positional initializers.** The aggregate initialization in `face_lineage_digest_mesh` uses 8 values and leaves region at its default. It also compiles on origin.
- **Protected files untouched.** DESIGN.md, ORIENTATION.md, ROADMAP.md, the policy files and agent-dispatch-request.json are not modified.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-278-P13-QUAD-LINEAGE-SCHEMA
Owner: compile-only CB; apply the frozen schema diff exactly (CertifiedRegionAssembly = 6 and its name; PureQuadFaceLineage::region = -1 appended last; hash_completion and benchmark face record take region only when >= 0; four witnesses).
Authority: Architecture_M6_CP3_DEFN_P13_Quad_Lineage_Schema_20261207.md; gates/Architecture_M6_CP3_CB278_TB237_Quad_Lineage_Schema_Exact_Manifest.md (sha256 3280eb381e162443b2e5f6a93dbe367c4415298ba3ca3eb733876863f4cbb075); diff 2e2a465a63e0941e695d547abe42a2cce76c91233058b787419cadcf43af546f.
Do: verify diff sha and pre blobs 8c90ed88 (PureQuadCompletion.h), ebb0ebf7 (BenchmarkQuality.cpp), ab489614 (PatchDescriptor.cpp), 0da27831 (RemeshPipeline.cpp), 041d18e6 (SurfaceCellTracingDisplayTests.cpp), d6518abe (SurfaceCellTransitionQuotientTests.cpp); apply; verify post blobs f8280ad5, 5b034caf, 0d579f2f, bf9d6d1a, ef5559e4, 2c82ecb9 and that only those six files changed; compile directional_compiled_api_tests and directional_surface_cell_producer_tests; no runtime.
STOP: any blob/sha mismatch, edit beyond the diff, compile failure (report, do not fix), chain writer or sourcePatch change, enum reordering, region not last.
Then: TB-EXEC-237 -> TB-REV-237 -> DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER (S2: sourcePatch 0, 5974 records, (region,q) oracle, rows 13/14 retarget) -> CB/TB/REV -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3: stitch/authoritative identities, cycle hashes) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
