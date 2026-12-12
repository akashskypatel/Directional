# M6-CP3 DEFN-P13-CHAIN-PATCH-IDENTITY (2026-12-05 UTC)

Runtime-free definition and flip-feasibility gate. Documents only, no CB diff. Base `027933f24`.

Authority:
- the [CHAIN-VERTEX-LINEAGE DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Lineage_20261205.md), V1–V5 and its adversarial AZ-1..AZ-4;
- the [QUAD-LINEAGE DEFN](Architecture_M6_CP3_DEFN_P13_Quad_Lineage_20261205.md), L4 and AY-1..AY-4;
- the [chain-mesh provenance DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md), R1–R5.

Scope: R1's closed, hard-feature-free meshes, with one region and one sheet per vertex.

**Corrections to earlier DEFNs:**
- CHAIN-VERTEX-LINEAGE V5 said "feasible". As AZ notes, that was overstated.
- QUAD-LINEAGE L4 used `sourcePatch` as the region index. P2 below withdraws that.

## P1 AZ-2 trace: how a boundary vertex shared by two patches is identified

1. **The identity of a shared vertex does not depend on its patch.**
   - `typed_lineage_stitch_identity` (`PureQuadCompletion.cpp:2819–2836`) sets the kind to `ArrangementBoundaryNode` when the vertex is in `patch.boundaryVertices`, with canonical values `{localVertex}`.
   - It sets `GeneratedPatchInterior` otherwise, with values `{patchOwner, localVertex}`.
   - Both kinds also carry the vertex's topology regions and isolation sheets.
   - `stable_patch_owner` (`:2588`, equal to `sourcePatch` when it is ≥ 0) enters **only interior** identities.
   - So two patches that list the same `localVertex` id as a boundary vertex give it the same identity, provided they claim the same regions and sheets.
2. **Completion matches the two copies.** It does this through `boundaryNodeIdentities`:
   - materialized boundary lineage takes the cached node identity (`:360–372`);
   - stitching rejects a lineage whose identity differs from the cached node (`:1488–1498`, `resolved_stitch_identity` `:2869–2895`, `stitch_pure_quad_patches` `:3284`).
   - Both run only inside the completion backends (`PatchDescriptor.cpp:3073`, `:3249`).
3. **The aggregate identity rebuild does not compare copies across patches.** `rebuild_aggregate_output_identity_caches` (`RemeshPipeline.cpp:17247`):
   - recomputes each patch vertex's identity (`:17297–17313`);
   - rebuilds the boundary cache from the patch's own lineage (`:17329–17344`; the only possible failure is `AggregateIdentityInvalidPatchBoundaryVertex`);
   - writes per-quad cycle hashes for each patch quad (`:17345–17375`) and for each output quad (`:17431–17452`).
   - It never compares a patch-quad hash with an output-quad hash.
   - The hashes are read only by the completion digest (`:2844–2845`) and the benchmark (`BenchmarkQuality.cpp:1338`).
4. **When a region-B quad's corner carries region A's identity, nothing fails by name.** Interior identities would differ only in the hash. Boundary identities are equal by item 1.
5. **The rebuild runs only on the disconnected-component path.**
   - It is called from `remesh_surface_cell_components_from_cross_field_aggregate_impl` (`:19245`).
   - That function returns early for one component (`:17492–17499`), so on the sphere the rebuild never runs.
   - On the single-component path, the readers are the lineage gate (`:14478–14500`), the chart projection (`:14910`) and the validators.

**Conclusion.** The authoritative phase-front path, which the chain replaces, publishes **one patch per component**. `project_verified_surface_products` (`:9125–9220`) sets:
- `sourcePatch = 0` on the mesh, on every vertex lineage and on every quad lineage;
- `localVertex = outputVertex`;
- no `boundaryVertices`;
- `operationLocalQuad` = the local completed-quad row;
- and it publishes `completedPatches = {mesh}` (`:13983`, `:14393`).

A chain mesh published the same way has no shared boundary vertex between patches, so AZ-2's hazard does not arise. Every identity is `GeneratedPatchInterior {0, row}` plus the vertex's regions and sheets, and those come exactly from its `ExactSourcePoint` (CHAIN-VERTEX-LINEAGE V2). **That is the B2 rule.**

Per-region patches (8 meshes with duplicated seam vertices) would also pass the rebuild if seam vertices kept the global row as `localVertex` in every patch (item 1). They are not chosen, because:
- they depart from the authoritative publication;
- they label chain seam vertices as arrangement nodes;
- the rebuild would not check their cross-patch consistency (item 3).

## P2 AZ-1: the patch product

Rule: **one `PureQuadMesh` patch per component, mirroring `project_verified_surface_products`.** The producer is the flip CB's chain publication, built from `RegionQuadChainProducts::mesh` and `complex`.

| Field | Value | Size |
|---|---|---|
| `sourcePatch` | 0 | – |
| `vertices` | output rows 0..V−1 | V |
| `vertexLineage` | one record per vertex (CHAIN-VERTEX-LINEAGE V2), with `sourcePatch` 0 and `localVertex` = row | V |
| `vertexProvenance` | `assembled_mesh_source_provenance` | V |
| `quads` | the chain mesh quads | Q |
| `quadLineage` | one record per quad: `outputQuad` = row, `sourcePatch` 0, `operation` = B1's value, `operationLocalQuad` = row, `completionVariant` 0, `boundaryOnly` false | Q |
| `boundaryVertices`, `boundaryNodeIdentities`, `boundaryLoops` | empty (closed mesh) | 0 |

Every check at `:17284–17288`, `:17290–17323` and `:17380–17391` is met:
- the sizes match;
- each lineage's `sourcePatch` equals the patch's;
- `localVertex` is unique;
- every output vertex's key resolves to a patch vertex.

The component validity check (`:18240`, `sourcePatch ≥ 0`) also holds. **QUAD-LINEAGE L4 is revised:** `sourcePatch` is the component patch, 0, not the region.

The region and local-quad origin can no longer be carried in `PureQuadFaceLineage`. It becomes a chain-side record, B6. The assembly already knows (r, q) exactly when it emits each quad (`CertifiedQuadComplexAssembly.cpp:292–310`). The flip CB publishes it as a per-quad origin list on `AssembledQuadComplex`. Its named consumer is the wrong-owner validator (CHAIN-VERTEX-LINEAGE V4, C5), which now reads that list and does not read `sourcePatch`.

## P3 AZ-3: C4

C4 is bound to the existing fixture `make_disconnected_square_pair_mesh()` (`tests/SurfaceCellsPhase10Tests.cpp:6438`) and the existing seam `remesh_surface_cell_components_from_cross_field_counterfactual` (`RemeshPipeline.h:2140`, `ComponentAggregationInputMutator`). That seam runs after the components and before aggregation.

**Mutation.** In component 1's `outputQuadLineage`, add 1 to every `outputQuad`. No hook changes only the internal face offset, so this shifts the remap input by the same amount, which is equivalent.

**Single expected failure.** After the merge, component 1's records occupy `faceOffset+1 … faceOffset+n`. The last one equals the face count. The row loop meets it before the per-face loop, so the result is `AggregateIdentityInvalidOutputQuadLineage` (`:17412`), reported through `reject_merge_authority` (`:19251`).

This control exercises the pipeline merge remap on today's pipeline, independent of the chain. It belongs with the flip CB's control set.

## P4 AZ-4: `PureQuadCompletionBackend` branches and a new value

| Site | Kind | Behaviour for a new value |
|---|---|---|
| `PureQuadCompletion.h:118` `pure_quad_completion_backend_name` | switch, no default | returns `"unknown"` and does not fail. The flip CB adds the case and its name. A missing case gives a `-Wswitch` warning; no `-Werror` was found in `CMakeLists.txt`. |
| `PatchDescriptor.cpp:921–935` `completion_variant_count` | switch, no default | returns 1 and does not fail. Reached only by descriptor completion (`:2944`, `:3120`, `:3181`), not by the chain. |
| `PatchDescriptor.cpp:2313–2327`, `:2928–2941` | assigned from patch shape, compared through descriptor identity (`:2356`) | completion-descriptor path only. The chain is never a descriptor. |
| `RemeshPipeline.cpp:2840`, `:2848`, `:14309`, `:14685`, `:14736`; `PureQuadCompletion.cpp:3066`, `:3139–3140`; `BenchmarkQuality.cpp:1336`; `DirectionalBenchmark.cpp:2108`, `:2235`, `:2280` | cast to int for hashes, conflicts and diagnostics | value-agnostic |
| Assignments at `RemeshPipeline.cpp:9129`, `:9214`, `:9264`, `:11729`, `:11996`, `:12039` and `PureQuadCompletion.cpp:2063–2347` | producers | unaffected |

No branch treats an unknown value as an error. This settles O-AY2's second clause from the code. The owner keeps only the name (B1).

## P5 Verdict

**Feasible, with blockers.** Each blocker has a named owner; none needs invented authority.

| # | Blocker | Owner |
|---|---|---|
| B1 | Name the new backend value. Proposed: `CertifiedRegionQuadrangulation`. | owner |
| B2 | **Resolved here.** One patch per component (P1, P2). L4 is revised accordingly. | — |
| B3 | Chart-set rule: canonical charts of every face incident to the support (CHAIN-VERTEX-LINEAGE V2). | 65D flip DEFN |
| B4 | Wrong-owner validator plus controls C1–C6. C4 is bound as in P3. C5 reads B6. | 65D flip CB |
| B5 | Hard-feature, isolation-seam and multi-sheet vertices are out of scope. | sequenced DEFNs |
| B6 | Per-quad (region, local quad) origin list on `AssembledQuadComplex`, published by the assembly. Its consumer is the wrong-owner validator. | 65D flip CB |

## Preserved

- TB213 RED: row 1110's history and the accepted 1109-row selector are unchanged.
- No source, test, selector, budget, validator or tier change. No production wiring.

## STOP check

No STOP was triggered:
- no identity comes from proximity or position in an output order;
- every new item has a named consumer;
- C4 now runs on an existing fixture with one expected failure.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER
Owner: definition only, runtime-free; sliced.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Patch_Identity_20261205.md (P1-P5); CHAIN-VERTEX-LINEAGE V1-V5 + AZ; QUAD-LINEAGE L4 (revised by P2) + AY; TB-REV-228 AX-2; chain-mesh provenance DEFN R5; TB-REV-213.
Do: output an ordered list of narrow slices covering TR5, D5b sizes, AX-2 aggregate support/certificate admission (owner decision if budgets merge), R5(a) independent verifier, (b) requireFeatureRailAuthority, (c) sourceCharts, (e) insertion line; freeze at most the first slice. Carry flip blockers B1 (owner: backend value name), B3 (chart-set rule), B4 (wrong-owner validator + C1-C6, C4 on the square-pair counterfactual), B5 (scope), B6 (assembly quad-origin list). Preserve TB213 RED and the accepted selector.
STOP: invented sizes or authority, a multi-item CB, production wiring before the 65D flip DEFN, budget merge without owner, gate hiding RED, validator relaxation or tier decision.
Then: slice CB/TB/REVs -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1, B3, B4, B6) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Adversarial review (2026-12-05)

Citations re-checked against HEAD `709719dd2` (RemeshPipeline.cpp, PureQuadCompletion.cpp/.h).

- **Verdict.** The B2 rule (one patch per component) and the AZ-4 result are accepted. The feasibility verdict holds only with BA-1 and BA-2 added.
- **BA-1 (major).** `rebuild_aggregate_output_identity_caches` (`RemeshPipeline.cpp:17247`) is called only at `:19245`, on the multi-component path. A single component returns early at `:17493-17499`. The only pipeline calls to `canonical_authoritative_identity` (`:17307`, `:17396`, both inside that function) reach the owner check `owner_validated_typed_authority_certificate` (defined `PureQuadCompletion.cpp:2687`; called from `canonical_authoritative_identity`, `:3265-3273`). As a result:
  - on the one-component sphere, the typed region/sheet/chart/support claims in chain vertex lineage are never re-proved, so CHAIN-VERTEX-LINEAGE V2's statement that "a wrong claim is refused" is false for single-component inputs;
  - the patch-metadata checks (`:17284-17391`) do not run either.

  Required: the flip CB adds a chain lineage validator that runs on every insertion, whatever the component count. It recomputes `canonical_authoritative_identity` for each vertex lineage and refuses on invalid, as a new blocker **B7**. New control **C7**: corrupt one vertex's `sourceCharts` on the sphere; the single expected failure is the new chain-authority refusal.
- **BA-2.** C3 (duplicate `outputQuad`) on the sphere cannot reach `:17412`, which runs only on the multi-component path. On the sphere, the wrong-owner validator's `outputQuad == row` clause catches the duplicate first, so the expected failure is `ChainQuadLineageWrongOwner` (a proposed name; not yet in the code). Rebind C3 either to that failure on the sphere, or to `:17412` on the square-pair fixture. It must be one expected failure, not both.
- **BA-3.** The NEXT_TURN's B4 wording "C4 on square-pair counterfactual" is wrong. B4 is the wrong-owner validator plus C1-C7 (C3 rebound, C4 on the square pair).

## Realigned NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER
Owner: definition only, runtime-free; sliced.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Patch_Identity_20261205.md (B2 rule + adversarial BA-1..BA-3); CHAIN-VERTEX-LINEAGE DEFN V1-V5; QUAD-LINEAGE DEFN L4/AY-1..AY-4; chain-mesh provenance DEFN R5; TB-REV-213; TR5; D5b.
Do: output an ordered list of narrow slices covering TR5, D5b sizes, AX-2 aggregate support/certificate admission (owner decision if budgets merge), R5(a) independent verifier, (b) requireFeatureRailAuthority, (c) sourceCharts, (e) insertion line; freeze at most the first slice. Carry flip blockers B1 (backend value name; owner), B3 (chart-set rule), B4 (wrong-owner validator + C1-C7; C3 rebound, C4 on square pair), B5 (scope), B6 (assembly quad-origin list), B7 (chain lineage authority validator on every insertion, BA-1). Preserve TB213 RED and the accepted selector.
STOP: invented authority or sizes, a multi-item CB, budget merge without owner, production wiring before the 65D flip DEFN, gate hiding RED, validator relaxation or tier decision.
Then: slice CB/TB/REVs -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (resolves B1,B3,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

