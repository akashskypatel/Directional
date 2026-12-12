# M6-CP3 DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER (2026-12-07 UTC)

Runtime-free definition of slice S2. Authority:
- TB-REV-238 AP-1..AP-4 (AP-3 in particular);
- TB-REV-237 AO-1..AO-4 and AN-4;
- Field_Semantics §B, F3, AM-1..AM-4;
- the frozen S1 schema and gate-invariants contracts;
- DESIGN A8 (`:235`) and `:804`.

Frozen products:
- diff `Architecture_M6_CP3_CB280_P13_Chain_Quad_Lineage_Writer_Exact.diff` (sha256 `f779dc40…052b`);
- [exact manifest](gates/Architecture_M6_CP3_CB280_TB239_Chain_Quad_Lineage_Writer_Exact_Manifest.md) (`8b322457…74cd`);
- slice TSV, 40 rows (`03286eeb…35bf`).

No build or runtime was run. `-fsyntax-only` reported 0 errors.

**Outcome.** The chain Mesh stage now writes one `CertifiedRegionAssembly` record per quad: 5974 on the sphere. The writer is a public function of `(mesh, complex, supports)`. Its typed refusal is witnessed at runtime on synthetic supports. Both gates are predicted `valid=true`, checked against an origin-based oracle. Cycle hashes stay 0. A valid gate is **not** complete lineage (AP-2) until S3a/S3b.

## A Census (origin `9c1dc858a`)

1. **Product callers.** `build_region_quad_mesh` is defined only at `src/geometry/RegionQuadMeshChain.cpp:102`. It is called only from `tests/SurfaceCellTracingDisplayTests.cpp`: `sphere_region_quad_chain` `:6193` and the direct call `:10485`. `src`, `include` and `python` have no other caller, so behaviour changes only for test readers. `RemeshPipeline.cpp` is untouched.
2. **Mesh stage today** (`RegionQuadMeshChain.cpp:232-246`):
   - `assembled_quad_mesh`, then `certify_region_quad_separation`, then `assembled_mesh_source_provenance`, which copies `mesh.sourcePatch` (-1) into the vertex lineage (`AssembledQuadMeshGeometry.cpp:526`).
   - The vertex writer starts from `PureQuadMesh result = mesh` (`:455`), so it keeps any quad lineage, backend and sourcePatch already present.
   - `supports` and `complex` are chain products, so the writer can be called with both.
3. **Binding.** Separation already binds output quad `offset+q` to `supports[r].disc.quads[q]` through the origins, corner for corner (`AssembledQuadMeshGeometry.cpp:360-385`). Assembly enforces distinct, plan-ordered regions (`CertifiedQuadComplexAssembly.cpp:161-162`).
   - On a chain whose separation passed, the writer's refusal is therefore unreachable.
   - The refusal is a contract of the public writer. It is witnessed by calling the writer directly (rows 30–34), never statically.
4. **Readers of the chain mesh's changed fields** (`quadLineage`, `sourcePatch`, `backend`, vertex-lineage `sourcePatch`):

| Site (base lines) | Reads | Verdict |
|---|---|---|
| `:6237-6244`, `:6457-6464` | vertices, quads, positions | unchanged; guards rows 36, 37 |
| `:6819`, `:6862` | re-runs the vertex writer on `chain->mesh`; `chain->mesh.sourcePatch == lineage.sourcePatch` | 0 == 0; guard row 38 |
| `:6958` ownership validator | `lineage.sourcePatch != mesh.sourcePatch` (`PureQuadCompletion.cpp:1382`, `:1480`) | 0 == 0; it reads no quad lineage or backend (`:1352-1500`); guard row 39 |
| `:7009` row 12 | pre-writer `assembled_quad_mesh` | unchanged |
| `:7043`, `:7048` row 13 | `ASSERT_TRUE(quadLineage.empty())` on `chain->mesh` | would abort; **retargeted** |
| `:7091`, `:7099`, `:7144-7151` row 14 | empty quad lineage; `MissingOutputQuadLineage` | flips; **retargeted** |
| `:7311`, `:7564`, `:8480-8483`, `:10400-10454`, `:10477` | provenance, positions, quads, separation | do not read the changed fields |
| rows 1–11 (`:10775-11290`) | `complex`, or the final-validation provenance | do not read the changed fields |

   - Outside tests, `quadLineage` is read only in `PureQuadCompletion.cpp`, `PatchDescriptor.cpp` and `RemeshPipeline.cpp`, and none of those runs on chain products.
   - `mesh.backend` is read by `hash_completion` (`RemeshPipeline.cpp:2858`) and by refusal diagnostics (`PureQuadCompletion.cpp:604`, `:809`).
5. **Digest.** `hash_completion` (`RemeshPipeline.cpp:2744`) hashes `mesh.sourcePatch`, `backend` (`:2858`), every vertex-lineage `sourcePatch` and every face record (region tag only when region >= 0).
   - For the chain mesh, that unpinned digest changes: mesh sourcePatch -1 → 0; backend ClosedForm (0) → CertifiedRegionAssembly (6); 5976 vertex-lineage sourcePatch values -1 → 0; and 5974 new face records.
   - Nothing pins it. No product calls it on chain output, and tests hash only synthetic meshes (`:11493-11507`).
   - The S1 encoding is preserved, since no hashing code changes. Row 15 still pins the region-unset stream.
6. **Admission.** Records are one per admitted complex quad (`seam_mesh_resources`, `QuadAssemblyResourceAdmission.h:289-298`), so no new admission is needed. This follows the CB-277 vertex-lineage precedent.

## B Contract

- **Region mapping, in one place** (`AssembledQuadMeshGeometry.h`):
  - `face_lineage_region(NetworkRegionId) -> optional<int>` returns the plan index, or nothing when it exceeds int.
  - `face_lineage_network_region(int, regionCount) -> optional<NetworkRegionId>` returns nothing for -1 or a value outside the plan.
  - The writer uses the first; the oracle uses the second.
- **Writer** `assembled_mesh_quad_lineage(mesh, complex, supports)`, which checks in this order:
  1. Σ|disc.quads| == mesh quads, the count fits int, and every quad is 4 in-range complex ids; else `InputMismatch`.
  2. Each region's index fits int; else `InputMismatch` with that region.
  3. No two supports name the same region; else `RegionRepeated` with that region.
  4. In support order, every corner c of `mesh.quads[o]` has origin `{supports[r].region, disc.quads[q][c]}`; else `QuadOriginMismatch` with region and q.
- **Records:** `{o, 0, CertifiedRegionAssembly, q, variant 0, boundaryOnly false, hashes 0, region index}`. The result mesh gets `sourcePatch = 0` and `backend = CertifiedRegionAssembly`; nothing else changes.
- **Atomicity:** records are built in a local vector, and the mesh is copied only on success.
- **Chain:** after separation, a refusal becomes `run.failed(Stage::Mesh, name, region)`. Otherwise the result is handed to the vertex writer, which keeps it (now documented in that writer's header). `sourcePatch` is therefore 0 before the vertex writer runs.

## C Decisions (owner delegation 2026-12-07)

1. **Home `AssembledQuadMeshGeometry`**, beside separation and the vertex writer, which take the same inputs.
   - Rejected: a file-local chain helper, which cannot be tested on its own (AP-3).
2. **The writer binds through origins itself.**
   - Rejected: offset assignment that trusts separation (static-only refusal, AK-3).
   - Rejected: refactoring separation to share the loop (touches a certified producer for no behaviour gain).
3. **A mapping pair, not inline casts.**
   - Rejected: `static_cast` at each use, which narrows silently and is not one place.
4. **The writer owns `sourcePatch = 0` and the backend, and runs before the vertex writer.**
   - Rejected: a separate chain assignment (two owners of the convention).
   - Rejected: running after the vertex writer (vertex -1 ≠ mesh 0 breaks R18).
   - Rejected: keeping ClosedForm, a fabricated mesh backend. Every producer sets the mesh backend equal to its records' operation (`PureQuadCompletion.cpp:1754`).
5. **An explicit distinct-region check.** The duplicate gate (CB-279) is downstream; the writer must not emit repeats.
6. **The oracle lives in row 14**, because F3c requires the gate prediction and the oracle in one witness. The row keeps its name.
7. **Guards: TB221 rows 1097, 1102, 1106, 1108 and 1134** are the only accepted rows that read the changed fields or the Mesh-stage order.
   - Rejected: receipt rows (`:8673` ff., which read positions and quads only; costly) and a full gate (STOP).

## D Witnesses and predictions

| Row | Claim | Fails if |
|---|---|---|
| 13 | Gate order on the pre-writer mesh: `MissingOutputQuadLineage`, then valid with `{q,0,Pattern,q}` | the gate stops reading vertex lineage before quad lineage, or rejects complete lineage (input identical to TB238) |
| 14 | 5976 reference vertices (now also sourcePatch 0) and 5974 records against the origin oracle: exactly one support, q in range, corners cyclic, each (region,q) once, fields as in B; supports hold 6×985 + 2×32; both gates valid, paired false | swapped blocks, rotation, reused q, unknown region, a lost vertex claim, nonzero hashes, or any gate outcome |
| 29 | Literal records (0,0),(0,1),(1,0); mesh otherwise unchanged | offsets or region order are wrong; a field differs |
| 30 | Swapped supports → `QuadOriginMismatch` (region 1, q 0) | records are assigned by position without binding |
| 31 | Rotated quad → `QuadOriginMismatch` after region 0 bound; failure only | corners are compared as a set or rotation; partial records are published |
| 32 | Region named twice, with origins made consistent → `RegionRepeated` | the distinct check is removed (records (0,0) twice) |
| 33 | Region 2, with no origin anywhere → `QuadOriginMismatch` (region 2) | the binding ignores the region |
| 34 | Count short by one → `InputMismatch` | rows are left without records |
| 35 | Mapping round-trip; -1, out of plan and beyond-int refused | narrowing or off-plan acceptance |
| 36–40 | Inherited chain claims unchanged | the writer alters products, admission, :6862, R18 or the Mesh-stage order |

Rows 1–12 and 15–28 are unchanged. Every predicted hash is in the manifest.

## E Falsifiers

- The vertex reference changes (row 14's matching count).
- A fabricated identity or hash: rows 14 and 29 require hashes of 0, and no identity is written.
- An inherited claim is lost (rows 12, 13, 36–40).
- Gate-order control is lost (row 13).
- The unset-region digest changes (row 15; no hash code is touched).
- Any edit outside the five frozen paths.

## F STOP conditions and residuals

**STOP:** ambiguous ownership; static-only refusal; a weakened gate or test; RemeshPipeline wiring; B8/B9/B10; a CA-4b hoist; a full gate; a hidden TB213 RED; timing; promotion. None fired.

**Residuals:**
- Cycle hashes are 0 and chain vertex identities are unset until S3a (producer) and S3b (completeness gate). Until then `valid=true` is not complete lineage (DESIGN :804).
- P1 (precedence and region -2 witnesses) belongs to S3b.
- The `PatchDescriptor.cpp:2898` runtime reuse-path witness stays open.
- CA-4b: the merge copies `region` unchanged; it is remapped only if the aggregate gains a chain caller.

## G Adversarial self-review

- Row 13's helper input is byte-identical to the TB238 input, so its claims are kept, not re-derived.
- Row 14 previously asserted `MissingOutputQuadLineage`. That assertion is replaced by stronger acceptance plus an oracle. This is a predicted gate change (F3c, AM correction), not a weakening.
- The oracle never sums supports.
- The writer's synthetic fixture reuses `vertex_quads`, the separation fixture builder, so the writer sees exactly the layout the chain hands it.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-280-P13-CHAIN-QUAD-LINEAGE-WRITER
Owner: compile-only CB; apply the frozen chain quad-lineage writer diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Quad_Lineage_Writer_20261207.md; gates/Architecture_M6_CP3_CB280_TB239_Chain_Quad_Lineage_Writer_Exact_Manifest.md (sha256 8b322457bb089ed25ac6119635cc9df2075610bfbf80922fef7ec2b1026574cd); diff f779dc40558967a159e1095e40973e450d86bf13b8b1ad0a626899fa5610052b.
Do: verify diff sha and pre blobs 81ab06b7 (AssembledQuadMeshGeometry.h), 7d73a98b (RegionQuadMeshChain.h), 9c28425a (AssembledQuadMeshGeometry.cpp), 5ad8edfe (RegionQuadMeshChain.cpp), dead214b (SurfaceCellTracingDisplayTests.cpp); apply; verify post blobs 29f4672a, 7817eb7b, 3fb5d1ff, c1fa5834, 0818db58 and that only those five files changed; compile directional_compiled_api_tests, directional_surface_cell_producer_tests, directional_surface_cell_completion_tests; no runtime.
STOP: any blob/sha mismatch, edit beyond the diff, compile failure (report, do not fix), gate/enum/digest/RemeshPipeline change.
Then: TB-EXEC-239 (TSV rows 1-40) -> TB-REV-239 -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3a) -> CB/TB/REV -> DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b incl. P1) -> CB/TB/REV -> DEFN-P13-DEFAULT-PATH-CYCLE-HASH -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 delegated; CA-4b if aggregate caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
