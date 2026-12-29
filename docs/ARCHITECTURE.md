# Directional surface-cell remeshing architecture

[DESIGN.md](DESIGN.md) defines the exact remeshing contract. The [target pipeline](#target-pipeline) below is a proposed replacement for the parts of the current path that depend on floating-point decisions, integration or numerical factorization. The [current implementation](#overview) still defaults to `LegacyInteger`. Its experimental `SurfaceCells` option does **not** provide an end-to-end exact mode.

Paths are relative to the repository root. `path:N` denotes a source location. Bare line references in the production stage table refer to `src/pipeline/RemeshPipeline.cpp`.

## Contents

- [Target pipeline](#target-pipeline)
- [Current overview](#overview)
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

## Target pipeline

All public entry points resolve one request **before** mesh construction, field generation or backend dispatch. Carry the source representation, field mode (generated, primary ray, raw frame or prescribed connection), rail and sizing policies, arithmetic requirements, quality profile, permitted dispositions and work budget together. Resolve conflicting flags once. A strict request cannot enter `integration/`, the legacy mesher, a numerical factorization, source-grid recovery or an input-return branch. Unsupported exact execution returns a typed failure before attempting an approximate route.

```text
C++ / CLI / GUI / Python
       |
       v
admit source topology, exact geometry, mandatory rails and metric
       |
       +--> import prescribed field OR generate exact cross candidates
       |                      |
       v                      v
validate connection, winding, boundary sectors and ports
       |
trace and overlay on source --> cut disks and twin incidences
       |
declare admissible fill families --> solve shared counts and freeze paths
       |
build disk interiors --> certify charts --> lift complete face overlays
       |
assemble occurrence quotient and feature paths across all disks
       |
verify actual geometry, topology, field and size against source + plan
       |
publish exact mesh and report OR a typed failure
       |
optional checked format conversion
```

### Ownership and stage boundaries

These are logical contracts, not additional C++ symbols already available. The existing modules in the third column are starting points. A producer owns its output once. Rejected stages cannot leave a consumable partial result.

| Stage | Immutable product and required check | Existing implementation to adapt |
|---|---|---|
| A0 Source and constraints | Stable oriented simplices, links, components, boundaries, exact coordinates, fan and sheet scopes, protected edge chains, pinned corners and positive size samples. Reject incompatible data before any field solve | `InputConditioner`, `TriMesh`, `AdaptiveFeatureMap`, `SourceTopologyRegions` |
| A1 Field | Nonzero tangent rays, inverse matchings, integer lifts, generator cycles, sector and port inventory. Validate prescribed data or use the [factorization-free proposal](DESIGN.md#an-exact-cross-without-normalized-vectors) | `CrossField`, `FieldTransportAtlas` |
| A2a Tracing | Ordered exact segments, contact events, overlap owners and port consumption. Bound repeated trajectories without inventing endpoints | `SurfaceCellTracing`, `ExactSourcePath` |
| A2a′ Cuts | Conforming per-face arrangement, paired cuts and restoration map. Certify disks using cut occurrences | `SurfaceCutGraph`, `SurfaceArrangement` |
| A2b Layout | Oriented boundary walks, side multiplicities, admissible templates, sector counts, rail stops and count constraints. Include cuts and mandatory arcs | `GlobalTopologyPlan`, `RegionCornerSides` |
| A3 Conformity | One checked schedule per physical span, reverse maps per occurrence, positive counts, parity, producer-specific equations and exact breakpoints | `GlobalConformityBaseline`, `GlobalConformityPlan`, `RegionBoundarySchedule` |
| A4 Local construction | One candidate per **cut disk** with axis labels, exact chart coordinates, triangulation and correspondence. Consume the complete schedule | Phase-front producers or `RegionQuadMeshChain` behind the same contract |
| A5 Assembly | Corner occurrences, cut and trace twins, rail and periodic relations, selected paths and quotient classes. Reconcile the complete relation inventory | `SurfaceOccurrenceComplexProducer`, `SurfaceQuotientProducer`, `CertifiedQuadComplexAssembly` |
| A6 Geometry | Exact lifted source points, paths, per-face overlays, export diagonals, oriented cycles, all origins and lineage. Check each bank and each component | `RegionQuadSupport`, `SourceAttachedGeometryProducer`, `AssembledQuadMeshGeometry` |
| A7 Verification | Independent reconstruction of coverage, topology, features, embedding, branch consistency and metrics on the assembled candidate | `SurfaceProductVerifier`, `SourceAuthoritativeMeshValidator`, `SurfaceMeshOptimizer` validation code |
| A8 Optional improvement | New immutable candidate with unchanged hard plan. Rebuild affected geometry and run A7 again. Keep the original only if independently valid | Replace floating placement on the strict route |
| A9 Publication | Bind the report to the exact chosen payload and policy. Publish only a permitted [disposition](DESIGN.md#product-contract-and-disposition). Validate loss during serialization separately | `RemeshResult`, diagnostics and application adapters |

In a ring (a component with exactly two boundary loops and Euler characteristic 0), the A2a′ cut is the shortest source-edge path between the two loops (by source length, then edge count, then lowest edge key); components with three or more loops keep the dual-spanning-tree proposal.

**Two dependencies change the order of work.** First, A2b needs sector and template feasibility *before* A3. Separate this from the current post-schedule `CornerSides` step that also reads counts. A tensor region contributes opposite-side equations, while a general fill may require only parity and bounds. Second, A4 must return geometry sufficient for an overlay, including all path fragments. A6 reconciles these witnesses across the quotient. A corner-to-triangle lookup alone cannot establish coverage.

### Dispatch, evidence and isolation

- Preflight the fill domain before freezing counts. Treat `NotApplicable` as a domain decision. Once committed, an odd disk perimeter or missing interval is a plan violation. A failed producer cannot silently select another algorithm. Explicit D2/D3 handling belongs outside strict dispatch and must retain the unchanged source and original plan alongside any omission ledger.
- Replace the competing completion paths with a single assembly interface. Each disk supplies oriented local quad cycles, exact point and path witnesses, labels, an overlay and a bijection from boundary edge uses to `(span, bank, interval, direction)`. Obtain expected uses from A2b/A3, compare sets with multiplicity and consume each relation once. Artificial twins sew even when both banks belong to the same disk. Physical boundaries stay one-sided. Interior features remain protected after sewing.
- Keep a source component, a field chart, an isolation sheet, a cut disk and a quotient vertex in distinct identity domains. Parallel workers receive deterministic reservations from one request ledger and return indexed results. Aggregate before global intersection checks, including between disconnected components. A component error never triggers a hidden whole-mesh retry.
- Keep exact data in the core through A9. Cache typed, validated source views once. Display matrices, chart previews, timing, hashes and progress are one-way projections. A clean report authorizes only its matching payload, including the field policy, feature map and selected diagonals. Reordering storage must preserve the complete identity mapping.
- Return a stable failure category, stage, entity keys, predicate, witness and resource counters through every binding. Separate invalid input, infeasible constraints with a proof, unsupported construction, indeterminate predicate, work exhaustion and rejected output. A timeout or generic `NotProductionReady` cannot establish mathematical impossibility.
- Make the exact dependency boundary testable. Compile a strict core with GMP and without linkage to integer integration or solver adapters. Check template-instantiated Eigen solver calls as well as external library symbols. Exercise mesh-only, raw-field and prescribed-field requests with forbidden-call traps. Disabling PARDISO alone leaves Eigen factorizations available. The current traps are `FloatingSolveCountScope` and the strict-route source-token allowlist test.
- Expose the same selector, field policy, feature keys, recovery flags and dispositions through C++, native CLI, GUI and Python. Return requested and executed routes, arithmetic backend and per-stage evidence. A diagnostics view may display rejected intermediates but cannot export them as certified meshes. Switch defaults only after direct and binding-level acceptance.

## Overview

The following is the **current** control flow. Some overloads construct a mesh or field before conditioning. The diagram separates the two sources of completed geometry.

```text
mesh-only -> extract_cross_field (floating power-system solve)
field input -> raw directions / CrossFieldResult
                          |
                effective backend
          +---------------+------------------+
          |                                  |
    LegacyInteger (default)         SurfaceCells (opt-in)
    integration + mesher            condition + source + field
                                             |
                                   rails, metric, labels, atlas
                                             |
                                   network, cuts, global plans
                                             |
                                   tracing / phase-front cascade
                                      |                 |
                                 produced          no front allowed
                                      |                 |
                            verified projection         |
                                      +--------+--------+
                                               |
                             strands, embedding, arrangement,
                                    simplification
                                               |
                            completion selects projected mesh
                              OR completes the cell complex
                                               |
                            lineage, validation, optimization,
                              validation or rollback, result
```

Inside the region quad chain domain (`inside_region_quad_chain_domain`: a closed layout forming one connected component, every region with four corner sides, and a positive side balance) the chain is the producer. The phase-front cascade, strands, embedding, arrangement and simplification stages do not run for that layout. Its completion goes to lineage, validation, optimization and output, and a refusal ends the run with the chain's typed reason. The diagnostics field `surfaceCellStagesNotRun` lists the stages that were skipped. Outside the domain the cascade and ordinary completion run as described above, and a `NotProductionReady` refusal still stops a sharp-edged layout that no producer handles.

## Entry points and backend selection

- `remesh_from_mesh` (`src/pipeline/RemeshPipeline.cpp:20411`), `remesh_from_cross_field*` (:20270-20390) and `remesh_from_raw_cross_field` (:20195) select a backend from `RemeshOptions::backend` (`include/directional/pipeline/RemeshPipeline.h:260`).
- The default `RemeshBackend::LegacyInteger` constructs the tangent bundle, matches the field, sets up and solves integration, then meshes and finalizes output (`remesh_from_raw_cross_field_impl_with_stage_products`, `src/pipeline/RemeshPipeline.cpp:15766-15998`). A mesher refusal gives `RemeshFailureKind::MesherRejected`, stage `mesher` (:15998).
- The surface-cell backend runs only when `backend == SurfaceCells` or `surfaceCells.enabled` is set. `SurfaceCellOptions::enabled` defaults to false (`RemeshPipeline.h:143`), and the header marks the backend experimental (`RemeshPipeline.h:259`).
- The raw-field and structured-field surface-cell adapters run input conditioning (`condition_surface_cell_input`, `ConditioningPolicy::production_identity()`, `RemeshPipeline.cpp:20207–20233,20285–20318`). A rejection returns `SurfaceCellRejected` with `InputConditioningRejected` and stage `input-conditioning/<code>`.
- Component mode (`parallelizeComponents`, default false, `RemeshPipeline.h:251`) dispatches to the component aggregation path (:19947, :19910). The raw-field adapter can fall back to whole-mesh execution on an exception (:20237–20251). The structured-field adapter dispatches directly to the requested component or whole-mesh implementation.
- A produced `RemeshResult` can carry `RemeshProductKind::Meshed` or `InputMeshFallback` (`RemeshPipeline.h:618`). The default `SurfaceCellFallbackPolicy` is `Fail` (`RemeshPipeline.h:181`). A refusal returns `RemeshFailureKind::SurfaceCellRejected` with code and stage (:12965). `ReturnInputMesh` returns the input mesh with origin `InputMeshFallback` (`src/pipeline/RemeshPipeline.cpp:12939-12960`).

### Application routes today

| Caller | Behavior to account for |
|---|---|
| C++ `remesh_from_mesh` | Calls `TriMesh::set_mesh` and `fields::extract_cross_field` before `remesh_from_cross_field_result`, also for `SurfaceCells`. The preconditioner branch is excluded for surface cells |
| C++ direction overloads | `remesh_from_cross_field` constructs a raw frame, potentially normalizing or generating a complement. `remesh_from_raw_cross_field` consumes an F-by-12 matrix. `remesh_from_cross_field_result` also accepts existing matching and singularity records |
| Native CLI | `src/cli/RemeshCommand.cpp` parses `--remesh-backend SurfaceCells --surface-cell-fallback Fail`. This selects the experimental path. Mesh-only execution still includes field extraction |
| GUI | `src/gui/GuiRemesh.cpp` explicitly selects surface cells for diagnostics and requests intermediate snapshots. Diagnostic stage stops do not count as completed remeshes |
| Python | `python/src/bindings.cpp` exposes `RemeshOptions` and remesh calls but omits `backend` and `surfaceCells` from the bound options. `python/directional/cli.py` separately forwards to the native CLI |

## Surface-cell stage chain

These are production stage labels in execution order. Some stages select a path or reuse an earlier product. Bare `:N` references are lines of `src/pipeline/RemeshPipeline.cpp`.

| Stage label | Product | Owning module | Refusal (`SurfaceCellFailureCode`, stage) |
|---|---|---|---|
| input-conditioning | `ConditionedSourceProduct` | `pipeline/InputConditioner` | `InputConditioningRejected` (:20203) |
| source, cross-field | source identity and `CrossFieldResult` | `pipeline`, `fields` | `InvalidFieldDimensions` at `cross-field-validation` (:12979-12983, :13097) |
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
| completion | `PureQuadMesh` patches, lineage, ownership | `geometry/PureQuadCompletion`, `PatchDescriptor` | `NotProductionReady` (:14885, :15551). Output validation precedes optimization |
| optimization | `SurfaceOptimizationResult` | `geometry/SurfaceMeshOptimizer` | stage `optimization` (:15472-15719) |
| validation | `SurfaceFinalValidationReport` | `geometry/SurfaceMeshOptimizer` | stage `validation` (:15648, :15743) |

The production call at `:13599` builds the baseline, which solves parity by minimum T-join and canonical prefix refinement (`GlobalConformityBaseline.cpp`). Opposite-side equalities come from two rules. A periodic strip whose rims belong to no other region takes the smaller preferred count of each column pair (`repair_periodic_strips`). A strip whose rims other regions share is listed in `uncoveredSideStrips`: the pair rule does not repair it, and its counts stay the parity mapping's until the side balance below. Each connected group that still has an unequal opposite pair in a four-sided region is solved once by `GlobalConformityExactSolver` with the squared objective: least total deviation, then least sum of squared changes (even spacing), then lexicographically least counts in ascending arc order. A periodic strip's four sides are its rim and seam runs, so a shared-rim strip is balanced as a sum of spans like any four-sided region. A group above 300 spans is refused as `WorkLimit` before solving, and a group holding an isolated-rim periodic strip, or a strip with no sides, as `UnsupportedPeriodicStrip`. Refused, unsupported, infeasible and failed groups keep their counts (`WorkLimit`, `UnsupportedPeriodicStrip`, `UnsupportedChain`, `Infeasible`, `SolverFailure`), and the certificate lists each group outcome. The round and matching limits remain as backstops. It does not call the framed solver. `GlobalConformityBaselineSupport.cpp` floors each straight run’s metric at 64 fractional bits before aggregating. This is an exact integer computation for a discretized metric. It can differ from rounding the sum of real lengths. The floor is a declared sizing convention (class Bounded in DESIGN.md, "Exactness policy"). Record the metric version with each count.

**Feature corner rule.** `AdaptiveFeatureMap` (`is_corner`, `include/directional/geometry/AdaptiveFeatureMap.h`) marks a feature vertex with two curve edges as a corner iff its unsigned turn, in [0°, 180°], is at least `cornerAngleDegrees` (inclusive). The turn is never folded to its supplement. A 3D feature curve has no reference normal, so no signed turn is used. The test compares `-d0·d1` with `cos(T)`, with `cos(90°)` set to exactly zero. The dihedral sharpness tests use a strict `< cos T` instead, so an angle equal to the threshold is not sharp there. That disagreement is open under E02-T09.

## Phase-front cascade and authoritative product chain

Outside the region quad chain domain, `build_surface_cell_network` (`src/geometry/SurfaceCellTracing.cpp:21818`, called at `RemeshPipeline.cpp:13636`) offers each source-topology region, to the uniform planar producer (`build_uniform_phase_front_for_faces`, `SurfaceCellTracing.cpp:15136`), then the periodic annulus producer (:16296) and the curved bounded-disk producer (:17858). Only `NotApplicable` advances to the next producer (dispatch loop :20860-20905). `Rejected` stops the cascade with the typed phase-front reason. If every producer returns `NotApplicable` (`UnsupportedSourceSheetTopology`), a run with hard-feature edges fails `NotProductionReady` at `tracing` (:13838-13850). Without hard-feature edges the older whole-surface tracer may continue inside `SurfaceCells` for a region with at most one boundary loop; a region with two or more boundary loops (an annulus or a multi-hole domain) is refused in the same way, as `UnsupportedSourceSheetTopology` at `tracing`, because its whole-surface arrangement does not complete to a valid quad decomposition. The whole-surface tracer's barycentric derivative (`barycentric_derivative`) is the exact cross-product formula over the binary64 inputs, each component published as its nearest binary64 value; a zero-area face is refused. This alternative is distinct from executing `LegacyInteger` integration. When the field carries exact representatives, the uniform producer also receives the exact reference frame (d, N×d) of its reference face, and its point location is exact, with one rounding rule (docs/DESIGN.md, Exactness policy, "Coincidence within rounding"): frame coordinates are exact rationals; lattice counts are decided exactly: for the exact extent W of the active vertices along an exact axis vector a and the exact target t (the exact mean of the binary64 target sizes when the binary64 mean rule applies, else the exact default), the count is llround(W / (t·|a|)), computed as (n + 1) / 2 with n = floor(sqrt(R)) for R = 4W² / (t²·|a|²) from `sqrt_bounds(0).first`, so halves round away from zero, and clamped to one cell; refused as `UniformLatticeMagnitudeExceeded` (72) past the exact continuation limit, `InvalidInput` for a zero axis vector, and `InvalidTargetSize` for a non-positive exact target; lattice coordinates are exact between the exact extents of the active vertices; each node is first published on the coincidence snap of the active faces (a source vertex or edge within its coincidence threshold, otherwise the node itself), then located by exact Cramer's rule on the first face of `activeFaces` whose exact barycentrics of the published point lie in [0, 1]. The published point is the canonical source point `exactPoint`, with binary64 barycentrics equal to the nearest binary64 of the exact values. A node is refused as `UniformLatticeMagnitudeExceeded` (72) when a coordinate exceeds the exact continuation limit, and as `ExactBarycentricRoundingChangedPattern` (73) only if a published point would change which barycentrics are exactly 0 or 1, which the snap prevents except for near-flat triangles. Side segments publish their ends and exits through the same snap: the side ends are the published corners, and exits whose side parameters differ by at most the rounding unit are one exit. Uniform exact-frame and periodic phase-front segment endpoints carry their exact source points (`SurfaceTraceSegment::startExactPoint` and `endExactPoint`); bounded-disk and legacy no-exact-frame endpoints do not. A field without exact representatives keeps the floating inverse and the binary64 counts.

The periodic annulus producer takes its chart from the stored binary64 (s, t, period) values of each triangle, and that stored chart is the declared chart authority. Its orientation is certified exactly by `certify_periodic_chart_orientation`: the exact orientation determinant of every triangle must have one strict sign. A chart whose determinants are all negative is reversed as a whole: pairs of corners 1 and 2 are swapped for location, and the barycentrics are published in face corner order. Zero or mixed signs are refused as `UncertifiedPeriodicChart`, and an exact value beyond the locator bound as `PeriodicChartWidthExceeded`. `locate_periodic_chart_node` then places each node exactly on the stored chart: the node is first published on the coincidence snap of the chart's triangles (DESIGN.md, "Coincidence within rounding"), containment of the published point uses exact barycentrics, a point on a shared edge is assigned to the containing triangle with the least sorted vertex key, and the exact face point is published as `exactPoint`, with the binary64 barycentrics as its nearest-binary64 view. A published projection that would change an exact zero or one is refused as `ExactBarycentricRoundingChangedPattern`, an invariant that only near-flat triangles can reach. Side segments are clipped exactly on the stored chart by `clip_periodic_chart_side`, between the exact node points: each breakpoint is the exact parameter at which a triangle's barycentric coordinate crosses zero, and each piece takes the least sorted vertex key among the triangles containing its midpoint. Side ends publish the snapped corners, and breakpoints whose side parameters differ by at most the rounding unit are one exit, published at the snapped midpoint. Piece endpoints are published as nearest-binary64 views of the exact barycentrics, under the same zero/one refusal as the nodes. A piece whose published ends coincide is dropped. The periodic side path uses the same coincidence thresholds as the nodes and the same rounding unit for breakpoints, and no other tolerance. The seam closes by construction: the period is the stored `s.back()`, the last periodic coordinate is that same value, and the seam corners and seam lattice column carry it, so the producer runs no closure check.

For a produced phase front, `build_authoritative_phase_front_mesh_with_hard_features` (`src/pipeline/RemeshPipeline.cpp:9776`) runs five stages. Each consumes only earlier immutable products.

1. `SurfaceOccurrenceComplexProducer::produce` (:9794), typed by `SurfaceOccurrenceComplexErrorCode` (header :922).
2. `SurfaceQuotientProducer::produce` (:9824), typed by `SurfaceQuotientProductErrorCode` (header :1236).
3. `SourceAttachedGeometryProducer::produce` (:9879), typed by `GeometryEmbeddingFailureCode` (header :1420).
4. `produce_verified_surface_products` (:9927), typed by `VerificationStage` and `VerificationFailureCode` (header :1515, :1523).
5. `project_verified_surface_products` (:9940).

The A3 span coverage summary (`:13851–13865`) records counters only. The phase-front verifier (`SurfaceProductVerifier::verify_records`) checks submitted immutable records before projection. Outside the chain domain the pipeline still constructs strands and an arrangement, then `useAuthoritativePhaseFront` selects the already materialized mesh after an ownership check (`:14483`). The other branch invokes `complete_surface_cell_complex`. This split makes it essential to verify the schedule against the **selected** result.

The pair-boundary recovery path (`:14913–14960`) requires a non-front completion reusing only source triangle-pair boundaries, `allowSourceGridRecovery` and no proof-mode veto. Recovery defaults off. The lineage gate (`:15000`) and the completed checkpoint (`:15499`) precede optimization. The gate rejects completion output that is only source triangle-pair boundaries; the authoritative phase front's own output is validated with `authoritativePhaseFrontOutput` set, so it is not rejected for coinciding with those pairs. Final validation (`:15567`) may roll back a rejected improvement to that accepted checkpoint. A clean phase-front report alone cannot certify later materialization.

## Module map

Each `src/<dir>` pairs with `include/directional/<dir>`, except where noted.

| Directory | Responsibility |
|---|---|
| `core` | mesh (`TriMesh`), DCEL, tangent bundle, Cartesian field |
| `authority` | exact source identities (`SemanticId`, `SourceEdgeTopologyKey`), source paths, canonical routes, `FieldTransportAtlas` |
| `numerics` | exact arithmetic: GMP `ENumber` (`ENumberGMP.h`), or the `BigInteger`/`ExactNumber` (`ExactNumber.h`) fallback |
| `fields` | cross-field representation (`fields/CrossField.h`), matching, combing, curl projection, conversions |
| `geometry` | surface-cell backend: topology regions, curve network, cut graph, global plans, phase-front tracing, strands, arrangement, completion, quad chain, optimizer |
| `pipeline` | orchestration, options, results, input conditioning, product chain |
| `integration` | legacy integer seamless parametrization |
| `meshing` | legacy mesher, TriFlow simplification, patch classification and repair |
| `validation`, `diagnostics`, `io`, `util` | validators, diagnostics, OBJ, OFF, DMAT, raw field, matching and singularity I/O, graph utilities, progress and order predicate |
| `visualization` | display helpers, built into `directional_pipeline` |
| `src/cli`, `src/gui`, `src/bench` | optional `directional_cli` (`src/cli/Main.cpp`), Polyscope GUI, benchmark tool (`src/bench/BenchmarkCases.cpp`) |
| `include/directional/operators` | DEC and gradient, divergence and curl matrices. Header-only, referenced by neither `src/` nor `tests/` |
| `include/directional/Deprecated` | one commented-out header excluded from the build |

### Diagnostic output

Library diagnostics (stage progress, timing, debug dumps and failure reports) go through one sink, declared in `include/directional/util/DiagnosticSink.h`. Library code writes with `diagnostic_stdout()` or `diagnostic_stderr()`, never to `std::cout` or `std::cerr` directly. `set_diagnostic_sink` installs a process-wide sink and returns the previous one. The default sink writes standard-output diagnostics to `std::cout` and standard-error diagnostics to `std::cerr`. An empty sink disables diagnostics, and no diagnostic text is then written to either stream. Applications under `src/cli`, `src/gui` and `src/bench` are outside the library and may write directly. The source scan `DiagnosticSink.LibrarySourcesHaveNoDirectStandardWrites` fails on any other direct write.

- Sink calls are serialized across threads, so a sink needs no locking. A sink must not call the library.
- One call carries one statement's text. A report written by several statements arrives as several calls unless its statements share a `DiagnosticScope`.
- The sink only chooses where text goes. Whether a stage emits diagnostics is still its run's `verbose` option. The sink carries no run state, so it cannot change a result.
- A remesh run can carry its own sink in `RemeshOptions::diagnosticSink`. Each public remesh entry point opens a `RequestDiagnosticSinkScope` for it on its thread, and each component worker opens one too, so concurrent runs with different sinks each receive only their own text. An empty request sink keeps the process-wide sink. A library call outside a remesh entry point uses the process-wide sink.

### Request state

A library result depends only on its inputs and its request's options. Library code does not read environment variables, and no process-wide value changes a result between runs. A setting that a caller may change belongs in an options struct. Counts that tests read (such as source-authority binding checks) are charged only to the `SourceAuthorityWorkTally` that the caller scopes on the thread, so runs do not accumulate into each other. The source scan `LibrarySourceScan.LibrarySourcesReadNoEnvironment` fails on any environment read under `src/` or `include/`. The applications under `src/cli`, `src/gui` and `src/bench` are exempt.

### Exact tangent-ray matching and index

Implemented in `authority/ExactTangentRays.h` (no floating point; square roots appear only as certified dyadic enclosures in the delta sign below).

- Rays: a nonzero tangent `d` of a face with normal `N = (b-a) x (c-a)` (exact vertex coordinates) gives the cross `d, N x d, -d, -(N x d)`. A raw vector `u` projects to `d = (N.N)u - (N.u)N`; a zero projection or zero normal is refused. Rays are never normalized.
- Nearest-branch matching across a shared directed edge `e`: the hinge frame `(e, N x e)` identifies the two tangent planes. The label `j` in Z/4 is the branch of the second cross nearest to the first face's representative. Writing `X = u.e`, `Y = u.(N x e)`, `A = N_f.N_f`, `B = N_g.N_g`, the unfolded cosines are proportional to `D0 = X_u X_w sqrt(AB) + Y_u Y_w`, `D1 = -X_u Y_w sqrt(A) + Y_u X_w sqrt(B)` and their negatives. The sign of `D0^2 - D1^2 = (A X_u^2 - Y_u^2)(B X_w^2 - Y_w^2) + 4 X_u X_w Y_u Y_w sqrt(AB)` and the signs of `D0`, `D1` are decided exactly by squaring. The formula is not rational: the unfolded angle depends on the dihedral factor `|N_f||N_g|`.
- Tie order: (1) the nearest branch by exact comparison of `|D0|` and `|D1|`; (2) on an exact tie `|D0| = |D1|` (both nonzero), the candidate with the positive turn, counterclockwise about the canonical face's normal in the hinge frame `(e, N x e)`. The canonical face is the lower-rank face of the edge (the first argument of the forward call), where rank is the sorted exact corner order of the sweep. The two tied candidates are mirror images, so exactly one has a positive turn. Its sign is exact and root-free: the odd candidate (labels 1, 3) turns positively iff `sign(D0) sign(D1) > 0`, since `cross(P_u, R P_w) = D0` and `cross(P_u, P_w) = -D1` for the quarter turn `R` and `P = (X n, Y)`. A backward call takes the negative turn from its fixed ray, which is the positive turn from the canonical face, so both calls name the same physical pair and `r_gf = -r_fg` holds. The label order is not used, so the physical turn does not depend on the representative gauge. The hinge sign does not matter, since both `P` vectors flip. Reciprocity is an exact check, and an unresolved tie is an internal error.
- Index: the quarter-turn residue of a positively oriented star (the sum of its labels, mod 4) equals `k mod 4` for the vertex index `k/4` (DESIGN "Index budget"). The integer lift is `exact_vertex_index_numerators` (`authority/ExactCrossIndex.h`), which uses only the representatives:
  - Star: faces `f_0..f_{m-1}` in positive order around the interior vertex `v`, with spokes `s_i = w_i - v` and face `f_i = (v, w_i, w_{i+1})`. `E_i` is the cross of `f_i`: the rays `R, N x R, -R, -N x R`.
  - Rule: `k = 4 - W + H`. `W` counts, over all faces, the rays of `E_i` in the half-open wedge `(s_i, s_{i+1}]` (a ray on `s_{i+1}` counts, a ray on `s_i` does not). `H` counts the passes at the hinges: at hinge `s_{i+1}` each ray `e` of `E_i` moves to its nearest-branch partner `e'` in `E_{i+1}` by a rotation of sign `sigma` (the sign is decided exactly, by the square-root sign of the unfolded cross product). A counterclockwise move (`sigma > 0`) adds 1 when `s_{i+1}` lies in `[e, e')`; a clockwise move subtracts 1 when it lies in `[e', e)`. Membership is decided by the signs of `dot` and `cross` with the hinge direction and the face normals.
  - Why it is an integer: with `delta = 2 pi - sum theta_i` the angle defect, `(2/pi)(sum rho_i + delta)` is the real lift of `k`. Summing the counting function `ceil(angle/2pi)` over the four rays and using Hermite's identity `sum_j ceil(x + j/4) = ceil(4x)` gives exactly `4 - W + H`; the holonomy makes the total turn a multiple of `pi/2`, so the count is exact.
  - Sign: counterclockwise (surface orientation) rotation is positive; a cube corner has `k = 1` (defect `pi/2`), and a flat fan whose representatives turn `+90` degrees counterclockwise has `k = +1`.
  - Residue: the stored edge labels, taken in the positive traversal direction, sum to `k mod 4`; otherwise `IndexResidueMismatch`.
  - Boundary vertices have no index (`nullopt`) because their star is not closed. `check_poincare_hopf_index_sum` checks `sum_v k(v) = 4 chi` on a closed mesh.

- Candidate set (`face_candidate_set`): the three incident edge directions, the caller's rail tangents, and the three medians `3v - (a+b+c)`. Each raw vector is projected to the face tangent plane, and zero projections are skipped. Candidates with equal crosses (one a positive multiple of a ray of the other's cross) collapse to the first in the order edges by sorted endpoint keys, rails by id, medians by vertex key. The result depends only on the physical face.
- Hinge energy (`hinge_mismatch_term`): for candidates `u` on face `f` and `w` on face `g`, the weighted term is `weight * (1 - D^2 / (Q_f Q_g))`, with `Q_f = X_u^2 A + Y_u^2`, `Q_g = X_w^2 B + Y_w^2` and `D` the nearer branch (`D0` when `D0^2 >= D1^2`, else `D1`). It is stored exactly as `(p + q sqrt(AB)) / d` with rational `p`, `q`, `d`. The radicand `AB` depends only on the hinge.
- Certified delta (`certified_energy_delta_sign`): changing one face's candidate changes the terms of its incident hinges, so the delta is `R + sum_h c_h sqrt(r_h)`. Square classes that cancel exactly leave the sign of `R`. Otherwise the sign is read from dyadic enclosures refined in doubling stages up to `kFieldExactContinuationMagnitudeBits` minus the widest input. A sign still undecided there is `Unresolved`. An input already at the cap is `WidthExceeded`. Only `Negative` is a certified decrease. `Unresolved` and `WidthExceeded` are not decreases.
- The square-class collection and the rational-plus-roots sign are in `authority/FieldExactSquareRoots.h`. The arrival-order comparison of the field-aligned trace uses the same collection.
- Mesh-only sweep (`sweep_exact_cross_field`, `authority/ExactCrossSweep.h`). Seeds: each free face takes the first candidate of `face_candidate_set`. A face incident to a hard-rail edge (`SurfaceCellRail::sourceEdges` representation) takes that edge's cross and never moves. Two rail edges on one face with inequivalent crosses refuse as `HardConstraintConflict`. Pinned vertices and soft-feature edges refuse as `UnsupportedHardConstraint` and `UnsupportedSoftConstraint`, because the strict route has no pin input and no soft term.
- Energy and barrier rule: the sum over interior hinges, once per hinge, of `hinge_mismatch_term` with unit weight. A hinge whose edge carries a rail edge is a barrier and is left out of the energy, as the strict route treats HardFeature edges as non-traversable (`FieldTransportAtlas`). Labels are still computed on every interior edge.
- Sweep rule and limits: free faces are visited in canonical order (sorted exact corners, so row and corner order do not matter). A face takes the first candidate in declared order whose certified energy delta over its incident hinges is `Negative`. `Zero`, `Unresolved` and `WidthExceeded` are not moves. A sweep with no move ends the run as converged. Otherwise the run stops after `maxSweeps` (default 64, not converged). There is no wall-clock limit.
- Output: an exact representative ray per face (first nonzero coordinate positive), and a Z/4 label per interior edge measured from the lower-key face, checked by `check_reciprocal_labels`. The labels depend on the representative gauge: a flat seed with axis-aligned crosses does not give zero labels in general.

- Exact cross carried in the result (`authority/ExactCrossFieldImport.h`, `import_exact_cross_field`): `fields::CrossFieldResult::exactFaceRepresentatives` holds the sweep's representative `d` per face as `std::array<ENumber, 3>` (a numerics type, so the fields layer does not include authority headers). The four rays are `d, N x d, -d, -(N x d)`.
- Rounding: `primaryDirections` is the nearest binary64 of each component of `d / |d|`, and `secondaryDirections` of `(N x d) / |N x d|`; `rawField` holds the four rays in the same rounding. Each component is `(c / |v|^2) * sqrt(|v|^2)` enclosed by `FieldExactRational::sqrt_bounds`, refined until both ends round to one double (`round_unit_vector`). There is no `std::sqrt` and no normalization.
- Import path: the rounded `rawField` becomes the extrinsic field of a raw `CartesianField` (`set_extrinsic_field`), which goes through `finalize_cross_field_result` without combing. Matching, effort, edge transitions and singularities are that path's binary64 values. No new trig or solve is added.
- Prescribed rays (`authority/PrescribedFieldImport.h`, `import_prescribed_rays`): a supplied per-face row of four binary64 rays is imported under a caller-declared mode. `ExactRays` requires the four rays to be an exact cross up to positive scale and cyclic order, with `d = u0`. `SampledPrimary` takes `d = (N.N)u0 - (N.u0)N` as the representative and reconstructs rays 1-3 as `N x d, -d, -(N x d)`, requiring `u1 . (N x d) > 0`; every supplied ray is reported against its reconstruction (exact squared-sine pair and the sign of the dot product) and never refused. Published rays are the supplied bytes. Each refusal names its face. Prescribed matchings and singularities (`import_prescribed_records`): a supplied Z/4 label per interior edge (relative to `EF(e,0)`) and supplied vertex indices are kept only when they equal the exact values computed from the representatives; a missing, swapped or mismatched record refuses with its edge or vertex. Absent records are generated exactly and marked `Generated`; supplied ones are marked `Prescribed`. Poincare-Hopf is checked per closed component, and open components are skipped. `import_strict_cross_field` is the one strict entry: raw input generates the records, and a computed result keeps its own records or refuses them.
- Combed import (`combDirections`): the raw field is combed as the strict route combs it; each face's turn `t` is recovered exactly from the copied intrinsic row, its carrier is the exact branch `t`, and the agreement check uses the combed gauge: expected matching = label + `t(EF(e,0)) - t(EF(e,1))` mod 4.
- Strict mesh-only route (`remesh_from_mesh`, SurfaceCells backend): the field comes from the exact chain. `HardFeature` rails are the sweep's hard constraints, and combing is kept. `normalizeDirections=false` is refused as `UnsupportedInput` at stage `cross-field-exact`. A sweep conflict or unsupported exact step maps to `ExactCrossFieldRefused`, a rail edge missing from the mesh to `InvalidRailTopology`, and an import disagreement to `ExactCrossFieldDisagreement`. These refusals go through the fallback policy. Gaps: boundary alignment and soft features do not constrain the strict field yet, and sweep counts (sweeps run, moves, convergence) are not recorded in the diagnostics. A sweep that does not converge is not refused.
- Matching mapping: the exact label is counted from the lower-rank face (`ExactSweptCrossField::edgeLabelForwardFaces`). The import counts from `EF(e, 0)`, so the expected import matching is the label when that face is `EF(e, 0)`, and its negation mod 4 otherwise.
- Singularity mapping: `singularCycles` are vertex ids and `singularIndices` the numerator `k(v)` (index `k/4`), 0 where none is listed. Boundary vertices are not compared, since the exact field defines no index there.
- Agreement: the import's matching and singularities must equal the exact field on every interior edge and every vertex. A difference is `ExactImportDisagreement` naming the edge or vertex. Neither side overrides the other.
- Raw and caller-result routes: the strict pipeline imports the cross field after validation (`apply_strict_cross_field_import`). The exact matching, edge transitions and singularities replace the floating values downstream, and the import product keeps the exact representatives (`productSnapshots.crossFieldImport`); the representatives are not published to tracing until E02-T29 resolves the binary64 flow-rep arcs, and the exact mesh chain is not imported again.

## Build and toolchain

- CMake 3.22 minimum with language CXX (OBJCXX only for the macOS GUI). Core and pipeline targets require C++20 (`CMakeLists.txt:1-8, 265, 302`).
- `directional_core` (sources listed at `CMakeLists.txt:148-243`) and `directional_pipeline` (`:267-284`, which adds `RemeshPipeline.cpp` and the visualization sources and links core PUBLIC). `directional` is an interface aggregate of pipeline (`:307-309`).
- Shared by default on non-Windows (`BUILD_SHARED_LIBS`) and static on Windows, because a shared core exceeds the 65,535-export DLL limit (`:139-146`). MSVC adds `/bigobj` to large translation units (`:311-319`).
- Project targets get two policies from `CMakeLists.txt` and `cmake/DirectionalTests.cmake`, never from `CMAKE_CXX_FLAGS`, so third-party targets keep their own settings. `directional_enable_warnings()` sets the warning flags. `directional_enable_fp_contraction_policy()` (`cmake/DirectionalFloatingPoint.cmake`) sets floating-point contraction off: `-ffp-contract=off` for GCC, Clang and AppleClang, and `/fp:precise` for MSVC. A fused multiply-add rounds once where a separate multiply and add round twice, so a sum or a sign test can change with the compiler default. GCC defaults to `fast` in GNU modes, Clang and AppleClang default to `on` (which fuses inside one expression), and MSVC under `/fp:precise` does not contract in Visual Studio 2022 and later (`/fp:fast` enables it, per the `/fp` reference). On arm64 macOS the default fuses, so a rounding-sensitive decision can differ from Linux. The policy applies to every project unit, including the test and fuzz executables, and to Eigen headers only where a project unit includes them. `.github/scripts/check_fp_contraction_policy.py` fails when a project unit lacks the flag. `cmake -P cmake/DirectionalFloatingPointTest.cmake` checks the MSVC flag without a Windows runner. The tie witness is `FloatingPointContraction.*` (`tests/FloatingPointContractionTests.cpp`): a predicate whose fused and separate evaluations differ, so the exact-tie result fails if contraction returns.
- Options (`CMakeLists.txt:20-50`) include `BUILD_PYTHON` (pybind11 module `_directional`, `:624-628`), `DIRECTIONAL_BUILD_CLI`, `DIRECTIONAL_BUILD_GUI`, `DIRECTIONAL_BUILD_BENCHMARKS`, `DIRECTIONAL_BUILD_TESTS` (`cmake/DirectionalTests.cmake`, historical, legacy-integration and optional-guidance tests default OFF), `DIRECTIONAL_ENABLE_GMP` (default ON), `DIRECTIONAL_ENABLE_PARDISO` (default ON on MSVC only), `DIRECTIONAL_ENABLE_CUDSS`, `DIRECTIONAL_ENABLE_SUITESPARSE`.
- The project version is the single line in `VERSION`. CMake `project()`, `pyproject.toml` (`[tool.setuptools.dynamic]`) and `setup.py` read it, and `DIRECTIONAL_VERSION` derives from the CMake project version. The CTest case `directional_version_single_source` (`cmake/RequireSingleVersionSourceTest.cmake`) fails when the CMake or Python metadata version differs from `VERSION` or a build file states a version literal.
- At most one integration solver backend is enabled, chosen in priority PARDISO, cuDSS, SuiteSparse. Eigen SparseLU is the baseline (`CMakeLists.txt:58-122`).
- Dependencies include Eigen (`external/eigen` submodule, `:257-261`), Lemon at a pinned revision for weighted perfect matching (`cmake/DirectionalDependenciesLemon.cmake`), polyscope and googletest submodules (`.gitmodules`) and pybind11 via `find_package` for optional targets.
- GMP is found by `find_package(GMP)` through `cmake/FindGMP.cmake`, honouring `GMP_ROOT`. `GMP::GMP` and `GMP::GMPXX` link PUBLIC into `directional_core` (`CMakeLists.txt`, GMP block) and `USE_GMP_ENABLED` is defined. Configure stops with an error when either library is missing or `DIRECTIONAL_ENABLE_GMP=OFF`. The `BigInteger.cpp`/`ExactNumber.cpp` branch that `DIRECTIONAL_ENABLE_GMP=OFF` would select is unreachable.
- Required build policy for evidence of exact execution
  - Every authoritative compile uses the GMP backend. The `BigInteger`/`ExactNumber` fallback is never accepted as compile, package or test authority.
  - Configure with `DIRECTIONAL_ENABLE_GMP=ON`. A configure that disables GMP, falls back silently, or links only one of gmp and gmpxx is invalid and fails closed, as enforced by the `directional_configure_gmp_*` CTest cases. Every consumer of `directional_core` must resolve both `gmpxx` and `gmp`, and the build must record `exactArithmeticBackend=GMP`.
  - Linux provisions `libgmp-dev` before configure and uses `GMP_ROOT=/usr` unless an equivalent prefix is given. macOS uses Homebrew `gmp` with `-DGMP_ROOT=$(brew --prefix gmp)`. Windows (MSVC) uses vcpkg `gmp:x64-windows` installed with `--x-install-root=<source>/.deps/gmp`; the MSVC lookup in `cmake/DirectionalDependenciesGMP.cmake` reads that directory and ignores `GMP_ROOT`.
  - Artifact-only test runs supply the GMP runtime libraries. They may not relink to repair a missing one.
- In the Python build (`setup.py`, `directional_build_backend.py`), `--enable-gmp` (default) and `--disable-gmp` map to `-DDIRECTIONAL_ENABLE_GMP` (`setup.py:320-323`).

## Region quad-mesh chain

`build_region_quad_mesh` (`src/geometry/RegionQuadMeshChain.cpp:177`, declared `include/directional/geometry/RegionQuadMeshChain.h:173`) runs ten stages in enum order and stops at the first failure. It does not test the declared domain itself; the pipeline calls it only inside that domain (see Pipeline use). It returns `RegionQuadChainProducts`, or `RegionQuadChainFailure { stage; optional<StagedAdmissionRefusal> admission; const char *reason; optional<NetworkRegionId> region; vector<stage> completed }`. An admission refusal sets `admission`, uses the resource-admission failure name as `reason`, carries no region, and names the stage it guarded. Other failures use the stage's own failure name.

### Stage table

| # | Stage | Input | Product | Refusal reasons (stage-local names) |
|---|---|---|---|---|
| 0 | Schedules | topology plan, baseline plan | `RegionBoundarySchedule[]` | TopologyPlanMismatch, ArcNotScheduled, IncidenceNotFound |
| 1 | CornerSides | plan, network, schedules | `RegionCornerSides[]` | topology-plan-mismatch, network-mismatch, **unsupported-arc-kind**\*, **unsupported-contact-node**\*, port-not-found, **turning-not-four-quarter-turns**\* |
| 2 | Fragments | faces, vertices, source authority, plan, admission (fragments) | `RegionFillDomain[]` | fragment failure names, admission refusal |
| 3 | Triangulation | domains, schedules, sides, admission (triangulation) | `RegionFillTriangulation[]` | **no-corner-sides**\*, input-mismatch, breakpoint-not-on-region-boundary, others |
| 4 | SquareMaps | triangulations, schedules, sides, admission (aggregate, reported here) | `RegionSquareMap[]` | square-map failure names, input-mismatch, admission refusal |
| 5 | Discs | four counts per corner-side region | `EmbeddedFourSidedDisc[]` | input-mismatch, count-overflow (chain-local), **odd-boundary**\*, **non-positive-side**\*, **side-beyond-size-bound**\*, **outside-construction-domain**\*, resource-budget-exceeded |
| 6 | QuadSupports | triangulation, map, disc, sides, source data | `RegionQuadSupport[]` | quad-vertex-support failure names (locate), then certify_region_quad_lift names |
| 7 | Seams | schedules, sides, supports, admission (seams and mesh, reported here) | `CertifiedSeam[]` | seam-reciprocity names (for example input-mismatch, under-consumed-side), admission refusal |
| 8 | Assembly | schedules, sides, supports, seams | `AssembledQuadComplex` | quad-complex-assembly names |
| 9 | Mesh | complex, supports, source data | `PureQuadMesh` with lineage and hashes, plus `admitted` | see below |

\* NotApplicable (domain decline). Every other failure is Rejected.

At the Mesh stage, `mesh-unavailable` carries no region. Separation and quad lineage failures identify the region. Provenance and cycle-hash failures identify invalid source or corner authority without a region. Keep the stage with each reason, since several stages can report `input-mismatch`.

### Assembly, identity and lineage

- The Mesh stage runs `assembled_quad_mesh` (vertex ids, positions, quads), `certify_region_quad_separation`, `assembled_mesh_quad_lineage`, `assembled_mesh_source_provenance`, `assembled_mesh_face_cycle_hashes`. Each step consumes the previous product. No step writes partially on refusal.
- Quad lineage: output quad o binds to region-local quad q only when each corner c is a complex vertex whose origins include {region, local quad corner c}. Records use operation `CertifiedRegionAssembly`, sourcePatch 0, and both cycle hashes 0 until the hash stage. The mesh's source patch becomes 0 and its backend `CertifiedRegionAssembly` (`src/geometry/AssembledQuadMeshGeometry.cpp:671`, :679).
- For each vertex the provenance stage writes a source point and a source-triangle lineage record from the exact source point, then runs `pure_quad_detail::validate_materialized_completion_domain_ownership` with no hard-feature edges (`src/geometry/AssembledQuadMeshGeometry.cpp:574`). A refusal publishes nothing.
- In `chain_vertex_stitch_identity` (`AssembledQuadMeshGeometry.cpp:424-440`) the canonical origin is the minimum (region index, local vertex) over `origins`. Kind is `ArrangementBoundaryNode` with more than one origin, otherwise `GeneratedPatchInterior`. Values are {region index, local vertex}, with the lineage's topology regions and isolation sheets. Origin order, output row and source patch do not enter it. An empty origin list or out-of-range integer yields an invalid identity. The chain calls `pure_quad_detail::canonical_authoritative_identity` with no hard-feature edges.
- Both cycle hashes of each quad use `pure_quad_detail::canonical_stitch_cycle_hash` of its corners' stitch identity, respectively authoritative identity, in emitted order. Stored values are not read. A corner with an invalid identity is refused, never hashed. Encoding: the smallest of four forward rotations, then a 64-bit FNV fold from offset 1469598103934665603. 0 means unset.
- `validate_completed_output_lineage` (`PureQuadCompletion.h`) is the completeness check: vertex lineage, then quad lineage, four distinct corners per quad, and nonzero hashes equal to the recomputed values. Its only caller is the pipeline completion path (`src/pipeline/RemeshPipeline.cpp:15000`). The chain does not run it. Passing the chain's gates therefore does not establish complete lineage downstream.

### Current input domain

CornerSides (`src/geometry/RegionCornerSides.cpp:111-148`) declines three kinds of input.
- Any non-Trace arc at a walk node, as UnsupportedArcKind. Arc kinds are `Mandatory = 0`, `Trace = 1`, `Cut = 2` (`GlobalTopologyPlan.h:30-34`), so a region touching a Mandatory or Cut arc is refused here (test `tests/GlobalConformityBaselineTests.cpp:2388`, BoundaryRailSquareIsDeclinedAtCornerSides).
- A node without ports in the valence table, unless it is a rotation of exactly three counterclockwise entries with distinct in and out traces. This gives `UnsupportedContactNode`. A missing port is PortNotFound (Rejected).
- A turning other than four quarter turns, only when `interiorSingularityFree` is set: TurningNotFourQuarterTurns (domain decline). A network or plan mismatch is Rejected.

Later stages decline only the names in the classification. The chain always embeds discs (`embedded = true` to the aggregate admission), so the non-embedding path is not exercised.

The square map requires four sides. The assembly in `src/geometry/CertifiedQuadComplexAssembly.cpp` groups uses by unordered endpoint pair, requires exactly two opposite uses and a single connected component. It rejects physical boundaries and disconnected outputs, and cannot distinguish parallel edges from their endpoints alone. These are constructor restrictions. They are not tests of whether the source admits a quadrangulation. Extending `CornerSides` without changing assembly, feature provenance and verification would still leave open and featured surfaces unsupported.

### Refusal classification

`classify_region_quad_chain_failure` (pure) returns `RegionQuadChainOutcome { kind; stage; reason; region, admission }`, with kinds `NotApplicable` and `Rejected`. NotApplicable applies only to the reasons listed per stage in the table (CornerSides 3, Triangulation 1, Discs 4). Admission refusals and all other or unlisted reasons are Rejected. This is the current helper classifier. A strict caller must distinguish a domain decline from an invalid count in a committed plan. See `tests/SurfaceCellTracingDisplayTests.cpp:6522` and `:6657`.

### Pipeline use

The surface-cell pipeline decides the chain domain (`inside_region_quad_chain_domain`) from layout and balance before any phase front is scheduled. The layout is closed (every arc bounds two region boundary occurrences), forms one connected component, gives every region four corner sides, and has a positive side balance (every balance solved, every span count positive). Inside that domain the chain is the producer and no front is scheduled. Outside it the chain is not offered, and the front and ordinary completion run. `region_quad_chain_completion` maps the outcome: for a layout outside the domain, NotApplicable gives nothing, so ordinary completion runs; inside the domain (`domainIsFinal`) NotApplicable is a refusal too. Any other failure is a `PatchCompletionRejected` refusal, with detail `region-quad-chain/<stage>/<reason>`, and it is terminal. For a closed, one-component mesh the result is a one-patch produced completion whose assembly is that mesh. A produced chain result is recorded as the `region-quad-chain` producer. Its vertices carry exact source provenance, so the optimizer is told to project each vertex back to its provenance entity; the prescribed singular vertices therefore stay at their source vertices.

### Crossing merge

`canonical_field_aligned_traces_and_events` merges opposite stops of one chord in every pass, after the thin-strip collapse (`field_aligned_join_crossing_stops` in `src/geometry/SurfaceCellTracing.cpp`). A pair is joined when its stops coincide within the coincidence threshold of their triangle; the connector pass also joins a pair closer than the requested length (`FieldAlignedCurveNetwork::connector_joins`). Region corner reading (`src/geometry/RegionCornerSides.cpp`) accepts contact nodes with three or four arcs.

### Thin-strip retry

When the first layout is refused, is closed, and proves a side balance infeasible, the layout is built again with its thin strips collapsed at the requested target length (`lengthRatio` times the bounding-box diagonal, or the absolute target length). Only a proved infeasible side balance triggers the retry; every other side-balance outcome, and an empty schedule, keeps the first refusal. The collapsed layout is used only when its pass produces and its balance is positive; otherwise the first refusal is returned unchanged. Each removal is recorded in `RemeshDiagnostics::surfaceCellStripRemovals` (removed trace, kept trace, separation, threshold), and a result with removals carries the soft miss `thinStripRemoved`. When the collapsed layout is still closed and proves a side balance infeasible, one more pass also joins its short connectors at the same length (`joinShortConnectors`); that pass is used only when it produces and its balance is positive. Each join is recorded in `RemeshDiagnostics::surfaceCellConnectorJoins`, and a result with joins carries the soft miss `shortConnectorJoined`. Joins never merge boundaries, sharp edges or irregular points, and never change topology. The collapse never changes Mandatory edges, merges singular vertices, or changes topology or the total index (`FieldAlignedCurveNetwork::make_collapsing_thin_strips`).

## Testing architecture

**Targets** are registered by `cmake/DirectionalTests.cmake` under `DIRECTIONAL_BUILD_TESTS`. Parentheses give GoogleTest prefixes. Every test has one CTest role label (testing strategy §11.2), assigned by the rows of `cmake/test-roles.txt`.

- `directional_compiled_api_tests`: public API and display contracts.
- `directional_surface_cell_producer_tests` (`Producer.`) is the default producer target. It includes `SurfaceCellTransitionQuotientTests`, `SurfaceCellDesignAcceptanceTests`, `FieldAlignedCurveNetworkTests`, `GlobalConformityBaselineTests`, `SourceGridRecoveryAuthorityTests`, the other mandatory sources in `cmake/DirectionalTests.cmake`, and the benchmark sources.
- `directional_surface_cell_oracle_tests` (`Oracle.`, `tests/support/SurfaceCellProductOracle.cpp`; its negative controls carry `oracle-mutation`, its positive and canonicalization tests `intent-smoke` and `metamorphic`), `directional_surface_cell_authority_kernel_tests` (`AuthorityKernel.`), `directional_surface_cell_completion_tests` (`Completion.`) and `directional_surface_cell_validation_tests` (`Validation.`).
- Optional targets include guidance tests (`DIRECTIONAL_BUILD_OPTIONAL_GUIDANCE_TESTS`), legacy integration tests (`DIRECTIONAL_BUILD_LEGACY_INTEGRATION_TESTS`) and historical tests (`DIRECTIONAL_BUILD_HISTORICAL_TESTS`). These default to off and carry the role `historical-diagnostic`. Migrate historical tests individually and require direct product evidence.

**Packaging guard.** `directional_require_default_packaged_test_contract` fails configure unless a mandatory test identity is defined exactly once, in its packaged source, in the default producer target. `directional_require_absent_test_contract` fails if a retired identity remains.

**Fixtures (semantic names).** `hard_rail_fixture`, `square_fixture` and `overlap_fixture` (`tests/SurfaceCellTransitionQuotientTests.cpp`). The hard-rail fixture is a 3x3 grid with hard edges {1,4} and {4,7}, terminals {1,7} and junction vertex 4, and exercises junction clauses. `make_periodic_holonomy_route_fixture` is a periodic cylinder route. The torus fixture exercises multi-sheet chain inputs. The representative matrix (one class each, all triangle-only) is `plane`, `multi_face_seam`, `close_sheets`, `cylinder`, `torus`, `thin_bent_tube`, `sphere_prescribed`, `mechanical_feature`, `bunny_random` and `vase`.

**Oracle principles.**
- **Non-vacuity.** A negative reaches its intended guard on a valid producer-built baseline and fails for its own typed reason. An earlier rejection leaves the intended guard untested. Premises (nonempty sets, traversed stages, nonzero terms, preconditions around a tamper) are asserted in the test body. A failed premise fails the test and never skips.
- **Real tampers.** A tamper changes the semantic record, asserted first, then the exact code and site. Tampers come from real pipeline output, never hand-built records. A no-op tamper proves nothing.
- **Load-bearing guards.** Each guard has a retained attempt, a forgery it must reject. Removing one rule in a mutant must fail the test that names that rule.
- **Independence.** Expected values come from authority (source topology, stage products plus fixed rules), never from the mutated record, the producer formula or adapter helpers. Hash witnesses use test-local references.
- **Distinct controls.** Two fixtures on the same mesh and feature are not independent controls. Each negative family has an unmodified positive control that passes first.
- **Exact expectations.** Metrics are hand-computed in exact arithmetic. Corruption tests compare the full name-to-rejection map exactly. A typed-error assertion is a valid mutant only if it asserts the violated invariant.
- **Receipts are not assertions.** Measurements without an acceptance rule are printed receipts, not pass conditions.
- **Never weaken.** An expectation is never rewritten to obtain green. A mismatch is first checked against independent authority. A known-red test stays discovered and red. Never disable it or count it as green. An invalid fixture is a fixture defect to fix, not a case to exempt. An unterminated test start fails the harness.
- **Assertion scope.** Exact counts, hashes, raw IDs and row order are diagnostic unless they are the documented contract.
- **Public calls only.** Tests call public product functions and never copy a private predicate.

### Input fuzzing

Three libFuzzer targets exercise untrusted input: `directional_fuzz_obj_reader`, `directional_fuzz_off_reader` and `directional_fuzz_input_conditioner` (sources in `tests/fuzz/`). They are built only with `DIRECTIONAL_BUILD_FUZZERS=ON`, which requires Clang with libFuzzer and `DIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED=ON`. Each target checks the property oracles in `tests/support/FuzzInputOracles.cpp` and aborts on a violation. Apple Command Line Tools Clang does not ship libFuzzer; Homebrew LLVM does.

On macOS with Homebrew LLVM, link with the Command Line Tools linker. The default ld64 asserts (`buildChainedFixupInfo`) when it links the sanitized fuzzer executables; the Command Line Tools `ld` links them. Use static libraries (`BUILD_SHARED_LIBS=OFF`), which is the configuration that was verified.

```sh
cmake -S . -B build-fuzz -G Ninja -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_COMPILER=/opt/homebrew/opt/llvm/bin/clang++ \
  -DDIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED=ON -DDIRECTIONAL_BUILD_FUZZERS=ON \
  -DDIRECTIONAL_BUILD_TESTS=ON -DBUILD_SHARED_LIBS=OFF \
  -DCMAKE_EXE_LINKER_FLAGS=-fuse-ld=/Library/Developer/CommandLineTools/usr/bin/ld
cmake --build build-fuzz --target directional_fuzz_obj_reader directional_fuzz_off_reader directional_fuzz_input_conditioner
mkdir -p corpus/obj corpus/off corpus/cond crashes
./build-fuzz/directional_fuzz_obj_reader corpus/obj -max_total_time=300 -max_len=4096 -timeout=10 -artifact_prefix=crashes/
./build-fuzz/directional_fuzz_off_reader corpus/off -max_total_time=300 -max_len=4096 -timeout=10 -artifact_prefix=crashes/
./build-fuzz/directional_fuzz_input_conditioner corpus/cond -max_total_time=300 -max_len=2048 -timeout=10 -artifact_prefix=crashes/
```

Each command stops after 300 seconds. A crash writes its input to `crashes/`. Copy it to `tests/fuzz/replay/<obj|off|input_conditioner>/`, add a `FuzzReplay*` test to `tests/FuzzReplayTests.cpp`, and list the test in `.github/ci/smoke-selection.txt`. Those replay tests need no fuzzing engine and run on every push. Fuzzing itself is not part of the foundation CI.

### Adversarial acceptance cases

These are **required probes for the target**, not a report of passing tests. Retain the six parameterized cases in `tests/SurfaceCellDesignAcceptanceTests.cpp` and the ten-case [direct matrix](../tests/TESTING_STRATEGY.md#4-mandatory-committed-direct-matrix). Add a positive control for each mutation. Run mesh-only and field-supplied routes separately.

| Input or mutation | Independent expectation |
|---|---|
| Single triangle with shared midpoints and centroid | Three oriented quads, six boundary edges, one interior valence-three vertex, boundary contribution three. Fixing all three source sides to one interval instead must fail parity |
| Disk with side counts `(3,1,1,1)` | Even boundary, failed tensor constraint. A two-quad hexagon is a connectivity control only |
| Slit traversed twice in one disk, and an annulus with two odd boundary loops | Slit count cancels modulo two but both uses remain. Total boundary parity is even. Do not force every loop even |
| Disk, cylinder, sphere, torus and genus-two surface | Per-component `χ` is respectively `1,0,2,0,−2`. Closed defect sums for sphere, torus and genus two are `8,0,−8`. Exchange components with equal aggregate Euler sum and require a correspondence failure |
| One-sided boundary rail, nonseparating crease and marked polyline with a very small bend | No fabricated boundary twin. Two ordered crease banks. Reject a shortcut across the bend even if endpoints and counts match |
| Three faces on one edge, bow-tie vertex, intersecting components and two disjoint sheets closer than a display tolerance | Reject the first three at admission, keep the last pair distinct. Test cross-component intersections after assembly too |
| Hit at a vertex, two edge parameters less than `2^−52` apart, reversed shared edge, collinear trace interval | Preserve distinct exact events, reverse `t` to `1−t`, split overlaps once and consume both owners. An exact comparison cannot merge them |
| Closed orbit and non-repeating spiral | Recognize a witnessed periodic state. Exhaustion on the spiral yields no fabricated arc and no infeasibility proof |
| Change face gauge, reverse a transition, compose a quarter turn with a translation, negate minimum signed integer | Gauge-equivalent results agree. A missing inverse or wrong composition order fails. Widen or refuse overflow before arithmetic |
| Two valid source points with the same support, swapped cut twins, duplicated interval masking a gap | Verify parameters, banks and interval multiplicities even when counts, coordinates or hashes agree |
| Collapsed boundary triangle, positive chart with a folded export, missing interior fragment offset by duplicate area | Check chart, exported geometry and source partition independently. Each mutation must reach its own guard |
| All four sides assigned one field family, or a field-aligned boundary with misaligned interior | Reject invalid alternation and measure the interior. A high nearest-axis score cannot pass either case by itself |
| Valid exact mesh whose binary export collapses two vertices | Fail checked conversion or publish an explicitly approximate preview separately. Never reuse the exact output report for the lossy artifact |
| Forced width limit, simultaneous component exhaustion, altered retention flag and forbidden solver invocation | Distinguish deterministic refusal from timeouts. Require identical semantics with diagnostics off and zero forbidden calls on all strict routes |

## Engineering lessons

- Two copies of a floating-point rule disagree at near-ties. One owner must decide. A tolerance-decided predicate plus FMA contraction caused a platform split. Give each near-tie one owner and record its tie rule. Use an exact decision only where the final verifier cannot catch a wrong answer.
- Unit-step work budgets do not measure big-number arithmetic. Charge each operation by limb size before it runs.
- Resource demand must derive from the members the producer stores. A count from another representation undercounts silently.
- A validator that returns at its first failure hides the rest. Count every failure and bin by shape before naming an owner.
- A sign test on one vertex weight proxies direction only when the third vertex projects inside the edge. Use the exact along-edge rate.
- Match authority granularity to the question: rail-, edge- and endpoint-level authorities cannot answer one another's questions. An equal support is not an equal point.
- A per-element rescan of a mesh-sized collection is memory-bound. Index by filter key. List every consumer before replacing a grouping relation or coupling a field to a second authority.
- One integer can denote two index domains. Name the domain of every identifier and compare only within one namespace.
- A face gauge relabel changes branch labels while preserving geometry. Compare gauge-corrected branches. A gauge-invariant relation cannot authenticate absolute gauge.
- Digests that hash `sizeof`-measured structs change when a field is added. Keep new types out of hashed structs. Exact width compounds with trace length, so the representation belongs in the producer that every consumer replays.
- A timed-out run is never evidence of correctness. Exact conversion of separately rounded coordinates can preserve a discrepancy. Compare the original authoritative construction before blaming the predicate.
- A verifier may accept or reject submitted evidence. It cannot merge, repair or recover a representative using proximity. A duplicated predicate in a diagnostic drifts from its owner. A tie-break must be total.
- Symmetric field-aligned collision: when two arrivals at one shared carrier point on distinct faces compare exactly equal (proven by cancelling shared radicands and by square class), both traces stop. This tie rule reads no container or trace index, so row order cannot change the result. A pair that is genuinely unequal but undecided at the local width limit, or whose equality check would exceed that limit, is refused, never treated as a tie.

## Certificates, outcomes and refusal enums

Inventory for the [domain model](DESIGN.md#canonical-domain-model).

- Occurrence and quotient certificates (`include/directional/pipeline/RemeshPipeline.h`): `OccurrenceComplexCertificate` (:909), `QuotientRelationCertificate` (:1056), `QuotientSelectedPathCertificate` (:1107), `QuotientCertificate` (:1214), `MaterializationCertificate` (:1226), `SourceSupportCertificate` (:1377) and `GeometryEmbeddingCertificate` (:1404).
- Conformity and topology: `GlobalConformityCertificate` and `ConformityRowCertificate` (`geometry/GlobalConformityPlan.h:109`, `:101`), `GlobalConformityBaselineCertificate` (`geometry/GlobalConformityBaseline.h:159`), `GlobalTopologyRegionDiscCertificate` (`geometry/GlobalTopologyPlan.h:91`), `SurfaceCutGraphFaceCertificate` and `SurfaceCutGraphCellularityCertificate` (`geometry/SurfaceCutGraph.h:57`, `:270`), and `FieldQuadrangulabilityCertificate` (`authority/FieldTransportAtlas.h:401`).
- Seams and hard rails: `SurfaceIsolationSeamTransportCertificate` (`geometry/SurfaceCellTracing.h:1679`), `SurfaceHardRailRouteEndpointCertificate` (:1845), `SurfaceHardRailRouteJunctionCertificate` (:1869) and `SurfaceHardRailRouteCertificate` (:1875). A seam-transport certificate's construction rejects a forward and reverse transport pair whose composition is not the identity.
- Completion and conditioning: `SelectedRelationPathCertificate` (`geometry/PureQuadCompletion.h:246`) and `ConditioningCertificate` (`pipeline/InputConditioner.h:97`).
- `RemeshFailureKind {None, SurfaceCellRejected, MesherRejected, ComponentRejected, Exception}` (`RemeshPipeline.h:630`). `RemeshProductKind {Meshed, IntegrationOnly, InputMeshFallback}` (:618).
- `SurfaceCellFailureCode` (`RemeshPipeline.h:99`) includes `NotProductionReady`, `FlowRepMandatoryRailLoss` and `InjectedStageFailure`. Other error families include input exceptions and legacy failures.
- `PureQuadCompletionBackend` (`geometry/PureQuadCompletion.h:107`): `ClosedForm=0`, `TransitionTemplate`, `Pattern`, `BoundedCombinatorial`, `PoleTemplate`, `SourceGridRecovery=5` and `CertifiedRegionAssembly=6`. Value 6 is produced only by the chain assembly (`src/geometry/AssembledQuadMeshGeometry.cpp:680`) and reuses no existing value.
- Refusal enums are closed and typed per product: `VerificationFailureCode` (`RemeshPipeline.h:1523`), `SurfaceOccurrenceComplexErrorCode` (:922), `SurfaceQuotientProductErrorCode` (:1236), `SeamReciprocityFailureReason` (`geometry/SeamReciprocityCertificate.h:27`), `GeometryEmbeddingFailureCode` (`RemeshPipeline.h:1420`), `QuotientRelationDisposition` (`RemeshPipeline.h:1074`, `Joining`, `CycleClosing`) and `ConformityInfeasibilityReason` (`geometry/GlobalConformityPlan.h:123`).

## Current implementation state and known gaps

This is a source audit. Historical fixture observations below are unverified on this checkout. A symbol or certificate type demonstrates implementation scope only. It does not establish runtime acceptance.

### Capability state

| Capability | State | Evidence |
|---|---|---|
| Exact boundary-edge field branch (rational cos² test) | implemented | `src/geometry/SurfaceCellTracing.cpp:17791` |
| Field corner derivation for boundary vertices | implemented | `src/geometry/SurfaceCellTracing.cpp:23735`, `include/directional/geometry/SurfaceCellTracing.h:3347` |
| Co-trace deletion (default on) | implemented | `src/geometry/SurfaceCellTracing.cpp:5510` |
| Edge-port departure and vertex outflow follow | implemented, runtime unverified | `SurfaceCellTracing.cpp:2171`, `:1916` |
| Square map, rounded mean-value weights followed by rational elimination | implemented | `src/geometry/RegionSquareMap.cpp:351` |
| Four-sided disc: pentagon-triangle family, exact hub intersection | implemented | `src/geometry/FourSidedDiscQuadrangulation.cpp:299-311`, `src/geometry/PentagonTriangleSpokes.h` |
| Corner-side and disc domain refusals as typed reasons | implemented | `src/geometry/RegionCornerSides.cpp:22-28`, `src/geometry/RegionQuadMeshChain.cpp:89-97` |
| Region support location and lift certificate | implemented | `src/geometry/RegionQuadSupport.cpp:273`, called at `RegionQuadMeshChain.cpp:269-276` |
| Chained rim schedules | partial: opt-in, default off | `include/directional/pipeline/RemeshPipeline.h:172`, `src/pipeline/RemeshPipeline.cpp:13570` |
| Stitch and authoritative identity, cycle hashing | implemented | `src/geometry/PureQuadCompletion.cpp:181` |
| Completed-output lineage validation | implemented | `src/geometry/PureQuadCompletion.cpp:4445` |
| Final-surface validator (convexity, Jacobian, inversion) | implemented | `src/pipeline/RemeshPipeline.cpp:15499` |
| Completed-mesh quality thresholds | implemented as named soft misses, uncalibrated; not an accept gate | `src/geometry/SurfaceMeshOptimizer.cpp` (`SurfaceFinalValidationReport::softMisses`) |

The historical record lists Plane, MultiFaceSeam and CloseSheets as passing controls, with Cylinder, BunnyRandom and Vase unaccepted. No current production acceptance is inferred.

### Exactness audit

A successful local GMP calculation says nothing about what selected its input or which later writer supplies the mesh. These sites block an end-to-end claim.

| Site | Current operation | Required change on the strict route |
|---|---|---|
| `src/fields/CrossField.cpp`, `solve_power_field` | `Eigen::SimplicialLDLT` on a complex power system and floating fourth roots on the mesh-only route | Dispatch before extraction. Generate rational rays or import authoritative field data, then certify the connection |
| `src/geometry/SurfaceCellTracing.cpp`, `solve_bounded_disk_chart` (no factorization) | Bounded-disk interiors are placed by binary64 unit-weight sweeps, accepted only at an exact fixed point and certified exactly on the stored values; lattice nodes without an accepted boundary point are located exactly in the certified chart (`locate_bounded_disk_point`); the rejection evidence probe (`latticeUvCandidateProbes`) uses the same exact locator, so no floating chart inverse remains | The disk placement needs no further change here. Supplying an external field alone does not remove these risks |
| `SurfaceCellTracing.h`, `SurfaceCellTracing.cpp` | `SurfaceTracePoint` carries floating barycentrics. Continuation has a 4096-bit cap. Exits are exact rationals; the `2^52` exit grid was removed in 7f5d0b66a | Keep exact edge and face points throughout, compare unrounded event order and refuse before exceeding a bound |
| `SurfacePointSupport.h:101–104` and `SurfaceCellTracing.cpp:19895–19903` | Barycentric tolerance and UV proximity can affect support or clear an exact tag | Classify by exact zero sets and paired source keys. Reject conflicting observations |
| `src/geometry/RegionSquareMap.cpp` and `AssembledQuadMeshGeometry.cpp` | `evaluate_exact_source_point` accumulates rational coordinates then rounds to `Eigen::Vector3d`. `square_root_down` and `round_down` with `kWeightBits=32` approximate mean-value weights. Dense elimination and back substitution are rational for that surrogate system | Separate proposals from evidence. Replace dense solves on the strict path with direct constructions or bounded rational sweeps. Verify boundary order, every oriented triangle and the complete lift |
| `include/directional/authority/GridAutomorphism.h` | `LatticeTranslation` uses signed 64-bit addition and negation. Rotation can negate either component | Check representability before each operation or use arbitrary precision. Keep ordinary integer translations separate from branch residues |
| `src/geometry/SurfaceMeshOptimizer.cpp:2763,2933` | Floating nearest-axis alignment, sampled distances and fixed thresholds enter `report.accepted` | Recompute assigned-axis alignment, signed quality tests and overlay bounds on the selected product. Distinguish hard predicates from calibrated soft gates |

For `n` free chart vertices the existing dense square map allocates `n²` rational coefficients and can use cubic arithmetic operations, with variable operand widths. A factorization-free proposal still has to certify every element. Convergence, performance and chart injectivity are separate questions.

### Tolerance dispositions

Each tolerance reachable from the SurfaceCells route has one disposition. The rules follow `docs/DESIGN.md`: a floating threshold may shape a proposal, and an exact verifier must check the output before it becomes a claim or product (lines 68 and 285). It may not decide an exact event. D means diagnostic only: no read feeds control flow or product data. P means proposal heuristic, with a named exact verifier. X means the site decides an outcome that no exact check verifies. It becomes P with its verifier, or it is replaced by an exact rule on a named defect (E14-T05). The card is named in `E02-T09`. O means another card owns the site or it is outside the route. Validators and verifiers are never P, and a tolerance in an accept path is X. A site may be P only when the exact accept path (E02-T28) verifies its outcome and refuses a wrong outcome. The owning card records that verifier.

Proven D sites: `hash_combine_double` and the stage-digest helpers in `src/pipeline/RemeshPipeline.cpp` (their values reach only lineage flags, debug products, and serialized output), and `complex_structural_hash` and the transaction hashes in `src/geometry/SurfaceComplexSimplification.cpp`. The exact patch-cache bucket key in `src/geometry/PatchDescriptor.cpp` is not a tolerance site: a bucket hit is confirmed by exact dependency fields.

P sites are sizing and count policies, for example `compute_adaptive_target_size` (`src/geometry/AdaptiveTargetSize.cpp`), the periodic-annulus grid count in `build_periodic_annulus_phase_front_for_faces`, and the subdivision count in `recover_unique_field_aligned_source_quads`. Each is checked by `validate_completed_output_lineage` (`src/geometry/PureQuadCompletion.cpp`), which checks quad corner distinctness and lineage hashes exactly. The quad embedding is checked exactly by `quad_embedding_failure` in the same file. A quad with a corner that has no source lineage uses a floating orientation check (`floating_source_orientation_passes`) under a declared margin. That is the bounded rule for the corner, and E02-T30 keeps it. Its exact replacement is deferred (E14-T06). The P sizing sites are verified exactly for topology and for embedding of quads whose corners all have lineage.

`validate_source_authoritative_surface_mesh` (`src/validation/SourceAuthoritativeMeshValidator.cpp`) refuses an output face when two of its distinct corners lie within `source_position_tolerance` of each other (`CoincidentFaceCorners`). This tolerance can only refuse an output. It never accepts one that an exact check rejects.

Pipeline B arrangement comparators and membership keys in `src/geometry/SurfaceArrangement.cpp` were X sites owned by E02-T18. Under the exactness policy they are bounded sites owned by E02-T18. Their quantized keys (`llround` at 1e10 and 1e12 in comparators and dedupe keys) and their 1e-10 and 1e-12 equivalence merges stay until a named output defect shows that they merge distinct facts. Then the site is replaced by an exact comparison (E14-T05). The final verifier checks the arrangement output. Ties never break on a row index or halfedge id. Face-row keys use `SourceFaceTopologyKey`; vertex-row keys wait for E02-T20. Orders that only assign numbers (loops, ownership ordinals, cell and halfedge ids) are routed to E02-T21. The cyclic start of a fan (`startEdge`) is routed to E02-T19. The predicate tolerances in the same file are bounded under E02-T27, and each is replaced only on a named defect: the split-parameter merge (1e-10), the boundary coverage gap, `positionTolerance` with `embeddingValid`, and the wedge y test (`-1e-10`). The stage-digest quantization is D and is unchanged.

Canonical source order. `compute_source_canonical_order` in `src/authority/SourceCanonicalOrder.cpp` (declared in `include/directional/authority/SourceCanonicalOrder.h`) computes once from `V` and `F` a rank for every source vertex and the sorted-rank keys and ranks of every source face and edge. Vertex ranks follow the exact binary64 coordinates (signed zeros compare equal), refined by incident-face signatures until stable, so coincident vertices with distinct topology stay distinct. No row index takes part in any comparison. An unbroken tie between distinct vertex rows refuses with `AmbiguousSourceVertexOrder`, and two faces with one vertex triple refuse with `DuplicateSourceFace`. Rows remain locators, and `SourceVertexId` and `SourceFaceId` keep their row ordering. Decision sites do not use the canonical order yet. Those that still depend on row order can change the produce/refuse verdict, not only the geometry: for some coarse closed-around (tube) inputs, a renumbered copy of an input that produces can be refused.

### Integration sequence

1. Isolate exact admission, field generation and the selected backend. Prove there is no integration or factorization dependency on every strict route. Preserve legacy compatibility outside it.
2. Carry rational point and path witnesses through events and the cut arrangement. Verify restoration of the physical source including boundary and nonseparating rail banks.
3. Move fill preflight before schedule selection. Require the chosen count equations and bijective interval consumption before dispatching disk interiors.
4. Integrate only producers that satisfy the shared disk contract. The region quad-mesh chain feeds the pipeline only inside its declared domain. Extend it to physical boundaries, multiple components, marked carriers and complete overlays before considering it a production substitute outside that domain.
5. Verify the actual assembled result and each changed realization. Bind verification, quality, lineage and resource receipts to publication through all adapters. Run the adversarial and representative matrices before any default switch.

### Known gaps by area

**Disposition and degradation**
- No verifier-assigned tiers exist. Strict gates are binary. `DispositionTier`, `DegradationCertificate` and `OutputDisposition` are absent from `include/` and `src/`. The degraded producer is not implemented, so D2 is unreachable.
- `ReturnInputMesh` (`src/pipeline/RemeshPipeline.cpp:12939-12960`) returns the input triangle mesh as produced output (origin `InputMeshFallback`). It is outside the all-quad contract and has no certified disposition. Keep it outside strict dispatch.
- The whole-surface tracing alternative after a phase-front decline needs an explicit domain and the same plan-consumption proof before strict admission.
- Some completion errors collapse to aggregate codes. Factory `InvalidSourceAuthority` covers distinct causes. `InvalidFrontBoundaryAuthority` can lose cell and side locations when a helper defaults them to -1 (`src/geometry/SurfaceCellTracing.cpp:13468`).
- The completed checkpoint can report `AggregateCompletionValidationFailure` when there is no specific validation issue or rail error. Propagate per-measure discrepancies from the validation report.
- An earlier Vase run failed completion with `AggregateCompletionValidationFailure`. Its candidate quads are not accepted output, and the failure is separate from disc sizing. The historical report mentions a non-manifold stitched vertex, negative Jacobians and nonconvex quads (unverified).

**Product wiring and completion**
- With chained rim schedules (`SurfaceCellOptions::chainRimSchedules`, `RemeshPipeline.h:172`) on, the uniform producer declines every chained region (`src/geometry/SurfaceCellTracing.cpp:15184-15193`).
- Interior size grading is unbuilt, so chained schedules stay off. Grading on chained multi-face seams is open. Its owner is the region producer.
- Per-disc dispatch is not implemented. The phase-front cascade iterates source-topology regions (`src/geometry/SurfaceCellTracing.cpp:20860-20905`).
- Component dispatch is default-off, and the default route still owns rail inputs. Parallel component mode is opt-in (`src/pipeline/RemeshPipeline.cpp:18010-18016`). The aggregate identity-cache path runs only in that mode.
- The region quad-mesh chain feeds pipeline completion only inside its declared domain. Elsewhere ordinary completion runs. The chain has staged admission (`RegionQuadMeshChain.cpp:203,216,235,285`). A shared production ledger across all producers, adapters and verification is still required.
- Rail-topology refusals report stage `feature`, although a `rails` product is recorded at `RemeshPipeline.cpp:13146`.
- Source-grid activation conditions are visible in the completion branch. A configured recovery attempt must remain observable even if it fails.
- Verify preservation of cross-sheet rejection sites through each adapter.

**Region quad-mesh chain**
- The pipeline offers the chain only inside its declared domain: a closed layout of one component, four corner sides in every region and a positive side balance. It is not a substitute for ordinary completion outside that domain.
- Chain output used by the pipeline goes through completion lineage validation. A direct `build_region_quad_mesh` call does not run it. Chain lineage completeness requires vertex and quad lineage plus both cycle hashes. The target contract requires full lineage on every route.
- Schedules and corner sides are constructed before the first staged admission. Seam storage and mesh conversion have a demand term in `QuadAssemblyResourceAdmission.cpp`. Check actual peak allocations and intermediate arithmetic against those estimates.
- Support location costs O(Q × T). Size-aware support and certificate charges are not built.
- The ambiguous-source-sheet guard in support has not been reached by real input.
- Hard-feature and cut regions have no chain path. They are declined at CornerSides, so the chain's hard-feature scope is empty.
- Chain-local reason strings (`input-mismatch`, `count-overflow`, `mesh-unavailable`) are literals outside the enum name tables.
- Closed rims with no stop are not cut by corners and stay per-arc (unverified).

**Topology, rails and field transport**
- Artificial cuts need their own paired carrier inventory. Requiring all cuts to be hard edges would prevent opening smooth handles.
- Audit whether every periodic cut is represented as a chart boundary independently of the typed hard-feature set.
- A front occupying one carrier edge and ending at a junction vertex has no certificate. Its endpoint faces can come from two different hard edges.
- A boundary hard edge with one incident face publishes no transition record. The distinction from carrier mismatch is not enforced at every consumer.
- On a torus, pairing independent rail sides by source support cannot resolve differing discretizations.
- Historical torus slit sweep (unverified) — 181 of 216 single-edge barriers yield genus 1. The other 35 fail closed because a generator crosses the slit.
- Earlier Vase observation (unverified) — the cross field differed from the rim and support traces left the rim at 0.1 to 88 degrees.
- Earlier BunnyRandom observation (unverified) — source vertex 49 had numerator -1 with four port classes where five are expected. Whether the field or the port rule owns this is unresolved.
- Verify field alignment across regions for rail-grazing lenses and seam-collinear arcs.
- Singular-vertex interiority (`validate_region_interior_singularities`) is partial.
- Co-traced reverse pairs need a producer rule that picks one port owner per pair.
- Consumers cannot read the A4 fan potentials. None is published.
- Only source-boundary rails chain across vertices. Feature rails stay per arc.
- Periodic transport composition to the declared holonomy is partial.
- Tracing can enter a minimal component or approach a periodic orbit without an exact repeated state. Require explicit resource and unsupported-layout outcomes.
- Verify the unique owner for a separatrix lying exactly on a radial edge.
- Verify outflow checks during vertex transit against the follow rule at `SurfaceCellTracing.cpp:1916`.
- Ordinary grazing contact ignores the slide part of grazing segments (unverified).

**Identity, occurrence and quotient**
- Chain-level parity and multiplicity are not computed from logical sides. Raw child occurrences must collapse to logical sides (maximal cyclic, orientation-consistent runs in a region boundary).
- Face-authority keys hold the raw child arc, not the chain span. A span-alias lookup fails.
- Rail `sourceEdges` are still raw feature-map integers and must become typed `SourceEdgeTopologyKey` values.
- No trace-seam relation kind exists in the plan layer. A trace seam (two discs of one source region) must not be relabelled as a hard rail.
- Relations owned by an omitted region are not yet removed and recorded as the rule requires.
- Full chart-component membership identity is not separate from chart binding.
- A representative face need not lie in the occurrence's wedge. Fan completeness needs checked side anchors, winding-directed adjacency and a seam inventory. Face uniqueness alone is insufficient.
- Stitch and authoritative identities stay unset in the writer until patch-local authority exists. The ownership closure fills charts, regions and sheets.
- No produced seam relation has yet passed both occurrence-side checks and the turning-angle comparison.
- Stitch keys must be injective on original scoped nodes. Merging by numeric id, position or occurrence-set equality is not yet ruled out on every path.
- Seam certificates do not yet prove occurrence completeness for malformed schedules.
- Region-pair separation is not owned by the mesh stage on the emitted mesh. The check is open.
- A passing lineage gate proves that stored hashes match stored identities, not that the identities are correct.
- Direct-production exit evidence (permutation invariance, distinctness of coincident unrelated classes, exactly-once consumption of each relation) is not yet established.
- Reindexing an already built complex does not exercise a full arrangement rebuild after face-row permutation.

**Exact arithmetic and tracing numerics**
- Trace-time tolerances remain (`SurfaceCellTracing.cpp:12349,12912–12924,14230–14233`). Audit every path to the decisions identified in the [exactness audit](#exactness-audit).
- `SurfacePointSourceSupportResolver` decides support with a 1e-8 snap on binary64 barycentrics until E02-T31 removes it (`include/directional/geometry/SurfacePointSupport.h`). The final validator checks the support it produces.
- The arrangement keys edge parameters and face UVs rounded to 1e-10 and has no position check of its own (`make_node_key`, `src/geometry/SurfaceArrangement.cpp:491-516`). The final validator is the only check on its merges.
- Unverified: the wedge angle `acos(start·end)` (wedge block of `build_surface_cell_network` in `src/geometry/SurfaceCellTracing.cpp`) folds a reflex sector above 180° to its supplement. Trace continuation ranking and rail-alignment tests carry similar folds (see E02-T09).
- Measure exact width growth across traces, chart iterations and overlays. A bound on the width of an individual weight does not bound a rational solution.
- The final validator tests convexity exactly against the exact source face normal. For a quad without a source reference, commit 67c092220 refuses the verdict. The policy says this case is a bounded floating check under a declared margin (E02-T30). The refusal is a code follow-up under E02-T30, so the code and the docs differ until it lands. The per-quad check in the optimizer still reads the floating `quality.convex` (`src/geometry/SurfaceMeshOptimizer.cpp:1861`). E02-T30 owns that site. The agreement between the two tests is unmeasured.
- Edge parameters agree to one ULP but not bit-identically in 324 measured instances. Exact-equality consumers refuse them (unverified).

**Verification and diagnostics**
- Chart-authority tallies use process-global relaxed atomics in the validator hot path. Their cost and concurrency effect are unmeasured.
- The coverage index is same-face only. Distance across a shared edge is infinite, so support selection is inert.
- Interior-endpoint branch negatives are untested: differing parameters, interior-endpoint contacts, carrier mismatch, and both endpoints interior.
- Optimizer normal and field references read the representative face of corner 0 (unverified).

**Determinism and platform**
- Project targets set the contraction policy (see Build and toolchain). Third-party targets keep their defaults.
- Vase Linux and macOS embedding hashes differ with equal counts. The cause is undetermined (last observed).
- Relief classification is exact over its normalized inputs (`src/geometry/ReliefTopology.cpp`). The normalization divide and the 1e-14 watershed and root-selection comparisons remain floating (E02-T09).
- One legacy integer-mesher case (`segment_arrangement`, `src/meshing/GenerateMesh.cpp:330`) fails on macOS only. The cause is unresolved (unverified).
- Structural digests quantize values with `llround` at 1e10 (`src/geometry/SurfaceComplexSimplification.cpp:103-120`). They are same-artifact diagnostics. Identity is not derived from them.
- Semantic stage digests (`include/directional/pipeline/StageDigest.h`, schema v1) hash canonical stage content, not raw double bits. Comparable stages are source, source-labels, surface-cut-graph, feature and validation. Arrangement, simplification, completion and optimization are digested but not comparable until E14-T02. Global-topology-plan has no digest until E02-T22 and E14-T01. Linux and macOS agree on the comparable digests of both fixtures in `tests/StageDigestTests.cpp`. Windows is deferred to E01-T12. Cross-platform equality of digests is a diagnostic until E14-T04.

**Build and toolchain**
- Configure does not install GMP. A missing GMP or GMPXX stops configure with an error, on every platform. `--disable-gmp` in `setup.py` and `-DDIRECTIONAL_ENABLE_GMP=OFF` also stop configure, because the policy forbids them.
- `.github/workflows/linux-build-and-test.yml` runs on every push to the branch. It configures with GMP, builds only the test executables the push selects through ccache (restored from and saved to the Actions cache), runs the CTest configure and version checks, and runs the selected gtests through the Linux known-failure list. The selection and its rules are described under "Foundation test selection" below. Tier triggers, roles, the known-failure ratchet and budgets are defined in [the testing strategy §11](../tests/TESTING_STRATEGY.md#11-build-discovery-tiers-and-labels). The product corpus cases (`SurfaceCellDesignAcceptance`, `SurfaceCellDesignD4RimCensus`) are not foundation tests.
- After the build, the Linux foundation job runs `ci_selection.py labels`, which checks the test role labels against `cmake/test-roles.txt` (no unclassified or duplicate test, one role per test, every PR-tier role non-empty) and writes the per-role counts to the job summary.
- Foundation test selection: `.github/ci/smoke-selection.txt` names the smoke tests (one or two per test executable), and `.github/ci/targeted-map.txt` maps tracked source, include, test and cmake paths to executables and gtest filters; an entry marked `required` keeps its tests ahead of the budget cut (see Budget guard). `.github/scripts/ci_selection.py` builds the selection for a push from the paths changed since its base (a platform can pass `--targets` to build and run only some executables; the report names each entry it skipped), and writes a report that names each selected test and why it was selected. A path outside the map runs the smoke selection only, and the report says so. `ci_selection.py check` fails when a tracked code file has no map entry, and when a gtest suite defined in a mapped test source file is selected by none of that file's entries (entries marked `-` are exempt).
  - Base: the targeted selection diffs the push against the head of the newest successful push run of the same workflow on the branch whose head is an ancestor of the pushed commit. A failed or cancelled run is skipped, so its changes are targeted again on the next green push. The job reads the runs through the GitHub API with `actions: read`. When no such run exists, or the API cannot be read, the base is `github.event.before` (the parent of the head for a dispatch), and the selection report and a job warning name the fallback. Only push runs count as bases, so a dispatch run never becomes one. A successful run whose own base was a fallback is accepted, and its report names the fallback. `workflow_dispatch` takes an optional `base` input: a commit that is an ancestor of the run's commit overrides the automatic base, so an operator can re-run the targeted set of an earlier range. The selection report names the base and the reason for it.
  - Role filter: targeted tests are kept only when their role is PR-tier (`intent-smoke`, `contract-required`, `oracle-mutation`, `metamorphic`, `fuzz-replay`). Tests labelled `quality-benchmark`, `corpus-nightly` or `historical-diagnostic` are dropped from the targeted selection, and the report counts them. Smoke entries are not filtered.
  - Budget guard: before the tests run, `expand` estimates the test step from `.github/ci/test-durations.txt`, which holds each gtest's measured seconds on Linux and on macOS. Executables run in parallel with the job's worker count, so the estimate is the longest-first schedule of per-executable sums. The budget is 450 s on Linux and 480 s on macOS. On Linux the test step, a cold-cache build (about 20 minutes) and setup must fit the 30-minute timeout; the warm compiler cache shortens the build. Smoke tests are always kept. The other selected tests are taken in tiers while the estimate stays within the budget: first the required tests (map entries marked `required`, the end-to-end witnesses of a path, taken right after the smoke tests), then the tests the push adds (a `TEST`, `TEST_F` or `TEST_P` line in its diff of a changed test file), then the tests whose source the push changes in a changed test file (a test's source runs from its `TEST` line to the next one; a change above the first test changes them all), then the rest. Within a tier, tests are taken in name order, so map order does not change the cut. The report names each tier as the reason a test was kept, and says `DIRECT TESTS ALONE EXCEED THE BUDGET` when the added and changed tests alone do. A required test that does not fit is named as `REQUIRED TEST NOT RUN` in the report and in a job warning, apart from the general residual. An added test that no built map entry selects is named `ADDED TEST NOT SELECTED`. The rest are named as `RESIDUAL` in the report and in a job warning, are not run, and must be run locally before a card that depends on them is accepted. A test with no measured duration is estimated at 30 s and named in the report. Each value is the largest time of the test in the completed green CI runs that the file header names, per platform; a test no such run executed has no value. Regenerate the durations file from those runs' test reports when tests are added or their cost changes materially, with `ci_selection.py durations` (the file header gives the commands). The rules are checked by `.github/scripts/test_ci_selection.py`, which the Linux job runs before the selection.
- Run the selection locally from a configured build directory (`<dir>` is any scratch directory):
  ```
  python3 .github/scripts/ci_selection.py plan --paths <paths-file> --out <dir>   # or --base <sha> --head <sha>
  cmake --build <build> --target $(cat <dir>/executables.txt) -- -k 0
  python3 .github/scripts/ci_selection.py expand --out <dir> --build-dir <build> [--budget-seconds 480 --duration-column macos --jobs <n>]
  python3 .github/scripts/pr_gate.py --build-dir <build> --known cmake/<platform>-pr-gate-known-failures.txt \
    --report-dir <dir>/gtest --executables "$(cat <dir>/executables.txt)" --gtest-filter "$(cat <dir>/selected-filter.txt)"
  ```
- `.github/workflows/macos-windows-build-and-test.yml` runs the foundation selection on every push on macOS (Homebrew GMP), builds all six selected executables, and uses its own known-failure list. The Windows job (MSVC, vcpkg GMP, PARDISO off) is disabled (`if: false`) pending E01-T12, which must make it fit the 30-minute budget first. Its build of the library and `directional_compiled_api_tests` is the target list in `.github/ci/windows-build-targets.txt`, and its GMP install is cached by vcpkg version. On a cold cache the run was cancelled at the 30-minute timeout: the GMP install took 13m42s and the build was still at 79 of 127 steps after 15m25s. Verify the `exactArithmeticBackend=GMP` record and link-command checks in any external build separately.

**Testing**
- Fuzz evidence for the target contract is outstanding. The sanitizer jobs are foundation smoke jobs on every push. `.github/workflows/linux-sanitizer-build-and-test.yml` builds the library and `directional_compiled_api_tests` once under AddressSanitizer with UndefinedBehaviorSanitizer, and once under ThreadSanitizer, then runs a named smoke selection in each. They prove the sanitizer builds work and run; full-suite sanitizer runs are deferred with the full gate (testing strategy §11.4). The corpus tests stay out of the PR tier (testing strategy §4, §11.4).
- Establish open hard-rail route coverage and unequal rim lengths in direct runs. The smooth-rim receipt in `SurfaceCellDesignAcceptanceTests.cpp` is distinct from strict output acceptance.
- No mixed-component later-binding witness exists. A first-binding-only checker is not discriminated.
- Prefer deterministic work counters for gated resource checks. Keep wall-clock benchmarks separate.

**Quality and performance**
- Quality metrics do not gate acceptance. Each completed-mesh threshold that a mesh misses is recorded by name in `SurfaceFinalValidationReport::softMisses` (`src/geometry/SurfaceMeshOptimizer.cpp`). An independently calibrated quality profile and oracle for D0 are still missing, and the thresholds are uncalibrated and owner-governed. The optimizer wall-time observation is diagnostic and never enters acceptance. The immutable-rail size tolerance is 4x (`include/directional/geometry/SurfaceMeshOptimizer.h:564`).
- Known gap: accepted output with soft misses carries no D0/D1 disposition label yet, so nothing distinguishes Certified from QualityRelaxed. Owner: E03-T09.
- Feature fidelity is not part of the verdict: `featureMax` and `featureP95` are computed in `validate_final_surface_mesh` (`src/geometry/SurfaceMeshOptimizer.cpp`) but do not enter `report.accepted`. Owner: E02-T30.
- The sphere chain fixture (`tests/SurfaceCellTracingDisplayTests.cpp`) is census evidence. Historical reports disagree on threshold coverage. Require a fresh run with the metric version, measurements and decision predicates recorded together.
- Two-sided needle and lens cells in Vase have unresolved owners (unverified).
- Pairwise face intersection is O(Q²) with no culling and must run in full once Vase completes. The per-edge vertex extent is a full scan (`src/geometry/SurfaceArrangement.cpp:468`, :642 call `source_vertex_extent`. Cost unverified).
- Region location runs O(Q·T) box tests (unverified). The authority loop is O(V·Q). Whether to change it is undecided (unverified).
- Owner checks each build a chart transition graph (192 face rows and 288 edges for the sphere). Sharing needs owner equivalence first. Per-patch BVH, certificate matching and aggregation remain O(F) per call.
- Per-region work limits can accumulate even with the chain’s staged storage checks. Require a single request-wide cap for repeated attempts, parallel workers and the verifier.
