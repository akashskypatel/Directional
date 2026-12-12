# CB-254 exact manifest and TB-EXEC-213 contract (DRAFT, 2026-12-02 UTC)

Authority:
- [definition](../Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Final_Validation_20261202.md), which holds the field inventory and V1–V5;
- TB-REV-212 adversarial review AE2;
- [chain-mesh provenance DEFN](../Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md), R1–R5.

CB-254 is Code + Build only:
- apply exactly one test-only diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Base: HEAD `512c369a9`.

## `M6-CP3-CB-254-P13-SPHERE-CHAIN-FINAL-VALIDATION`

Diff `Architecture_M6_CP3_CB254_P13_Sphere_Chain_Final_Validation_Exact.diff`: SHA-256 `031bba30dde957dc0122b31a77fd434771c22289906dfd2aefb7ee5ff20e3eee`, 15,188 B, +281/−0.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `0ba690c8` | `d5b97288` | `ea48b0ab82eb74ee4e98f39b8da82daa4f014c559c9adc77ef6920763abbb5c9` |

**Content.** The diff appends two tests and their helpers. It makes no product, pipeline or validator change, and leaves every existing test byte-unchanged.

Inputs are built by the functions the pipeline itself uses, all public:
- `hard_feature_edge_keys_from_rails`;
- `assembled_mesh_source_provenance`;
- `pure_quad_detail::validate_materialized_completion_domain_ownership`;
- `project_surface_cell_vertex_chart_authority`;
- `fill_surface_cell_rail_constraints`;
- the per-quad source faces set to -1, the pipeline's own constant (`RemeshPipeline.cpp:17596`, `:18488–18491`).

The `SurfaceOptimizationConstraints` are filled field by field as the per-component capture fills them (`:17587–17611`): source vertices, faces and authority; hard-feature edges; provenance; per-quad source faces; projected charts; rail and boundary authority. The capture's later boundary-loop replacement (`:17616–17635`) needs non-empty completed-mesh loops, and that premise excludes it.

Before validating, both rows assert the pipeline's gates as premises:
- `geometry::source_optimization_has_complete_authority(constraints)`, the capture gate at `:17639–17640`;
- the final-validation authority gate at `:19235–19243`: one chart record per vertex, one source face per quad, and `featureRailAuthorityProvided`;
- the capture entry sizes at `:17578–17584`: one provenance point and one lineage record per vertex.

Options follow `:19270–19291`, with every `require*` flag true. The test validates the chain mesh before the optimizer, following the precedent at `SurfaceCellsPhase10Tests.cpp:9608–9693`.

**Check.** In a scratch worktree at `512c369a9`, the diff passes `git apply --check`, applies to post blob `d5b97288`, and reverse-applies to a clean tree. `-fsyntax-only` on the test TU reports 0 errors and 27 → 27 warnings, an identical multiset. This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB254_TB213_Sphere_Chain_Final_Validation_Full_Gate_Case_Manifest.tsv`

- 1111 rows, 1112 lines, 171,504 B. SHA-256 `7c0c94b7c5bf594a9ede99c9be783470db2eb3201cda2fc4ce7e4a9fe7b1f96b`.
- The first 1110 lines are byte-identical to `355b031c…e132` (TB212).
- New rows: binary `directional_compiled_api_tests`, identity prefix `defn-sphere-chain-final-validation:`, kind GUARD, expected PASS.
  - 1110 `AssembledQuadMeshProvenance.SphereChainMeshPassesTheFinalSourceAuthorityValidator`
  - 1111 `AssembledQuadMeshProvenance.FinalSourceAuthorityValidatorRejectsBrokenAuthority`
- RR4 is asserted: row ids equal their line positions, and identities and (binary, filter) pairs are unique. No new pair is in the deferred ledger (`fd433f54…`, 81), and no gate row overlaps it.
- Membership: 1111 + 81 = **1192**.

## `M6-CP3-TB-EXEC-213`

**Pass rule:**
- All 1111 rows PASS.
- Rows 1–1109 each equal the TB212 result `15588641665` raw log under N1 (GoogleTest elapsed time) and N2 (CRLF) only. Zero tolerance; no N3, strip or count contract.

**Expected output of the new rows.** Rows 1110 and 1111 each reach `prescribed_sphere_run()` through `sphere_chain_products()`.

Nothing they call writes to a stream:
- the validator and `MeshValidator`;
- `SurfaceOptimizationRailConstraints`;
- the chart projection and `hard_feature_edge_keys_from_rails`;
- the ownership closure and the conversion.

Each new row must equal TB212 row 1108's raw log under N1/N2, with `SphereChainLineagePassesTheOwnershipValidator` replaced by the new test name (same suite), and with the 334-line block once, in the same position. Issue names print only inside a failed assertion.

**Derivations for row 1111** (`SourceAuthoritativeMeshValidator.cpp`):
- **F1 (provenance moved):**
  - The point gate (`:1208–1218`) still passes: the face is in range, and CB-253 weights are once-rounded exact non-negative weights summing to 1.
  - The test picks the first face whose reconstruction (the same expression as `:1227–1230`) is more than 1e-3·diag away. The tolerance is 32e-9·diag (`:1053–1062`, `:1184–1185`). Hence `{SourcePositionMismatch, vertex 0}` at `:1231–1235`.
- **F2 (chart authority one entry short):**
  - Cardinality is false (`:1191–1194`). The binding holds: `sourceAuthorityUsed` (`:1072–1081`).
  - So `localSheetCompatibilityPassed = false` and `{LocalSheetMismatch, -1, -1}` (`:1246–1251`).
  - With a short vector the chart resolvers take the scalar branch (`:806`), never the complete-authority branch (`:825–830`), so there is no out-of-range read.
- **F3 (one more expected feature rail than given):** expected = given + 1, so `featureRailsPassed = false` (`:1163–1164`). Then `{MissingFeatureRail}` (`:1176–1177`).
- **F4 (forged boundary loop):**
  - The loop's edges enter the authority edge set (`:1097–1103`), so the expected loops are the single 4-cycle (`:1127–1132`, `:485–541`).
  - Actual loops follow only edges with a single incident face (`:548–564`). The premise that quad 0's edges are interior (two quads each) makes the loops unequal. So `orderedBoundaryCyclesPassed = false` (`:1141–1145`).
  - The `MissingBoundaryAuthority` branch needs empty expected loops (`:1146–1149`), so the result is `{ChangedBoundaryLoop}` (`:1150–1151`). This holds whatever `requireAuthoritativeBoundary` is (`:1105–1107`).

**RED and STOP semantics:**
- **Premise failure:** an assertion message starting `premise failed:` in row 1110 or 1111. The premises are:
  - the rails were kept;
  - no hard-feature rail;
  - no boundary rail;
  - no lineage quotient class;
  - empty mesh `boundaryLoops`;
  - one provenance point and one lineage record per vertex;
  - complete source authority in the constraints;
  - complete final-validation authority;
  - a closed source (row 1110);
  - quad 0's edges are interior (row 1111 F4).

  A premise failure is not evidence about the hypothesis. STOP and route to a Review DEFN.
- A message that names a refused build step (provenance, ownership closure, chart projection) is also a STOP; route it to a Review DEFN.
- **Row 1110 RED past the premises** falsifies the hypothesis that the materialized sphere chain mesh passes final validation. It is not a product defect. The test is not weakened. The issue names go to the caller and quad-lineage DEFNs.
- **Row 1111 RED** means one of the falsifier derivations above is wrong. STOP and correct the derivation; do not drop the falsifier.
- STOP also on a hash or compile mismatch, an inherited-row difference, a new-row output difference, or any need to edit an existing test.

**Not allowed.** A caller or option field; product, pipeline, validator, dispatch, veto, φ, budget or admission changes; relaxing any `require*` flag; inventing charts, rails or quad lineage; a tier decision; weakening tests.
