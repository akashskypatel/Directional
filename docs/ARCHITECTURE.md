# Directional Surface-Cell Remeshing: Architecture

This document describes how the surface-cell remeshing capability is built in the current tree: stages, modules, build, the region quad-mesh chain, testing, and the implementation state with its open gaps. The required behaviour and the rules it must follow are in [DESIGN.md](DESIGN.md).

Paths are relative to the repository root. `path:N` is a line number. In the stage table, bare `:N` references are lines of `src/pipeline/RemeshPipeline.cpp`.

## Contents

- [Overview](#overview)
- [Entry points and backend selection](#entry-points-and-backend-selection)
- [Surface-cell stage chain](#surface-cell-stage-chain)
- [Phase-front cascade and authoritative product chain](#phase-front-cascade-and-authoritative-product-chain)
- [Module map](#module-map)
- [Build and toolchain](#build-and-toolchain)
- [Region quad-mesh chain](#region-quad-mesh-chain)
- [Testing architecture](#testing-architecture)
- [Engineering lessons](#engineering-lessons)
- [Certificates, outcomes and refusal enums](#certificates-outcomes-and-refusal-enums)
- [Current implementation state and known gaps](#current-implementation-state-and-known-gaps)

## Overview

```
 triangle mesh + tangent cross field + features + target size
                     |
            RemeshOptions::backend
        +------------+-------------+
        | default:                 | opt-in: backend == SurfaceCells,
        | LegacyInteger            | or surfaceCells.enabled
        v                          v
  legacy integer path     input-conditioning (InputConditioner)
                                   |
             source, cross-field, rails, feature, metric, relief, source-labels
                                   |
             field-transport-atlas -> field-aligned-network -> surface-cut-graph
                                   |
             global-topology-plan -> global-conformity-baseline
                                   |
             tracing (phase-front cascade per source region) -> strands
                                   |
             embedding -> arrangement -> simplification -> completion
                                   |
             optimization -> validation
                                   |
             RemeshResult: Meshed, or SurfaceCellRejected (no partial product)

 Region quad-mesh chain (src/geometry/RegionQuadMeshChain.cpp): implemented;
 called only from tests/.
```

## Entry points and backend selection

- `remesh_from_mesh` (`src/pipeline/RemeshPipeline.cpp:20411`), `remesh_from_cross_field*` (:20270-20390) and `remesh_from_raw_cross_field` (:20195) select a backend from `RemeshOptions::backend` (`include/directional/pipeline/RemeshPipeline.h:260`).
- The default is `RemeshBackend::LegacyInteger`: tangent bundle, field matching, integration setup and solve, mesher, output finalization (`remesh_from_raw_cross_field_impl_with_stage_products`, `src/pipeline/RemeshPipeline.cpp:15766-15998`). Refusal is `RemeshFailureKind::MesherRejected`, stage `mesher` (:15998).
- The surface-cell backend runs only when `backend == SurfaceCells` or `surfaceCells.enabled` is set. `SurfaceCellOptions::enabled` defaults to false (`RemeshPipeline.h:143`), and the header marks the backend experimental (`RemeshPipeline.h:259`).
- Surface-cell requests first run input conditioning (`condition_surface_cell_input`, `ConditioningPolicy::production_identity()`, `RemeshPipeline.cpp:20203`). A rejection returns `SurfaceCellRejected` with `InputConditioningRejected` and stage `input-conditioning/<code>`.
- Component mode (`parallelizeComponents`, default false, `RemeshPipeline.h:251`) dispatches to the component aggregation path (:19947, :19910). If that throws, the whole-mesh path runs (:20213-20226).
- Results: `RemeshResult` with `RemeshProductKind::Meshed` or `InputMeshFallback` (`RemeshPipeline.h:618`). The default `SurfaceCellFallbackPolicy` is `Fail` (`RemeshPipeline.h:181`). A refusal returns `RemeshFailureKind::SurfaceCellRejected` with code and stage (:12965). `ReturnInputMesh` returns the input mesh with origin `InputMeshFallback` (`src/pipeline/RemeshPipeline.cpp:12939-12960`).

## Surface-cell stage chain

Run in this order. Bare `:N` references are lines of `src/pipeline/RemeshPipeline.cpp`.

| Stage label | Product | Owning module | Refusal (`SurfaceCellFailureCode`, stage) |
|---|---|---|---|
| input-conditioning | `ConditionedSourceProduct` | `pipeline/InputConditioner` | `InputConditioningRejected` (:20203) |
| source, cross-field | source identity; `CrossFieldResult` | `pipeline`, `fields` | `InvalidFieldDimensions`; `cross-field-validation` (:12979-12983, :13097) |
| rails | authoritative hard rails | `pipeline`, `geometry/SurfaceCellTracing` | `InvalidRailTopology`, stage `feature` (:13128) |
| feature, metric, relief | `AdaptiveFeatureMap`, target size, relief topology | `geometry` | stages `feature`, `metric`, `relief` (:13129-13257) |
| source-labels | source classification and labels | `pipeline` | `InvalidClassifierOptions` (:13285) |
| field-transport-atlas | `authority::FieldTransportAtlas` | `authority/FieldTransportAtlas` | `InvalidFieldTransportAtlas` (:13328, :13465, :13669) |
| field-aligned-network | `FieldAlignedCurveNetwork` (`SurfaceCellTracing.h:610`) | `geometry/SurfaceCellTracing` | `NotProductionReady` (:13481-13520) |
| surface-cut-graph | `SurfaceCutGraph` | `geometry/SurfaceCutGraph` | `NotProductionReady` (:13504) |
| global-topology-plan | `GlobalTopologyPlan` | `geometry/GlobalTopologyPlan` | `NotProductionReady` (:13520) |
| global-conformity-baseline | `GlobalConformityBaselinePlan` | `geometry/GlobalConformityBaseline*` | `chained-input` or `NotProductionReady` (:13590-13604) |
| tracing | `SurfaceCellNetwork`, `SurfacePhaseFrontProduct` | `geometry/SurfaceCellTracing` | phase-front cascade (:13786, :13838-13850) |
| strands | flow-representation strands | `geometry/FlowRepStrands` | `surface_cell_failure_from_flow_rep` (:14067, :14158) |
| embedding | embedded network | `geometry/EmbeddedGraphTopology` | stage `embedding` (:14210) |
| arrangement | `SurfaceArrangement` | `geometry/SurfaceArrangement` | `NotProductionReady` (:14306) |
| simplification | `SurfaceComplexSimplification` | `geometry` | stage `simplification` (:14446) |
| completion | `PureQuadMesh` patches, lineage, ownership | `geometry/PureQuadCompletion`, `PatchDescriptor` | `NotProductionReady` (:14885, :15551); output validation precedes optimization |
| optimization | `SurfaceOptimizationResult` | `geometry/SurfaceMeshOptimizer` | stage `optimization` (:15472-15719) |
| validation | `SurfaceFinalValidationReport` | `geometry/SurfaceMeshOptimizer` | stage `validation` (:15648, :15743) |

Refusal behaviour today: genus regions are refused with `NoCornerSides` for the whole plan. Torus regions are refused at the corner-side stage with unsupported-arc-kind and produce no products.

## Phase-front cascade and authoritative product chain

`build_surface_cell_network` (`src/geometry/SurfaceCellTracing.cpp:21818`, called at `RemeshPipeline.cpp:13636`) offers each source-topology region, in order, to: the uniform planar producer (`build_uniform_phase_front_for_faces`, `SurfaceCellTracing.cpp:15136`); the periodic annulus producer (:16296) and the curved bounded-disk producer (:17858), each only on `NotApplicable` (dispatch loop :20860-20905). `Rejected` stops the cascade with the typed phase-front reason. If every producer returns `NotApplicable` (`UnsupportedSourceSheetTopology`), a run with hard-feature edges fails `NotProductionReady` at `tracing` (:13838-13850). A run without hard-feature edges continues on the legacy whole-surface tracing path.

Authoritative product chain for a produced phase front (`build_authoritative_phase_front_mesh_with_hard_features`, `src/pipeline/RemeshPipeline.cpp:9776`), each stage consuming only earlier immutable products:

1. `SurfaceOccurrenceComplexProducer::produce` (:9794), typed by `SurfaceOccurrenceComplexErrorCode` (header :922);
2. `SurfaceQuotientProducer::produce` (:9824), typed by `SurfaceQuotientProductErrorCode` (header :1236);
3. `SourceAttachedGeometryProducer::produce` (:9879), typed by `GeometryEmbeddingFailureCode` (header :1420);
4. `produce_verified_surface_products` (:9927), typed by `VerificationStage` and `VerificationFailureCode` (header :1515, :1523);
5. `project_verified_surface_products` (:9940).

## Module map

Each `src/<dir>` pairs with `include/directional/<dir>`, except where noted.

| Directory | Responsibility |
|---|---|
| `core` | mesh (`TriMesh`), DCEL, tangent bundle, Cartesian field |
| `authority` | exact source identities (`SemanticId`, `SourceEdgeTopologyKey`), source paths, canonical routes, `FieldTransportAtlas` |
| `numerics` | exact arithmetic: GMP `ENumber` (`ENumberGMP.h`), or the `BigInteger`/`ExactNumber` (`ExactNumber.h`) fallback |
| `fields` | cross-field representation (`fields/CrossField.h`), matching, combing, curl projection, conversions |
| `geometry` (69 files) | surface-cell backend: topology regions, curve network, cut graph, global plans, phase-front tracing, strands, arrangement, completion, quad chain, optimizer |
| `pipeline` | orchestration, options, results, input conditioning, product chain |
| `integration` | legacy integer seamless parametrization |
| `meshing` | legacy mesher, TriFlow simplification, patch classification and repair |
| `validation`, `diagnostics`, `io`, `util` | mesh and source-authority validators; diagnostics records; OBJ, OFF, DMAT, raw field, matching and singularity I/O; graph utilities, progress, order predicate |
| `visualization` | display helpers, built into `directional_pipeline` |
| `src/cli`, `src/gui`, `src/bench` | optional `directional_cli` (`src/cli/Main.cpp`), Polyscope GUI, benchmark tool (`src/bench/BenchmarkCases.cpp`) |
| `include/directional/operators` | DEC and gradient, divergence and curl matrices; header-only, referenced by neither `src/` nor `tests/` |
| `include/directional/Deprecated` | one commented-out header; not built |

## Build and toolchain

- CMake 3.21 minimum; language CXX (OBJCXX only for the macOS GUI). Core and pipeline targets require C++20 (`CMakeLists.txt:1-8, 265, 302`).
- `directional_core` (sources listed at `CMakeLists.txt:148-243`) and `directional_pipeline` (`:267-284`, which adds `RemeshPipeline.cpp` and the visualization sources and links core PUBLIC). `directional` is an interface aggregate of pipeline (`:307-309`).
- Shared by default on non-Windows (`BUILD_SHARED_LIBS`) and static on Windows, because a shared core exceeds the 65,535-export DLL limit (`:139-146`). MSVC adds `/bigobj` to large translation units (`:311-319`).
- Options (`CMakeLists.txt:20-50`): `BUILD_PYTHON` (pybind11 module `_directional`, `:624-628`), `DIRECTIONAL_BUILD_CLI`, `DIRECTIONAL_BUILD_GUI`, `DIRECTIONAL_BUILD_BENCHMARKS`, `DIRECTIONAL_BUILD_TESTS` (`cmake/DirectionalTests.cmake`; historical, legacy-integration and optional-guidance tests default OFF), `DIRECTIONAL_ENABLE_GMP` (default ON), `DIRECTIONAL_ENABLE_PARDISO` (default ON on MSVC only), `DIRECTIONAL_ENABLE_CUDSS`, `DIRECTIONAL_ENABLE_SUITESPARSE`.
- At most one integration solver backend is enabled, chosen in priority PARDISO, cuDSS, SuiteSparse. Eigen SparseLU is the baseline (`CMakeLists.txt:58-122`).
- Dependencies: Eigen (`external/eigen` submodule, `:257-261`); Lemon at a pinned revision for weighted perfect matching (`cmake/DirectionalDependenciesLemon.cmake`); polyscope and googletest submodules (`.gitmodules`); pybind11 via `find_package` for optional targets.
- GMP is found by `find_package(GMP)` through `cmake/FindGMP.cmake`, honouring `GMP_ROOT`. On success `GMP::GMP` and `GMP::GMPXX` link PUBLIC into `directional_core` (`CMakeLists.txt:377-397`) and `USE_GMP_ENABLED` is defined. Without GMP, `BigInteger.cpp` and `ExactNumber.cpp` compile in place of `src/numerics/ENumberGMP.cpp` (`:411-417`).
- GMP compile policy, which is mandatory:
  - Every authoritative compile uses the GMP backend. The `BigInteger`/`ExactNumber` fallback is never accepted as compile, package or test authority.
  - Configure with `DIRECTIONAL_ENABLE_GMP=ON`. A configure that disables GMP, falls back silently, or links only one of gmp and gmpxx is invalid and must fail closed. Every consumer of `directional_core` must resolve both `gmpxx` and `gmp`, and the build must record `exactArithmeticBackend=GMP`.
  - Linux provisions `libgmp-dev` before configure and uses `GMP_ROOT=/usr` unless an equivalent prefix is given. Windows resolves both libraries through the configured mechanism.
  - Artifact-only test runs supply the GMP runtime libraries. They may not relink to repair a missing one.
- Python build (`setup.py`, `directional_build_backend.py`): `--enable-gmp` (default) and `--disable-gmp` map to `-DDIRECTIONAL_ENABLE_GMP` (`setup.py:320-323`).

## Region quad-mesh chain

`build_region_quad_mesh` (`src/geometry/RegionQuadMeshChain.cpp:102`, declared `include/directional/geometry/RegionQuadMeshChain.h:140`) runs ten stages in enum order and stops at the first failure. It returns `RegionQuadChainProducts`, or `RegionQuadChainFailure { stage; optional<StagedAdmissionRefusal> admission; const char *reason; optional<NetworkRegionId> region; vector<stage> completed }`. An admission refusal sets `admission`, uses the resource-admission failure name as `reason`, carries no region, and names the stage it guarded. Other failures use the stage's own failure name.

### Stage table

| # | Stage | Input | Product | Refusal reasons (stage-local names) |
|---|---|---|---|---|
| 0 | Schedules | topology plan, baseline plan | `RegionBoundarySchedule[]` | TopologyPlanMismatch, ArcNotScheduled, IncidenceNotFound |
| 1 | CornerSides | plan, network, schedules | `RegionCornerSides[]` | topology-plan-mismatch, network-mismatch, **unsupported-arc-kind**\*, **unsupported-contact-node**\*, port-not-found, **turning-not-four-quarter-turns**\* |
| 2 | Fragments | faces, vertices, source authority, plan; admission (fragments) | `RegionFillDomain[]` | fragment failure names; admission refusal |
| 3 | Triangulation | domains, schedules, sides; admission (triangulation) | `RegionFillTriangulation[]` | **no-corner-sides**\*, input-mismatch, breakpoint-not-on-region-boundary, others |
| 4 | SquareMaps | triangulations, schedules, sides; admission (aggregate, reported here) | `RegionSquareMap[]` | square-map failure names, input-mismatch; admission refusal |
| 5 | Discs | four counts per corner-side region | `EmbeddedFourSidedDisc[]` | input-mismatch, count-overflow (chain-local), **odd-boundary**\*, **non-positive-side**\*, **side-beyond-size-bound**\*, **outside-construction-domain**\*, resource-budget-exceeded |
| 6 | QuadSupports | triangulation, map, disc, sides, source data | `RegionQuadSupport[]` | quad-vertex-support failure names (locate), then certify_region_quad_lift names |
| 7 | Seams | schedules, sides, supports; admission (seams and mesh, reported here) | `CertifiedSeam[]` | seam-reciprocity names (for example input-mismatch, under-consumed-side); admission refusal |
| 8 | Assembly | schedules, sides, supports, seams | `AssembledQuadComplex` | quad-complex-assembly names |
| 9 | Mesh | complex, supports, source data | `PureQuadMesh` with lineage and hashes, plus `admitted` | see below |

\* NotApplicable (domain decline). Every other failure is Rejected.

Mesh stage reasons, in run order: `mesh-unavailable` (no region); separation (InputMismatch, WorkLimitExceeded, QuadsIntersect; region named); quad lineage (InputMismatch, RegionRepeated, QuadOriginMismatch; region named); source provenance (InputMismatch, MissingSourceFace, AmbiguousSourceSheet, UnclosedSourceAuthority, UncertifiedVertexIdentity; no region); face cycle hash (InputMismatch, UncertifiedCornerIdentity; no region).

### Assembly, identity and lineage

- Mesh-stage order: `assembled_quad_mesh` (vertex ids, positions, quads), `certify_region_quad_separation`, `assembled_mesh_quad_lineage`, `assembled_mesh_source_provenance`, `assembled_mesh_face_cycle_hashes`. Each step consumes the previous product. No step writes partially on refusal.
- Quad lineage: output quad o binds to region-local quad q only when each corner c is a complex vertex whose origins include {region, local quad corner c}. Records use operation `CertifiedRegionAssembly`, sourcePatch 0, and both cycle hashes 0 until the hash stage. The mesh's source patch becomes 0 and its backend `CertifiedRegionAssembly` (`src/geometry/AssembledQuadMeshGeometry.cpp:671`, :679).
- Source provenance: per vertex, writes a source point and a source-triangle lineage record from the exact source point, then runs `pure_quad_detail::validate_materialized_completion_domain_ownership` with no hard-feature edges (`src/geometry/AssembledQuadMeshGeometry.cpp:574`). A refusal publishes nothing.
- Stitch identity (`chain_vertex_stitch_identity`, `AssembledQuadMeshGeometry.cpp:424-440`): the canonical origin is the minimum (region index, local vertex) over `origins`. Kind is `ArrangementBoundaryNode` with more than one origin, otherwise `GeneratedPatchInterior`. Values are {region index, local vertex}, with the lineage's topology regions and isolation sheets. Origin order, output row and source patch do not enter it. An empty origin list or out-of-range integer yields an invalid identity. Authoritative identity: `pure_quad_detail::canonical_authoritative_identity`, with no hard-feature edges.
- Face cycle hashes: both hashes of each quad are `pure_quad_detail::canonical_stitch_cycle_hash` of its corners' stitch identity, respectively authoritative identity, in emitted order. Stored values are not read. A corner with an invalid identity is refused, never hashed. Encoding: the smallest of four forward rotations, then a 64-bit FNV fold from offset 1469598103934665603. 0 means unset.
- `validate_completed_output_lineage` (`PureQuadCompletion.h`) is the completeness check: vertex lineage, then quad lineage, four distinct corners per quad, and nonzero hashes equal to the recomputed values. Its only caller is the pipeline completion path (`src/pipeline/RemeshPipeline.cpp:15000`). The chain does not run it. Passing the chain's gates therefore does not establish complete lineage downstream.

### Current input domain

CornerSides (`src/geometry/RegionCornerSides.cpp:111-148`) declines:
- Any non-Trace arc at a walk node, as UnsupportedArcKind. Arc kinds are `Mandatory = 0`, `Trace = 1`, `Cut = 2` (`GlobalTopologyPlan.h:30-34`), so a region touching a Mandatory or Cut arc is refused here (test `tests/GlobalConformityBaselineTests.cpp:2388`, BoundaryRailSquareIsDeclinedAtCornerSides).
- A node without ports in the valence table, unless it is a rotation of exactly three counterclockwise entries with distinct in and out traces: UnsupportedContactNode (domain decline). A missing port is PortNotFound (Rejected).
- A turning other than four quarter turns, only when `interiorSingularityFree` is set: TurningNotFourQuarterTurns (domain decline). A network or plan mismatch is Rejected.

Later stages decline only the names in the classification. The chain always embeds discs (`embedded = true` to the aggregate admission), so the non-embedding path is not exercised.

### Refusal classification

`classify_region_quad_chain_failure` (pure) returns `RegionQuadChainOutcome { kind; stage; reason; region; admission }`, with kinds `NotApplicable` and `Rejected`. NotApplicable applies only to the reasons listed per stage in the table (CornerSides 3, Triangulation 1, Discs 4). Admission refusals and all other or unlisted reasons are Rejected. Tests: `tests/SurfaceCellTracingDisplayTests.cpp:6522` and `:6657`.

## Testing architecture

**Targets** (`cmake/DirectionalTests.cmake`, under `DIRECTIONAL_BUILD_TESTS`; GoogleTest prefix and CTest labels in parentheses):

- `directional_compiled_api_tests` (`api`): public API and display contracts.
- `directional_surface_cell_producer_tests` (`surface-cell;producer`, `Producer.`): the default producer target. Includes `SurfaceCellTransitionQuotientTests`, `SurfaceCellDesignAcceptanceTests`, `FieldAlignedCurveNetworkTests`, `GlobalConformityBaselineTests`, `SourceGridRecoveryAuthorityTests`, the other mandatory sources in `cmake/DirectionalTests.cmake`, and the benchmark sources.
- `directional_surface_cell_oracle_tests` (`contract-required;oracle-mutation`, `Oracle.`; `tests/support/SurfaceCellProductOracle.cpp`), `directional_surface_cell_authority_kernel_tests` (`AuthorityKernel.`), `directional_surface_cell_completion_tests` (`Completion.`) and `directional_surface_cell_validation_tests` (`Validation.`).
- Off by default: guidance tests (`DIRECTIONAL_BUILD_OPTIONAL_GUIDANCE_TESTS`), legacy integration tests (`DIRECTIONAL_BUILD_LEGACY_INTEGRATION_TESTS`) and historical tests (`DIRECTIONAL_BUILD_HISTORICAL_TESTS`). Historical tests migrate one at a time; enabling them wholesale is not product proof.

About 1,700 `TEST(` definitions exist in `tests/`.

**Packaging guard.** `directional_require_default_packaged_test_contract` fails configure unless a mandatory test identity is defined exactly once, in its packaged source, in the default producer target. `directional_require_absent_test_contract` fails if a retired identity remains.

**Fixtures (semantic names).** `hard_rail_fixture`, `square_fixture` and `overlap_fixture` (`tests/SurfaceCellTransitionQuotientTests.cpp`); the hard-rail fixture is a 3x3 grid with hard edges {1,4} and {4,7}, terminals {1,7} and junction vertex 4, and is the only fixture class exercising junction clauses. `make_periodic_holonomy_route_fixture` is a periodic cylinder route. The torus fixture is the only real multi-sheet fixture with complete chain inputs. The representative matrix (one class each, all triangle-only) is `plane`, `multi_face_seam`, `close_sheets`, `cylinder`, `torus`, `thin_bent_tube`, `sphere_prescribed`, `mechanical_feature`, `bunny_random` and `vase`.

**Oracle principles.**
- **Non-vacuity.** A negative reaches its intended guard on a valid producer-built baseline and fails for its own typed reason; one rejected by an earlier guard is a reachability result, not coverage. Premises (nonempty sets, traversed stages, nonzero terms, preconditions around a tamper) are asserted in the test body; a failed premise fails the test and never skips.
- **Real tampers.** A tamper changes the semantic record, asserted first, then the exact code and site. Tampers come from real pipeline output, never hand-built records. A no-op tamper proves nothing.
- **Load-bearing guards.** Each guard has a retained attempt, a forgery it must reject. Removing one rule in a mutant must fail the test that names that rule.
- **Independence.** Expected values come from authority (source topology, stage products plus fixed rules), never from the mutated record, the producer formula or adapter helpers. Hash witnesses use test-local references.
- **Distinct controls.** Two fixtures on the same mesh and feature are not independent controls. Each negative family has an unmodified positive control that passes first.
- **Exact expectations.** Metrics are hand-computed in exact arithmetic. Corruption tests compare the full name-to-rejection map exactly. A typed-error assertion is a valid mutant only if it asserts the violated invariant.
- **Receipts are not assertions.** Measurements without an acceptance rule are printed receipts, not pass conditions.
- **Never weaken.** An expectation is never rewritten to obtain green. A mismatch is first checked against independent authority. A known-red test stays discovered and red; it is never disabled or counted green. An invalid fixture is a fixture defect to fix, not a case to exempt. An unterminated test start fails the harness.
- **Assertion scope.** Exact counts, hashes, raw IDs and row order are diagnostic unless they are the documented contract.
- **Public calls only.** Tests call public product functions and never copy a private predicate.

## Engineering lessons

- Two copies of a floating-point rule disagree at near-ties. One owner must decide. A tolerance-decided predicate plus FMA contraction caused a platform split; compute the exact answer and record the tie rule.
- Unit-step work budgets do not measure big-number arithmetic. Charge each operation by limb size before it runs.
- Resource demand must derive from the members the producer stores; a count from another representation undercounts silently.
- A validator that returns at its first failure hides the rest. Count every failure and bin by shape before naming an owner.
- A sign test on one vertex weight proxies direction only when the third vertex projects inside the edge. Use the exact along-edge rate.
- Match authority granularity to the question: rail-, edge- and endpoint-level authorities cannot answer one another's questions. An equal support is not an equal point.
- A per-element rescan of a mesh-sized collection is memory-bound; index by filter key. List every consumer before replacing a grouping relation or coupling a field to a second authority.
- One integer can denote two index domains. Name the domain of every identifier and compare only within one namespace.
- A face gauge relabel changes branch labels, not geometry. Compare gauge-corrected branches; a gauge-invariant relation cannot authenticate absolute gauge.
- Digests that hash `sizeof`-measured structs change when a field is added; keep new types out of hashed structs. Exact width compounds with trace length, so the representation belongs in the producer that every consumer replays.
- A timed-out run is never evidence of correctness. An exact-rational closure on rounded doubles can never hold; verify predicate satisfiability, not only faithfulness.
- Reject-only validation never accepts, merges or recovers a representative, and geometric proximity is never recovery or route authority. A duplicated predicate in a diagnostic drifts from its owner. A tie-break must be total.

## Certificates, outcomes and refusal enums

Inventory for the [domain model](DESIGN.md#canonical-domain-model).

- Occurrence and quotient certificates (`include/directional/pipeline/RemeshPipeline.h`): `OccurrenceComplexCertificate` (:909), `QuotientRelationCertificate` (:1056), `QuotientSelectedPathCertificate` (:1107), `QuotientCertificate` (:1214), `MaterializationCertificate` (:1226), `SourceSupportCertificate` (:1377) and `GeometryEmbeddingCertificate` (:1404).
- Conformity and topology: `GlobalConformityCertificate` and `ConformityRowCertificate` (`geometry/GlobalConformityPlan.h:109`, `:101`), `GlobalConformityBaselineCertificate` (`geometry/GlobalConformityBaseline.h:159`), `GlobalTopologyRegionDiscCertificate` (`geometry/GlobalTopologyPlan.h:91`), `SurfaceCutGraphFaceCertificate` and `SurfaceCutGraphCellularityCertificate` (`geometry/SurfaceCutGraph.h:57`, `:270`), and `FieldQuadrangulabilityCertificate` (`authority/FieldTransportAtlas.h:401`).
- Seams and hard rails: `SurfaceIsolationSeamTransportCertificate` (`geometry/SurfaceCellTracing.h:1679`), `SurfaceHardRailRouteEndpointCertificate` (:1845), `SurfaceHardRailRouteJunctionCertificate` (:1869) and `SurfaceHardRailRouteCertificate` (:1875). A seam-transport certificate's construction rejects a forward and reverse transport pair whose composition is not the identity.
- Completion and conditioning: `SelectedRelationPathCertificate` (`geometry/PureQuadCompletion.h:246`) and `ConditioningCertificate` (`pipeline/InputConditioner.h:97`).
- `RemeshFailureKind {None, SurfaceCellRejected, MesherRejected, ComponentRejected, Exception}` (`RemeshPipeline.h:630`). `RemeshProductKind {Meshed, IntegrationOnly, InputMeshFallback}` (:618).
- `SurfaceCellFailureCode` (`RemeshPipeline.h:99`) includes `NotProductionReady`, `FlowRepMandatoryRailLoss` and `InjectedStageFailure`. A case either produces output or refuses with one of these codes.
- `PureQuadCompletionBackend` (`geometry/PureQuadCompletion.h:107`): `ClosedForm=0`, `TransitionTemplate`, `Pattern`, `BoundedCombinatorial`, `PoleTemplate`, `SourceGridRecovery=5` and `CertifiedRegionAssembly=6`. Value 6 is produced only by the chain assembly (`src/geometry/AssembledQuadMeshGeometry.cpp:680`) and reuses no existing value.
- Refusal enums are closed and typed per product: `VerificationFailureCode` (`RemeshPipeline.h:1523`), `SurfaceOccurrenceComplexErrorCode` (:922), `SurfaceQuotientProductErrorCode` (:1236), `SeamReciprocityFailureReason` (`geometry/SeamReciprocityCertificate.h:27`), `GeometryEmbeddingFailureCode` (`RemeshPipeline.h:1420`), `QuotientRelationDisposition` (`RemeshPipeline.h:1074`, `Joining`, `CycleClosing`) and `ConformityInfeasibilityReason` (`geometry/GlobalConformityPlan.h:123`).

## Current implementation state and known gaps

Checked against the working tree by grep. Runtime results were not re-run for this document. Items marked **(unverified)** come from earlier runs and are not confirmed against the current tree.

### Capability state

| Capability | State | Evidence |
|---|---|---|
| Exact boundary-edge field branch (rational cos² test) | implemented | `src/geometry/SurfaceCellTracing.cpp:17791` |
| Field corner derivation for boundary vertices | implemented | `src/geometry/SurfaceCellTracing.cpp:23735`; `include/directional/geometry/SurfaceCellTracing.h:3347` |
| Co-trace deletion (default on) | implemented | `src/geometry/SurfaceCellTracing.cpp:5510` |
| Edge-port departure and vertex outflow follow | implemented; runtime unverified | `SurfaceCellTracing.cpp:2171`, `:1916` |
| Square map, Floater weights in exact GMP arithmetic | implemented | `src/geometry/RegionSquareMap.cpp:351` |
| Four-sided disc: pentagon-triangle family, exact hub intersection | implemented | `src/geometry/FourSidedDiscQuadrangulation.cpp:299-311`; `src/geometry/PentagonTriangleSpokes.h` |
| Corner-side and disc domain refusals as typed reasons | implemented | `src/geometry/RegionCornerSides.cpp:22-28`; `src/geometry/RegionQuadMeshChain.cpp:85-93` |
| Region support location and lift certificate | implemented | `src/geometry/RegionQuadSupport.cpp:273`; called at `RegionQuadMeshChain.cpp:194-201` |
| Chained rim schedules | partial: opt-in, default off | `include/directional/pipeline/RemeshPipeline.h:172`; `src/pipeline/RemeshPipeline.cpp:13570` |
| Stitch and authoritative identity, cycle hashing | implemented | `src/geometry/PureQuadCompletion.cpp:181` |
| Completed-output lineage validation | implemented | `src/geometry/PureQuadCompletion.cpp:4445` |
| Final-surface validator (convexity, Jacobian, inversion) | implemented | `src/pipeline/RemeshPipeline.cpp:15499` |
| Completed-mesh quality thresholds | implemented in code; uncalibrated | `src/geometry/SurfaceMeshOptimizer.cpp:2933` |

Production acceptance is not met. Last observed, Plane, MultiFaceSeam and CloseSheets passed as controls; Cylinder, BunnyRandom and Vase were not accepted (not re-run for this document).

### Known gaps by area

**Documentation alignment**
- Earlier design text named Tutte embedding for quad disc interiors. The tree uses Floater mean-value weights; no Tutte solver exists.
- The design names Pipeline B as the default. The code's default backend is still `LegacyInteger` (see [entry points](#entry-points-and-backend-selection)).
- The Bi-MDF refinement remains on the framed path. Which path production uses for each case needs confirmation.

**Disposition and degradation**
- No verifier-assigned tiers exist; strict gates are binary. `DispositionTier`, `DegradationCertificate` and `OutputDisposition` are absent from `include/` and `src/`. The degraded producer is not implemented, so D2 is unreachable.
- `ReturnInputMesh` (`src/pipeline/RemeshPipeline.cpp:12939-12960`) returns the input triangle mesh as produced output (origin `InputMeshFallback`). It is outside the all-quad contract and not a certified tier; it needs a defined disposition or removal.
- A4 not-applicable routes to a legacy whole-surface fallback. This conflicts with the design text and is unresolved.
- Completion rejections often carry no detail code: three of five sites report none. Factory `InvalidSourceAuthority` collapses distinct causes. Many sites emit `InvalidFrontBoundaryAuthority` through a helper whose cell and side arguments default to -1 (`src/geometry/SurfaceCellTracing.cpp:13468`), so most such failures lack a location.
- Completed-mesh validation uses one aggregate code; per-measure values appear only in census output.
- Vase fails completion with `AggregateCompletionValidationFailure`. Its candidate quads are not accepted output, and the failure is separate from disc sizing. Last observed: a non-manifold stitched vertex, negative Jacobians, nonconvex quads, zero accepted output (unverified).

**Product wiring and completion**
- With chained rim schedules (`SurfaceCellOptions::chainRimSchedules`, `RemeshPipeline.h:172`) on, the uniform producer declines every chained region (`src/geometry/SurfaceCellTracing.cpp:15184-15193`).
- Interior size grading is unbuilt, so chained schedules stay off. Grading on chained multi-face seams is open; its owner is the region producer.
- Per-disc dispatch is not implemented; the phase-front cascade iterates source-topology regions (`src/geometry/SurfaceCellTracing.cpp:20860-20905`).
- Component dispatch is default-off, and the default route still owns rail inputs. Parallel component mode is opt-in (`src/pipeline/RemeshPipeline.cpp:18010-18016`); the aggregate identity-cache path runs only in that mode.
- Chain products consumed by the pipeline (patch list, prepared complex, descriptors, singular vertices) are not confirmed as produced (unverified).
- Quad-assembly admission (`src/geometry/QuadAssemblyResourceAdmission.cpp`) is not wired; its aggregate budget and admission figures are unmeasured.
- Rail-topology refusals report stage `feature`, although a `rails` product is recorded at `RemeshPipeline.cpp:13146`.
- Source-grid activation is unverified; nine files reference source-grid symbols.
- The cross-sheet site is dropped in the adapter (last observed at `RemeshPipeline.cpp:7462`, now in a different function; unverified).

**Region quad-mesh chain**
- The chain has no production caller; its output is test-only until a production consumer is wired.
- Completion lineage validation is not applied to chain output. Chain lineage completeness requires vertex and quad lineage plus both cycle hashes. Whether downstream consumers require quad lineage is undecided.
- Schedules, corner sides, seam storage and mesh conversion have no admission demand term.
- Support location costs O(Q × T); size-aware support and certificate charges are not built.
- The ambiguous-source-sheet guard in support has not been reached by real input.
- Hard-feature and cut regions have no chain path; they are declined at CornerSides, so the chain's hard-feature scope is empty.
- Chain-local reason strings (`input-mismatch`, `count-overflow`, `mesh-unavailable`) are literals outside the enum name tables.
- Closed rims with no stop are not cut by corners and stay per-arc (unverified).

**Topology, rails and field transport**
- Accepted cut carriers are not proved to be hard edges, and the make path does not receive the cut set.
- Unmarked periodic-cut carriers are not promoted to chart barriers. The chart-barrier set comes from the single typed hard-feature set; no builder with the name the design uses was found, so its derivation is unverified.
- A front occupying one carrier edge and ending at a junction vertex has no certificate; its endpoint faces can come from two different hard edges.
- A boundary hard edge with one incident face publishes no transition record. The distinction from carrier mismatch is not enforced at every consumer.
- Torus hard-rail pairing: independently produced sides cannot be paired by point-support keys across different local discretizations.
- Torus slit sweep: 181 of 216 single-edge barriers yield genus 1; the other 35 fail closed because a generator crosses the slit.
- Vase: the cross field is not aligned with its rim; support traces leave the rim at 0.1 to 88 degrees.
- BunnyRandom source vertex 49 has index -1 with four port classes where five are expected. Whether the field or the port rule owns this is unresolved.
- Rail-grazing lenses (traces meeting a rail at 0.2 to 27 degrees) and seam-collinear arcs: field alignment across network arcs between regions is unestablished.
- Singular-vertex interiority (`validate_region_interior_singularities`) is partial.
- Co-traced reverse pairs need a producer rule that picks one port owner per pair.
- Consumers cannot read the A4 fan potentials; none is published.
- Rail chaining is partial: only source-boundary rails chain across vertices; feature rails stay per arc.
- Periodic transport composition to the declared holonomy is partial.
- Motorcycle termination is conditional on the field; the minimal-component case is a disposition, not a proof.
- A separatrix lying exactly on a radial edge: the owner decision is open; current handling is unverified.
- Owner election for vertex transit: whether it checks outflow is unverified (a follow rule exists at `SurfaceCellTracing.cpp:1916`).
- Ordinary grazing contact ignores the slide part of grazing segments (unverified).

**Identity, occurrence and quotient**
- Chain-level parity and multiplicity are not computed from logical sides. Raw child occurrences must collapse to logical sides (maximal cyclic, orientation-consistent runs in a region boundary).
- Face-authority keys hold the raw child arc, not the chain span; a span-alias lookup fails.
- Rail `sourceEdges` are still raw feature-map integers and must become typed `SourceEdgeTopologyKey` values.
- No trace-seam relation kind exists in the plan layer. A trace seam (two discs of one source region) must not be relabelled as a hard rail.
- Relations owned by an omitted region are not yet removed and recorded as the rule requires.
- Full chart-component membership identity is not separate from chart binding.
- A representative face need not lie in the occurrence's wedge. Fan completeness needs checked side anchors, winding-directed adjacency and a seam inventory; face uniqueness alone is insufficient.
- Stitch and authoritative identities stay unset in the writer until patch-local authority exists; the ownership closure fills charts, regions and sheets.
- No produced seam relation has yet passed both occurrence-side checks and the turning-angle comparison.
- Stitch keys must be injective on original scoped nodes; merging by numeric id, position or occurrence-set equality is not yet ruled out on every path.
- Seam certificates do not yet prove occurrence completeness for malformed schedules.
- Region-pair separation is not owned by the mesh stage on the emitted mesh; the check is open.
- A passing lineage gate proves that stored hashes match stored identities, not that the identities are correct.
- Direct-production exit evidence (permutation invariance, distinctness of coincident unrelated classes, exactly-once consumption of each relation) is not yet established.
- Face-row permutation reindexes a built complex without rebuilding the arrangement.

**Exact arithmetic and tracing numerics**
- Trace-time tolerances use binary64 (`1.0e-9`, `1.0e-10`; `SurfaceCellTracing.cpp:12349`, `:12912-12924`). Agreement with exact consumers is unverified.
- Tolerance constants remain in tracing code (`src/geometry/SurfaceCellTracing.cpp:12912-12924`, `:14230-14233`, 1e-10). Which contract is authoritative is unresolved.
- Point-to-support resolution uses a barycentric tolerance of 1e-8 (`include/directional/geometry/SurfacePointSupport.h:101,104`). This conflicts with the no-tolerance rule for topological decisions. Unresolved.
- `append_point` merges UV-close points within `1.0e-10`. On an exact-point mismatch it clears the exact tag and returns success instead of refusing (`src/geometry/SurfaceCellTracing.cpp:19895-19903`).
- `is_corner` takes `acos(|d0·d1|)`, folding the turning angle into [0°, 90°]. Sharp turns above 90° are measured as their supplement and can fall below the threshold (`include/directional/geometry/AdaptiveFeatureMap.h:804`).
- Exact continuation width grows by roughly 200 bits per face on measured inputs. No general bound is proven; the 4096-bit cap is the only bound present.
- Floater denominator growth is unmeasured (expected 45 to 75 bits).
- Production convexity uses doubles against one local source normal; the certificate uses exact turning signs against summed face normals. Their agreement is unmeasured.
- Edge parameters agree to one ULP but not bit-identically in 324 measured instances; exact-equality consumers refuse them (unverified).

**Verification and diagnostics**
- Chart-authority tallies use process-global relaxed atomics in the validator hot path; their cost and concurrency effect are unmeasured.
- The coverage index is same-face only. Distance across a shared edge is infinite, so support selection is inert.
- Interior-endpoint branch negatives are untested: differing parameters, interior-endpoint contacts, carrier mismatch, and both endpoints interior.
- Optimizer normal and field references read the representative face of corner 0 (unverified).

**Determinism and platform**
- The project build sets no floating-point contraction flag; FMA follows compiler defaults.
- Vase Linux and macOS embedding hashes differ with equal counts; the cause is undetermined (last observed).
- Relief classification depends on rounding (FMA in a weighted sum) (last observed).
- One legacy integer-mesher case (`segment_arrangement`, `src/meshing/GenerateMesh.cpp:330`) fails on macOS only; the cause is unresolved (unverified).
- Structural digests quantize values with `llround` at 1e10 (`src/geometry/SurfaceComplexSimplification.cpp:103-120`). They are same-artifact diagnostics; identity is not derived from them.

**Build and toolchain**
- GMP is not fail-closed in CMake on the MSVC path: a missing GMP prints a warning and sets `DIRECTIONAL_ENABLE_GMP=OFF` (`CMakeLists.txt:398-407`). An explicit `-DDIRECTIONAL_ENABLE_GMP=OFF` or `--disable-gmp` is accepted silently, which the compile policy forbids. On non-MSVC platforms, `find_package(GMP REQUIRED)` (`cmake/DirectionalDependenciesGMP.cmake:2-5`) fails closed.
- The Homebrew auto-install branch (`cmake/DirectionalDependenciesGMP.cmake:178-186`) is unreachable on Apple, because the REQUIRED find fails first.
- No CI workflow exists (no `.github/`). The compile policy's GitHub Actions requirements, the `exactArithmeticBackend=GMP` record and the link-command check cannot be verified here.

**Testing**
- No fuzz targets, sanitizer configuration or CI workflow directory exist; the fuzz and sanitizer layers are unimplemented.
- CTest labels (`api`, `surface-cell`, `producer`, `contract-required`, `oracle-mutation` and others) do not match the role labels the testing policy names (`intent-smoke`, `metamorphic`, `fuzz-replay`, `corpus-nightly`, `quality-benchmark`).
- No test observes an open hard-rail route certificate built from real geometry. No fixture has rims of different length; a smooth-rim disc is not covered through the full pipeline.
- No mixed-component later-binding witness exists; a first-binding-only checker is not discriminated.
- Wall-clock bounds in gated tests must be replaced by deterministic counters or calibrated on the Linux ratio.
- 
**Quality and performance**
- Quality metrics are not gating. No approved thresholds or independent quality oracle exist for alignment, approximation or element quality. The completed-mesh thresholds in code (`src/geometry/SurfaceMeshOptimizer.cpp:2933`) are uncalibrated and owner-governed. The immutable-rail size tolerance is 4x (`include/directional/geometry/SurfaceMeshOptimizer.h:564`).
- The sphere chain fixture (5976 vertices, 5974 faces) exists as a census test (`tests/SurfaceCellTracingDisplayTests.cpp:3941-3951`). Its last observed result failed ten calibrated quality conjuncts (unverified). The contract summary says the sphere chain has never been measured against the thresholds; these two statements are not reconciled.
- Two-sided needle and lens cells in Vase have unresolved owners (unverified).
- Pairwise face intersection is O(Q²) with no culling and must run in full once Vase completes. The per-edge vertex extent is a full scan (`src/geometry/SurfaceArrangement.cpp:468`, :642 call `source_vertex_extent`; cost unverified).
- Region location runs O(Q·T) box tests (unverified). The authority loop is O(V·Q); whether to change it is undecided (unverified).
- Owner checks each build a chart transition graph (192 face rows and 288 edges for the sphere); sharing needs owner equivalence first. Per-patch BVH, certificate matching and aggregation remain O(F) per call.
- Admission is per region with no aggregate cap (16 × 2^30 over eight regions).
