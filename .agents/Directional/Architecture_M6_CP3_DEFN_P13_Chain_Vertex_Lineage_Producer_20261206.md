# M6-CP3 DEFN-P13-CHAIN-VERTEX-LINEAGE-PRODUCER (2026-12-06 UTC)

Runtime-free definition. Base `43b499361` (`36b6eac87` plus STATUS; first entry `9645ac03e`). Authority: TB_REV_235 AJ-1..AJ-5; [Chain_Lineage_Gate_Witness DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Lineage_Gate_Witness_20261206.md).

**Outcome:** CB-277 frozen ([manifest](gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Exact_Manifest.md)). The first pass of this turn stopped on accepted row 12 (section E); the coordinator ruled option 1 (retarget), and the slice was frozen on resume.

## A Contract

- Wiring point (frozen): `build_region_quad_mesh` (`RegionQuadMeshChain.cpp:102`), after the separation certificate passes (`:233-238` pre) and before `products.mesh = …` (`:239` pre): call `assembled_mesh_source_provenance(*mesh, products.complex, sourceVertices, sourceFaces, sourceAuthority)` (`AssembledQuadMeshGeometry.cpp:423`); on a failure return `run.failed(Stage::Mesh, assembled_mesh_provenance_failure_reason_name(reason))`; on success store the returned mesh. All five inputs are in scope (AJ-3).
- Placing it after the separation certificate keeps the separation refusal test's `completed` list and reason unchanged (`tests/…:10398` region).
- No partial output: the writer returns `std::variant<PureQuadMesh, AssembledMeshProvenanceFailure>`, and the chain returns `RegionQuadChainFailure` on refusal, so `products` is never published.
- No RemeshPipeline change; no quad lineage; no new writer.
- Thin identities (`stitchIdentity`, `authoritativeIdentity`, charts, regions, sheets) stay unset in this slice. Charts/regions/sheets are derived later by the ownership closure (writer header `AssembledQuadMeshGeometry.h:166-171`); stitch/authoritative identities need patch-local authority the chain does not hold. Residual for the quad slice: its cycle hashes must not read these fields until a producer defines them.

## B Independent reference (per row)

For vertex v, from `complex.vertices[v].point` (an `ExactSourcePoint`) and `SourceTopologyRegions`, without calling the writer:
- `support = exact_support_vertices(point)` (test helper, `tests/…:6707`);
- `face` = lowest source row r whose three corners contain every support vertex (computed inline in the test);
- the reference requires `lineage.outputVertex == v`, `kind == SourceTriangle`, `sourcePoint.face == face`, the point's support equals `lineage.sourceSupport`, the barycentric weight is 1 on each support vertex's corner for vertex points and 0 on non-support corners otherwise, and `regions.region_for_row(face)` / `sheet_for_row(face)` agree for every containing row (single region/sheet, else the writer must have refused).
- Positions are not part of the reference (they are the mesh's, unchanged).

## C Counts and paired outcome

- 5976 vertex records, 5974 quads, 0 quad lineage (accepted chain rows; writer idempotent on ids/positions, `:433-440`, `:456-458`).
- Gate after wiring: allVerticesMapped true, allQuadsMapped false, reason `MissingOutputQuadLineage`.
- **Paired outcome: false, derived from accepted data.** Row 13 (`SphereChainLineageGateReadsVertexThenQuadLineage`, TB235 PASS) applies the same writer to the same chain mesh, complex, `V`, `F` and authority, then asserts `solelyPairedSourceTriangleBoundaries == false` (`tests/…:7062`) on that provenance. The wired product mesh is byte-identical to the row-13 input (deterministic writer, same arguments), and the paired predicate (`PureQuadCompletion.cpp:4314`) reads only `vertices`, `quads`, `vertexProvenance` and `F`. So it is false on the wired mesh.

## D Accepted-row impact

| Row | Effect | Additive? |
|---|---|---|
| 12 `SphereChainMeshFailsTheCompletedOutputLineageGate` (TB235) | on `chain->mesh` its three values would flip; retargeted per ruling (section E) to the pre-writer mesh, where all assertions and the log stay identical. | assertions unchanged |
| 13 `SphereChainLineageGateReadsVertexThenQuadLineage` (TB235) | writer re-applied to an already-provenanced mesh; input checks (`:433-440`) read only counts/positions; output identical. Unchanged. | n/a |
| `SphereChainLineagePassesTheOwnershipValidator` (`:6945`) and other writer tests on `chain->mesh` | same idempotence; unchanged. | n/a |
| Chain rows comparing `chain->mesh` ids/quads/positions with `assembled_quad_mesh` (`:6237-6244`, `:6457`) | writer keeps those fields (`PureQuadMesh result = mesh`, `:455`). Unchanged. | n/a |
| Separation refusal row (`:10398`) | refusal precedes the writer; unchanged. | n/a |
| Rows 1-11 (TB234 slice), 1067/1083 assembly rows | read `complex`, `supports`, chart-set lineages built in tests, or `assembled_quad_mesh` directly; they do not read `products.mesh` lineage. Unchanged, by static reading. | n/a |
| TB220/CP2 pipeline rows | no pipeline caller of the chain (S2 DEFN); unchanged. | n/a |

## E Row 12 ruling and the frozen slice

- **First pass.** Wiring flips three asserted values of accepted row 12 (`SphereChainMeshFailsTheCompletedOutputLineageGate`), so the turn stopped (BLOCKED, commit `36b6eac87`).
- **Ruling (coordinator, option 1, retarget).** Row 12's claim is that the gate rejects a mesh without lineage with the vertex reason first. That claim stays true for `assembled_quad_mesh(chain->complex, run.mesh.V)`, the unwired mesh, which is still a product function. Its assertions are unchanged, so nothing is weakened; the product-path claim moves to row 14. Row 12's name and TSV row are byte-identical; only the subject changes.
- **Note:** row 12's test name now describes the pre-writer chain mesh (the `assembled_quad_mesh` output of the chain complex), not `products.mesh`. Its comment says so.
- **Row-12 diff:** the comment is rewritten for the subject, and `const g::PureQuadMesh &mesh = chain->mesh;` becomes `const auto unwritten = g::assembled_quad_mesh(chain->complex, run.mesh.V); ASSERT_TRUE(unwritten.has_value()); const g::PureQuadMesh &mesh = *unwritten;`. No assertion changes. Its predicted log hash equals the TB235 observed hash (manifest).
- **Row 14** `AssembledQuadMeshProvenance.SphereChainProductMeshCarriesReferenceVertexLineage` (test `:7082` post), on `chain->mesh`: 5976 complex vertices, 5976 position rows, 5974 quads, 5976 vertex lineage and provenance records, quad lineage empty; per row the section-B reference (`matching == 5976`); gate: vertices mapped, quads not, paired false, valid false, reason `MissingOutputQuadLineage`.
- **Refusal control.** Not cheap on an existing fixture: every writer refusal needs inputs that also break earlier chain stages. Static property instead: the writer returns a variant and the chain returns `run.failed(Stage::Mesh, …)` before `products.mesh` is assigned, so no partial products are published (`RegionQuadMeshChain.cpp` post, the new `get_if<AssembledMeshProvenanceFailure>` branch).

## F Falsifiers

Wrong-row or wrong-owner record versus the reference; vertex records not 5976 or any invalid; gate reason not `MissingOutputQuadLineage`; paired true; a refusal publishing products; any other accepted row changed.

## G STOP conditions

Blob/sha mismatch; edit beyond the diff; compile failure (report, do not fix); quad lineage; duplicate writer; RemeshPipeline wiring or insertion line; owner B8/B9/B10; CA-4b; weakened checks; timing claim; tier/selector promotion; hidden TB213 RED.

## H Residuals

Thin identities for the quad slice (A); phase-front gating (AH-4); AG-2; CA-4b; CA-5a/CA-6a/CA-6b; H; production V; the reference in B uses test helpers, so it is independent of the writer but shares the support-extraction helper with rows 1-2.

## I Adversarial self-review

- **Row 12 after the retarget.** Its subject is a different object than its first-pass subject, so it no longer witnesses the product mesh; row 14 carries that claim. The retarget is the coordinator's ruling, recorded above.
- **Reference strength.** Row 14's reference is computed from the exact point and `F`/authority only; it would catch a wrong row, face, support, owner, output/local vertex or kind. It does not check positions or region/sheet lists (left empty by design).
- **Paired derivation.** It rests on row 13 running the identical writer call. If the product wiring passed different arguments (for example another `V`), the derivation would not carry; the designed call uses the same `sourceVertices`/`sourceFaces`/`sourceAuthority` the sphere test fixture passes into `build_region_quad_mesh` (`tests/…:6193`), which are the arguments row 13 uses.
- **Other fixtures.** Only sphere tests call `build_region_quad_mesh` (`tests/…:6193`, `:10398`); no product caller exists, so writer refusals (`MissingSourceFace`, `AmbiguousSourceSheet`) cannot change another accepted row today.
- **No runtime.** All impact claims are static.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-277-P13-CHAIN-VERTEX-LINEAGE-PRODUCER
Owner: compile-only CB; apply the frozen diff exactly (chain Mesh stage writes source provenance and vertex lineage via assembled_mesh_source_provenance; row 12 retargeted to the pre-writer mesh; one product-path witness).
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Lineage_Producer_20261206.md; gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Exact_Manifest.md (sha256 89d68ed49c4b94c9d2ec6db94eaa5dfc9ade31701994c49ee1fc0e251ea3e949); diff bc9e87887ceb0619615b68c516a0d5d3db441c56a0ec196e3190173278302b85.
Do: verify diff sha and pre blobs f6768489 (RegionQuadMeshChain.h), 3afc6b30 (RegionQuadMeshChain.cpp), 3c367a63 (test file); apply; verify post blobs 7d73a98b, 5ad8edfe, 041d18e6 and that only those three files changed; compile directional_compiled_api_tests; no runtime.
STOP: any blob/sha mismatch, edit beyond the diff, compile failure (report, do not fix), product change beyond the diff, quad lineage, RemeshPipeline wiring, tier decision, gate hiding TB213 RED.
Then: TB-EXEC-236 -> TB-REV-236 -> DEFN chain quad lineage producer (region/localQuad identity) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
