# Directional Surface-Cell Remeshing: Design

This document states what the certified all-quad remeshing capability must produce, the rules it must obey, and why. How the code is built today, its stage chain, and its open gaps are in [ARCHITECTURE.md](ARCHITECTURE.md).

## Contents

- [Purpose and scope](#purpose-and-scope)
- [Product contract and disposition](#product-contract-and-disposition)
- [Validation and verification](#validation-and-verification)
- [Scientific basis and algorithms](#scientific-basis-and-algorithms)
- [Canonical domain model](#canonical-domain-model)
- [Global topology and conformity](#global-topology-and-conformity)
- [Determinism and complexity](#determinism-and-complexity)
- [Design principles](#design-principles)

## Purpose and scope

Directional is a directional-field processing library, shipped as a C++ package and a Python extension module. This document covers one capability within it: remeshing a triangle surface, guided by a tangent cross field, feature edges and a target size, into a deterministic, source-attached, manifold pure-quad mesh. The design calls this path Pipeline B. The code implements it as the surface-cell backend.

- **Inputs:** triangle mesh, tangent cross field, features (hard rails), target size.
- **Output:** a source-attached pure-quad mesh, or a typed refusal with no partial product.
- **Discrete problem:** topology (curve network, regions, charts, quotient classes, conformity counts) is solved as graph and flow problems with exact arithmetic. Coordinates are not solved globally.
- **Cost rule:** no global coordinate linear system or factorization is solved. Interval assignment uses no integer program and no branch-and-bound. Global mixed-integer coordinate solving (Pipeline A) is not scheduled and is rejected from the default path.
- **Default backend:** Pipeline B is the design default. The code's default backend is still the legacy integer backend (see [ARCHITECTURE.md](ARCHITECTURE.md#entry-points-and-backend-selection)). The legacy backend is outside this document.

## Product contract and disposition

A result is certified only if it meets ten conditions: pure quads; explicit topology authority; distinct features and sheets; auditable support; exact-once relations; recomputed topology; unmodified plan; invariant identity; bounded work; calibrated quality.

### Acceptance

- A product is accepted only on immutable runtime evidence obtained through the production entry point. Compilation, focused test passes, diagnostic receipts, staged or unwired helpers, and census observations are candidate evidence only.
- A capability closes only when its authority is produced, consumed, independently verified and accepted. Accepting one verifier or producer slice does not accept the production package or a full authority chain.
- Each registered case runs exactly once. A missing, skipped, duplicate, abnormal, unexpected-pass or control-failure result is a failure. Process exit code 0 is not case success. A timeout is abnormal and is never a pass.
- Strict direct testing runs the surface-cell backend with fallback `Fail` and source-grid recovery off (`include/directional/pipeline/RemeshPipeline.h:181`). Legacy comparisons do not count.
- Design acceptance fixtures are Plane, MultiFaceSeam, CloseSheets, Cylinder, BunnyRandom and Vase. A strict pass requires a direct completed product, zero fallback, an all-quad mesh and face degree 4.
- Correctness precedes quality. Quality thresholds stay outside the correctness gate until calibrated against measured baselines.

Current acceptance status is in [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps).

### Output disposition

Each run ends in one typed tier, assigned by the independent verifier. Tiers only move down. Strict gates require D0.

| Tier | Name | Meaning |
|---|---|---|
| D0 | Certified | Pure-quad output passing all strict gates |
| D1 | QualityRelaxed | Valid output failing a quality threshold |
| D2 | LocallyDegraded | Output containing one or more degraded-producer regions |
| D3 | Partial | Output with omitted regions or an infeasible rail subset |
| D4 | DiagnosticOnly | Evidence only; not consumable as output |

Degradation is permitted only at four points: a quality miss (D1), a rejected region replaced by the degraded producer (D2), an omitted region (D3), and an infeasible rail subset (D3). Degradation is one finite, non-recursive substitution per region and is never retried. Stages A0, A1, A2a, A2a′, A2b, A5, A6, A7 and A9 have no degraded mode. A consumer cannot repair their failures.

Output origin is recorded as an enum (`include/directional/diagnostics/RemeshDiagnostics.h:42-47`).

### Catastrophic conditions

A catastrophic condition terminates the stage with a typed failure and publishes no product. The completed-product list keeps only earlier stages.

- Missing, foreign, mismatched or unbound source authority. Factory rejections return `InvalidSourceAuthority` with a unique site label (`src/geometry/SurfaceCellTracing.cpp:10037`). Recovery with foreign authority refuses with no partial product.
- Invalid incidence drops all cells. Forwarding an empty complex downstream is rejected.
- Torn hard-rail input (a non-rail hard edge, or hard edges cleared while chains remain) is rejected fail-closed with a typed site. A caller-set override that production never derives is not a valid witness.
- A missing feature rail gives `MissingFeatureRail`. A changed boundary loop gives `ChangedBoundaryLoop`.
- A non-manifold stitched vertex is refused. A stitched vertex is valid only if its incident quads form one edge-connected fan.
- Publisher rejection reports `PublishedProductRejected`, not a generic invalid-state code.
- Resource limits refuse before allocation, with checked arithmetic. Exact continuation magnitude is capped at 4096 bits (`kFieldExactContinuationMagnitudeBits`, `include/directional/geometry/SurfaceCellTracing.h:1246`). Above the cap the continuation declines with `BranchContinuationExactMagnitudeExceeded` (`include/directional/geometry/SurfaceCellTracing.h:161`). Triangulation work is capped at 2^28 exact predicate evaluations per region, reported as `WorkLimitExceeded` (`include/directional/geometry/RegionFillTriangulation.h:102`).

### Degraded producers

- The design defines one degraded producer. It consumes the unmodified boundary plan, emits pure quads conforming to the A3 breakpoints, is bounded and non-recursive, makes no quality claim, cannot itself degrade, and attaches a degradation certificate. Source-grid subdivision is a separate mechanism and is not the degraded producer.
- Producer declines are typed `NotApplicable`. Failures are typed `Rejected` and terminal. `NotApplicable` lets the dispatcher try the next producer. `Rejected` never falls through to a substitute (`include/directional/geometry/RegionQuadMeshChain.h:82-85`; classifier at `src/geometry/RegionQuadMeshChain.cpp:70`).
- Only domain declines may be `NotApplicable`: unsupported arc kind, unsupported contact node, turning not four quarter-turns, triangulation without corner sides, disc outside construction domain, odd boundary, non-positive side, and side beyond size bound. Null reasons and typed admission refusals are `Rejected`. An unlisted reason is a stop, never a default.
- Uniform and annulus producers must decline every planned region. They publish under an A3 receipt without consuming scheduled breakpoints. Only curved-disk regions with hard features read A3.
- Chained rim schedules become production only after an independent activation decision.

Implementation status of the degraded producer and of tier assignment is in [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps).

## Validation and verification

Producers validate at construction. Each stage's checked factory refuses invalid input before publishing, so a rejected product is never consumable. Stages reference only earlier immutable products and never write into them.

**Independent verifier.**
- `SurfaceProductVerifier::verify_records` (`src/pipeline/RemeshPipeline.cpp:8180`) takes immutable record views. It recomputes only elementary facts (incidence, shared support, cell ownership, side cycles, manifoldness, payload equality), emits a report, and never repairs, canonicalizes, substitutes, welds or mutates.
- The verifier is independent of producers. It shares only definitions: the position tolerance, the quad normal and the embedding predicate. A producer's decision procedure is never reused as verification.
- A verification report is clean only when it has no findings (`include/directional/pipeline/RemeshPipeline.h:1558`). Projection accepts only a token that exists when the report is clean. A successful result carries the exact report that authorized it.
- The source-authoritative validator (`src/validation/SourceAuthoritativeMeshValidator.cpp`) binds chart authority once per validation call. Per-vertex or per-face rebinding is a defect.
- Final output acceptance is `validate_source_authoritative_final_surface_mesh` (`src/geometry/SurfaceMeshOptimizer.cpp:2958`). It returns `SurfaceFinalValidationReport` with an `accepted` flag (`include/directional/geometry/SurfaceMeshOptimizer.h:227-228`). Its gate covers approximation, normal, field, size, angle and Jacobian bounds.
- Pure-quad completion checks manifoldness and Euler characteristic 2, and rejects a cell with two logical sides (`src/geometry/PureQuadCompletion.cpp:4219-4294`). Rejection reasons are a closed enum (`include/directional/geometry/PureQuadCompletion.h:43`).

**Numeric and predicate rules.**
- One position tolerance drives validator and completion contact tests: `max(geometric, 1e-12) * bbox_diagonal * 32` (`src/validation/SourceAuthoritativeMeshValidator.cpp:1091`).
- Corner incidence is exact. A terminal corner requires bit-exact one-hot barycentrics on both paired points. Incidence is never derived from floating barycentrics. Floating placement is provenance, never topological authority.
- Polygon predicates are order-invariant: the Newell normal and projection onto that plane, shared by producer and validator. Axis-aligned projection is not used.

**Refusal and test semantics.**
- Every failure carries a typed code and a site label naming the clause and entity. Sub-codes exist only for reachable predicates.
- The fallback policy defaults to `Fail`. `TryLegacy` is deprecated and maps to `Fail`. `ReturnInputMesh` is the only non-fail policy (`include/directional/pipeline/RemeshPipeline.h:91-96`). It returns a triangle mesh, which is outside the all-quad contract, so its disposition is unresolved (see [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps)).
- No epsilon, interpolant change, side-count relaxation, validator weakening, fixture special-casing, count-based ownership, positional sheet merging, timeout-as-correctness or post-hoc cell merging may satisfy a failure.
- A validator must accept valid input and reject each violation. A pass counts every failure before naming an owner. A validator that stops at its first hit reports only a lower bound.
- A post-processing fix-up that never fires on correct output is a second writer and is removed.

## Scientific basis and algorithms

Each technique below supplies one guarantee. Locations are `path:line` in the current tree.

- **Field topology is explicit data** (Vaxman et al., 2016). Period jumps, matchings, singularity indices and holonomy are first-class discrete data. Transport is never inferred from geometry or a selected representative. Face charts, isolation sheets and source-topology regions are separate authorities. A cycle-closing relation must equal the exact composed transport along the selected path; a non-identity residual is a conflict, never a fallback. Singularity ports derive from the field index and are owned once. Implemented by `FieldTransportAtlas` (`include/directional/authority/FieldTransportAtlas.h:877`; `transport()` at `src/authority/FieldTransportAtlas.cpp:3440`).

- **Transport algebra** (MIQ, Bommes et al., 2009). Transitions are T(p) = R90^r p + t with r in Z4 and t in Z2^2. Implemented as `GridAutomorphism` (`include/directional/authority/GridAutomorphism.h:82`): rotation and shift are distinct typed fields, `compose` applies the right operand first, and `inverse()` is defined. Zero rotation is an ordinary value, not a special case. Route steps are `TransitionStep` and `CanonicalRoute` (`include/directional/authority/CanonicalRoute.h:23,64`), pairing source-edge topology with an optional interior transition. Route effort is the sum of absolute step efforts, never the signed sum. MIQ's integer-rounding solver is not used.

- **Exactness boundary** (QEx, Ebke et al., 2013). Numeric inputs are sanitized once, by `InputConditioner` (`src/pipeline/InputConditioner.cpp`), the only stage permitted to change values. Source authority afterwards validates and canonicalizes but does not change values. Topological decisions use exact predicates on `FieldExactRational` (`include/directional/authority/FieldTransportAtlas.h:461`, GMP-backed). Connectivity comes from explicit relations, never world-space coincidence. Corner occurrences remain separate from quotient vertices.

- **Global before local conformity** (QuadWild, Pietroni et al., 2021). All shared boundary subdivision counts are decided once, globally, before any region commits cells. Owned by `GlobalConformityPlan` (`include/directional/geometry/GlobalConformityPlan.h:153`). Baseline production counts are positive, region incidence sums are even, and the solution is an exact minimum T-join (`minimum_t_join_cardinality`, `src/geometry/GlobalConformityParityGraph.h:35`; called from `src/geometry/GlobalConformityBaseline.cpp:593`). Target-size counts are partition-stable: floor(2^64 times the run metric) per equal-metric run, by exact integer root.

- **Combinatorial field tracing** (Ray and Sokolov, 2014). Inflow and outflow are resolved per triangle combinatorially, so traces never cross. Branch decisions use exact barycentric signs; face disagreement is a typed rejection, never a tie-break. Grazing rule: a trace on an edge that both faces drive toward the same endpoint slides there in one step (`resolve_field_edge_port_slide`, `src/geometry/SurfaceCellTracing.cpp:2195`), unless the edge is a hard rail. Vertex owners are elected by geometry alone. An owner with no outflow follows the field by the existing edge rules: cross, or slide along a mutual radial edge. Continuation is `resolve_field_branch_continuation` (`SurfaceCellTracing.cpp:555`). Interior exits round to the dyadic grid n/2^52 (`field_dyadic_interior_exit_parameter`, `SurfaceCellTracing.cpp:537`; `kFieldDyadicExitFractionBits = 52`, `include/directional/geometry/SurfaceCellTracing.h:1257`). Changing 2^52 is a design change. Arrivals at singularities are classified by `classify_field_aligned_singularity_arrivals` (`SurfaceCellTracing.cpp:6870`). An ambiguous arrival fails closed. Traces end only on contact with a singularity, a rail or an existing trace. The network container is `FieldAlignedCurveNetwork` (`include/directional/geometry/SurfaceCellTracing.h:610`).

- **Motorcycle-graph region decomposition** (Eppstein et al., 2008). Each trace stops at first contact, giving a canonical partition. Disc-region authority comes from `SurfaceCutGraph` (`include/directional/geometry/SurfaceCutGraph.h:397`; candidate classes at `:40`), derived from source topology and the traced network before any region exists. Closed index-free surfaces are first completed to a cellular embedding. Termination is conditional: the counting argument assumes walks on an existing quad mesh, and tracing a triangle-mesh field admits limit cycles. Crash-on-contact and the perpendicular branch family handle the known case; a field without that property yields a quadrangulability disposition. Region count is a quality objective, never a validity condition.

- **Interval assignment as a flow problem** (Campen et al., 2015; Heistermann et al., 2023). Opposite cell sides must carry equal counts: a sparse integer system with coefficients in {-1, 0, 1}. The baseline solves it as an exact minimum T-join plus canonical refinement, with no integer program and no branch-and-bound. The framed schedule uses exact Bi-MDF refinement with fixed bound M = 2 (`src/geometry/GlobalConformityExactSolver.cpp:20`). Counts are per arc. Merging per-edge counts into chains requires a chain contract.

- **Exact combinatorial coordinates** (Gillespie, Sharp and Crane, 2021). Source support is one tagged kernel, `SourceSupportKind` = {Vertex, Edge, FaceInterior} (`include/directional/authority/SourceSupport.h:38`). Identity is typed and exact: same vertex, same canonical edge, or same face key. There is no cross-kind coercion, and no quantized key defines identity. Interior witnesses exist only for 0 < p < 1. p in {0, 1} is a vertex. Point-to-support resolution uses a barycentric tolerance of 1e-8 (`include/directional/geometry/SurfacePointSupport.h:101,104`). This is a tolerance in a support decision and conflicts with the no-tolerance rule; see [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps).

- **Injective interiors without optimization** (Floater mean-value weights; Fu et al., 2021 survey). Region-to-square maps use positive mean-value weights computed from exact source positions (`include/directional/geometry/RegionSquareMap.h:65,98`; `evaluate_exact_source_point`, `src/geometry/AssembledQuadMeshGeometry.cpp:68`). The certificate requires strictly counterclockwise triangle images and strictly ordered boundary images (`ImageNotStrictlyPositive`, `src/geometry/RegionSquareMap.cpp:437`). Together these prove injectivity by a degree argument. Quadrilateral disc interiors use closed-form placement. `quadrangulate_four_sided_disc` (`src/geometry/FourSidedDiscQuadrangulation.cpp:417`) builds a grid for equal opposite sides and a pentagon-triangle layout for unequal sides. Other inputs fail with a typed error. Injectivity and distortion are separate concerns with separate mechanisms.

- **Quadrangulability is a checked precondition** (Campen et al., 2019; Shen et al., 2022). Field admissibility is verified once at transport and carried as a certificate (`FieldTransportAtlas::quadrangulability()`, `FieldTransportAtlas.h:913`). Infeasibility discovered downstream is treated as over-constraint or discretization, not as a property of the input.

- **Quad embedding predicate.** A quad is embedded only if it is simple in its own Newell plane and its area vector lies within 60 degrees of the summed source normal (`quad_embedding_failure`, `src/geometry/PureQuadCompletion.cpp:505`; cosine test at about `:591-597`). Boundary-only completion keeps the balanced split when all its quads embed.

- **Discrete turning constraints.** For each singularity-free region, the sum over corners of (2 - gap) equals 4 (discrete Gauss-Bonnet). Separatrix counts have the parity of 4 - k for a singularity of index k (Poincaré-Hopf). A pure-quad disc with one interior +1/4 singularity and a singularity-free interior forces rim turning of -270 degrees, so it needs at least three extra irregularities.

- **Other ingredients.** Intrinsic mollification (Gillespie et al.) changes values and is therefore confined to the pre-A0 conditioner. The integer edge coordinates it yields are the exact identity carried afterward. Local heuristics (Instant Meshes; FlowRep) supply proposals and quality scores only, not topology authority. Only FlowRep's network-selection principle is carried over. Edge lengths on a straight piece are length times the mean of 1/h, exact and additive under collinear subdivision. Breakpoint placement uses ceiling weights so every positive run receives at least one unit.

### Rejected alternatives

| Alternative | Why rejected |
|---|---|
| Global mixed-integer coordinate solve (MIQ-style rounding) | One re-solve per integer variable; the default path keeps integer variables out of all linear systems |
| Bi-MDF flow as the production interval solver | The T-join baseline is cheaper and exact; Bi-MDF is used only on the framed path, which needs an upstream frame certificate |
| Tutte barycentric embedding for quad disc interiors | An exact solve adds premise checks and bit growth; closed-form placement suffices |
| Principal matching as topology authority | Aliases field topology; transport must be explicit data |
| Absolute gauge pin on face gauges | Consumers use only Z4 differences; an absolute pin constrains nothing |
| Binary64 normal-based branch selection | Changed answers under added normal components and scaling; replaced by an exact rule |
| Epsilon or tolerance in topological decisions and certificates | Exact ties are undecided or fail closed; no tolerance may enter a certificate |
| Proximity merge, world-space weld or point equality for vertex identity | Proximity and equal coordinates are not identity; only certified equivalences merge |
| Quantized or rounded keys as source identity | Source support is an exact tagged kernel; quantized keys cannot define identity |
| Trace termination by length budget | Length carries no information about termination; it cuts an arc that bounds no region |
| Trace stop on self-contact | Same-face, same-branch visits lay parallel segments and never cross |
| Post-hoc side pairing across independently built regions | Shared subdivisions must be decided globally before local producers commit |
| Post-hoc rail pairing, world-space welds, proximity seam closure | Not identity or topology authority; seams are closed only by checked seam certificates |
| Instant Meshes proximity extraction as topology authority | Not semantic topology; quad-dominant acceptance rejected |
| Perceptual or quality score as validity | Validity (injectivity, embedding) is separate from distortion |
| Sign-only orientation test | Noisy near 90 degrees; replaced by a normal-cone test |
| Axis-aligned projection for polygon validity | Misclassifies folded quads; Newell-plane projection is used |
| Coons or index-uniform grid targets | Failed 20 fixture cases |
| Strip DP replacing the field-driven ladder | Replaces field structure with an arbitrary quadrangulation |
| Endpoint-rate proxy for edge-port attachment | Fails on obtuse faces and depends on vertex numbering |
| Fail-closed on no-outflow vertex owners | Leaves a fixture red; the owner follows the field by edge rules |
| Hard-rail branch comparison via face-gauge difference | The face-gauge term makes it invalid; rail placement is coordinate-rigid |
| Hole repair, largest-island selection or n-gon output (AutoRemesher-style) | Incompatible with pure-quad authority at any tier |
| Summed or per-stage admission budgets | Separate admissions double the allowed budget |
| Gate threshold relaxation or validator weakening to pass | Quality policy is an owner decision; oracles must not be weakened |
| Hash, ordinal or representative face as source authority | Authority must be a typed exact producer result |
| Literal refusal at the per-patch writer (rejects every completed patch) | Replaced by a zero-means-unset rule |
| Raising the sliver threshold to reject needles | No observed cell is classified by it; not justified |
| Relaxing sliver or needle cells via width epsilon or rail suppression | Not permitted |
| Source-grid subdivision as the degraded producer | A separate mechanism |
| Validator weakening, fixture special-casing, count-based ownership, generic substitution, positional sheet merging, seam welding, timeout as correctness | Never permitted to satisfy a failure |

## Canonical domain model

Paths are relative to the repository root.

### Identity

- Typed semantic IDs are `authority::SemanticId<Tag>` (`include/directional/authority/AuthorityIds.h:173`). Aliases include `SourceVertexId`, `SourceFaceId` (:219), `SourceComponentId` (:222), `IsolationSheetId`, `TopologyRegionId`, `FieldChartId`, `NetworkNodeId`, `NetworkEdgeId`, `NetworkArcId` (:235), `SingularityPortId`, `TraceId`, `HardRailId` (:239), `CellId` (:240) and `QuotientClassId` (:291). Each has a fixed extent. Out-of-range construction yields a `DomainError` (:63, :73).
- Composite identities are dedicated classes: `OccurrenceId` (`AuthorityIds.h:250`, built by `from_cell_corner(CellId, canonicalCornerRole)`), `SourceEdgeTopologyKey` (:331), `PeriodicRelationId` (:381), `SourceFaceTopologyKey` (:437, three sorted `SourceVertexId`s) and `ConformitySpanId` (`include/directional/geometry/GlobalConformityPlan.h:30`, wraps one `NetworkArcId`).
- Cross-domain conversion is a named, checked function, never numeric coincidence.
- **`SourceFaceId` is a row locator, not an identity.** It is a checked `SemanticId` built from a source-face row index with `from_index`. Its `index()` is a representation-leaf projection, "never a semantic identity" (`AuthorityIds.h:208-209`). `SourceTopologyRegions` keeps it "only as a checked matrix-row locator" and takes region, component and sheet identity from row-independent member authority (`include/directional/geometry/SourceTopologyRegions.h:125-127`). Face identity is `SourceFaceTopologyKey`. Authority APIs such as `FieldTransportAtlas::transport` (`include/directional/authority/FieldTransportAtlas.h:928`) still pass `SourceFaceId` row values. Identity comparisons use the member authority, never the row.

Semantic identity holds only source-invariant facts. Equality never reads handles, hashes, container order, addresses, storage rows or emission position.

| Entity | Semantic identity | Not identity |
|---|---|---|
| Occurrence | `(CellId, canonical corner role)` | storage row, coordinates, sheets, hashes, positions |
| Quotient class | sorted unique set of member `OccurrenceId`s | roots, smallest member, hashes, ordinals |
| Source face | `SourceFaceTopologyKey` | source row number |
| Source entity (wedge) | (component, edge or vertex fan, field chart) | face chart |
| Chart component | sorted unique typed members (source component, isolation sheet, source face topology key) | persisted ordinal, hash, representative face, first-member shortcut |
| Span | its first arc (`ConformitySpanId`) | chain record |
| Vertex (output) | minimum certified (region, local-vertex) origin | source patch 0, positions |
| Stitch | canonical kind, values, topology regions, isolation sheets, support faces | |
| Periodic relation | carrier identity (kind, topology, interior id) | transports or action |

- Raw row indices, memory positions, feature-map integers, stage-local node ids, region ids (which depend on face order) and emitted vertex indices are distinct identity domains. Mapping between them requires proof of injectivity and scope.
- Labels such as `<row>/<sheet>` and hash values are equality handles or diagnostics only. Output hashes fold typed collection sizes and are not a canonical order.
- Identity survives copies, merges and renumbering. Derived caches reuse the owner or key constructors.

### Source support

- `authority::SourceSupport` is `std::variant<SourceVertexSupport, SourceEdgeSupport, SourceFaceInteriorSupport>` (`include/directional/authority/SourceSupport.h:35`). Support equality compares the typed payload, not coordinates.
- An edge parameter of 0 or 1 canonicalizes to a vertex. A source-entity classifier maps barycentric value exactly 1 to a vertex, exactly 0 to a canonical `(lo, hi)` edge pair, and anything else to a face interior.
- Corner support names an entity, not a point. Equal support does not prove point equality.
- `SurfaceTracePoint` is `{int face; Eigen::RowVector3d barycentric; optional<ExactSourceEdgePoint> exactEdgePoint}` (`include/directional/geometry/SurfaceCellTracing.h:91`). Its barycentrics are face-relative. The exact edge witness is producer provenance and becomes identity only when exact-bound.
- Exact paths are `authority::ExactSourcePath` (`include/directional/authority/ExactSourcePath.h:48`), a vector of pieces with a canonical-form predicate.
- `SurfaceSharedBoundaryInterval` (`SurfaceCellTracing.h:1767`) uses exact rational ordinals. Final front intervals are unit width. Piece-local breakpoints may be fractional.
- Source topology is owned by `SourceTopologyRegions`. Its `matches_source_faces` (`include/directional/geometry/SourceTopologyRegions.h:160`) is the row-to-topology predicate. A face count is not authority. A topology region tuple (region id, component, Euler characteristic, boundary-loop count, face and sheet membership, boundary edges, isolation seams) is compared whole, never by hash.

### Charts and transport

- `SourceProjectionChart {FieldChartId chart; SourceFaceTopologyKey face}` (`include/directional/geometry/SurfaceCellOwnership.h:122`). Two faces may share an inner chart id; the full chart is the pair.
- `CornerWedgeFaceBinding {face, sheet, chart}` (`include/directional/pipeline/RemeshPipeline.h:786`). Equality requires all three fields. A wedge binding carries no branch rotation.
- `LocalLatticeState::branchRotation` is source-local. It is bound per corner and never subtracted across regions.
- `CanonicalRoute` (`include/directional/authority/CanonicalRoute.h:64`) is one canonical sequence of `TransitionStep`s. It keeps the lexicographically smaller of the observed and reversed signed steps. `oriented_steps()` gives the observed traversal.
- A periodic relation id hashes the carrier identity, not the transports (`periodic_relation_id`, `CanonicalRoute.h:101`).
- Carrier route (reciprocal provenance) and placement transport are distinct values. Placement transport is the cut-domain map between paired endpoint placements.
- `SurfaceHardRailFieldTransition {edge, firstFace, secondFace, firstToSecond}` (`SurfaceCellTracing.h:1835`) is keyed by one source edge. It has no route-level tau.
- Relation kinds: `SurfaceOccurrenceRelationKind {OrdinaryFront=0, HardRail=1, Periodic=2, SingularityPort=3}` (`RemeshPipeline.h:759`). `SurfaceQuotientEdgeRelationKind {Ordinary, HardRail, Periodic}` (:1159). `OrdinaryFront` relations are owner-less. `HardRail`, `Periodic` and `SingularityPort` carry semantic owners.

### Certificates and producer outcomes

- `ProducerOutcome<T, Failure>` = `std::variant<NotApplicable, Produced<T>, Rejected<Failure>>` (`include/directional/geometry/SurfaceCellTracing.h:2470`). A producer is exactly one of the three. Mutable success or attempt flags beside it are forbidden. Domain declines map to `NotApplicable`. All other failures, including admission refusals, map to `Rejected`, which keeps the stage, reason and record. A rejected outcome carries no partial payload.
Certificate, outcome and refusal-enum inventories with their locations are in [ARCHITECTURE.md](ARCHITECTURE.md#certificates-outcomes-and-refusal-enums).

### Occurrence and quotient

Products and producers are kept separate:

- `SurfaceOccurrenceComplex` (`RemeshPipeline.h:997`), built by `SurfaceOccurrenceComplexProducer` (:1032).
- `SurfaceQuotientProduct` (:1292), built by `SurfaceQuotientProducer` (:1356).
- Embedding and verification are further products. Verification derives geometry, field alignment, topology and quality from independent authority. Output hashes and emitted order are never the semantic oracle.

Rules:

- **Single writer.** One producer owns each semantic fact. Downstream stages never repair upstream products.
- Occurrence-to-cell map is built only from actual cells, after unique-ID and region validation. Lookups happen only after the complete domain partition is checked.
- Checks are per occurrence. A `HardRail` quotient class may span regions. No check requires one region or one chart per class.
- Each occurrence's region is that of its actual cell. The expected map comes from the actual phase front, never from submitted occurrence records.
- The quotient builder rejects duplicate, conflicting, unowned or nonreciprocal relations, and requires each relation to be consumed exactly once.
- Each owned relation yields exactly one certificate and one consumption row, even when its endpoints are already joined. Each row is `Joining` (endpoints in different components when consumed) or `CycleClosing`. Joining rows form the deterministic selected forest.
- Classes are the transitive closure of verified owned relations. Each class roots its selected paths at its smallest member, as evidence only. Ledger invariants: certificate, consumption and owned-relation counts match; ids biject; every joining row is in the forest.
- Transport by kind: `OrdinaryFront` is always identity. `HardRail` is the exact selected placement transport. `Periodic` is the semantic action or its inverse.
- Closed view: nodes are class ids, faces are classed quads, and edges are keyed by sorted incident-side sets so parallel edges do not collapse. Closed requires each side in exactly one two-sided edge.
- Arrangement nodes intern by `ScopedNodeKey = (node key, topology region, authority scope)` (`src/geometry/SurfaceArrangement.cpp:525`). Scope is the vertex fan for vertices and the sheet for face interiors.
- Chains: two or more `Mandatory` arcs head-to-tail through two-incidence nodes with one rail id. Stops are singularity-port, feature corner and junction, hard-feature edge end, and corner-product nodes (`derive_mandatory_chain_stop_nodes`, `src/geometry/GlobalConformityBaselineSupport.cpp:537`).
- Seam certificates are keyed by (region, seam-edge key) and oriented from-sheet to to-sheet. No relation owns one.

Implementation gaps in this model are in [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps).

## Global topology and conformity

### Authority separation

Four authorities are kept separate and are never aliased by numeric value:

| Authority | Owns | Does not decide |
|---|---|---|
| Source region | Connected component of the source dual graph with hard-feature edges omitted (`build_source_topology_regions`, `src/geometry/SurfaceCellTracing.cpp:11285`) | Sheets, charts |
| Isolation sheet | Local sheet label per face; reciprocal sheet certificates across seams | Region membership |
| Field chart | Transport domain of the cross field | Region or sheet identity |
| Quotient class | Membership in an equivalence class of occurrences | Anything by coordinate, hash, row or cache equality |

- Region merging uses component labels only. Two faces join a region across any non-hard-feature two-face edge, regardless of sheet (`raw_share_component`, `SurfaceCellTracing.cpp:11360`). The sheet predicate (`raw_compatible`, `:11314`) is not used for merging.
- An inter-sheet edge inside a region is an internal isolation seam. It is recorded in `SourceTopologyRegions` (`include/directional/geometry/SourceTopologyRegions.h`, `internalIsolationSeamTopology_`), not as a cut arc, region boundary or plan edge.
- Hard rails and features are region and chart barriers. They are never isolation-sheet authority.
- Component labels are ingress authority. They are not re-derived from triangle connectivity, and one component may span several regions.
- Quotient equality across a seam is established only by the checked seam certificate. Coordinate, lattice, point, row, scheduler, representative-sheet, hash or cache equality never creates occurrence or class equality.
- A wedge never crosses a hard rail or region boundary.

Rejected: sheet-aware region merging (sheets are isolation authority, not topology; a sheet mismatch becomes an internal seam instead); relation-kind labels as protection (a periodic-kind label would leave hard-rail carriers unprotected); per-face wedges for separatrices (a separatrix can lie on a mesh edge).

### Curve network and region derivation

- Arc kinds are closed: `GlobalTopologyArcKind { Mandatory = 0, Trace = 1, Cut = 2 }` (`include/directional/geometry/GlobalTopologyPlan.h:30-34`).
  - `Mandatory`: source edges that must lie on a region boundary (hard features and rails).
  - `Trace`: traced separatrix arcs. The only kind a region corner accepts.
  - `Cut`: cut sub-arcs owned by a trace-crossed cut edge.
- Regions are walks over arcs with port, T, singular and contact nodes, built by `build_regions` (`src/geometry/GlobalTopologyPlan.cpp:973`).
- The curve network has one node per source vertex. Chains join only at nodes with exactly two incidences.
- A vertex where a hard rail ends at a boundary is a corner. A terminal one-carrier contact is distinct from a multi-carrier through-junction. The boundary stop applies only to through-junction transport.
- Edges with incidence other than two are skipped before hard-feature classification (`include/directional/geometry/SourceChartTransitions.h:753-756`). A one-face boundary edge publishes no transition, so carrier absence and carrier mismatch are distinct outcomes.
- Every trace is branch-consistent, ends at a typed event, and each intersection is an explicit node. Traces end only on rails, features or singularities.
- Corner sides are computed by `RegionCornerSides` (`src/geometry/RegionCornerSides.cpp:111-114`). A non-`Trace` arc yields `UnsupportedArcKind` (`unsupported-arc-kind`).
- The curve-network stage is closed: ports are typed and uniquely owned, boundaries and hard features are mandatory graph authority, branch-consistent tracing is intrinsic and exact, and termination is typed.

### Single-writer scheduling and hard rails

- Each hard rail has one breakpoint sequence fixed before any region is built. Producers cannot insert, remove or reorder breakpoints.
- Hard-feature authority derives from one typed feature map. Rail vertex chains, terminal contacts, open chains and closed chains are produced by the same rail-building functions. Checks against projections of the same product are not independent evidence.
- Terminal contact owner is the rail producer, built from curve-network vertices.
- Singularity ports derive from the field index and are owned once. A port's separatrix trace is deleted when another arrival realizes it uniquely. Ambiguity is a typed failure and is never re-traced.
- Overfull hard-feature incidence (more than two per edge) is unrealizable and is rejected. Every `TriMesh` is built through `set_mesh` (`include/directional/core/TriMesh.h:331`). Injected edge tables that disagree with the faces are rejected (`:348`).
- Quotient edges carry the rail relation kind. Protection is read from a separate typed attribute (`hardFeatureProtected`, `src/pipeline/RemeshPipeline.cpp`).
- Every rail edge must lie on a region boundary as a `Mandatory` arc, or the plan is refused (`MandatoryEdgeNotOnAnyRegionBoundary`).
- A rail interior vertex is admitted as an endpoint only with exactly two hard spokes on chain edges, an outer vertex of its end step, and no contact.
- Hard-rail chains: closed-chain edges must equal the hard-feature edge set; open-chain edges must be a subset of it.
- Rails, singularity supports, spokes, proposals and rail-joining supports are untouched by optional-support pruning. Protected endpoints are hard-rail endpoints, singularity endpoints and degree-three-or-more junctions. Any removal that changes a protected degree is vetoed.
- Mandatory edges with two or more terminal cuts are refused (`MandatoryEdgeTerminalOrderUnresolved`).
- Slide edges are withheld from cuts until slide-start cuts exist (`SurfaceCutCandidateClass::TraceSlideCarrier`, `src/geometry/SurfaceCutGraph.cpp:326`).

### Field quadrangulability precondition

- Singularity class count must equal `4 - index`. Ports are classified face by face. Incidences join across radial edges by the transported branch. A mismatch is a typed refusal (`SingularityPortClassCountMismatch`, `FieldTransportAtlas.h`).
- Cellularity must be established before completion. Otherwise `CellularityNotEstablished` is refused at the cut-graph stage.
- Rotation-system inconsistency is a typed refusal (`RotationSystemInconsistent`).
- Each cell's boundary must be simple. Repeated boundary nodes are non-disk (`RepeatedBoundaryNode`). Same-cell twin halfedges and bridge excursions are non-disk.
- Each edge of the assembled complex is used exactly twice. Otherwise assembly refuses (`OpenOrNonManifoldEdge`, `src/geometry/CertifiedQuadComplexAssembly.cpp:315`).
- Pure-quad filling of a boundary is not guaranteed. Some four-sided boundaries (for example side counts (3,1,1,1) and (4,1,2,1) with regular corners) have no pure-quad filling and must be refused with a typed reason.

### Holonomy

- Periodic transport must compose to the declared holonomy around every owned cycle.
- Gauge pinning: a two-face edge is pinned unless it is a hard-feature edge or its faces lie in different regions. Regions are components of the same-component non-hard dual graph. On a connected pinned graph, the gauge is fixed up to one Z4 shift per region. Same-region membership is necessary but not sufficient for pinning.
- A region's transport domain is the region cut along its non-separating hard-feature barriers. Isolation seams are not barriers.
- A barrier edge between two barrier tips is slit in the cycle basis. A generator crossing the slit fails closed (`HandleGeneratorCrossesSlit`, `src/authority/FieldTransportAtlas.cpp`).
- Each source region's typed inventory includes its Euler characteristic, boundary loops, face and sheet sets, and boundary and isolation seams. Regions compare by this full inventory (`SourceTopologyRegions.h`). Reference fixtures: Plane, MultiFaceSeam and Vase have Euler characteristic 1; Cylinder 0; CloseSheets and BunnyRandom 2.

Implementation gaps for this section are in [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps).

## Determinism and complexity

### Determinism rules

Each rule needs a permutation, platform or tie-break test. A rule without one is an open gap (see [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps)).

- **Semantic identity only.** Canonical order is a tuple of typed semantic identities (source component, topology region, cell, edge, vertex, side). Hashes, addresses, thread and completion order, and source or output row order never participate. Raw structural hashes are same-artifact diagnostics; equal hashes do not prove equal topology. Only a validated canonical semantic digest may express invariant identity.
- **Total orders at every choice.** Sort keys are totally ordered. An ID key is injective or ends in a unique tie-break. A row-derived tie-break fixes one row order only and is invalid. Corner face selection takes the minimum admissible row (active faces are sorted ascending; the first match is the minimum). Angular gauge order is a strict weak order by counter-clockwise angle in [0, 2 pi).
- **Index-stored results.** Component results are read by index, never by completion order. Concurrent diagnostics are written as one complete string per insertion. Serial and parallel runs produce bitwise-identical feature output, including signed zero.
- **Exact arithmetic for topology.** Products hold no doubles. GMP rationals and dyadic values are used throughout, and doubles appear only in receipts and diagnostics. Certificate parameters are exact rationals: a double barycentric is not equality authority. Straddle and wedge decisions use exact rational signs. Edge attachment uses the exact along-edge rate in both incident faces, not the sign of one vertex weight.
- **Exact tie rule per topology choice.** FMA contraction and library tie order can flip a topology choice. Every such decision records an exact tie rule. A tolerance never decides an exact tie.
- **Test shuffles** use a fixed-seed Fisher-Yates on `std::mt19937`, not `std::shuffle`, whose order is implementation-defined.
- **One definition per predicate.** A geometric predicate has one production owner. A checker that re-implements it drifts. Test oracles are the exception and stay independent.

**Platform and FMA splits, in order:**
1. Compute the exact answer first. Never tune a tolerance to make platforms agree.
2. Randomize unspecified library tie order before blaming numerics. A count that varies across processes is an order defect.
3. Localize with bit-exact per-stage digests, excluding noise carriers (stages that hash exact double bits or upstream digests).
4. Pin only values the executing platform produced. Record other platforms; do not pin them.

**Numeric constants in force:** containment 1e-10; determinant floor 1e-18; corner separation max(1e-12, 1e-9 x target size); trace equality 1e-10; rebind tolerance 1e-8, which must not admit distinct occurrences. Structural digests quantize values with `llround` at 1e10 (`src/geometry/SurfaceComplexSimplification.cpp:103-120`). These digests are same-artifact diagnostics, not identity keys. Dyadic rounding is integer-only (ties to even) and is applied in one producer that all consumers replay.

Implementation gaps for these rules are in [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps).

### Work budgets and complexity

**Charge model.** An exact operation on operands u and v is charged before it runs at (1 + |u|)(1 + |v|), where |w| is the numerator plus denominator limb count. A reduction of w costs (1 + n)(1 + d). Sign, zero and equality tests are free. Schedule and boundary steps stay unit charges. The support limit is `kRegionQuadSupportWorkLimit = 2^30` (`include/directional/geometry/RegionQuadSupport.h:94`). Unit-step budgets do not measure big-number arithmetic and are not a valid bound.

**Demand admission.**
- Demand is computed before the stage allocates. An uncomputable demand is a stop condition.
- Demand derives from the members the producer stores. A count from another representation undercounts.
- Demand arithmetic is checked. Overflow reports `CountOverflow`.
- On refusal, admitted totals and stage counts are unchanged.

**Ledgers and exhaustion.**
- Each recursive or combinatorial producer uses one shared work ledger with a monotone progress measure (`GlobalConformityWorkLedger`, `include/directional/geometry/GlobalConformityPlan.h:70`).
- Exhaustion mid-construction makes the remaining regions non-constructible and is reported as typed partial omission. Exhaustion before any region is built is a catastrophic stop.
- A timeout is never correctness evidence. Per-stage observables print before each stage.

**Algorithmic rules.**
- Per-element checks index collections by filter key. Rescanning a mesh-sized collection per element is memory-bound.
- Immutable source structures (source-binding check, projection BVH, chart transition graph) are built once per graph, not per query.
- Verifier topology is a single O(n log n) pass over edge-to-cell and vertex-to-edge maps. It runs on every production pass.
- Chart authority is computed once per validator call.
- Cell sorts use decorate-sort, not per-comparison key rebuilds.

## Design principles

1. **Single writer.** Each semantic fact has one producer. Downstream stages consume immutable earlier products and never repair, canonicalize or weld them.
2. **Closed outcomes.** Every producer returns exactly one of `NotApplicable`, `Produced` or `Rejected`. Every failure carries a typed code and a site label. An unlisted reason is a stop, never a default.
3. **Fail closed.** A refusal publishes no partial product. The default fallback policy is `Fail`. No refusal is converted into a legacy or input-mesh result within the strict contract.
4. **Exact arithmetic boundary.** Values change once, in input conditioning. Topological decisions use exact predicates. No tolerance decides a topological choice or enters a certificate.
5. **No positional identity.** Identity is semantic and source-invariant. Equal coordinates, rows, hashes, handles, container order and emission position never create identity or equality.
6. **Explicit transport.** Field transport (rotation in Z4, translation in Z2 squared) is explicit data. It is never inferred from geometry or a representative face.
7. **Global before local.** Shared subdivision counts are decided globally before any region commits cells. No post-hoc side pairing, world-space weld or proximity closure.
8. **Independent verification.** The verifier recomputes elementary facts from immutable records and never reuses producer acceptance. It rejects and never repairs, canonicalizes or recovers a representative.
9. **Total orders.** Every sort key is total, ending in an injective ID or a unique semantic tie-break. Results do not depend on thread, row, hash or address order.
10. **Bounded work.** Demand is admitted before allocation with checked arithmetic. Exhaustion is typed. A timeout is never correctness evidence.
11. **Explicit, one-step degradation.** Degradation occurs only at the four permitted points, is a single non-recursive substitution per region, and is assigned by the verifier. Tiers only move down. Strict gates accept only D0.
12. **Oracles are not weakened.** Expectations come from authority, never from the record under test or the producer's formula. A known-red test stays discovered and red. A test whose fixture cannot prove its precondition is redesigned, not relaxed.

## Known gaps

The open items for each area of this design are listed once, in [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps).
