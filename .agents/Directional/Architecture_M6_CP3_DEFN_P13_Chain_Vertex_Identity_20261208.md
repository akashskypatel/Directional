# M6-CP3 DEFN-P13-CHAIN-VERTEX-IDENTITY (2026-12-08 UTC)

Runtime-free definition of slice S3a-2b-i.

**Status: the AT-2 decision is recorded here, and the package is not frozen.** TB-REV-241 AT-2 and the turn instructions say that if row-order invariance of `NetworkRegionId` cannot be proven, the decision is recorded and reported before anything beyond it is frozen. It could not be proven completely (§A). No diff, manifest or TSV exists yet. Nothing was built or run.

**Authority:**
- TB-REV-241 adversarial review AT-1 to AT-7;
- TB-REV-240 AS-2;
- the [S3a-1 DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Typed_Authority_20261208.md) and the [S3a-2a DEFN](Architecture_M6_CP3_DEFN_P13_Shared_Quad_Cycle_Encoding_20261208.md);
- DESIGN §10.1 (source-face row order does not take part in canonical ordering; source-face row permutation preserves the semantic output).

## A AT-2 finding (static, origin `d24347677`)

The AS-2 key is the minimum `(NetworkRegionId, localVertex)` origin. It is row-order invariant if both of its parts are.

### A1 Proven: region numbering is a function of row-free keys, given the network

1. **Region ids.** A region's id is its rank after sorting the interior face-walk orbits by their boundary vector of `(NetworkArcId, orientation)` (`src/geometry/GlobalTopologyPlan.cpp:1100-1114`; ids at `:1615-1628`).
   - Each orbit's boundary is canonicalized before the sort. `walk_graph_faces` rotates every orbit to its lexicographically smallest start (`src/geometry/EmbeddedGraphTopology.cpp:3353-3436`, `canonicalize_cycle` at `:3328`).
   - The successor of each dart comes only from the cyclic order at each node (`:3363-3390`), so the set of orbits as dart sets does not depend on where a rotation is written to start.
   - Distinct orbits hold distinct darts, so the sort has no ties.
   - Therefore region ids are a function of arc ids and the cyclic rotation system alone.
2. **Arc ids.** An arc's id is its rank after sorting drafts by `(kind, mandatoryEdge, trace, cutEdge, firstSegment, onePastLastSegment, firstNode, secondNode)` (`EmbeddedGraphTopology.cpp:1894-1913`). None of these is a source-face row:
   - **Nodes:** network nodes are numbered over the sorted set of node `SourceVertexId`s (`src/geometry/SurfaceCellTracing.cpp:5604`, `:5671-5676`). Face-contact nodes are appended in trace order (`:3018-3030`) and renumbered in creation order (`:4508-4530`).
   - **Mandatory edges:** they are numbered in `SourceEdgeTopologyKey` map order (`:5704-5750`). Mandatory pieces are oriented by edge parameter along the canonical edge key.
   - **Traces:** traces are numbered in port order (`:4560-4600`). Ports follow singularities sorted by `(sourceVertex, FieldSingularityId)` (`:5635-5639`; one singularity per vertex) and then the local slot.
   - **Slots:** slots are ordered counter-clockwise around a fan that starts at the minimum `SourceFaceTopologyKey`, not at a row (`src/authority/FieldTransportAtlas.cpp:452-503`). Ties are broken by an exact angle ratio, and a remaining tie is refused (`:1033-1058`).
   - **Cut edges:** they are chosen by union-find over `SourceEdgeTopologyKey`-ordered maps, with faces keyed by topology (`src/geometry/SurfaceCutGraph.cpp:334-427`), and sorted at `:1278`. Cut sub-arcs follow exact parameter order along the canonical edge key.
3. **Typed authority that enters the authoritative identity.** `TopologyRegionId` numbering sorts provisional regions by canonical face topology (`SurfaceCellTracing.cpp:11393-11397`), so it does not depend on row order. `SourceComponentId` and `IsolationSheetId` are taken from the raw per-row labels. The sphere fixture has one component and one sheet.

### A2 Not proven statically (the remaining premises)

- **(P1)** The field-aligned network itself is invariant up to relabelling `SourceFaceId`: the same ports, trace paths, contact events, claims and rotations. The atlas builds region-local meshes in source-row order (`FieldTransportAtlas.cpp:1180-1222`). Its per-row frames, pairings and branch classes, the trace integration in `SurfaceCellTracing.cpp`, and how `build_rotation_system` breaks ties were not audited to exactness. That audit spans thousands of lines.
- **(P2)** A region's disc `localVertex` numbering is invariant. It follows the region's corner-side schedule and disc construction, which this audit did not trace to the end.
- **Existing evidence only matches geometry, not indices.**
  - `CertifiedQuadComplexAssembly.SourceFaceRowPermutationLeavesTheComplexUnchanged` (`tests/SurfaceCellTracingDisplayTests.cpp:4686`) compares point multisets and quad point cycles.
  - `RegionSquareMap.SourceFaceRowPermutationLeavesTheMapPositionsUnchanged` (`:7707`) compares sorted (point, position) multisets.
  - Neither checks region ids or local vertex indices, so neither proves P1 or P2.

**Conclusion:** `NetworkRegionId` is row-order invariant if P1 holds (A1). P1 and P2 are not proven statically. No row-order dependence was found: none of the cited steps reads a row index or picks the first row found.

## B Decision (standing rule: design-conforming, production quality)

1. **Keep the AS-2 key unchanged:** the minimum `(NetworkRegionId, localVertex)` origin. Changing it, for example to an exact source point or a geometric key, without a shown defect would mask AT-2, which the turn forbids. It would also replace the certified origin identity with a representation leaf.
2. **No producer change in this DEFN.** No defect has been shown, and a speculative producer edit would be unscoped.
3. **Settle AT-2 with index-level metamorphic witnesses inside this DEFN, ordered by layer, so a failure points to its layer** (DESIGN §10.1 makes these invariants mandatory). These rows come first among the new TSV rows:
   - **Plan layer.** In the original and row-permuted sphere runs, each plan region's `NetworkRegionId` equals the id of the region with the same sorted `sourceFaces` topology keys and the same boundary arc kinds, in the other run. Matching is by geometric and topological correspondence, never by index. This tests P1's effect on ids directly.
   - **Disc layer.** For corresponding regions, each disc local vertex has the same exact source point at the same `localVertex` index. This tests P2.
   - **Identity layer.** Each chain output vertex's stitch and authoritative identities equal those of the permuted run's vertex with the same exact source point.
   - **Routing.** A RED in the plan or disc layer is a producer defect. It goes to a separate producer DEFN for that layer (region numbering or disc numbering) before S3a-2b-ii, and the key is never patched. A RED only in the identity layer is a defect of this slice.
4. **Rejected options:**
   - A separate prior DEFN for the plan-layer witness alone. It adds a CB/TB/REV cycle without adding evidence, because the layered rows in one TB isolate the layer anyway.
   - Claiming invariance from the multiset tests. They are index-free and cannot see numbering.
   - Changing the key to a geometric one, which masks AT-2.
   - A pre-emptive canonical renumbering of regions, which is a producer change with no shown defect.

## C Next step (awaiting coordinator)

On approval of §B, this DEFN continues and freezes:
- the writer diff: min-origin stitch identity with the AT-3 kind rule, then `canonical_authoritative_identity`, and a typed refusal if an identity cannot be certified;
- the layered witnesses in §B3;
- the remaining witnesses: validity, pairwise distinctness, origin-order and output-row permutation, and a test-local first-origin, row-index and sourcePatch discriminator;
- the flip of only the existing unset-identity pin. A grep of the test sources finds exactly one: row 41's `!lineage.stitchIdentity.valid() && !lineage.authoritativeIdentity.valid()` (`tests/SurfaceCellTracingDisplayTests.cpp:11841`). The row-14 zero-hash pins (`:7187-7188`) are untouched;
- the manifest and TSV (TB241's 50 rows carried byte-identical);
- the CB-283 NEXT_TURN.
