# DEFN-P13-SPHERE-CHAIN-FINAL-VALIDATION (2026-12-02 UTC)

Base `512c369a9`. Freezes CB-254 (test-only) and the TB-EXEC-213 manifest. No STOP: no field needs new authority, so quad lineage need not come first.

## Field inventory
Options are declared at `SourceAuthoritativeMeshValidator.h:69–86`. The pipeline sets them at `RemeshPipeline.cpp:19270–19291`. The per-component capture is at `:17571–17656`.

| Field | Classification | Source for the sphere chain mesh |
|---|---|---|
| `geometricTolerance` | EXACT (default 1e-9) | not set by the pipeline |
| `sourceVertices` / `sourceFaces` / `sourceAuthority` | EXACT | `run.mesh.V`, `run.mesh.F`, the snapshot regions; the binding is proven by TB212 rows 1097/1106 |
| `vertexProvenance` | EXACT | CB-253 output |
| `vertexChartAuthority` | existing closure + projection | `validate_materialized_completion_domain_ownership`, then `project_surface_cell_vertex_chart_authority` (`:17598`) |
| `outputQuadSourceFaces` | EXACT | all -1, the pipeline constant (`:17596`, `:18488–18491`); with -1 the validator takes the same path as `nullptr` (`.cpp:1292–1305`) |
| `sourceHardFeatureEdges` | EXACT | `hard_feature_edge_keys_from_rails(snapshot rails)`, as at `:12616` |
| boundary edges and loops | NOT-NEEDED (closed) | filled empty by `fill_surface_cell_rail_constraints` (`:17603`); gating at `.cpp:1105–1107`, `:1141–1151` |
| feature rails and count | NOT-NEEDED (no hard features) | filled 0/empty; check at `.cpp:1163–1177` |
| `require*` | kept true | — |

The rails come from the sphere run's `productSnapshots.authoritativeRails` (`:12619`). This is the same `railProduct->rails` that would be copied to `stageProducts` (`:15175`), but the failing sphere run never reaches that copy.

## Rulings
- **V1.** All -1 is the pipeline's constant. It is cited in the test comment.
- **V2.** Scope: pre-optimizer validation of the materialized chain mesh, following the precedent at `SurfaceCellsPhase10Tests.cpp:9608–9693`. Post-optimizer final validation stays under R5 for the caller DEFN.
- **V3.** Each falsifier is derived exactly; see below and the manifest.
- **V4.** The premises are asserted with `premise failed:` messages before validation. They include the pipeline's gates: `source_optimization_has_complete_authority` on the constraints, which are filled as at `:17587–17611` (`:17639–17640`); the final-authority sizes and `featureRailAuthorityProvided` (`:19235–19243`); and the capture entry sizes (`:17578–17584`).
- **V5.** Issue names print only inside failed assertions.

## Witnesses
- **1110 (hypothesis: acceptance).**
  - Premises, then the validator.
  - Assertions: `sourceAuthorityUsed`, `strictValidationUsed`, `provenanceValidationUsed`, `featureRailAuthorityUsed`; source boundary loop count 0; output faces = quad count; `accepted`; no issues; the four `*Passed` / `Complete` flags.
  - A RED past the premises falsifies the hypothesis.
- **1111 (falsifiers).** Each is independent of 1110.
  - **F1.** The first face whose reconstruction of vertex 0's weights is more than 1e-3·diag away. The tolerance is 32e-9·diag (`.cpp:1053–1062`). The point gate `:1208–1218` passes, so the result is `{SourcePositionMismatch, 0}` (`:1227–1235`).
  - **F2.** Charts one entry short: cardinality false (`:1191–1194`), giving `{LocalSheetMismatch, -1, -1}` (`:1246–1251`). The resolvers take the scalar branch (`:806`), so there is no out-of-range read.
  - **F3.** Expected rails = given + 1, giving `MissingFeatureRail` (`:1163–1177`).
  - **F4, kept.** Quad 0 is forged as a boundary loop. The premise is that its four edges each have two quads.
    - Expected loops: the 4-cycle (`:1097–1103`, `:1127–1132`, `:485–541`).
    - Actual loops use only single-incidence edges (`:548–564`), so the two differ and `orderedBoundaryCyclesPassed` is false (`:1141–1145`).
    - The `MissingBoundaryAuthority` branch needs empty expected loops, so the result is `ChangedBoundaryLoop` (`:1146–1151`).
    - This holds even though `requireAuthoritativeBoundary` is false for a closed source (`:1105–1107`).

## Identities
| Artifact | SHA-256 | Size |
|---|---|---|
| CB-254 diff | `031bba30dde957dc0122b31a77fd434771c22289906dfd2aefb7ee5ff20e3eee` | 15,188 B, +281/−0 |
| TB-213 TSV | `7c0c94b7c5bf594a9ede99c9be783470db2eb3201cda2fc4ce7e4a9fe7b1f96b` | 171,504 B; 1111 rows; membership 1192 |
| TB-213 manifest | `bdd2c337eb9ec988e6991db819ad196081f4cdd4036faa5bdd6d5a2c549a05d2` | 7,798 B |

`tests/SurfaceCellTracingDisplayTests.cpp`: pre `0ba690c8`, post `d5b97288`, post SHA-256 `ea48b0ab82eb74ee4e98f39b8da82daa4f014c559c9adc77ef6920763abbb5c9`.

## UNRESOLVED
- ~~The sphere's rail count.~~ [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md) confirms the no-hard-feature and no-boundary-rail premises for the pinned sphere only. No general hard-feature proof.
- Whether the aggregation remap (`:18695+`) is the identity for the single-component sphere. The test avoids the remap by using the snapshot authority bound to `run.mesh.F`.

## Turn sequence
1. CB-254, then TB-EXEC-213, then TB-REV-213.
2. Quad-lineage DEFN (R5d: whether quadLineage is required downstream).
3. DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a–e, including post-optimizer validation).
4. Hard-feature scope DEFN.
5. Isolation-seam sheet authority.
6. DEFN-P13-DEGRADED-REGION-PRODUCER slices.
7. Owner decision: Certified vs D1.
8. 65D flip DEFN.
9. YY5, then O53/HH1, GG3, Vase, O50, O41/switch.

## Review verification
- Phase 1 inventory accepted, so there is no STOP and quad lineage does not need to come first. `outputQuadSourceFaces` all -1 is the pipeline's own constant (`RemeshPipeline.cpp:17596`, `:18488–18491`), and -1 takes the same validator path as no input. Chart authority comes from the existing ownership closure plus the public projection (`:17598–17602`). Boundary and feature-rail inputs are empty because the pipeline's own fill produces them empty for a closed, hard-feature-free sphere. All `require*` flags stay true.
- Review correction: the test now asserts the pipeline's capture gates as named premises: `source_optimization_has_complete_authority` (`:17639–17640`), the capture entry sizes (`:17578–17584`), and the final-validation authority gate (`:19235–19243`). Without them the test could accept constraints the pipeline would never validate.
- Scope: validation of the materialized chain mesh before the optimizer. Validation after the optimizer remains under R5 for the caller DEFN. The ownership closure is `pure_quad_detail::validate_materialized_completion_domain_ownership` (a detail namespace), as in accepted row 1108; the caller must use the same function.
- Independent Haiku check: all 10 items PASS. The test-only diff (+281/−0) applies and reverse-applies on `512c369a9`, with tests going from `0ba690c8` to `d5b97288` (sha256 `ea48b0ab82eb74ee4e98f39b8da82daa4f014c559c9adc77ef6920763abbb5c9`). Every function it calls is public. Each of the F1–F4 refusals is confirmed against the validator lines; F4's `ChangedBoundaryLoop` is emitted regardless of `requireBoundaryAuthority`, because the source is closed and the expected loop is non-empty. The TSV prefix is identical, RR4 holds, and membership is 1192. -fsyntax-only gives 0 errors with warnings unchanged; this is not compile evidence.
- ~~The hypothesis is open.~~ [TB-REV-213](Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md) confirms row 1110 RED past its premises. The pre-optimizer acceptance hypothesis is false; the frozen obligation is unchanged and the test is not weakened. No product defect established. Root cause and post-optimizer outcome remain unresolved.
