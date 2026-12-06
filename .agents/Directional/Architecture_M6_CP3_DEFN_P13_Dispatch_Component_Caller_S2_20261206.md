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
NEXT_TURN: M6-CP3-DEFN-P13-HARD-FEATURE-SCOPE
Owner: runtime-free DEFN only (chain hard-feature scope incl. CA-6b); no product change or execution. Owner B8/B9/B10 are owner decisions, pending owner input in parallel; this DEFN does not depend on them (S2 DEFN section F).
Authority: Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_S2_20261206.md; TB_REV_212 item 5 (rail-identity authority or chain NotApplicable decline); TB_REV_233 CA-6b (wrong-address refusal, valid two-owner control); Chain_Mesh_Provenance DEFN R1 (no hard-feature edges).
Do: define the chain's hard-feature scope (rail-identity authority or NotApplicable decline) and the CA-6b obligations; freeze one exact test-only CB/TB/REV slice if a witness is possible on an existing fixture, else end static.
Falsifiers: per authority; any prediction unlike frozen counts.
STOP: owner decisions B8/B9/B10, choosing the insertion line or wiring (65D/B7), aggregate-hoist work (CA-4b), weakened checks, timing claim, tier/selector promotion, hidden TB213 RED.
Then: CB/TB/REV (if frozen) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; re-enter CA-4b if aggregate path gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
