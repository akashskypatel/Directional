# M6-CP3 DEFN-P13-CHAIN-LINEAGE-GATE-WITNESS (2026-12-06 UTC)

Runtime-free definition. Base `f8c3232f5` (`0648ab244` plus STATUS). Authority: [S2 DEFN](Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_S2_20261206.md) incl. AH-1..AH-4; [Chain_Mesh_Provenance DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md).

**Outcome:** one exact diff is frozen ([manifest](gates/Architecture_M6_CP3_CB276_TB235_Chain_Lineage_Gate_Witness_Exact_Manifest.md)): the inline gate is extracted into `geometry::validate_completed_output_lineage`, the pipeline calls it, and two tests apply it to the pinned sphere chain mesh. No producer fix, insertion line or wiring.

## A Contract

- `validate_completed_output_lineage(vertexLineage, vertexRows, quadLineage, quadRows, outputMesh, sourceFaces)` (header `PureQuadCompletion.h:864` post; body `PureQuadCompletion.cpp:4323` post) returns the pipeline's `PureQuadOutputLineageValidation`. Its body is the removed block token for token, with the pipeline locals as parameters.
- The pipeline (`RemeshPipeline.cpp:14477-14481` post) calls it with `completedVertexLineage`, `completedVertices.rows()`, `completedQuadLineage`, `completedQuads.rows()`, `aggregateLineageMesh`, `meshWhole.F`, the exact operands of the pre-image `:14477-14502`.
- **Why not reuse `validate_pure_quad_output_lineage`** (`PureQuadCompletion.cpp:4323` pre): it compares against `mesh.vertices.size()`, requires `quadLineage.sourcePatch == mesh.sourcePatch`, and makes paired rejection optional. It is a different predicate, so a test on it would not witness the pipeline gate.

## B Predicate trace (pre-image lines)

1. `allVerticesMapped` (`:14478-14483`): `completedVertexLineage.size() == completedVertices.rows()` and every record `valid()` (`PureQuadCompletion.h:306-312`: `outputVertex >= 0` and a valid SourceTriangle point or feature interval).
2. `allQuadsMapped` (`:14484-14489`): `completedQuadLineage.size() == completedQuads.rows()` and every record `valid()` (`:320`: outputQuad, sourcePatch, operationLocalQuad all `>= 0`).
3. `solelyPairedSourceTriangleBoundaries` (`:14489-14491`): `output_is_only_paired_source_triangle_boundaries`, which returns false when `vertexProvenance.size() != vertices.size()` (`PureQuadCompletion.cpp:4315`).
4. `valid` (`:14494-14496`) is the conjunction with "not paired"; failure order `:14497-14503`: vertex, then quad, then paired.
5. Gate: `completionAccepted = completedQuadCount > 0 && lineageValidation.valid` (`:14751-14752`); on rejection the reason is `lineageValidation.failure` unless a completion rejection detail exists (`:14812-14815`), then `fail_surface_cells(NotProductionReady, "completion")` (`:14817`).

**Chain mesh** (`RegionQuadMeshChain.cpp:232` → `assembled_quad_mesh`, `AssembledQuadMeshGeometry.cpp:116-139`: ids, positions, quads only). Rows: V=5976, Q=5974 (accepted chain rows). vertexLineage 0 ≠ 5976 → (1) fails; quadLineage 0 ≠ 5974 → (2) fails; provenance 0 ≠ 5976 → (3) false; `valid` false; reason **MissingOutputVertexLineage**. **Prediction confirmed** (it matches AH-3).

## C Tests (`tests/SurfaceCellTracingDisplayTests.cpp` post)

1. **`AssembledQuadMeshProvenance.SphereChainMeshFailsTheCompletedOutputLineageGate`** (`:7005`). Asserts 5976 position rows, 5974 quads, 0 vertex and 0 quad lineage; gate: allVerticesMapped false, allQuadsMapped false, paired false, valid false, failure `MissingOutputVertexLineage`.
2. **`AssembledQuadMeshProvenance.SphereChainLineageGateReadsVertexThenQuadLineage`** (`:7031`). On the test-only `assembled_mesh_source_provenance` mesh (5976 SourceTriangle records with `outputVertex = v` and a face-bearing point, `AssembledQuadMeshGeometry.cpp:518-529`; accepted by `SphereChainLineagePassesTheOwnershipValidator`): allVerticesMapped true, allQuadsMapped false, valid false, failure `MissingOutputQuadLineage`. Positive control: after adding one record `{q, 0, Pattern, q}` per quad: both mapped, paired false, valid true, failure empty.

## D Counts

Vertex lineage 0/5976, quad lineage 0/5974 on the product chain mesh; 5976/5976 vertex lineage with the test-only writer; 5974 synthetic quad records in the positive control.

## E Falsifiers

- Chain mesh passes, or a count differs: test 1.
- Reason or order changes (quad checked first, reason renamed): tests 1 and 2.
- Predicate vacuously false (rejects complete lineage): test 2 positive control.
- Predicate differs from the pipeline's: impossible without editing the call, since the pipeline calls the helper; a behaviour change would show in accepted TB220/CP2 rows that read `outputLineageValidation` or the completion reason.

## F Pipeline behaviour

Unchanged by static argument (manifest "Accepted rows affected"): identical expressions, order and operands; the local becomes `const` and has only reads afterwards (`:14482`, `:14730`, `:14792` post). No runtime evidence in this turn.

## G STOP

Blob/sha mismatch; edit beyond the diff; compile failure (report, do not fix); behaviour change beyond the extraction; producing chain vertex/quad lineage; insertion line or wiring (65D/B7); owner B8/B9/B10; aggregate hoist (CA-4b); weakened checks; timing claim; tier/selector promotion; hidden TB213 RED.

## H Residuals

- Phase-front branch: when the phase front is produced, `aggregateLineageMesh` is the phase-front mesh (`:14391-14393`); whether it is produced is decided at run time (AH-4), so which branch a chain caller would meet is not static.
- Positive control's quad records are synthetic; it shows the gate accepts complete lineage, not that a producer can supply it.
- Test 2 depends on the test-only provenance writer; the product path writes no vertex lineage (AH-2).
- Rows 12-13 hash predictions are cross-suite templates without a same-suite control.
- AG-2; CA-4b deferred; CA-5a/CA-6a/CA-6b; H; production V.

## I Adversarial self-review

- **Equivalence of extraction.** Checked by reading the removed block against the helper. Both use `static_cast<std::size_t>(rows)` comparisons, `all_of` with the same lambda, and the paired check is always evaluated (not short-circuited) in both. The only textual differences are names and `const`.
- **Reason reporting nuance.** The pipeline reports `lineageValidation.failure` only when no completion rejection detail exists (`:14812-14815` pre). The test witnesses the gate's own reason, not the final diagnostic string.
- **Not a pipeline run.** No pipeline run reaches this gate with chain products (no product caller); the test replays the gate on the chain mesh. Stated, not hidden.
- **Writer validity.** Test 2's "5976 valid" relies on every provenance point having `face >= 0`, which the writer guarantees by refusing otherwise (`MissingSourceFace`), and the accepted ownership test on the same mesh.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-276-P13-CHAIN-LINEAGE-GATE-WITNESS
Owner: compile-only CB; apply the frozen diff exactly (pipeline lineage gate extracted to validate_completed_output_lineage, called by the pipeline; two chain-mesh gate tests).
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Lineage_Gate_Witness_20261206.md; gates/Architecture_M6_CP3_CB276_TB235_Chain_Lineage_Gate_Witness_Exact_Manifest.md (sha256 b9afe182320877cf37faab25650a3342b62326f8a6463d95fb7563c278ba6a14); diff a7f04e8656058b1cf54093d7404ecc8733135e4cf63465bbebcc8f67cb4fcad7.
Do: verify diff sha and pre blobs ffcb099c (PureQuadCompletion.h), 358817e8 (PureQuadCompletion.cpp), 7097063d (RemeshPipeline.cpp), d70e0370 (test file); apply; verify post blobs 8c90ed88, cfbd3653, 0da27831, 3c367a63 and that only those four files changed; compile directional_compiled_api_tests; no runtime.
STOP: any blob/sha mismatch, edit beyond the diff, compile failure (report, do not fix), product behaviour change beyond the frozen extraction, producer fix, insertion line/wiring, tier decision, gate hiding TB213 RED.
Then: TB-EXEC-235 -> TB-REV-235 -> DEFN chain vertex+quad lineage producer -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
