# CB-253 exact manifest and TB-EXEC-212 contract (DRAFT, 2026-12-02 UTC)

Authority:
- [definition](../Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md): verdicts A–E and rulings R1–R5;
- DESIGN §6.5 (`:364–370`) and `:48` (no recovery in certified output).

CB-253 is Code + Build only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Base: HEAD `0643379de`.

## `M6-CP3-CB-253-P13-CHAIN-MESH-SOURCE-PROVENANCE`

Diff `Architecture_M6_CP3_CB253_P13_Chain_Mesh_Source_Provenance_Exact.diff`: SHA-256 `ccf307ebbdd055eac607a973bf951566659083875814c0c45013fd4628ef23ba`, 33,597 B, +593/−0.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `include/directional/geometry/AssembledQuadMeshGeometry.h` | `1c1627dd` | `6b7c5ae7` | `79f9afaa7bbd7a212c434b97e1aab56965eee7591b7b53aac7f7c15a3c90aa86` |
| `src/geometry/AssembledQuadMeshGeometry.cpp` | `19f0e9c9` | `9f406eaf` | `709d588f9818bf403446e469f93955fd1cef8fffbd9844d3b803736590f19ea7` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `77b34fe5` | `0ba690c8` | `78be5ec810bb157622cdef97a121279cefb2cd98ac31a467fc68c497ae7e150f` |

**Content.**
- **Pure conversion function:** `assembled_mesh_source_provenance(mesh, complex, V, F, sourceAuthority)` returns either a `PureQuadMesh` or an `AssembledMeshProvenanceFailure{reason, vertex}`. The reasons are InputMismatch, MissingSourceFace and AmbiguousSourceSheet.
- For each vertex it writes:
  - a `SurfacePoint`: the face row, barycentrics in row order (the exact weight rounded once), the row's component and sheet, the chain position (unchanged), and `squaredDistance = 0`;
  - SourceTriangle lineage: output and local vertex, sourcePoint, the mesh's sourcePatch, and the exact source support.
- Charts, regions, sheets and quad lineage are left for the ownership closure. Hard-feature edges are not read.
- No caller, option field, pipeline change or validator change. All existing tests are byte-unchanged; the four new tests are appended.

**Check.** In a scratch worktree at `0643379de`, the diff passes `git apply --check`, applies (post blobs as above), and reverse-applies to a clean tree. `-fsyntax-only` reports 0 errors, with warnings identical before and after: 22 / 22 for `AssembledQuadMeshGeometry.cpp` and 27 / 27 for the test TU, the same multiset ignoring line numbers. This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB253_TB212_Chain_Mesh_Source_Provenance_Full_Gate_Case_Manifest.tsv`

- 1109 rows, 1110 lines, 171,012 B. SHA-256 `355b031c0c61f04466d670f0da84eca0481d2c3663853984218569b11519e132`.
- The first 1106 lines are byte-identical to `3a823d6e3369dbe900ac6996f91848788eca27a9610d5be020fd1ba70e8b0344` (TB211).
- New rows (binary `directional_compiled_api_tests`, identity prefix `defn-chain-mesh-provenance:`, GUARD, PASS):
  - 1106 `AssembledQuadMeshProvenance.SphereChainVerticesCarryTheirExactSourcePoints`;
  - 1107 `AssembledQuadMeshProvenance.FacePointWeightsFollowTheFaceRowNotTheSortedKey`;
  - 1108 `AssembledQuadMeshProvenance.SphereChainLineagePassesTheOwnershipValidator`;
  - 1109 `AssembledQuadMeshProvenance.RefusesOutOfScopeInputsAtTheFirstOffendingVertex`.
- RR4 is asserted: row ids are unique and equal their line positions, and identities and (binary, filter) pairs are unique. No new pair is in the deferred ledger (`fd433f54…`, 81), and no gate row overlaps it.
- Membership: 1109 + 81 = **1190**.

## `M6-CP3-TB-EXEC-212`

**Pass rule:**
- All 1109 rows PASS.
- Rows 1–1105 each equal the TB211 result `15570169891` raw log under N1 (GoogleTest elapsed time) and N2 (CRLF) only. Zero tolerance; no N3, strip or count contract.

**Expected output of the new rows.** None of the four tests, the conversion, `assembled_quad_mesh`, `build_source_topology_regions`, `SourceTopologyRegions::make` or the ownership validator writes to any stream. "Name replaced" below means the full test name in the filter, RUN and OK lines, and the suite token `RegionQuadMeshChain` → `AssembledQuadMeshProvenance` in the suite summary lines.
- **Rows 1106 and 1108** reach `prescribed_sphere_run()` through `sphere_chain_products()` → `sphere_region_quad_chain()`. Each must equal TB211 row 1105's raw log under N1/N2 with the name replaced. The 334-line block appears once, in the same position.
- **Rows 1107 and 1109** use only hand-built faces, so they print **no** fixture block. Each must equal TB211 row 1103's raw log under N1/N2 with the name replaced.

**Falsifiers.**
- **1106:**
  - a face row that does not contain the point's support, or the wrong row for a face point;
  - component or sheet taken from another row;
  - row-order weights not giving the position;
  - the position not equal to the chain's bit for bit, or a nonzero squared distance;
  - lineage that disagrees with the provenance, the exact support, or the empty closure and quotient fields;
  - changed mesh ids, positions or quads.
- **1107:**
  - weights written in key order on the `(2, 0, 1)` row. The key-order copies of the face and edge points must fail the position check, and the row-order ones must pass it.
  - wrong exact values `(1/6, 1/2, 1/3)`, `(0, 3/4, 1/4)` or `(1, 0, 0)`, or wrong positions.
- **1108:**
  - the ownership validator rejects the converted sphere mesh;
  - the closure yields no chart, or more or fewer than one region or sheet, or one that differs from the provenance row's;
  - the dropped-support copy does not fail with `CompletionOwnershipInvalidMaterializedSourceSupport`;
  - the wrong-owner copy does not fail with `CompletionOwnershipInvalidMaterializedVertexOwner`.
- **1109:**
  - the in-scope control is refused, or does not pick row 1 for the face point and row 0 for the edge point;
  - a sheet split or region split is not `AmbiguousSourceSheet` at vertex 1;
  - a vertex, edge or face support with no row is not `MissingSourceFace` at vertex 1;
  - a count mismatch or an unbound authority is not `InputMismatch` with no vertex;
  - a moved position or a non-canonical point is not `InputMismatch` at vertex 1.
- **Inherited rows:** any difference beyond N1/N2.
- **New rows:** any output beyond the derived logs.

**STOP conditions.**
- A hash or compile mismatch.
- An inherited-row difference.
- A new-row output difference.
- Row 1106 or 1108 is refused with `ambiguous-source-sheet` or `missing-source-face`. This means the unmeasured sphere premise, one region and sheet at every chain vertex, is false. STOP; do not narrow the test.
- Row 1108 is rejected by the ownership validator, for example because tolerance-based support differs from the exact support, or a rebind or chart is missing. STOP and route to a Review DEFN.
- Row 1108's hard-feature premise assertion fails.
- Any need to edit an existing test.

**Not allowed.** A caller or option field; pipeline, dispatch, veto, φ, budget, admission or validator changes; a tier decision; weakening tests.
