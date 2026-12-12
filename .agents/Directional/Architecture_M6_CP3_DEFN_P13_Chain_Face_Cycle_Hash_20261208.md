# M6-CP3 DEFN-P13-CHAIN-FACE-CYCLE-HASH (2026-12-08 UTC)

Runtime-free definition of slice S3a-2b-ii.

**Status: frozen (runtime-free).** Base `0845fde46`. Nothing was built or run; clang `-fsyntax-only` only, 0 errors on every changed or including TU.

| Item | SHA-256 | Bytes |
|---|---|---|
| Exact diff `Architecture_M6_CP3_CB284_P13_Chain_Face_Cycle_Hash_Exact.diff` | `b8c4a377e597d826a448e37dd9bc31e82bcf2d9120c87b1140a57c9cb53c928f` | 28000 |
| Exact manifest `gates/Architecture_M6_CP3_CB284_TB243_Chain_Face_Cycle_Hash_Exact_Manifest.md` | `80cd5e8f779e9a985a92e87377f54b0b516c9176fa84379a3023f281a77c3d01` | 7427 |
| Slice TSV `gates/Architecture_M6_CP3_CB284_TB243_Chain_Face_Cycle_Hash_Slice_Case_Manifest.tsv` (62 rows; rows 1–58 byte-equal to TB242 `f673b33d…ffd6`) | `832e0b422a873dee214737c2f8dced1b16101a3d36cba4cfc0e4772f1eb7663b` | 14326 |

| Path | Pre blob | Post blob | +/− |
|---|---|---|---|
| `include/directional/geometry/AssembledQuadMeshGeometry.h` | `99ab7ccb1d4d281a84a549d01e64c42405083e27` | `b064110fc2c4a3a9c2135331d5fe75476a8fd070` | +44/−0 |
| `include/directional/geometry/RegionQuadMeshChain.h` | `792a90c14e5b17799a9147036392df9c1d09ba5a` | `5c85b039fc05fa33e342d19bdfc1eff2d8b89cb5` | +5/−2 |
| `src/geometry/AssembledQuadMeshGeometry.cpp` | `0fe1d38a0221ab1299e56b859b2e680d38981cc3` | `624cb3802b57eb24c462ea5e85e3d828b12dad30` | +48/−0 |
| `src/geometry/RegionQuadMeshChain.cpp` | `c1fa5834869a3efd6c788074253dc9168656d379` | `e1c08e64b52abb1238f8ddaf6410d5e5216f93b6` | +6/−1 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `61a0e6131b6f1b83ad35c77347c556a337c39eeb` | `b074bb26c12b38f35afcfb36b89d0b4b49d5bb39` | +314/−16 |

**Authority:**
- the handoff "Mandatory next turn";
- TB-REV-242 adversarial review AU-0 to AU-8;
- TB-REV-241 AT-4 and AT-5;
- the [S3a-2b-i DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Identity_20261208.md) (CB-283 identity contract);
- the [S3a-2a DEFN](Architecture_M6_CP3_DEFN_P13_Shared_Quad_Cycle_Encoding_20261208.md);
- DESIGN M2 (single writers).

## A Census (origin `0845fde46`; facts given by the coordinator, each re-read)

1. `build_region_quad_mesh` calls `assembled_mesh_quad_lineage` (`src/geometry/RegionQuadMeshChain.cpp:240`), then `assembled_mesh_source_provenance` (`:245-247`), then publishes `products.mesh` (`:251`). Confirmed.
2. The S2 writer builds one `PureQuadFaceLineage` per quad with `outputQuad`, `sourcePatch = 0`, `operation`, `operationLocalQuad` and `region`. It leaves both hashes at their default 0 (`src/geometry/AssembledQuadMeshGeometry.cpp:669-675`), and its header says so. Confirmed.
3. The provenance writer keeps the mesh's quad lineage (header contract), and no later step writes the hashes. The only `src` writers of `canonical*CycleHash` are the default path (`PureQuadCompletion.cpp:1782-1784`, `:3804-3806`) and `RemeshPipeline.cpp:17326-17329` and `:17405-17408`; the chain path has none. Confirmed.
4. Corners: `assembled_quad_mesh` copies `complex.quads` row for row into `mesh.quads`, and its vertex ids are complex rows (`mesh.vertices[v] = v`, `:117-140`). The provenance writer gives vertex lineage row v `outputVertex = v`. Confirmed.
5. The default-path writers hash corner identities without checking `valid()` (AU-3; `PureQuadCompletion.cpp:1766-1784`). Confirmed, and left for the default-path turn.
6. The only hash readers are the completion digest (`RemeshPipeline.cpp:2848-2849`) and the benchmark (`BenchmarkQuality.cpp:1338-1340`). No validator or gate reads them, so no gate verdict changes.
7. Test census of carried rows that read the chain's hashes:
   - row 14: its pins are `== 0U` and get flipped;
   - row 42: it compares the chain's records with the S2 writer's zeros (§D3);
   - rows 12 and 13 use the unwritten mesh; rows 15–17 use synthetic meshes; row 29 tests the S2 writer directly. All are unaffected.
   - Other test files read only default-path hashes.

## B Placement decision (standing rule: design-conforming, production quality)

**Chosen: a dedicated post-provenance writer**, `assembled_mesh_face_cycle_hashes(const PureQuadMesh &)`, called by `build_region_quad_mesh` right after `assembled_mesh_source_provenance`.

**Rationale:**
- It reads only published products: `mesh.quads` (emitted order) and the vertex lineage's identities. AU-2 holds by construction because it cannot run before the identities exist.
- It is the only writer of the two hash fields on the chain path (DESIGN M2). The S2 writer and the provenance writer keep their accepted contracts unchanged, including the documented "both cycle hashes 0 (no vertex identity is computed here)" and "Face lineage ... is not written".
- It has its own exhaustive typed refusal, `AssembledMeshFaceCycleHashFailureReason` (`InputMismatch`, `UncertifiedCornerIdentity`). The provenance enum is not widened.
- It can be tested alone on any mesh, which the rotation and reversal discriminators need.

**Rejected:**
- **(a) Reorder so the S2 lineage writer runs after provenance and reads the published vertex lineage.** This changes the accepted S2 contract (inputs, zero-hash documentation, row 29) and the provenance writer's "quad lineage kept" contract. It also mixes quad binding with identity hashing in one refusal enum.
- **(b) Fold the hashes into `assembled_mesh_source_provenance`.** This changes the S3a-2b-i contract that was just accepted ("Face lineage, and so every face cycle hash, is not written") and widens its enum with face concerns, so one writer would own two products.
- **(c) Compute inline in `build_region_quad_mesh`.** This leaves no named, testable product step: the refusal could only be exercised through the whole chain, and the chain's orchestration would carry product semantics.
- **(d) Reuse a default-path writer.** Those writers hash without validity checks (AU-3) and their fix belongs to a later turn, so reusing one would import the defect.

## C Contract (frozen)

`assembled_mesh_face_cycle_hashes(mesh)`:
1. **Count check.** It refuses `InputMismatch` with no quad if `quadLineage.size() != quads.size()`.
2. **Per quad, in order (o):**
   - refuses `InputMismatch` at o if `quads[o]` is not 4 corners or `quadLineage[o].outputQuad != o`;
   - for each corner c in emitted order:
     - refuses `InputMismatch` at o if the corner is not a vertex lineage row or that row's `outputVertex` is not the corner;
     - refuses `UncertifiedCornerIdentity` at (o, corner) if the corner's stitch or authoritative identity is not `valid()`.
   - Then it sets `canonicalStitchCycleHash = pure_quad_detail::canonical_stitch_cycle_hash(corner stitch identities)` and `canonicalAuthoritativeCycleHash` likewise from the authoritative identities.
3. **What it never does.** Stored values are not read; every other field is unchanged; a refusal returns only the failure (no partial mesh); nothing is printed.
4. **Chain wiring.** The chain maps a refusal to a Mesh-stage failure with `assembled_mesh_face_cycle_hash_failure_reason_name` and no region, the same way the provenance writer's refusal is mapped. `classify_region_quad_chain_failure` treats it as Rejected (Mesh is not a decline stage).
5. **Unchanged:**
   - the encoding;
   - the S2 writer, the S3a-1 closure and the S3a-2b-i identities;
   - digest format, gates and enums other than the new one;
   - `RemeshPipeline.cpp`, pipeline insertion and default-path writers.

## D Decisions

1. **New enum rather than new values in an existing one** (§B). Values: `InputMismatch = 0`, `UncertifiedCornerIdentity = 1`. Names: `input-mismatch` and `uncertified-corner-identity`.
2. **Corner-to-vertex binding checked by `outputVertex`.** On the chain, the vertex lineage row is the corner's row. Checking it means a misaligned lineage is refused rather than hashed.
3. **Row 42 change, beyond the row-14 flip.** Row 42 pinned the chain's hashes equal to the S2 writer's, which are 0. Any placement that publishes chain hashes breaks that pin, so the change follows from the requirement, not from §B. The new body keeps every earlier claim and adds one:
   - provenance keeps the S2 records field for field, zero hashes included (`:12406`);
   - the chain's records equal the S2 records except for the two hashes (`:12410`);
   - those hashes equal what `assembled_mesh_face_cycle_hashes` writes on the provenance mesh. This is the placement witness.

   Nothing is weakened: the "closure does not rewrite quad records" claim is now checked directly on the provenance output.
4. **Row 14 flip:** `== 0U` becomes `!= 0U` for both hashes (`:7212-7213`), and the comment now says "nonzero cycle hashes". The exact values are checked by row 59.
5. **Independent reference** (row 59). Everything is unrolled in the test from the definitions; `canonical_stitch_cycle_hash` is not called:
   - `reference_canonical_identity_hash` (`:12656`) unrolls `SurfaceCellCanonicalIdentity::hash()`;
   - `reference_forward_cycle_hash` (`:12685`) takes the least forward rotation by identity order, then folds kind and canonical hash with FNV, using the row-47 constants.

## E Witnesses (TSV rows 59–62, all `directional_compiled_api_tests`)

| Row | Test | Claim / falsifier |
|---|---|---|
| 59 | `AssembledMeshFaceCycleHashes.SphereChainFaceHashesEqualAnIndependentForwardFold` | All 5974 records are row-aligned with four in-range corners, have both hashes nonzero, have all corner identities valid, and match the reference for both hashes. |
| 60 | `…SphereChainStitchAndAuthoritativeHashesDifferWhereCyclesDiffer` | On every quad the stitch cycle differs from the authoritative cycle (5974 of 5974), and so do the stored hashes. |
| 61 | `…DiscriminatesAWrongStoredHashARotationAndAReversal` | The reference check rejects exactly one deliberately wrong stored value (5973 of 5974 match). The writer on rotated corners leaves all hashes the same; on reversed corners it changes both hashes of every quad, and the reversal matches its own reference. |
| 62 | `…RefusesAQuadWithAnInvalidCornerIdentity` | Control: the unmodified mesh is accepted. With corner v of quad 7 given an invalid stitch identity, then separately an invalid authoritative identity, the writer refuses `UncertifiedCornerIdentity` at the first quad with corner v, naming v, failure only. A misnumbered record is refused `InputMismatch` at 7. |

**Non-vacuity is asserted in each row's own body.** Line numbers are in post blob `b074bb26`. The helper `quads_matching_reference_hashes` (`:12716`) only counts; the rows assert its result.

- **Row 59:**
  - counts: 5974 quads `:12761`, aligned lineage `:12762`, 5976 vertices `:12763`;
  - per quad: row-aligned `:12768`, four corners `:12769`, corners in range `:12774-12775`;
  - all nonzero `EXPECT_EQ(5974U, nonzero)` `:12780`; all corners valid `:12781`; all match the reference `:12782`.
- **Row 60:**
  - counts `:12793-12794`; four corners `:12798`;
  - premise: cycles differ on all quads `EXPECT_EQ(5974U, differingCycles)` `:12808`;
  - every differing quad separated `:12805`, `:12809`.
- **Row 61:**
  - counts `:12827-12828`; four distinct corners per quad `:12830`, `:12832`;
  - control: all 5974 match before tampering `:12834`; the wrong value is detected `:12838`;
  - every quad's corners actually move under rotation and under reversal `:12846-12847`;
  - both writer runs succeed `:12851`, `:12854`;
  - same under rotation and changed under reversal, per quad `:12867-12868` and in total `:12872-12873`; the reversal matches its reference `:12874`.
- **Row 62:**
  - premises `:12888-12894`; corner identities valid before tampering `:12896`; control accepted `:12898`;
  - each refusal: failure only `:12904`, `:12906`; reason, quad and vertex `:12907-12909`.

Carried rows: row 14 is flipped (§D4); row 42 is changed (§D3); row 29's S2 zero-hash pins (`:11715-11716`) are untouched.

## F Residuals

1. **Orientation convention across producers (AU-5) is still open.** The hash is forward-only. Whether chain and default-path quads of the same geometry agree on orientation is not pinned. Owner: the Certified-vs-D1 turn.
2. **Hashes cannot detect typed-authority corruption (AU-4).** `canonical.hash()` folds only collection sizes. Row 59's reference reproduces that by design, so it cannot detect corrupted typed values either. Owner: S3b, which requires exact identity equality as well as hash recomputation.
3. **Default-path writers still hash invalid identities (AU-3).** Owner: the default-path cycle-hash turn (AS-1a).
4. **Collision dependence.** Rows 60 and 61's per-quad inequalities assume no 64-bit collision among 5974 quads. A RED there is first checked for a true collision before being treated as a defect.
5. **Sphere only.** Like S3a-2b-i, the witnesses run on one component and one sheet. The multi-component residual stays with the isolation-seam turn.
6. **Cost.** Each chain build adds one mesh copy and 2 × 5974 cycle hashes. Rows 42 and 61 run the writer one and two extra times. There is no wall-clock prediction; a row over 600 s is a cost STOP.

## G STOP

CB-284 applies the exact diff and compiles the three targets only. Any apply, blob or compile mismatch is a STOP. CB-284 does not run anything and does no gate, registration, promotion or docs closeout.

## H NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-284-P13-CHAIN-FACE-CYCLE-HASH
Owner: compile-only CB; apply frozen diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Face_Cycle_Hash_20261208.md (full shas there); manifest 80cd5e8f; diff b8c4a377.
Do: verify diff sha, pre blobs 99ab7ccb 792a90c1 0fe1d38a c1fa5834 61a0e613; apply; post blobs b064110f 5c85b039 624cb380 e1c08e64 b074bb26, only those five; compile directional_compiled_api_tests, directional_surface_cell_producer_tests, directional_surface_cell_completion_tests; no runtime.
STOP: blob/sha mismatch, edit beyond diff, compile failure (report, do not fix).
Then (each step CB/TB/REV): TB-243 -> S3b (P1, AU-4) -> default-path hash (AS-1a, AU-3) -> CA-6b -> isolation-seam -> degraded producers -> Certified-vs-D1 (AU-5) -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```

## Review verification

Independent Haiku check: PASS on the freeze (verifier result).
- Shas: diff `b8c4a377…`, manifest `80cd5e8f…`, TSV `832e0b42…` (62 rows). All five pre blobs and five post blobs match, and only those files changed.
- TSV header and rows 1–58 are cmp-identical to TB242. C++20 `-fsyntax-only` passed with 0 errors on the three changed TUs.
- `assembled_mesh_face_cycle_hashes` checks that both identities are valid for every corner before hashing. It refuses with `UncertifiedCornerIdentity` and publishes nothing partial. `build_region_quad_mesh` calls it after provenance; a refusal becomes a Mesh-stage failure. The lineage and provenance writer bodies are untouched.
- Row 59's reference is fully test-local: it re-implements the identity hash and calls no product hash function, so it independently confirms the encoding. It also reproduces the AU-4 limit, because the identity hash folds only collection sizes.
- Removed test lines are comments, the row-14 flip and row 42. Row 42 decision (§D3), accepted under the standing rule: its claim that the final hashes equal the lineage writer's zeros contradicted the requirement. The claim is kept on the provenance output; the non-hash fields are still compared, and the final hashes are checked against the new writer. No claim is lost.
- Row 29's zero pins are untouched. Rows 59–62 assert non-vacuity in their own bodies, with no silent success path. Runtime-free; nothing built or run.
- Decisions (standing rule): the dedicated post-provenance writer (rejected: reordering the lineage writer, folding into provenance, inline in the chain, reusing the default path); a separate refusal enum; the row-42 adjustment.
- Residuals: AU-3, AU-4, AU-5, the 64-bit collision assumption in rows 60–61, sphere only, cost (600 s STOP).
- The §H NEXT_TURN section held the author's draft; it is replaced by the final block below, byte-identical to the handoff and TODO copies.
- No new CLP pair, the same rule as last time: the DEFN is reachable through the NEXT_TURN Authority line.
