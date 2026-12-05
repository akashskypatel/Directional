# M6-CP3 DEFN-P13-QUAD-LINEAGE (R5d) (2026-12-05 UTC)

Runtime-free definition, documents only. Base `b8c4f7948`.

Authority:
- the [TB-REV-228 record](Architecture_M6_CP3_TB_REV_228_Region_Certificate_Charge_Independent_Review_20261205.md), including adversarial AX-1..AX-3;
- the [TB-REV-213 final-validation review](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md);
- the [chain-mesh provenance DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md), R1–R5 (this turn answers R5(d));
- the [sphere final-validation DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Final_Validation_20261202.md), V1–V5;
- the TODO R5d scope.

**Outcome: contract plus pre-registered controls only.** No producer field, CB diff, TB manifest or TSV is frozen. Wiring is deferred to the 65D flip DEFN. The successor is `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER`.

## L1 AX-1: production consumers

There are two kinds of production (non-test) consumers.

**Consumers of per-quad lineage (`PureQuadFaceLineage`).** All are in the live surface-cell pipeline. They read only phase-front and completion lineage.

| Site | Role | Kind |
|---|---|---|
| `src/pipeline/RemeshPipeline.cpp:14444` | Takes `completedQuadLineage` from `aggregateLineageMesh.quadLineage` (insertion candidates `:13961` and `:14391`, R5(e)). | carrier |
| `:14485–14500` | Lineage validation: every quad must have `valid()` lineage (`outputQuad`, `sourcePatch`, `operationLocalQuad` ≥ 0), else `MissingOutputQuadLineage`. | gate |
| `:15034–15037` | First invalid producer cell: `sourcePatch` of the issue face. | diagnostic |
| `:15156` | Publishes `outputQuadLineage`. | carrier |
| `:17264`, `:17408–17450` | Aggregate identity: extent, unique `outputQuad`, per-quad cycle hashes. Refusals: `AggregateIdentityInvalidOutputQuadLineage` / `…OutputQuad`. | gate |
| `:18981–19003`, `:19095`, `:19383` | Component merge: remaps `outputQuad` by the face offset and `sourcePatch` by the patch offset. | remap |
| `src/geometry/PureQuadCompletion.cpp:3063`, `:3136`, `:3426`, `:3768–3800` | Stitching of completion patches. | producer-internal |
| `src/geometry/PatchDescriptor.cpp:1609`, `:2327`, `:2402`, `:3022` | Size accounting and completion variant. | producer-internal |
| `src/bench/BenchmarkQuality.cpp:960`, `:1060` | Benchmark extent and readout. | diagnostic |

**Consumers of per-quad source faces (`outputQuadSourceFaces`).**

| Site | Role |
|---|---|
| `RemeshPipeline.cpp:14839`, `:17596` | Filled with the constant −1 for every quad. |
| `RemeshPipeline.cpp:18488–18498`, `:19277` | Remaps a non-negative face through `component.originalFaces`, else −1. |
| `SurfaceMeshOptimizer.cpp:1180`, `:1868` | Reads the source face. |
| `SourceAuthoritativeMeshValidator.cpp:1293` | Reads the source face. |

V-DEFN Phase 1 accepted the −1 path as identical to having no input.

**Is there a consumer of chain lineage outside the chain and the tests? No.**
- `build_region_quad_mesh` (`RegionQuadMeshChain.h:132`) has no production caller; its documentation says "no pipeline calls this". Its only callers are tests (`SurfaceCellTracingDisplayTests.cpp:6192`, `:10328`).
- The chain mesh (`RegionQuadMeshChain.cpp:232–240`, through `assembled_quad_mesh`, `AssembledQuadMeshGeometry.cpp:116–138`) has an empty `quadLineage`, and nothing outside tests reads it.
- The only reader of the chain's region-local quads is the test quality census (`SphereQualityDiagnosis…`), which binds quads by their four vertices.

## L2 Existing authority: chain inventory

| Item | Authority today | Exact? |
|---|---|---|
| Region/local-vertex origin of each global vertex | `AssembledVertex.origins`, audited exactly-once by `audit_assembled_vertex_origins` | yes |
| Source point of each vertex (its face, for face points) | `AssembledVertex.point` (`ExactSourcePoint`) | yes |
| Region/local-quad origin of each output quad | Implicit only: `assemble_certified_quad_complex` emits region by region, in disc order (`CertifiedQuadComplexAssembly.cpp:292–310`), and `assembled_quad_mesh` copies quads 1:1 (`:134`). Not published. | no published field; index order is not authority |
| Per-quad source face | None. A chain quad can span several source faces, and the pipeline passes −1. | not applicable (constant −1, accepted) |

Cardinality: the number of mesh quads equals the number of complex quads, which equals Σ_r `supports[r].disc.quads.size()`. On the sphere that is 6·985 + 2·32 = 5,974. Seams identify vertices only and never remap quads. The only quad remap downstream is the merge offset at `:18981`.

## L3 Decision

- **Today:** existing authority suffices exactly for every current consumer. No current consumer reads chain lineage, so adding a producer field now would be a lineage field with no named behavioural consumer, which is a STOP (AX-1).
- **After the 65D flip:**
  - Inserting the chain mesh at `:13961` or `:14391` would make the gate at `:14485` refuse with `MissingOutputQuadLineage`, because the chain mesh has empty lineage.
  - The aggregate identity (`:17408`) and the merge remap (`:18981`) would then consume chain lineage.
  - So the lineage must exist **at the flip**. It is owned by the producer, the assembly. It must not be inferred by the pipeline from index order or proximity.

## L4 Frozen contract for the flip DEFN

When the flip wires the chain mesh into the pipeline, the producer (the assembly, carried through `assembled_quad_mesh`) must emit exactly one `PureQuadFaceLineage` per output quad, with:

| Field | Value |
|---|---|
| `outputQuad` | That quad's row, unique. |
| `sourcePatch` | The owning region's patch identity, one per region, never shared. |
| `operationLocalQuad` | The region-local quad index q of `supports[r].disc.quads[q]`. |
| `completionVariant`, `boundaryOnly`, `operation` | Defined by the flip DEFN against the completion schema. Their value set is an obligation of the flip DEFN, not invented here. |
| Cycle hashes | Left to the aggregate identity's canonical constructor (`:17369–17372`), as today. |

`outputQuadSourceFaces` stays −1 (no new authority).

The DISPATCH-COMPONENT-CALLER DEFN owns the insertion line (R5(e)); this contract applies at whichever line it picks.

## L5 Pre-registered controls (frozen as falsifiers; implemented with the flip CB)

Each control must fail on exactly the property it violates, through the named consumer:

| Control | Mutation | Must fail with |
|---|---|---|
| missing | Drop one quad's lineage. | `MissingOutputQuadLineage` (`:14500`) or `AggregateIdentityInvalidOutputQuad` |
| duplicate | Two records with the same `outputQuad`. | `AggregateIdentityInvalidOutputQuadLineage` (`:17412`) |
| wrong-owner | A record whose (`sourcePatch`, `operationLocalQuad`) names another region's quad, or a quad whose four vertices are not that local quad's vertex origins. | An exact check of quad corners against `AssembledVertex.origins`. This check is the flip CB's obligation, because the current pipeline does not check owners. |
| remap | Two components merged. | Each `outputQuad` is shifted by exactly the face offset and each `sourcePatch` by the patch offset (`:18981–19003`), and records stay unique. |

A positive control must pass the unmutated sphere chain.

## L6 Preserved

- TB213 RED: row 1110 keeps its RED history, and the accepted 1109-row selector is unchanged.
- No gate, selector, budget, validator or tier change.
- Quad lineage alone is not claimed to correct the measured geometry.
- No source, test, fixture or runtime change in this turn.

## STOP check

None fired:
- authority is available, not invented;
- every lineage field has a named consumer at the flip (L1);
- the controls discriminate (L5);
- there is no production wiring;
- the RED is preserved.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER
Owner: definition only, runtime-free.
Authority: Architecture_M6_CP3_DEFN_P13_Quad_Lineage_20261205.md (L1-L6); TB-REV-228 AX-2; chain-mesh provenance DEFN R5 (a)-(e); sphere final-validation DEFN V1-V5; TB-REV-213; TR5; D5b.
Do: inventory and define, per item, the dispatch-caller contract: R5 (a) independent verifier, (b) requireFeatureRailAuthority, (c) sourceCharts, (e) exact insertion line; TR5; D5b production free-vertex/region/pair/operand sizes with their source; aggregate support/certificate admission (AX-2; owner decision if budgets merge). Output an ordered list of narrow slices (one CB/TB each, independently testable); freeze at most the first slice's exact diff and manifest. Carry QUAD-LINEAGE L4/L5 to the 65D flip. Preserve TB213 RED and the accepted selector.
STOP: invented authority or sizes, a monolithic multi-item CB, production wiring before the 65D flip DEFN, budget merge without owner, gate hiding RED, validator relaxation or tier decision.
Then: first slice CB/TB/REV -> remaining slices -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

Review amendment: successor NEXT_TURN restores TR5/D5b production sizes and requires sliced outputs.

## Adversarial review (2026-12-05)

Citations re-checked against HEAD `c4217a17e` (RemeshPipeline.cpp, PureQuadCompletion.h, AssembledQuadMeshGeometry.cpp).

- **Verdict: L1 consumer inventory confirmed. L3/L4 incomplete; realign before DISPATCH.**
- **AY-1 (major): vertex lineage omitted.**
  - The gate at `RemeshPipeline.cpp:14478-14484` checks `allVerticesMapped` (`completedVertexLineage`: one valid `PureQuadVertexLineage` per vertex) before quads, so a flip would refuse with `MissingOutputVertexLineage` first.
  - The aggregate identity at `:17431-17441` needs per-vertex `stitchIdentity`/`authoritativeIdentity` (`AggregateIdentityMissingOutputVertexLineage`).
  - `assembled_quad_mesh` (`AssembledQuadMeshGeometry.cpp:116-138`) emits no vertex lineage.
  - `PureQuadVertexLineage` (`PureQuadCompletion.h:282`) carries kind, sourcePoint, featureInterval, and stitch/authoritative identity with typed region/sheet/chart/support fields. Whether `AssembledVertex.origins`/`ExactSourcePoint` suffices for those fields, or would be invented authority, is undecided. L3's "existing authority suffices" holds only for today's consumers, not for the flip contract.
- **AY-2: `operation` is `PureQuadCompletionBackend`** (ClosedForm..SourceGridRecovery, `PureQuadCompletion.h:107`). There is no chain value, and reusing an existing value would mislabel provenance (invented authority). The next DEFN must decide between a new semantic value and an owner decision; it may not pick an existing one.
- **AY-3: the L5 controls do not all discriminate.**
  - "missing" lists two alternative failures. Since `:14485` runs first, the expected failure is exactly `MissingOutputQuadLineage`.
  - "remap" has no mutation. Define one, e.g. an off-by-one face offset that must fail at `:17410` (`AggregateIdentityInvalidOutputQuadLineage`) or the extent check.
- **AY-4: nothing checks `outputQuad == row`.** `:17406-17417` checks only uniqueness and extent, so swapping `outputQuad` between two regions' quads passes every existing gate. The wrong-owner check is a new validator. It must compare corners with `AssembledVertex.origins` and the (`sourcePatch`, `operationLocalQuad`) pair, and the swap mutation is its pinned control.

## Realigned NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-VERTEX-LINEAGE
Owner: definition only, runtime-free.
Authority: Architecture_M6_CP3_DEFN_P13_Quad_Lineage_20261205.md (L1-L6 + adversarial AY-1..AY-4); chain-mesh provenance DEFN R1-R5; TB-REV-213.
Do: (1) inventory every PureQuadVertexLineage field read by RemeshPipeline :14478 gate, :17431 aggregate identity, merge remap and validators (file:line); (2) for each, map to exact chain authority (AssembledVertex.origins, ExactSourcePoint) or mark MISSING - never fill from proximity/index; (3) resolve AY-2 operation value (new semantic value or owner item; no reuse); (4) restate L5 controls exactly per AY-3/AY-4 (single expected failure each; remap mutation; outputQuad swap as wrong-owner control). Output a flip-feasibility verdict: all fields exact, or a named owner/authority blocker list. No CB diff.
STOP: invented authority, a field with no named consumer, a non-discriminating control, production wiring, source/test/selector change, gate hiding TB213 RED.
Then: DEFN-P13-DISPATCH-COMPONENT-CALLER (sliced; TR5, D5b sizes, AX-2 aggregate admission) -> slice CB/TB/REVs -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

