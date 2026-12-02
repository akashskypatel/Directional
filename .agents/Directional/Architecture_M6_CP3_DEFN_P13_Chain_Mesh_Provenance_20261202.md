# DEFN-P13-CHAIN-MESH-PROVENANCE (2026-12-02 UTC)

Base `0643379de`. Freezes CB-253 and the TB-EXEC-212 manifest.

## Verdicts (A–E)
- **A.** `SurfacePhaseFrontProduct` (`SurfaceCellTracing.h:2293`) has one real consumer, `build_authoritative_phase_front_mesh_with_hard_features` (`RemeshPipeline.cpp:9255`).
  - It runs A5 (`:3930`) → A6 → geometry → verification → `project_verified_surface_products` (`:9125`).
  - The resulting `PureQuadMesh` is what downstream reads: ownership `:13961`, aggregate `:14391`, charts `:14909`/`:17598`, rails `:14916`/`:17606`, final validator `:19274`.
- **B.**
  - **EXACT:** position, `SurfacePoint`, SourceTriangle lineage. Charts come from the non-A5 closure (`PureQuadCompletion.cpp:1035–1057`).
  - **NEW-AUTHORITY:**
    - phase-front cells: irregular disc vertices (`FourSidedDiscQuadrangulation.h:70`), no lattice, no source paths;
    - front-edge rail equivalences;
    - the sheet on a seam;
    - quotient and occurrence ids.
- **C.** (i), producer-level insertion: **STOP**.
- **D.** (ii), final-mesh insertion: feasible in scope.
- **E.** No full STOP.

## Rulings
- **R1.** Scope is closed meshes, one region and sheet per vertex, and no hard-feature edges, with typed fail-closed reasons. The hard-feature NotApplicable decline belongs to the caller DEFN and is not encoded here.
- **R2. Design choice:** the position is the chain's once-rounded exact position.
- **R3.** Non-vacuity comes from a synthetic `(2,0,1)` triangle. The sphere permutation count is neither asserted nor printed, and is **UNMEASURED** (observation only).
- **R4.** The recovery path is evidence only (DESIGN `:48`), not authority.
- **R5.** Caller DEFN obligations:
  - (a) which independent verifier replaces the A5/A6 chain. The final validator alone must be justified against DESIGN, or it is a STOP;
  - (b) `requireFeatureRailAuthority`;
  - (c) how sourceCharts reach `:17639`;
  - (d) whether quadLineage is required;
  - (e) the exact insertion line, moved from DR1's `traceNetwork.phaseFront` to completion (`:13961`) or aggregate lineage (`:14391`).

## Design
- **Location:** `AssembledQuadMeshGeometry.{h,cpp}`, geometry layer (`directional_core`).
  - The file already turns the complex into a `PureQuadMesh` and owns the rounding R2 uses.
  - Its header already reaches `PureQuadCompletion.h`, `SourceTopologyRegions.h` and `SurfacePointSupport.h`.
  - There is no pipeline include.
- **Checks:**
  1. The authority is bound to (F, |V|), as the chain's fragments stage requires (`EmbeddedGraphTopology.cpp:57`), and counts match. Otherwise InputMismatch, no vertex.
  2. Per vertex: id, canonical point and exact position. Otherwise InputMismatch at that vertex.
  3. The support rows. None → MissingSourceFace; differing region or sheet → AmbiguousSourceSheet; else the lowest row is used.
- **Written:** row-order weights, the row's component and sheet, squared distance 0, and lineage with output and local vertex, SourceTriangle, the point, the sourcePatch and the exact support.
- **Not written:** charts, regions, sheets, quad lineage. Hard edges are not read.
- **Closedness:** guaranteed by `assemble_certified_quad_complex`.
- `vertex` is empty only for the binding or count mismatch.

## Witnesses (rows 1106–1109)
- **1106, S1 sphere (consistency):**
  - the row contains the support;
  - component, sheet, weights → position;
  - bit-equal position, zero distance;
  - lineage matches; mesh unchanged.
- **1107, R3:**
  - row-order face weights `(1/6,1/2,1/3)` and edge weights `(0,3/4,1/4)` pass;
  - the key-order copies fail.
- **1108, S2 sphere:**
  - the ownership validator passes, with one region and sheet and at least one chart per vertex;
  - falsifiers: dropped support → `…InvalidMaterializedSourceSupport`; wrong local vertex → `…InvalidMaterializedVertexOwner`.
- **1109, S3:**
  - the in-scope control passes;
  - a sheet or region split → Ambiguous@1;
  - no row → Missing@1 (vertex, edge, face);
  - count or binding mismatch → InputMismatch with no vertex;
  - moved position or non-canonical point → InputMismatch@1.
- **Unmeasured premises (STOP if false):**
  - one region and sheet at every sphere chain vertex;
  - the tolerance support resolver agrees with the exact support.

## Identities
| Artifact | SHA-256 | Size |
|---|---|---|
| CB-253 diff | `ccf307ebbdd055eac607a973bf951566659083875814c0c45013fd4628ef23ba` | 33,597 B, +593/−0 |
| TB-212 TSV | `355b031c0c61f04466d670f0da84eca0481d2c3663853984218569b11519e132` | 171,012 B; 1109 rows; membership 1190 |
| TB-212 manifest | `ac8f631ca0cc9290f3a8fc8e2c13d3bcdae552fcd9177794d57983d948dc9689` | 7,021 B |

| Path | Pre | Post | Post SHA-256 |
|---|---|---|---|
| `AssembledQuadMeshGeometry.h` | `1c1627dd` | `6b7c5ae7` | `79f9afaa…aa86` |
| `AssembledQuadMeshGeometry.cpp` | `19f0e9c9` | `9f406eaf` | `709d588f…9ea7` |
| `SurfaceCellTracingDisplayTests.cpp` | `77b34fe5` | `0ba690c8` | `78be5ec8…150f` |

## Turn sequence
1. CB-253, then TB-EXEC-212, then TB-REV-212.
2. Successors:
   1. A test-only CB re-validating the sphere with the final validator.
   2. Quad-lineage DEFN.
   3. Caller DEFN (R5).
   4. Hard-feature scope.
   5. Isolation-seam sheet authority.
3. DEGRADED-REGION-PRODUCER slices.
4. Owner decision: Certified vs D1.
5. 65D flip.

## Review verification
- Review rulings: R1 is final-mesh insertion (level ii), restricted to closed meshes with one region and sheet per vertex and no hard-feature edges; producer-level insertion (level i) is a STOP because chain quads are not phase-front cells. R2 keeps the chain's once-rounded position. R3 adds a synthetic permutation witness (row 1107); the sphere permutation count is unmeasured. R4: the recovery path is not authority. R5 (a)–(e) are obligations of the caller DEFN. Accepted deviation: `vertex` is optional only for refusals that concern no single vertex.
- Independent Haiku check: all 8 items PASS. The diff applies and reverse-applies on `0643379de` and only adds lines (+593/−0) in the geometry layer, with no pipeline or validation include. It has no caller outside the tests. Post blobs: AssembledQuadMeshGeometry.h `1c1627dd` → `6b7c5ae77`, AssembledQuadMeshGeometry.cpp `19f0e9c9` → `9f406eaf1`, tests `77b34fe5` → `0ba690c88` (sha256 `78be5ec810bb157622cdef97a121279cefb2cd98ac31a467fc68c497ae7e150f`). The TSV prefix is identical, RR4 holds, nothing is deferred, and membership is 1190. -fsyntax-only gives 0 errors and unchanged warnings, which is not compile evidence.
- Open premises, which are named STOP conditions for TB-EXEC-212: every sphere chain vertex has one region and one sheet (rows 1106/1108); and the ownership validator's tolerance-based support agrees with the exact support (row 1108). A RED on either falsifies the premise, not the product, and goes to TB-REV-212.
