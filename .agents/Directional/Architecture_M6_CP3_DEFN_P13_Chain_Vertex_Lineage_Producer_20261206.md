# M6-CP3 DEFN-P13-CHAIN-VERTEX-LINEAGE-PRODUCER (2026-12-06 UTC)

Runtime-free definition. Base `9645ac03e` (`6ddbf1d00` plus STATUS). Authority: TB_REV_235 AJ-1..AJ-5; [Chain_Lineage_Gate_Witness DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Lineage_Gate_Witness_20261206.md).

**Outcome: STOP, no CB frozen.** The wiring would change the expected output of accepted row 12 (`AssembledQuadMeshProvenance.SphereChainMeshFailsTheCompletedOutputLineageGate`, TB235 PASS, TB-REV-235 accepted), and that change is not additive (section E). The design, reference, paired outcome and impact analysis below are complete, so the CB can be frozen as soon as the coordinator rules on row 12.

## A Contract (designed, not frozen)

- Wiring point: `build_region_quad_mesh` (`RegionQuadMeshChain.cpp:102`), after the separation certificate passes (`:233-238`) and before `products.mesh = …` (`:239`): call `assembled_mesh_source_provenance(*mesh, products.complex, sourceVertices, sourceFaces, sourceAuthority)` (`AssembledQuadMeshGeometry.cpp:423`); on a failure return `run.failed(Stage::Mesh, assembled_mesh_provenance_failure_reason_name(reason))`; on success store the returned mesh. All five inputs are in scope (AJ-3).
- Placing it after the separation certificate keeps the separation refusal test's `completed` list and reason unchanged (`tests/…:10398` region).
- No partial output: the writer returns `std::variant<PureQuadMesh, AssembledMeshProvenanceFailure>`, and the chain returns `RegionQuadChainFailure` on refusal, so `products` is never published.
- No RemeshPipeline change; no quad lineage; no new writer.
- Thin identities (`stitchIdentity`, `authoritativeIdentity`, charts, regions, sheets) stay unset in this slice. Charts/regions/sheets are derived later by the ownership closure (writer header `AssembledQuadMeshGeometry.h:166-171`); stitch/authoritative identities need patch-local authority the chain does not hold. Residual for the quad slice: its cycle hashes must not read these fields until a producer defines them.

## B Independent reference (per row)

For vertex v, from `complex.vertices[v].point` (an `ExactSourcePoint`) and `SourceTopologyRegions`, without calling the writer:
- `support = exact_support_vertices(point)` (test helper, `tests/…:6707`);
- `face` = lowest source row r with `source_face_contains_support(support, r, F)` (test helper, used by rows 1-2);
- the reference requires `lineage.outputVertex == v`, `kind == SourceTriangle`, `sourcePoint.face == face`, the point's support equals `lineage.sourceSupport`, the barycentric weight is 1 on each support vertex's corner for vertex points and 0 on non-support corners otherwise, and `regions.region_for_row(face)` / `sheet_for_row(face)` agree for every containing row (single region/sheet, else the writer must have refused).
- Positions are not part of the reference (they are the mesh's, unchanged).

## C Counts and paired outcome

- 5976 vertex records, 5974 quads, 0 quad lineage (accepted chain rows; writer idempotent on ids/positions, `:433-440`, `:456-458`).
- Gate after wiring: allVerticesMapped true, allQuadsMapped false, reason `MissingOutputQuadLineage`.
- **Paired outcome: false, derived from accepted data.** Row 13 (`SphereChainLineageGateReadsVertexThenQuadLineage`, TB235 PASS) applies the same writer to the same chain mesh, complex, `V`, `F` and authority, then asserts `solelyPairedSourceTriangleBoundaries == false` (`tests/…:7062`) on that provenance. The wired product mesh is byte-identical to the row-13 input (deterministic writer, same arguments), and the paired predicate (`PureQuadCompletion.cpp:4314`) reads only `vertices`, `quads`, `vertexProvenance` and `F`. So it is false on the wired mesh.

## D Accepted-row impact

| Row | Effect | Additive? |
|---|---|---|
| 12 `SphereChainMeshFailsTheCompletedOutputLineageGate` (TB235) | asserts `0U == mesh.vertexLineage.size()`, `allVerticesMapped == false`, failure `MissingOutputVertexLineage` on `chain->mesh` (`tests/…:7013`, `:7018`, `:7022`); after wiring these become 5976, true and `MissingOutputQuadLineage`. **FAILS.** | No |
| 13 `SphereChainLineageGateReadsVertexThenQuadLineage` (TB235) | writer re-applied to an already-provenanced mesh; input checks (`:433-440`) read only counts/positions; output identical. Unchanged. | n/a |
| `SphereChainLineagePassesTheOwnershipValidator` (`:6945`) and other writer tests on `chain->mesh` | same idempotence; unchanged. | n/a |
| Chain rows comparing `chain->mesh` ids/quads/positions with `assembled_quad_mesh` (`:6237-6244`, `:6457`) | writer keeps those fields (`PureQuadMesh result = mesh`, `:455`). Unchanged. | n/a |
| Separation refusal row (`:10398`) | refusal precedes the writer; unchanged. | n/a |
| Rows 1-11 (TB234 slice), 1067/1083 assembly rows | read `complex`, `supports`, chart-set lineages built in tests, or `assembled_quad_mesh` directly; they do not read `products.mesh` lineage. Unchanged, by static reading. | n/a |
| TB220/CP2 pipeline rows | no pipeline caller of the chain (S2 DEFN); unchanged. | n/a |

## E STOP and options for the coordinator

STOP: an accepted row's expected output changes non-additively (row 12). Freezing a diff that edits row 12 would adapt an accepted test to new behaviour, which this turn forbids without a ruling. Options:
1. Retarget row 12 to the pre-writer mesh `assembled_quad_mesh(chain->complex, run.mesh.V)`. Its expected values are unchanged; it keeps witnessing the gate on a lineage-free mesh, but it no longer describes the product chain mesh.
2. Supersede row 12: retire its product-mesh expectations in a recorded supersession and let the new product witness (5976 / MissingOutputQuadLineage / paired false) replace it.
3. Keep the product path unchanged and witness the writer only on a test-side mesh (no product wiring), which does not meet the authority's "product path" requirement.

## F Falsifiers (for the frozen slice once ruled)

Wrong-row or wrong-owner record versus the reference; vertex records not 5976 or any invalid; gate reason not `MissingOutputQuadLineage`; paired true; a refusal publishing products; any other accepted row changed.

## G STOP conditions

Row-12 ruling absent; quad lineage; duplicate writer; RemeshPipeline wiring or insertion line; owner B8/B9/B10; CA-4b; weakened checks; timing claim; tier/selector promotion; hidden TB213 RED.

## H Residuals

Thin identities for the quad slice (A); phase-front gating (AH-4); AG-2; CA-4b; CA-5a/CA-6a/CA-6b; H; production V; the reference in B uses test helpers, so it is independent of the writer but shares the support-extraction helper with rows 1-2.

## I Adversarial self-review

- **Is the row-12 change really non-additive?** Yes: three asserted values flip. No reading of "additive" covers a changed EXPECT value.
- **Paired derivation.** It rests on row 13 running the identical writer call. If the product wiring passed different arguments (for example another `V`), the derivation would not carry; the designed call uses the same `sourceVertices`/`sourceFaces`/`sourceAuthority` the sphere test fixture passes into `build_region_quad_mesh` (`tests/…:6193`), which are the arguments row 13 uses.
- **Other fixtures.** Only sphere tests call `build_region_quad_mesh` (`tests/…:6193`, `:10398`); no product caller exists, so writer refusals (`MissingSourceFace`, `AmbiguousSourceSheet`) cannot change another accepted row today.
- **No runtime.** All impact claims are static.

## NEXT_TURN

Unchanged: the Mandatory block still names `M6-CP3-DEFN-P13-CHAIN-VERTEX-LINEAGE-PRODUCER`, to be re-entered after the coordinator rules on section E.
