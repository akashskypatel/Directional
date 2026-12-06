# M6-CP3 DEFN-P13-DISPATCH-COMPONENT-CALLER-S2 (2026-12-06 UTC)

Runtime-free definition. Base `d546dc32e` (`41b38a783` plus STATUS). Scope: [Dispatch_Component_Caller DEFN](Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_20261205.md) D2 S2 as resolved by [TB-REV-234](Architecture_M6_CP3_TB_REV_234_Shared_Chart_Graph_Owner_Independent_Review_20261206.md) AG-5: evidence only. The insertion line (D1 R5(e); [Chain_Mesh_Provenance](Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md) R5(e)) stays with 65D/B7. Nothing is chosen or wired.

**Outcome:** static census. No CB is frozen (section D).

## A Anchors at HEAD (`src/pipeline/RemeshPipeline.cpp`)

- `completionResult` declared at `:13960`; assigned at `:13992` (phase-front `produced`) or `:13995` (`complete_surface_cell_complex`).
- `aggregateLineageMesh` declared at `:14388`; assigned at `:14392` (phase-front) or `:14396-14398` (`completionProduct.assembly.mesh`). The `:14396-14398` read is included because it is the read that defines the aggregate mesh.

## B Census

**Diagnostic reads** (`:13998-14358`): 119 reads of 76 distinct `completionResult` members: parity/side/ownership counters, hashes, byte counts, `ownershipRepairAttempts` (`:14151`), `firstCompletionOwnershipRejection`/`firstCompletionEmbeddingFailure` (`:14153`, `:14155`), `rejection()->detail` (`:14156-14159`), `firstInvalidDomain` (`:14161-14164`), `firstParityScopeFailure` (`:14273`), `firstCompletionOwnershipRejection` (`:14296`). Each writes only `result.diagnostics`, `record_memory_ownership` or a `surfaceCellContext` audit/log field; none feeds the mesh. They are out of the product census (a chain caller would leave them at defaults).

**Product reads** (6):

| # | Line | Read | Consumer | Chain supply | Evidence |
|---|---|---|---|---|---|
| P1 | `:14359`, `:14367`, `:14371` | `is_rejected()` / `is_produced()` / `product()` | terminal `fail_surface_cells` with `surface_cell_complex_completion_failure_name(kind)` | **not supplied** | Chain refusals are `RegionQuadChainFailure` (`RegionQuadMeshChain.h:69`), not `SurfaceCellComplexCompletionFailureKind` (`PatchDescriptor.h:414-420`). |
| P2 | `:14372` | `completedPatches` (`std::vector<PureQuadMesh>`) | `completedPatchesProduct` → product snapshot (`:14385`), non-empty gate (`:14506`), component products (`:15177`) | **approximate** | Chain has one `mesh` (`RegionQuadMeshChain.h:59`), no per-patch list. A one-element list is the existing phase-front form (`:14393`), but that mesh lacks lineage (P6). |
| P3 | `:14376` (retain only) | `preparedComplex` (`SurfaceCellComplex`) | `surfaceCellContext.completionComplex` | **not supplied** | `RegionQuadChainProducts` (`:49-61`) has `AssembledQuadComplex` (`CertifiedQuadComplexAssembly.h:82-87`: vertices, quads), a different type. |
| P4 | `:14380` (retain only) | `descriptors.descriptors` | `surfaceCellContext.patchDescriptors`, `hasPatchDescriptors` | **not supplied** | No `PatchDescriptorSet` in `RegionQuadChainProducts`. |
| P5 | `:14382` (retain only) | `descriptors.unresolvedSingularVertices` | `surfaceCellContext.completionUnresolvedSingularVertices` | **not supplied** | As P4. |
| P6 | `:14396-14398` | `assembly.mesh` | `aggregateLineageMesh` → `output_is_only_paired_source_triangle_boundaries` (`:14400`), completed vertices/provenance/vertexLineage/quadLineage/quads (`:14441-14455`) | **approximate** | `assembled_quad_mesh` (`AssembledQuadMeshGeometry.cpp:116-139`; header `:71-79`) fills vertex ids, once-rounded positions and quads only; "Lineage and completion fields keep their defaults". Provenance/vertex lineage come from the chain provenance writer without charts, regions, sheets or quad lineage (Chain_Mesh_Provenance `:41-42`); charts exist only in the test chart-set helper (CB-270). `quadLineage`, `domainIdentity`, boundary fields: not supplied. |

## C Counts

- Product reads: 6. Supplied exactly: **0**. Approximate: **2** (P2, P6). Not supplied: **4** (P1, P3, P4, P5). P3-P5 are read only under `retainForExecution`.
- Diagnostic reads: 119 (76 distinct members).
- On the pinned sphere chain (Q=5974, V=5976) P6 supplies 5976 position rows and 5974 quads (accepted rows); its `quadLineage` size is 0 by construction (`assembled_quad_mesh` never writes it). No pipeline count is derivable without a runtime path that reaches this region with chain products, which does not exist (no chain caller in the pipeline).

## D Why no CB

A witness must pin the census on an existing fixture and fail if the census is wrong. P1, P3-P5 are type facts (the chain product has no such member); a test cannot fail on them that the compiler does not already enforce. P6's field verdicts follow from `assembled_quad_mesh`'s documented contract and are already covered by accepted chain rows (positions/quads) and the provenance DEFN rows (lineage without charts). A pipeline-level witness would need the chain wired at an insertion line, which is 65D/B7 (STOP). So the census stays static.

## E Falsifiers and STOP

- Falsifiers: a product read in `:13960-14398` missing from the table; a diagnostic read that feeds the mesh; a chain product member that supplies P1/P3/P4/P5; `assembled_quad_mesh` writing lineage or quad lineage.
- STOP: choosing the insertion line or wiring; aggregate hoist (CA-4b); owner decisions B8/B9/B10; weakened checks; timing claim; tier/selector promotion; hidden TB213 RED.

## F Next item and B8/B9/B10 independence

Owner B8 (production sizes), B9 (aggregate admission cap/budget) and B10 (R5(a) verifier justification) are owner decisions (Dispatch DEFN `:59-61`); the chain is blocked on owner input for them. The hard-feature scope DEFN is defined in the records as rail-identity authority or a chain NotApplicable decline (TB_REV_212 `:46`) plus CA-6b wrong-address refusal and a two-owner control (TB_REV_233 `:45`). None of those reads production sizes, aggregate admission or the R5(a) verifier, and no record states a dependency; the only link is list order. It is therefore the next runnable item. B8/B9/B10 are still required before 65D.

## G Residuals

- AG-2: row 10 is a refusal-equality check, not a reuse check.
- CA-4b aggregate hoist deferred (AG-3).
- CA-5a, CA-6a lifetime, CA-6b open.
- H not derivable; production V unwitnessed.
- No pipeline-level count of this region with chain products.

## H Adversarial self-review

- **Completeness.** The census is a grep of `completionResult` members in `:13998-14358` plus a read of `:14359-14398`. The `completionProduct` alias (`:14371`) is read only at `:14372-14398`. Other state written before `:13960` (e.g. `authoritativePhaseFrontMesh`) is not a completion read and is excluded.
- **Classification risk.** `firstInvalidDomain` and the ownership rejection go into `surfaceCellContext`; I treated them as diagnostic because no later product code in this region reads them. A later reader outside the region is not ruled out.
- **"Approximate" vs "not supplied" for P2/P6.** Both have a container the chain can fill, but neither carries the lineage the downstream reads; 65D/B7 must decide whether that suffices.
- **Independence claim (F)** rests on record content, not an explicit owner statement.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-LINEAGE-GATE-WITNESS
Owner: runtime-free DEFN only; no product change or execution.
Authority: S2 DEFN incl. AH-1..AH-4; RemeshPipeline.cpp completion lineage validation (:14477-14502) and gate (:14752); AssembledQuadMeshGeometry.cpp assembled_quad_mesh; Chain_Mesh_Provenance DEFN.
Do: confirm from code exactly which lineage-validation predicates the pinned sphere chain mesh (Q=5974, V=5976) passes/fails (sizes, per-record valid()); freeze one exact CB/TB/REV slice whose test applies the same predicate the pipeline applies (reuse; if the predicate is inline, a narrowly scoped extraction with unchanged pipeline behaviour is allowed) and pins predicted outcome (expected: vertexLineage 0 vs 5976 and quadLineage 0 vs 5974 both fail; reported reason MissingOutputVertexLineage); no producer fix in this slice.
Falsifiers: predicate differs from pipeline's; predicted pass/fail or counts wrong; pipeline behaviour change.
STOP: producing chain vertex/quad lineage (separate later slice), insertion line/wiring (65D/B7), owner B8/B9/B10, aggregate hoist (CA-4b), weakened checks, timing claim, tier/selector promotion, hidden TB213 RED.
Then: CB/TB/REV -> DEFN chain vertex+quad lineage producer -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Adversarial review (AH)

Each cited line was checked against the code at HEAD (`src/pipeline/RemeshPipeline.cpp`, `src/geometry/AssembledQuadMeshGeometry.cpp`, `src/geometry/PureQuadCompletion.cpp`, `include/directional/geometry/AssembledQuadMeshGeometry.h`, `src/geometry/SurfaceCellTracing.cpp`, `include/directional/geometry/SurfaceCellTracing.h`).

- **AH-1 (accept):** P1, P3, P4 and P5 are "not supplied", and a static census with no CB is accepted for those items. Confirmed: no `RegionQuadChainProducts` member of the chain's type supplies them, and P3–P5 are read only under `retainForExecution`.

- **AH-2 (erratum, factual, with correction):** The census premise that `assembled_quad_mesh` writes vertex provenance and vertex lineage is wrong. Verified:
  - `assembled_quad_mesh` (`AssembledQuadMeshGeometry.cpp:116–139`) writes only `vertexPositions`, `vertices` and `quads`. Its header (`AssembledQuadMeshGeometry.h:71–79`) says that "Lineage and completion fields keep their defaults; the validator reads none of them." That statement concerns `validate_pure_quad_completion`, not the pipeline's lineage gate at `RemeshPipeline.cpp:14478–14502`.
  - The verifier's writes are real: `result.vertexProvenance.assign` (`:456`), `result.vertexLineage.assign` (`:457`), `result.vertexProvenance[v] = provenance` (`:520`) and the lineage fields from `:522`. But they are in a different function, `assembled_mesh_source_provenance` (`:423`). It is not `assembled_quad_mesh`.
  - `quadLineage` is written nowhere in `AssembledQuadMeshGeometry.cpp`. The verifier's `quadLineage` statement is correct.
  - `assembled_mesh_source_provenance` has no product caller. Its only callers are in `tests/SurfaceCellTracingDisplayTests.cpp`. The product chain caller, `RegionQuadMeshChain.cpp:232`, calls only `assembled_quad_mesh`. So on the product path no code writes vertex provenance or vertex lineage.
  - Erratum to the DEFN: "Provenance/vertex lineage come from the chain provenance writer" (section B, P6) is true of the writer's name but misleading for the product path. Read P6 as: the product chain mesh has no vertex provenance or vertex lineage, because the only writer is test-only.
  - The DEFN body is not edited, per the instruction.

- **AH-3 (P6 reclassified, verified):** The gate is real, and the census window did hide it.
  - `aggregateLineageMesh` gets `completedVertexLineage` and `completedQuadLineage` at `:14441–14444`. `lineageValidation.allVerticesMapped` is at `:14478–14483` (size and per-record `valid()`). `allQuadsMapped` is at `:14484–14489`. `valid` is set at `:14494`. The failure reasons are at `:14498–14502`. `completionAccepted` is at `:14751–14752`. The failure is recorded at `:14814–14816` and the `fail_surface_cells(... NotProductionReady, "completion")` call is at `:14817`.
  - The stitch output does satisfy this by construction: `stitch_pure_quad_patches` writes `result.mesh.quadLineage` at `PureQuadCompletion.cpp:3776, :3784, :3808`.
  - Correction to the expected outcome in the NEXT_TURN: the gate tests vertices first. For the chain mesh, `allVerticesMapped` fails (`0` vertex lineage against `5976` rows), and `failure` is therefore set to `MissingOutputVertexLineage` (`:14498–14499`), not `MissingOutputQuadLineage`. `allQuadsMapped` also fails (`0` against `5974`). Both predicates fail; the reported reason is the vertex one. The NEXT_TURN text is kept as the coordinator wrote it; the next DEFN must derive the first-failing predicate from code.
  - Reclassification:
    - positions and quads: supplied;
    - quadLineage: NOT supplied, and blocking at `:14484–14489`, `:14752`;
    - vertexLineage and provenance: NOT supplied on the product path (the only writer is test-only, AH-2), and blocking at `:14478–14483`, not merely "written with unverified validity";
    - P2 follows P6, because it uses the same aggregate mesh.
  - Insertion-line independence: the gate is downstream of both candidate lines, because the chain mesh would reach `aggregateLineageMesh` in either case. The claim that the gate rejects "whatever insertion line is chosen" holds for either candidate.

- **Default of `useAuthoritativePhaseFront` (`RemeshPipeline.cpp:13329`):** `useAuthoritativePhaseFront = phaseFrontProduct != nullptr`, where `phaseFrontProduct = traceNetwork.phaseFront.produced_product()` (`:13120–13121`). Statically, the default is the option `enableUniformPhaseFront = true` (`SurfaceCellTracing.h:2657`). `RemeshPipeline.cpp` does not override it, and the other uses in `SurfaceCellTracing.cpp` only gate the attempt. Whether the phase front is produced or rejected is decided at run time by `publish_phase_front_result` (`SurfaceCellTracing.cpp:15044`, called at `:22751`). That outcome is not statically determined, so the default truth value of `useAuthoritativePhaseFront` is not statically established.
  - Consequence worth recording: when the phase front is produced, `aggregateLineageMesh` comes from `authoritativePhaseFrontMesh.mesh` (`:14391–14393`), not from the completion branch. The P6 analysis for the completion branch applies only when the phase front is not produced.

- **Other cites checked:** `:14359`, `:14367`, `:14371`, `:14372`, `:14376`, `:14380`, `:14382`, `:14385`, `:14396`, `:14400`, `:14441`, `:14506`, `:15177`, `:13960`, `:13992`, `:13995`, `:14388` and `:14392` all match the statements in the DEFN. I did not re-derive the "119 diagnostic reads" count or the "5976 position rows" claim.

- **NEXT_TURN correction:** the NEXT_TURN in this section, the handoff Mandatory block and the first fenced NEXT_TURN in TODO.md were corrected to AH-3 correction 1 (expected outcome: vertexLineage 0 vs 5976 and quadLineage 0 vs 5974 both fail, reported reason MissingOutputVertexLineage) and AH-2 correction 2 (vertex/quad lineage producer). The wording changes are: "confirm from code", "vertex+quad lineage producer" and "vertex/quad lineage".

- **Residual:** the chain has no product caller, so no pipeline run reaches this gate with chain products. Any pinned count for the gate must come from a test-side replay of the same predicate (the NEXT_TURN slice).

NEXT_TURN (identical in this section, the handoff Mandatory block and the first fenced NEXT_TURN in TODO.md):

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-LINEAGE-GATE-WITNESS
Owner: runtime-free DEFN only; no product change or execution.
Authority: S2 DEFN incl. AH-1..AH-4; RemeshPipeline.cpp completion lineage validation (:14477-14502) and gate (:14752); AssembledQuadMeshGeometry.cpp assembled_quad_mesh; Chain_Mesh_Provenance DEFN.
Do: derive from code exactly which lineage-validation predicates the pinned sphere chain mesh (Q=5974, V=5976) passes/fails (sizes, per-record valid()); freeze one exact CB/TB/REV slice whose test applies the same predicate the pipeline applies (reuse; if the predicate is inline, a narrowly scoped extraction with unchanged pipeline behaviour is allowed) and pins predicted outcome (expected: quadLineage 0 vs 5974 → reject); no producer fix in this slice.
Falsifiers: predicate differs from pipeline's; predicted pass/fail or counts wrong; pipeline behaviour change.
STOP: producing chain quad lineage (separate later slice), insertion line/wiring (65D/B7), owner B8/B9/B10, aggregate hoist (CA-4b), weakened checks, timing claim, tier/selector promotion, hidden TB213 RED.
Then: CB/TB/REV -> DEFN chain quad-lineage producer -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
