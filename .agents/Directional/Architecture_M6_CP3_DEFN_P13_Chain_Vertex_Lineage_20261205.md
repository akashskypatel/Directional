# M6-CP3 DEFN-P13-CHAIN-VERTEX-LINEAGE (2026-12-05 UTC)

This is a runtime-free definition: documents only, no CB diff. Base `f37adb783`.

Authority:
- [QUAD-LINEAGE DEFN](Architecture_M6_CP3_DEFN_P13_Quad_Lineage_20261205.md), L1–L6 and its adversarial review AY-1..AY-4;
- [chain-mesh provenance DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md), R1–R5;
- [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md).

Scope is R1's final-mesh insertion: closed, hard-feature-free meshes with one region and one sheet per vertex.

**Correction carried from QUAD-LINEAGE:**
- Its L5 "missing" control named two possible failures, so it did not discriminate (AY-3). It also left out vertex lineage (AY-1).
- That DEFN's statement that existing authority suffices held only for today's consumers.
- C1–C6 below replace L5.

## V1 Facts checked against the source

| Claim | File:line | Checked |
|---|---|---|
| The gate checks per-vertex lineage before per-quad lineage | `RemeshPipeline.cpp:14478–14483` (`allVerticesMapped` = size equals the vertex count, and every `PureQuadVertexLineage::valid()`), then quads at `:14484–14488`; failures at `:14498` and `:14500` | yes |
| The aggregate identity reads the stitch and authoritative identities | `:17431–17441` (corner cycles). Both are **recomputed** before that: per patch at `:17297–17313` (`canonical_lineage_stitch_identity`, `canonical_authoritative_identity`) and per output vertex at `:17378–17401` | yes |
| `PureQuadVertexLineage` | `PureQuadCompletion.h:282` | yes |
| `PureQuadCompletionBackend` (ClosedForm=0 … SourceGridRecovery=5) | `PureQuadCompletion.h:107` | yes |

## V2 Field table

Every field the pipeline reads, its consumer, and the chain authority for it. The chain authority is one of:
- `AssembledVertex.origins`, a list of (region, localVertex), audited exactly once;
- `AssembledVertex.point`, an `ExactSourcePoint`;
- `assembled_mesh_source_provenance` (R1–R4);
- `SourceTopologyRegions` with `SourceChartTransitionGraph`.

| Field | Consumer (file:line) | Chain authority | Exact? |
|---|---|---|---|
| `outputVertex` | `valid()` (`PureQuadCompletion.h:306`); `:17380–17385`; chart projection `:10139`; merge remap `:18907–18916` | the global vertex row of the assembled complex (`assembled_quad_mesh` copies 1:1) | yes |
| `kind` | `valid()` | `SourceTriangle`. Hard-feature-free scope means the `OrderedFeatureInterval` kind is never used. | yes, in scope |
| `sourcePoint` (`SurfacePoint`: face, component, sheet, double barycentric, position) | `valid()` (face ≥ 0); `:17321` (copied into `vertexProvenance`) | `assembled_mesh_source_provenance`. It turns `ExactSourcePoint` into `SurfacePoint`: the row chosen by source authority, the once-rounded position (R2), and the canonical exact point kept as the authority. This is a representation change, not a new source. | yes, by existing R1–R4 authority |
| `featureInterval` | merge remap reads `railId` (`:18926–18933`); `valid()` only for the feature kind | empty: no rails in scope | yes, in scope |
| `sourcePatch` | `:17293`, `:17382`, `:17389`; merge remap `:18916–18922` | the owning region's typed `NetworkRegionId` index. Not a position in an output order. | yes |
| `localVertex` | `:17293–17294` (unique per patch), `:17382`, `:17389` (the (patch, localVertex) key must exist) | the origin's `localVertex` for the chosen origin. The rule for choosing that origin, and the patch vertex numbering, is blocker B2. | data exact, rule open |
| `stitchIdentity` | recomputed at `:17299` from `typed_lineage_stitch_identity` (`PureQuadCompletion.cpp:2819`). That function reads the regions, sheets, charts, support, `boundaryVertices`, `stable_patch_owner` (= `sourcePatch` when ≥ 0, `:2588`) and the patch vertex id. Read at `:17431`. | derived from the rows below and the patch structure (region patch: its vertices and boundary vertices from the origins) | yes, given B2 |
| `authoritativeIdentity` | recomputed at `:17307` and `:17396` by `canonical_authoritative_identity` (`:3265`) through `owner_validated_typed_authority_certificate` (`:2687`). Each claimed chart must be the canonical chart of a face incident to `sourceSupport`, and its region and sheet must equal source authority's. Read at `:17431`. | derived. Its owner check re-proves every typed field below against source authority, so a wrong claim is refused, not accepted. | yes, given the rows below |
| `sourceSupport` | `typed_lineage_stitch_identity` (non-empty); owner check | the typed map from `ExactSourcePoint` to `SourceSupport` (`authority/SourceSupport.h`): vertex to `SourceVertexSupport`, edge point to its edge support, face point to its face support. Checked by `exact_source_support_contains_point` (`ExactSourcePath.h:135`). | yes |
| `sourceTopologyRegions`, `sourceIsolationSheets` | stitch identity (non-empty, normalized); owner check compares them with `region_for_row` and `sheet_for_row` | `region_for_row` and `sheet_for_row` of the support's incident faces. R1 makes each a single value. | yes |
| `sourceCharts` | stitch identity; owner check; chart projection `:10151–10160+` (validator chart authority) | `SourceChartTransitionGraph::chart(face)` for **every** source face incident to the support. The set is fixed by the support, not chosen. The rule itself is blocker B3. | data exact, rule open |
| `quotientClass`, `sourceOccurrences`, `equivalences`, `selectedRelationPaths` | completion hash `:2778–2811` (diagnostic digest); chart projection iterates `equivalences` | empty. These carry phase-front quotient provenance, which the chain does not have. Empty is the true value, not a fill, and the digest is diagnostic. | yes (empty) |

Patch-level fields that the aggregate identity reads for each chain region patch (`:17284–17288`):
- `sourcePatch`: the region id;
- `vertexLineage` and `vertexProvenance`: one entry per patch vertex;
- `quadLineage`: QUAD-LINEAGE L4;
- `boundaryVertices`: the region's seam vertices, read from the origins;
- `boundaryNodeIdentities`: a derived cache, rebuilt at `:17324–17331`.

Nothing in this table is filled from proximity or from position in an output order.

## V3 AY-2 resolution: the `operation` value

**Proposed:** one new semantic value, `PureQuadCompletionBackend::CertifiedRegionQuadrangulation` (= 6), named `"certified-region-quadrangulation"`.

**Meaning:** the quad belongs to one region's four-sided-disc quadrangulation, located by an exact square map, lift-certified, and assembled through certified seams. It was not produced by a completion backend.

**Rules:**
- No existing value is reused.
- The flip CB adds it, together with every switch over the enum (the name function at `PureQuadCompletion.h:116`).

**Owner item O-AY2:** the owner confirms the value name and confirms that no backend-specific branch treats unknown values as an error. This is listed as a blocker.

## V4 Controls (replace L5; one expected failure each)

| # | Control | Mutation of the unmutated sphere chain insertion | Single expected failure |
|---|---|---|---|
| C1 | vertex-lineage missing | delete one vertex lineage record | `MissingOutputVertexLineage` (`:14498`), because the vertex gate runs first |
| C2 | quad-lineage missing | delete one quad lineage record (vertices intact) | `MissingOutputQuadLineage` (`:14500`) |
| C3 | duplicate | overwrite one quad record's `outputQuad` with another record's value (count unchanged, `valid()` holds) | `AggregateIdentityInvalidOutputQuadLineage` (`:17412`, uniqueness) |
| C4 | remap | merge two components with the face offset +1 for the second | `AggregateIdentityInvalidOutputQuadLineage` (`:17412`, extent): the last record goes out of range. The row loop reaches it before the per-face loop. |
| C5 | wrong-owner | swap `outputQuad` between a region-0 record and a region-1 record | `ChainQuadLineageWrongOwner`, from the new validator below. Every existing gate passes this mutation (AY-4). |
| C6 | positive | none | passes every gate and the new validator |

**New validator (specified here, implemented by the flip CB):** for every quad lineage record at row i with (`sourcePatch` = r, `operationLocalQuad` = q), it requires all of:
- `outputQuad == i`;
- q < `supports[r].disc.quads.size()`;
- for each corner c, output vertex `faces(i, c)` has (r, `supports[r].disc.quads[q][c]`) among its `AssembledVertex.origins`.

Any violation refuses with `ChainQuadLineageWrongOwner`.

## V5 Flip-feasibility verdict

**Feasible with blockers.** Every field read has exact chain authority, and none is MISSING. The open items are rules and an owner decision, not missing data:

| # | Blocker | Owner / authority |
|---|---|---|
| B1 | O-AY2: confirm the new backend value `CertifiedRegionQuadrangulation`. | owner |
| B2 | Shared-vertex rule: which origin gives an output vertex's (`sourcePatch`, `localVertex`), and how patch vertices and `boundaryVertices` are numbered (global row vs region-local index), consistently with `typed_lineage_stitch_identity`'s `{localVertex}` key for boundary nodes. The data is exact (`AssembledVertex.origins`). | 65D flip DEFN |
| B3 | Chart-set rule: `sourceCharts` = canonical charts of all faces incident to the support, consistent with the validator's chart authority. The data is exact (`SourceChartTransitionGraph`). | 65D flip DEFN |
| B4 | The wrong-owner validator (V4) and controls C1–C6 are implemented with the flip CB. | 65D flip CB |
| B5 | Out of scope: hard-feature, isolation-seam and multi-sheet vertices. | hard-feature / isolation-seam DEFNs (already sequenced) |

## Preserved

- TB213 RED: row 1110's history and the accepted 1109-row selector are unchanged.
- No source, test, selector, budget, validator or tier change. No production wiring.

## STOP check

No STOP was triggered:
- authority is exact or the item is named as a blocker;
- every field has a named consumer (V2);
- every control discriminates (V4);
- there is no wiring.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER
Owner: definition only, runtime-free; sliced.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Lineage_20261205.md (V1-V5); QUAD-LINEAGE DEFN L4 + AY-1..AY-4; TB-REV-228 AX-2; chain-mesh provenance DEFN R5; TB-REV-213.
Do: output an ordered list of narrow slices covering TR5, D5b sizes, AX-2 aggregate support/certificate admission (owner decision if budgets merge), R5(a) independent verifier, (b) requireFeatureRailAuthority, (c) sourceCharts, (e) insertion line; freeze at most the first slice. Carry flip blockers B1 (owner: backend value CertifiedRegionQuadrangulation), B2 (shared-vertex origin/numbering rule), B3 (chart-set rule), B4 (wrong-owner validator + C1-C6 at the flip CB). Preserve TB213 RED and the accepted selector.
STOP: invented authority, production wiring before the 65D flip DEFN, budget merge without owner, gate hiding RED, validator relaxation or tier decision.
Then: slice CB/TB/REVs -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (resolves B1-B4) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
