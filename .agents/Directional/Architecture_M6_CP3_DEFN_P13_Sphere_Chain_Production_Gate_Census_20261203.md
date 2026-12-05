# M6-CP3-DEFN-P13-SPHERE-CHAIN-PRODUCTION-GATE-CENSUS — definition (2026-12-03 UTC)

## Situation

The census row is defined and CB-257 (test only) is frozen with the TB-EXEC-216 contract. The turn was runtime-free: nothing was built or run, and `-fsyntax-only` is not compile evidence. The diff is stored, never applied. Authority:
- [TB-REV-215 adversarial review](Architecture_M6_CP3_TB_REV_215_Adversarial_Review_20261203.md), whose CH1–CH5 are binding;
- [TB-REV-215 independent review](Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md);
- [TB-EXEC-215](Architecture_M6_CP3_TB215_Region_Lift_Certificate_Execution_Report_20261203.md), result `15700898951` (the comparator).

## Design

### D1 What is measured

Row 1119, `RegionQuadMeshChain.SphereChainMeshFinalSurfaceGateReceipt`, runs production's pre-optimizer gate on the sphere chain mesh that row 1110 measures.
- **The gate:** `validate_source_authoritative_final_surface_mesh`.
- **The arguments:** those of `RemeshPipeline.cpp:14998–15001`, that is the vertices, the quads, the constraints, a checkpoint result, the options, `0.0` and `infinity`.
- **The mesh.** Row 1119 measures the same mesh as row 1110, established by construction plus an asserted premise:
  - It calls row 1110's own input builder, `build_sphere_chain_final_validation_inputs`, on the same process-wide chain, `sphere_chain_products()`.
  - It passes the same `inputs.mesh.vertexPositions` and `inputs.quads` that row 1110 passes.
  - It asserts that these positions and quads equal the chain mesh's, bit for bit.
- **The checkpoint result** carries the vertices, the quads and the chain mesh's `vertexProvenance`, as production's `completedCheckpoint` does (`:14989–14992`).
  - The validator reads the provenance from this result (`SurfaceMeshOptimizer.cpp:2581`), so a result without it would not be production's argument.
  - Production's `initialEnergy` and `finalEnergy` (`:14993–14997`) stay default, because `validate_final_surface_mesh` reads no energy. The result fields it does read (`topologyHashFixed`, `featureParametersOrdered`, `projectionStayedOnComponents`) keep their defaults, as in production.

### D2 Constraint fields (CH1)

Every field the validator reads, directly or through its helpers, comes from a named product or a declared choice. All snapshots are those of `prescribed_sphere_run()`; R is `RemeshPipeline.cpp` and S is `SurfaceMeshOptimizer.cpp`.

| Field | Source in the census | Production site | Reason / note |
|---|---|---|---|
| `sourceVertices`, `sourceFaces` | `run.mesh.V`, `run.mesh.F` (builder) | R:14832–14833, `meshWhole.V/F` | Production conditioning is `production_identity()`, which is bit-preserving (`InputConditioner.h:20`), so the conditioned `meshWhole` equals the fixture mesh. |
| `sourceNormals` | `run.mesh.faceNormals` | R:14834, `meshWhole.faceNormals` | Both come from `TriMesh::set_mesh` on the same V and F (`ReadOBJ.cpp:65`). Premise: one row per source face. |
| `sourceFieldX`, `sourceFieldY` | snapshot `crossField.primaryDirections` / `secondaryDirections` | R:12739–12742 (`faceAxisX/Y`), R:14835–14836 | The snapshot is taken at R:12465, after the last mutation (`normalize_surface_cell_cross_field_directions`). Later uses are const. Premise: one row per source face. |
| `sourceAuthority` | `&*snapshots.sourceTopologyRegions` (builder) | R:14837 `retainedSourceAuthority` → R:13435–13438 `sourceTopologyRegionsProduct` | The snapshot is a copy of that product (R:12809). |
| `sourceHardFeatureEdges` | `hard_feature_edge_keys_from_rails(snapshots.authoritativeRails, V.rows())` (builder) | R:12616–12618, R:14838 | Premise: rails are empty on the sphere, so this field is empty. |
| `outputQuadSourceFaces` | all −1 (builder) | R:14839–14840, set to −1 unconditionally | This is production's value on every branch, not a choice (see the correction below). |
| `constrainVerticesToProvenanceEntities` | `false` | R:14841–14843: `recovery ∨ phaseFront` | **Declared choice.** The chain has neither branch. The validator does not read this field; only the optimizer's `project_vertices` does (S:818). |
| `sourceVertexFaces`, `sourceEdgeFaces` | the loop of R:14849–14864, transcribed | R:14849–14864 (the adversarial record cites :14848–14862) | No public product function exists. The loop is inline in production and is copied verbatim. The field-chart lookup reads it (S:449–495). |
| `localTargetSize` | `surfaceCellContext.metricField.targetSize` | R:14866, `targetSize.targetSize` | Kept at R:12656, and the same object is passed to the baseline at R:13073–13075. The sphere takes the plain baseline branch, because `chainRimSchedules` is false (`RemeshPipeline.h:172`, the default, not set in `surface_cell_options`). Both branches pass the same vector. Recovery's override (R:14869–14907) does not apply: the fixture sets `allowSourceGridRecovery = false`, and recovery requires it (R:14422). Premise: one entry per source vertex. |
| `vertexProvenance` | `assembled_mesh_source_provenance` (builder) | R:14908 `completedProvenance` | The chain's provenance product. |
| `vertexChartAuthority` | `project_surface_cell_vertex_chart_authority(chain lineage)` (builder) | R:14909–14913, phase-front branch only | **Declared choice** (see D3). |
| feature/rail fields (`featureVertices`, `featureCurveIntervals`, `featureRailIds`, `authoritativeFeatureRails`, `requiredFeatureRailCount`, `missingFeatureRailIds`, `featureRailAuthorityProvided`) | `fill_surface_cell_rail_constraints(rails, positions, provenance)` (builder) | R:14914–14915 | Production's call, on empty rails. The materialized-rail projection (R:14916–14926) runs only on the phase-front branch; with no quotient class it would not run in the capture either. |
| boundary fields (`authoritativeBoundaryEdges/Loop/Loops`, `boundaryValenceTargets`) | empty, after the rail fill | R:14927–14965, recovery or phase-front with aggregate loops only | Premise: the chain mesh has no boundary loops, and the constraint loops and edges are empty. |
| `requiredSingularityValenceTargets` | `fill_required_singularity_valence_targets(V, F, crossField.singularCycles, crossField.singularIndices, positions, provenance)` | R:14974–14978, S:1668 | Production's call. Premise: one target per singular cycle (D4). |
| `options.targetSize` | `metricField.targetSize.mean()` | R:13104–13105 (`defaultTargetSize`), R:14868, R:14980 | **Declared choice.** This is production's non-recovery expression, evaluated on the same product. It is the test's only computed input. The validator uses it only as the fallback size (S:603–631). |
| `options.enforceOptimizerTimeGate`, `options.maxOptimizerTimeRatio` | `surface_cell_options(-1).surfaceCells` | R:14985–14988 | The run's own options. With `(0.0, ∞)` the time conjunct holds whatever their values. Other options are not read by the validator. |

Production also sets four fields, or picks their values, only on branches the chain has no equivalent of. Each is declared here, and the caller DEFN (R5) must reuse these choices or re-run the census:
- **`constrainVerticesToProvenanceEntities = false`.** It is not read by the gate.
- **`vertexChartAuthority` projected from the chain lineage.** See D3.
- **`outputQuadSourceFaces` all −1.** This is production's unconditional value, so no choice was needed.
- **`options.targetSize` and the effective target size: the non-recovery value.** The chain has no source-grid recovery, and the fixture forbids it.

### D3 Chart authority choice

Production's pre-gate projects `vertexChartAuthority` only on the phase-front branch (R:14909–14913). It does so with `project_surface_cell_vertex_chart_authority`, the same public function the per-component capture uses (R:17598–17602).

The census projects it from the chain mesh's lineage with that function, as row 1110's builder does. Reasons:
- **The chain is a lineage-carrying producer, like the phase front.** Leaving the authority empty would turn off chart-resolved projection in the gate, so any local-sheet or provenance finding would come from the choice, not the mesh.
- **The strict part then equals row 1110's accepted measurement.** With these constraints, `make_source_authoritative_validator_options` (S:1856–1889) yields options equal to row 1110's `sphere_chain_final_validation_options`:
  - the same sources, provenance, chart authority, per-quad faces, hard edges, boundary and rail sets and expected rail count;
  - `requireBoundaryAuthority` true;
  - `requireFeatureRailAuthority` equal to `featureRailAuthorityProvided`, which the builder asserts true;
  - `requireLocalSheetCompatibility` true.

### D4 Premises (CH2)

The test does no threshold or metric arithmetic and asserts nothing about `accepted` or any threshold. It asserts only these premises.

Pre-run ASSERTs:
1. Row 1110's builder succeeds. This covers:
   - the chain produced;
   - source regions kept;
   - rails kept, with no hard-feature or boundary rail;
   - provenance succeeded;
   - no mesh boundary loop;
   - ownership closure accepted;
   - no quotient class;
   - one provenance and one lineage record per vertex;
   - chart projection;
   - complete source authority;
   - complete final-validation authority;
   - all faces are quads.
2. The chain exists and its quad count is greater than 0.
3. The measured positions and quads equal the chain mesh's, bit for bit.
4. The authoritative rails are empty.
5. The cross field and its singularities are kept. The field has one X row and one Y row per source face. The singular cycles and indices have equal length, and that length is greater than 0: the sphere has χ = 2, so the indices sum to 8 quarter-turns.
6. The metric field is kept, with one target size per source vertex.
7. There is one face normal per source face.
8. The constraints have no boundary loop and no boundary edge.

Post-run EXPECTs. These run after the receipt is printed, so a failure still leaves the full receipt.
9. `strictValidationUsed && provenanceValidationUsed`.
10. `sourceAuthoritativeValidationUsed`. Item 9 alone is not enough: the incomplete-authority early return (S:2559–2568, S:2964–2973) also sets both flags of item 9.
11. `requiredSingularityValenceTargetCount` equals the singular-cycle count. The fill skips singularities that have no incident output vertex or an out-of-range valence, and merges singularities that share an output vertex (S:1682–1736).
12. `quadToSourceSampleCount > 0` and `sourceToOutputSampleCount > 0`. These counts are structural: 9 samples per quad, and a fixed set per source triangle. A sample the gate cannot project is recorded as +∞ and shows in the P95 and max receipts.

**CH2 falsifier check.** If the census passed emptied inputs, these premises would fail:
- emptied singularity targets fail item 11, with 0 ≠ K > 0;
- an emptied field fails item 5;
- an emptied size fails item 6.

### D5 Receipt and joins

The receipt prints, in a fixed order:
- the inputs (quads, vertices, singularities, options target size);
- all 58 scalar fields of `SurfaceFinalValidationReport`, in declaration order, including `accepted`;
- the strict issues, as a count and then code, face, vertex and edge for each;
- the missing feature rail ids.

Doubles are printed with 17 digits and bools as words. The output is deterministic for a fixed binary and platform.

**Joining strict-issue faces to regions.** Each strict-issue face is joined to `region:localQuad` through existing product relations:
- `assembled_quad_mesh` keeps the complex's vertex ids and quads (`AssembledQuadMeshGeometry.h`);
- each complex vertex lists the region-local vertices it stands for (`AssembledVertex::origins`), and the inventory is exact (`audit_assembled_vertex_origins`).

A face maps to the support quads whose corners map onto its corners in the same order. A face with no match prints `none`, and an issue with no face prints `-`.

**What is not joined.** The report gives `nonConvex` and the metric failures as counts, not faces. Naming the offending faces would mean re-evaluating the gate's metric in test code, which CH2 forbids. That face attribution, and the chain-level lineage, are carried to R5d and to any producer-defect DEFN.

### D6 Routing (CH3, pre-registered as the adversarial record states it)

- **(A) Accepted** → `DEFN-P13-REGION-PAIR-INTERSECTION`.
- **(B) Only calibrated quality conjuncts fail** (distance, normal, field, size, angle, warpage, aspect, scaled Jacobian P5):
  - record the values and escalate to the owner. Either the full-threshold pre-gate stays on the chain path (a DESIGN/policy change, owner only), or the owner decides Certified-vs-D1;
  - validity slices continue, and 65D stays blocked;
  - no optimizer-before-gate, no threshold change, no counterfactual optimizer run.
- **(C) Any validity conjunct fails** (`nonConvex`, `inverted`, `selfIntersecting`, `scaledJacobianMin <= 0`, `tJunctions`, `nonManifold`, `degenerate`, singularity/boundary valence, provenance or authority):
  - this is a producer defect; STOP before the pair slice;
  - open a producer-defect DEFN on the joined region and quad.

TB-REV-216 decides the route, not TB-EXEC-216. A premise failure or a derivation error (see the manifest) comes before any route.

**Reading note (not a new route).** A non-finite approximation value means the gate could not project a sample onto its authoritative chart. That is a measurement fact, not a calibrated quality value, and TB-REV-216 adjudicates it with the rest of the receipt.

### D7 Certificate and production convexity (CH4)

The validator counts `nonConvex` with `evaluate_surface_quad_quality` in doubles. The reference is `local_source_normal` at one quad reference point (S:2722–2734). CB-256 instead uses exact turn signs against `n_q`, the sum of the face normals of the face-point corners. Neither criterion implies the other.

The census measures whether they agree on the sphere. If any `nonConvex > 0` appears on quads that are all certified (row 1115 PASS), that routes to (C) and reopens the certificate's normal criterion. Neither predicate may be weakened.

### D8 Correction (CH5)

The DEFN-REGION-LIFT-CERTIFICATE closeout called the certificate "the production validity rule". That overstates it:
- the certificate checks the same property class (convex, correctly oriented, not self-intersecting);
- but it uses a different reference normal and different arithmetic (D7).

It is not production's local-normal criterion.

## Corrections to the task brief

- **`outputQuadSourceFaces`.** It is all −1 on every production branch (R:14839–14840), not only on the recovery or phase-front branches.
- **The checkpoint result.** It must carry `vertexProvenance` as well as vertices and quads, because production sets it (R:14992) and the gate reads it.

## Frozen identities

- **Diff:** `Architecture_M6_CP3_CB257_P13_Sphere_Chain_Production_Gate_Census_Exact.diff`, sha256 `2bfa2c4855cea41f883639ccaa117537595da9da7bac3f4ebf6285c9a393782b`, 12,083 B, +207/−0.
  - One path: `tests/SurfaceCellTracingDisplayTests.cpp`, blob `5a952a10` → `56764b53` (post SHA-256 `c25cdb59…c833`).
  - Base: HEAD `70709a41c`.
- **TSV:** `gates/Architecture_M6_CP3_CB257_TB216_Sphere_Chain_Production_Gate_Census_Full_Gate_Case_Manifest.tsv`, sha256 `62016608a4fb98423337aa7fd863d4b4ee41e7737ceb2a0955d51b88ebc3d10f`.
  - 1119 rows; the first 1119 lines equal the TB215 TSV `af63656a…`.
  - Membership 1200 = 1119 gated + 81 deferred.
- **Manifest:** `gates/Architecture_M6_CP3_CB257_TB216_Sphere_Chain_Production_Gate_Census_Exact_Manifest.md`, sha256 `3aa745e07edf3eb9dcc802f85846be0cd1e6494adb53013b57be804324e30c15`. It holds the TB-EXEC-216 rules, the cost estimate and the syntax check.

## Not established

- **Measured values.** The receipt values, the strict-issue list and `accepted` are unknown until TB-EXEC-216. Nothing is predicted except the derivation in the manifest (strict part equals row 1110).
- **Elapsed time.** Row 1119's time is an estimate (about 120–250 s), not a measurement. TB215's own row-1110 time is not in the committed records; the estimate uses TB214's 102.76 s.
- **GCC diagnostics.** The syntax check used clang; GCC-only diagnostics in CI are not covered.
- **Face identities.** The faces behind `nonConvex` and the metric counts are not exposed by the gate (D5).

## Turn sequence

1. CB-257 NEXT (compile-only, exact diff only), then TB-EXEC-216 (1119 rows), then TB-REV-216.
2. Route per D6:
   - (C): a producer-defect DEFN before any pair slice;
   - (B): owner escalation; validity slices continue and 65D stays blocked;
   - (A): DEFN-P13-REGION-PAIR-INTERSECTION.
3. Then CB-258 → TB-EXEC-217 → TB-REV-217 → DEFN-P13-REGION-MAP-SCALING-CENSUS → CB-259 → TB-EXEC-218 → TB-REV-218.
4. Then DEFN-P13-QUAD-LINEAGE (R5d), followed by DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a–e; reuse D2's choices or re-run the census).
5. Then the hard-feature scope DEFN and the isolation-seam sheet authority.
6. Then the DEFN-P13-DEGRADED-REGION-PRODUCER slices.
7. Then the owner's Certified-vs-D1 decision and the 65D flip DEFN.
8. Then YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## Carried

- **From TB-REV-215:** BG1 scaling; slice 2 and slice 3 pairs; R5d lineage; the conservative zero-normal refusal.
- **Owner items:** Certified-vs-D1 with AF4; the ORIENTATION move; REVIEW_TURN_POLICY §3.1 wording.
- **Open obligations:** AC2/SA3/UU1/HH2 and YY4/YY5.
- **Unchanged counts:** stable 67/17/50; debt 1 and deferred 81; CP2 491/491.
- **Turn boundary:** no promotion, no tier decision, no product code.
