# M6-CP3 DEFN-P13-CHAIN-VERTEX-IDENTITY (2026-12-08 UTC)

Runtime-free definition of slice S3a-2b-i.

**Status: frozen (runtime-free), refrozen once.** The coordinator approved §B (layered witnesses first, minimum-origin key kept, rejected options stand). Independent verification of the first freeze (`bc7bc92f5`, diff `f479fd2a…7a12f`) found two defects:
- §E claimed non-vacuity checks that rows 51–53 and 56 did not all assert;
- the kind comment in the writer said "joins regions".

Both are fixed in this freeze (§D6, §E), which supersedes the first. Nothing was built or run; clang `-fsyntax-only` only.

| Item | SHA-256 | Bytes |
|---|---|---|
| Exact diff `Architecture_M6_CP3_CB283_P13_Chain_Vertex_Identity_Exact.diff` | `357f47e8b391e21e8e81ad012fe05d70e9608fee873d2f54ec9279dbdc491678` | 37191 |
| Exact manifest `gates/Architecture_M6_CP3_CB283_TB242_Chain_Vertex_Identity_Exact_Manifest.md` | `70b39ddcbb107956059588b7a6418afc27dff200cb87856e381735259bcbfb12` | 9379 |
| Slice TSV `gates/Architecture_M6_CP3_CB283_TB242_Chain_Vertex_Identity_Slice_Case_Manifest.tsv` (58 rows; rows 1–50 byte-equal to TB241 `27882bd1…21e2`) | `f673b33da4a68eb1c4013fea7b6576175c12b65f07f47bb6f67024916d46ffd6` | 13388 |

| Path | Pre blob | Post blob | +/− |
|---|---|---|---|
| `include/directional/geometry/AssembledQuadMeshGeometry.h` | `f08a18e9805aae4acb65fad9c5779325bc51cb6c` | `99ab7ccb1d4d281a84a549d01e64c42405083e27` | +20/−6 |
| `src/geometry/AssembledQuadMeshGeometry.cpp` | `aab928694f85b3dc549db1dd734a96e4e10737c2` | `0fe1d38a0221ab1299e56b859b2e680d38981cc3` | +52/−0 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `36752adbfcdb06d64fdc7d9fcfdc8f22f74e35fe` | `61a0e6131b6f1b83ad35c77347c556a337c39eeb` | +508/−11 |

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

## C Contract (frozen)

`assembled_mesh_source_provenance`, after the unchanged S3a-1 closure succeeds, for every output vertex v in row order:
1. **Stitch identity** from `complex.vertices[v].origins` only. The canonical origin is the least by `(region.index(), localVertex)`; its position in `origins` and v play no part. Kind `ArrangementBoundaryNode` if `origins.size() > 1`, else `GeneratedPatchInterior`. `canonical.values = {region index, localVertex}`; `topologyRegions`/`isolationSheets` are the lineage's closure-published lists.
2. **Authoritative identity** = `pure_quad_detail::canonical_authoritative_identity(lineage, F, authority, nullptr, &graph)`, with one `SourceChartTransitionGraph` built once per call over the empty hard-feature set and reused for every vertex.
3. **Refusal** `UncertifiedVertexIdentity` (= 4, appended) at v, returning only the failure, if v has no origin, its canonical origin does not fit `std::int64_t`, or the authoritative derivation refuses. Never fabricated, never partial.
4. Not used: `origins[0]`, v, `sourcePatch`, `stable_patch_owner`, `canonical_lineage_stitch_identity`.
5. Unchanged: closure and `UnclosedSourceAuthority`; quad lineage; face cycle hashes stay unset (row-14 zero-hash pins untouched); gates, digests, enum values 0–3, shared cycle encoding, `RemeshPipeline.cpp`, pipeline insertion.

Row-freeness of the derived identity (static): every component is row-free — the stitch values (given §A), `TopologyRegionId`, `FieldChartId`, chart faces and face/edge supports as `SourceFaceTopologyKey`/`SourceEdgeTopologyKey` (`SurfaceCellOwnership.h:122-130`, `SourceSupport.h:18-32`), vertex supports as `SourceVertexId` (vertex rows are not permuted) — except `IsolationSheetId` (§F1).

## D Decisions

1. **New refusal reason `UncertifiedVertexIdentity = 4`** rather than reusing `UnclosedSourceAuthority`. The closure passed; conflating the two would misreport which certification failed. Appending keeps values 0–3 and their names.
2. **`point_complex` fixture correction (test-only).** It built vertices with no origin, which no real assembled vertex has (every assembled vertex stands for at least one region-local vertex). Point i now carries origin `(region 0, local vertex i)`. Without it, the positive controls in rows 43–46 would be refused by the new rule, i.e. the fixture, not the product, would change. The refusals those rows pin happen before the identity step.
3. **One shared chart graph per call**: the per-vertex local graph that `canonical_authoritative_identity` would otherwise build is avoided (5976 vertices on the sphere).
4. **Row-permuted fixture helper** generalized to `run_fixture_with_face_row_order(name, rowOrder)`; the existing reverse-and-rotate map is kept byte-for-byte in behaviour, so TB221 rows 1078/1114 are unaffected.
5. **Shuffle**: Fisher–Yates driven directly by `std::mt19937` (`engine() % (i + 1)`), pinned seed `20261208`. `std::shuffle` and distributions are implementation-defined and were not used. Not a rotation: each witness asserts more than half the rows move and row 0 moves.
6. **The AT-3 kind rule is by origin count**, not by region count. A vertex with more than one origin (more than one region-local vertex) is `ArrangementBoundaryNode`. The union-find merge (`CertifiedQuadComplexAssembly.cpp:243-284`) and its audit prove only that each `(region, localVertex)` pair appears once, not that a vertex's origins span distinct regions. The writer comment now says "stands for more than one region-local vertex", which matches the header.

## E Witnesses (TSV rows 51–58, all `directional_compiled_api_tests`)

Every permutation witness (rows 51–53 and 56) asserts each non-vacuity claim through ASSERT/EXPECT. Line numbers are in the post blob `61a0e613`. Helpers return a reason string or `std::nullopt`, and the row asserts on the result, so a failed check fails the row instead of returning silently.

**Shared helpers:**
- `moving_permutation_premise(order)` (`:11931-11945`):
  - nonempty (`:11932`);
  - a permutation of 0..n−1 (sorted equals identity, `:11936`);
  - more than half the rows move (`:11942`);
  - row 0 moves (`:11943`).
- `shuffled_rows_premise` (`:11950-11965`):
  - the same face count and the same `V` (`:11956`);
  - calls `moving_permutation_premise` (`:11958`);
  - row i of the run equals original row `order[i]` (`:11962`).
- `region_counterparts` returns `std::nullopt` unless the pairing is one-to-one:
  - nonempty with equal sizes (`:11981`);
  - keys unique in the shuffled plan (`:11984`);
  - every region found, none used twice (`:11990`).
- `vertex_counterparts` does the same for vertices (`:12000`, `:12005`, `:12011`).

| Row | Permutation, rows moved, row 0 moved, rows are the original rows | Bijection | Nonzero counts |
|---|---|---|---|
| 51 | `ASSERT_TRUE(premise.empty())` on `shuffled_rows_premise` (`:12073`) | `ASSERT_TRUE(counterparts.has_value())` (`:12082`) | `ASSERT_GT(regions.size(), 0U)` (`:12080`) |
| 52 | `ASSERT_TRUE(premise.empty())` (`:12098`) | regions `:12111`; supports: equal counts `:12113`, exactly one counterpart `:12124`, none reused `:12126`, all used `:12131` | supports `:12112`, local vertices `:12132` |
| 53 | `ASSERT_TRUE(premise.empty())` (`:12142`) | `ASSERT_TRUE(counterparts.has_value())` (`:12150`), equal lineage counts `:12151` | `ASSERT_EQ(5976U, …vertices.size())` (`:12148`), `EXPECT_EQ(5976U, equal)` (`:12162`) |
| 56 | `ASSERT_TRUE(premise.empty())` on `moving_permutation_premise(order)` (`:12258-12259`); the shuffled complex is built from that order (`:12261`) | the permutation asserted at `:12259` is the row-to-row bijection; equal lineage count `:12264` | `ASSERT_EQ(5976, count)` (`:12256`), `EXPECT_EQ(count, equal)` (`:12276`) |

| Row | Test | Claim / falsifier |
|---|---|---|
| 51 | `GlobalTopologyPlanRowOrder.RegionIdsFollowTheirSourceFacesUnderARowShuffle` | Plan layer: regions paired by (sorted source-face keys, boundary length) carry equal `NetworkRegionId` and boundary. RED → producer DEFN (region numbering). |
| 52 | `RegionQuadMeshChain.DiscLocalVerticesKeepTheirSourcePointsUnderARowShuffle` | Disc layer: paired supports have equal disc and equal exact source point at every `localVertex`. RED → producer DEFN (disc numbering). |
| 53 | `AssembledQuadMeshProvenance.ChainVertexIdentitiesSurviveASourceFaceRowShuffle` | Identity layer: vertices paired by exact point have equal valid stitch and authoritative identities. RED alone → this slice. |
| 54 | `…SphereChainVerticesCarryValidDistinctMinimumOriginIdentities` | All 5976 valid; equal to a test-local min-origin reference and to `canonical_authoritative_identity`; both kinds occur; pairwise distinct (stitch and authoritative). |
| 55 | `…ChainVertexIdentitiesIgnoreOriginOrder` | Origins reversed (some vertex's first origin changes) → identical identities. |
| 56 | `…ChainVertexIdentitiesFollowTheirVertexUnderAnOutputRowShuffle` | Complex rows shuffled, quads renumbered → each vertex keeps its identities. |
| 57 | `…FirstOriginRowAndSourcePatchKeysFailWhereTheMinimumOriginHolds` | Test-local discriminator: first-origin key moves under reversal, row key moves under the shuffle, `sourcePatch` collides (all 0); min-origin is stable, distinct, and equals every published value. |
| 58 | `…RefusesAVertexWithoutAnOriginAsAnUncertifiedIdentity` | Origin-less vertex 100 → `UncertifiedVertexIdentity` at 100, failure only. |

Flip: only row 41's pin (`tests/…:11866` post) now requires both identities valid. Row-14 zero-hash pins unchanged. Predictions and routing: exact manifest.

## F Residuals

1. **Unproven: multi-component `SourceComponentId`/`IsolationSheetId` row-order invariance.** These come from raw per-row labels (§A3). The sphere has one component and one sheet, so rows 51–53 cannot see a dependence, and the authoritative identity carries `IsolationSheetId`. **Owner (standing rule): the isolation-seam DEFN** in the chain below — the first turn whose fixtures need more than one sheet. It must add a multi-component, multi-sheet source-face row-shuffle witness (same non-vacuity rules) before any isolation-seam claim; RED routes to a producer DEFN for component/sheet labelling. Until then no turn may claim identity row-invariance beyond one component and one sheet.
2. **P1/P2 remain statically unproven**; rows 51–52 are their runtime evidence on the sphere only.
3. **Fixture limit**: if two regions shared sorted source faces and boundary length, rows 51–52 fail at their premise (fixture limit, not a defect).
4. **Kind by origin count.** If seams allow a vertex with more than one origin in the same region, it is labelled `ArrangementBoundaryNode`. This is harmless: nothing branches semantically on kind (AT-3). Kind enters the identity values only as a recorded label, and distinctness comes from the minimum origin.
5. **Cost**: authoritative derivation for every chain vertex adds writer time on every sphere-chain row; no wall-clock prediction. >600 s on a row is a cost STOP.

## G STOP

CB-283 applies the exact diff and compiles the three targets only. Any apply, blob or compile mismatch is a STOP. No run, gate, registration, promotion or doc closeout in CB-283.

## H NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-283-P13-CHAIN-VERTEX-IDENTITY
Owner: compile-only CB; apply the frozen diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Identity_20261208.md; gates/Architecture_M6_CP3_CB283_TB242_Chain_Vertex_Identity_Exact_Manifest.md (sha256 70b39ddc…fbb12); diff 357f47e8…91678.
Do: verify diff sha and pre blobs f08a18e9, aab92869, 36752adb; apply; verify post blobs 99ab7ccb, 0fe1d38a, 61a0e613, only those three files; compile directional_compiled_api_tests, directional_surface_cell_producer_tests, directional_surface_cell_completion_tests; no runtime.
STOP: blob/sha mismatch, edit beyond diff, compile failure (report, do not fix).
Then (each step CB/TB/REV): TB-EXEC-242/TB-REV-242 -> DEFN-P13-CHAIN-FACE-CYCLE-HASH -> S3b (P1, identity validity, recompute) -> default-path cycle hash (AS-1a) -> CA-6b -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```

## Review verification

Independent Haiku check: PASS on the refreeze.
- The first freeze (diff `f479fd2a`, commit `bc7bc92f5`) was checked independently: shas, apply and syntax passed. It found two defects: row 56 lacked the permutation and row-0-moved assertions, and the kind comment said "joins regions".
- The author fixed both by strengthening the tests and rewording the comment; no claim was weakened. Refreeze: diff `357f47e8…91678`, manifest `70b39ddc…bcbfb12`, TSV `f673b33d…` (unchanged), post blobs `99ab7ccb`, `0fe1d38a`, `61a0e613`.
- Re-verification passed: shas; pre and post blobs, with only the three files changed; `clang -fsyntax-only` C++20 with 0 errors; non-vacuity assertions at rows 51 (`:12072`), 52 (`:12097`), 53 (`:12141`) and 56 (`:12258`), with no silent success path; the old-to-new diff only adds assertions.
- Runtime-free: nothing built or run.
- Decisions (standing rule): min-origin key with layered row-shuffle witnesses (plan, disc, identity) first; new refusal `UncertifiedVertexIdentity = 4`; `point_complex` fixture origins; a shared chart graph per call; the isolation-seam DEFN owns the multi-component/sheet residual.
- The `cvidentity_defn` CLP pair was omitted because of the handoff size cap; this DEFN is reachable through the NEXT_TURN Authority line.
