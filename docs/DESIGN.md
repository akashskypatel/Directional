# Exact, field-guided surface quadrangulation

This is the target contract for Directional's library and applications (Pipeline B). [Architecture](ARCHITECTURE.md) distinguishes it from the experimental `SurfaceCells` backend and the current `LegacyInteger` default. Enabling GMP or selecting `SurfaceCells` alone does not meet this contract.

## Contents

- [Purpose and scope](#purpose-and-scope)
- [Product contract and disposition](#product-contract-and-disposition)
- [Exact arithmetic and input representation](#exact-arithmetic-and-input-representation)
- [Field, transport and singularities](#field-transport-and-singularities)
- [Canonical domain model](#canonical-domain-model)
- [Global topology and conformity](#global-topology-and-conformity)
- [Local construction and surface attachment](#local-construction-and-surface-attachment)
- [Validation and verification](#validation-and-verification)
- [Determinism and complexity](#determinism-and-complexity)

## Purpose and scope

Given an arbitrary triangulation, construct a new surface mesh whose faces are quads, whose edges follow a tangent cross field, and whose boundaries and hard features reproduce the source polylines. A user can supply the field or request one from the mesh. Input triangle pairs, a rectangular layout, UV coordinates, a particular genus and a pre-existing quad grid are never prerequisites.

The construction traces directions **on the source**, cuts the resulting arrangement into disks, schedules shared subdivisions once, fills locally and glues by explicit relations. It never integrates a field to global integer coordinates, rounds a seamless parametrization, or factors a floating-point system. Integer counts, exact matching, integer root comparisons and discrete rotations remain useful. Exactness describes computations on specified inputs. It cannot make incompatible geometric constraints feasible.

### Input domain

1. Accept finite indexed triangles. Check indices, duplicate simplices, repeated corners, unused vertices, zero area, edge multiplicities, vertex links, orientability and geometric intersections before building a tangent bundle. Record a consistent orientation and any face permutations with inverse maps. Distinguish invalid data from unsupported surfaces.
2. The embedded output contract covers compact oriented triangulated 2-manifolds, component by component, with or without boundary, holes or handles. An interior vertex link is one circle and a boundary link one interval. Arbitrarily close disjoint sheets stay distinct. An edge with three incident faces, a bow-tie link, non-orientable gluing or a nonincident intersection cannot pass this contract as supplied. Report the witnesses. Splitting fans, welding, perturbation, mollification or deleting components would define a different input and needs an explicit conversion with provenance.
3. Take positive target lengths `h` in source units, feature edge keys and pinned corners. Freeze the sampling rule for variable `h`. Source boundary edges and user hard edges are mandatory. Optional sharp-edge detection compares **oriented** face normals against a declared threshold, retaining dot-product sign before squaring. Record which edges were supplied, detected or soft. A smooth-looking bend on a protected polyline is still a bend.
4. Freeze the field model, constraints, quality profile, deterministic tie rules and work limits. A hard constraint has priority over soft alignment and sizing. Conflicting hard requirements, such as exact horizontal alignment of a diagonal rail in a fixed axis-aligned field, require a witnessed refusal. Never silently rotate the supplied field, drop the rail or relax a threshold.

**Existence check.** On any admitted surface, sharing the midpoint of each source edge and joining the three midpoints of each triangle to its centroid gives three quads per triangle. For oriented `(a,b,c)` one is `(a,m_ab,g,m_ca)`, with the other two obtained cyclically. This rational construction preserves every source edge as two segments and covers the triangle exactly. It proves a useful structural baseline and supplies a test oracle. It gives no field, singularity or size guarantee and cannot stand in for a successful remesh. Even a single triangle with all three boundary counts fixed to one has no all-quad filling.

## Product contract and disposition

A strict request publishes one complete, verified D0 mesh or a typed failure with no mesh. If an extended candidate would qualify only for D1–D3, retain that diagnosis even when the strict caller cannot receive its geometry. A mesh includes the oriented four-corner cycles, exact source points, edge paths, face coverage, feature correspondence, field and size evidence, selected geometric realization and verification report. Floating display coordinates are a projection of this product. A bare OBJ cannot carry the entire certificate.

The extended result model follows the [testing strategy](../tests/TESTING_STRATEGY.md). These are **target** dispositions. Callers must explicitly permit a non-strict product. Retain every cause and assign the worst applicable tier.

| Tier | Condition | Publication |
|---|---|---|
| D0 Certified | Complete, all structural and hard constraints pass, direct producers, every required calibrated quality gate passes | Strict product |
| D1 QualityRelaxed | Complete, structurally valid, named soft quality misses | Extended only |
| D2 LocallyDegraded | Complete, structurally valid, a declared substitute filled at least one region | Extended only, with substitution certificates |
| D3 Partial | Nonempty verified subset after explicit regional omission or localized rail infeasibility | Extended only, scoped to the retained surface |
| D4 DiagnosticOnly | No independently verifiable permitted product | Report only |

A producer returns exactly one of `NotApplicable` (outside its declared domain), `Produced` or `Rejected` (terminal for that dispatch). Only a decline permits the next strict producer. A preflight domain restriction belongs before scheduling. A violated committed schedule, wrong source binding or missing proof is never a decline. Only the extended disposition layer can commission one bounded, non-recursive substitute for an eligible regional construction failure. It consumes the unchanged schedule and must pass all structural and hard gates. Source-grid recovery, input triangles, legacy integration and partial intermediates are never substitutes.

For D3, remove entire explicitly identified regions, record every removed owner and relation, classify exposed sides as new subset boundaries, and reverify links, coverage, rail fragments and topology against the induced subdomain. Never hide a failed gluing by removing its evidence. If localization or a manifold subset cannot be proved, publish nothing.

**D4 conditions** are invalid or unbound input, unsupported mandatory domain, unresolved field or plan, global infeasibility, broken authority or incidence, violated hard constraints, unverified geometry or provenance, exhausted global resources, arithmetic failure, cancellation, internal error, or failure of every applicable construction with no verifiable subset. A merely disallowed D1–D3 candidate retains its tier. Distinguish a proved contradiction from an unsupported constructor, an unresolved comparison and a budget stop. Each failure names the stage, invariant, affected keys, expected and observed facts and, where applicable, the exceeded bound. A rejected producer publishes no partial product.

### Acceptance

Run the production entry point with `SurfaceCells`, fallback `Fail` and source-grid recovery disabled. Check executed path, lineage and independent oracle, including the absence of hidden substitution. Run Plane, MultiFaceSeam, CloseSheets, Cylinder, BunnyRandom and Vase plus the representative matrix in the testing strategy. A skipped, missing, duplicate, timed-out or abnormal case is no pass. Diagnostic receipts and helper successes cannot close a production gate. Uncalibrated quality measurements are observational and cannot establish D0 readiness.

## Exact arithmetic and input representation

Use integers and reduced rationals with positive denominators. Decode finite binary input as its exact dyadic value, canonicalize signed zero and reject NaN and infinity. Parse decimal text exactly when that is the declared input format. Record any prior conversion, including decimal-to-binary import. The certificate is relative to the values actually admitted. Exact arithmetic cannot recover digits lost before ingress.

| Quantity | Authoritative representation or test |
|---|---|
| Incidence, multiplicity, branch, count, winding | Checked integers, arbitrary precision where necessary |
| Positions, barycentrics, intersections, chart vertices, interpolation | Binary64 views with declared bounds. Exact rational tuples where the final verifier or the same-edge exit order reads them (see Exactness policy) |
| Orientation and order | Determinant sign, rational cross multiplication, explicit equality case |
| Length and angular decisions read by the final verifier | Squared norms and sign-aware products. For radicals use exact algebraic signs or outward rational enclosures with refinement. Producer lengths, angles and thresholds are binary64 values with a declared bound |
| Display, timing and plots | Derived values with no path back to incidence, acceptance or ordering |

A square root of a rational need not be rational. For `s ≥ 0`, compute `m = isqrt(floor(2^(2p) s))`. Then `m/2^p ≤ sqrt(s) < (m+1)/2^p`. Check equality by squaring. Overlapping enclosures require refinement, an exact equality/sign procedure or a typed indeterminate result. A declared rational surrogate can define a proposal metric. Keep it distinct from the real metric used in a claim. No tolerance, fixed dyadic snap, rounded root, floating eigenvector or exact conversion of an already rounded intermediate decides an exact event.

### Exactness policy

Producers build the product in binary64 or in a declared bounded precision. Their predicates use cheap, certified filters. Exact arithmetic is required only where a wrong answer makes the output invalid and the final check cannot catch it. The finished product passes one exact or certified verification before publication. A product that fails is refused with a typed reason. It is never published as silently invalid output.

Each exact rule names the invalid output it prevents, and why the final check cannot catch that output. Each rule belongs to one class.

| Class | Rule | Scope |
|---|---|---|
| Exact | Decide exactly, or refuse with a typed reason. | The final verifier: manifold and disk checks; overlap and embedding; orientation signs of quads whose corners all have lineage; source ownership of output vertices; index, count and integer range checks; exact decoding of admitted input. Identity keys that merge source points, because a wrong merge can still pass the final position check; a point merges with a source feature only through the coincidence rule below. The order of two trace exits on one edge, always compared exactly, on their published points, because a rounded tie can merge two exits and leave a crossing unrecorded that the final check does not see. Exits are not snapped to a grid; they are published on source features only through the coincidence rule below. |
| Bounded | Use binary64 or a declared approximation. A value that helps build the output is checked by the final verification. | Seeds, sweeps and chart proposals; walk, branch and continuation choices; arrangement and phase-front predicates within the declared bound; the coincidence of a chart point with a source feature within its threshold below; feature sharpness and relief thresholds; sizing metrics; quality measures and their thresholds; export approximations; orientation of quads with a corner that has no lineage, under a declared margin. |
| Deferred | Not required for release. Keep the check as a diagnostic or a later refinement. | Row-permutation invariance of output; canonical output numbering; cross-platform bit identity of products and digests; exact orientation for quads with partial lineage; exact replacement of an existing tolerance site that has no demonstrated output defect. |

Two rules apply to every bounded value. First, it has a declared error bound. The bound is scale-relative, named, and recorded with the product. Second, it never decides a topology or identity fact alone. The coincidence rule below is the one exception, and it is stated there. One bounded acceptance remains: a quad with a corner that has no lineage is refused when its floating orientation against the source normal is negative beyond the declared margin. No exact check is available for that corner until the deferred exact orientation (E14-T06) is built.

### Coincidence within rounding

Chart points come from binary64 inputs and binary64 constructions, so a lattice node, a side exit or a chart point can lie a rounding distance from a source vertex or edge that it coincides with. Such a point is published on that feature, under these rules.

- **Threshold.** A source vertex or edge `f` has the threshold

  `t_f = min( 2^14 DBL_EPSILON L_f + 4 DBL_EPSILON X_f , 2^-20 h_f )`

  where `L_f` is the largest longest-edge length of the candidate triangles that contain `f` (both triangles of an edge, the fan of a vertex), `h_f` is the smallest altitude of those triangles that have positive area (infinite when there is none), and `X_f` is the largest Euclidean norm of the source coordinates of `f` (zero for chart-only tests). The constants:
  - `2^14 DBL_EPSILON = 2^-38` times `L_f` is the local rounding unit. Every altitude of a triangle is at most its longest edge, so the absolute 1e-12 clamp that the earlier uniform producer applied to barycentric coordinates is a distance of at most `1e-12 L`; the unit covers it with a factor of 3.6. The unit covers `2^15` first-order binary64 roundings of size `L`, each at most `DBL_EPSILON / 2` of it. Measured offsets in the reported cases were about `DBL_EPSILON / 4`, that is `2^-16` of this term.
  - `4 DBL_EPSILON X_f` is four ulps of `X_f`: the error that binary64 source coordinates, each at most `DBL_EPSILON / 2` of its magnitude, carry into the chart. It is the only term that grows with the coordinate magnitude.
  - `2^-20 h_f` caps a snap at one millionth of the smallest altitude of the triangles that contain the feature. It binds only when the aspect ratio `L / h` exceeds `2^18`, so triangles of ordinary shape never reach it, and it keeps a sliver's width from being crossed by a snap.
- **Agreement.** A threshold depends only on the feature and on the candidate triangles that contain it, and minima and maxima do not depend on order. Two triangles that share an edge therefore compute the same threshold for that edge, the same nearest-feature decision and the same published exact point, so no crack, duplicate vertex or flipped quad can come from a snap. The cap is per triangle because its minimum runs over every triangle that contains the feature: a snap is at most `2^-20` of each of their altitudes.
- **What the cap protects.** A snap moves a point by at most the threshold of the feature it publishes on. For each triangle with a vertex `v` as a corner, the line through the opposite edge is one altitude from `v`, and the threshold is below `2^-20` of that altitude, so a snap to `v` cannot cross that edge. A snap can cross a line only when the feature lies within its threshold of that line, which is a gap at the scale of the threshold; the snap merges such a gap, and the final verifier checks the output.
- **Published point.** (A) A candidate vertex within its threshold publishes the nearest one, ties to the lowest source id. (B) Otherwise a candidate edge whose perpendicular foot lies within the edge threshold publishes the nearest foot, ties to the lowest edge, and a foot within a vertex threshold publishes that vertex. (C) Otherwise the point is published as it is. The published point is located in the closed candidate triangle that contains it, the least rank winning among those triangles. Rank is the producer's existing order: the active face order for the uniform producer, and the sorted vertex key for the periodic and bounded-disk producers.
- **Exits.** Breaks on one side whose side parameters differ by at most `2^-38` are one exit, published once at the midpoint of their cluster. The rule is a rule on side parameters, so it is invariant under reversing the side. It is the parameter form of the earlier 1e-12 rule, which the unit covers. A side end publishes its node's corner point and is refused before it is snapped if it is too wide.
- **Stops.** Two traced stops strictly inside one triangle, on opposite sides of one struck chord, with no other stop between them on the chord, and within the threshold of that triangle (the triangle as its only candidate), are one four-way crossing at the midpoint of the two stops. A triangle with a boundary, sharp or singular corner is not used, and neither is a stop whose contact node is a singular point or an endpoint of a boundary or sharp edge. Every comparison is exact.
- **Width and guard.** A published point is never wider than the exact continuation bound. A foot that would be wider is not published, so its edge is not used. The guard `ExactBarycentricRoundingChangedPattern` remains as an invariant on the binary64 barycentrics of a published point.
- **Scale and position.** The thresholds are relative to the local size. A mesh scaled by a power of two gives exactly scaled decisions, and a mesh scaled by another factor, such as 0.01 or 1000, gives the same decisions up to the rounding of its scaled coordinates. The thresholds depend on lengths and altitudes only, so rotation and mirroring leave them unchanged. Far from the origin the only added term is `4 DBL_EPSILON X_f`, so the threshold loses the precision the coordinates have lost and no more: at coordinates `10^6` times the local size, that term is about `10^-9` of the local size.
- **Exactness.** Every comparison is exact: each threshold is converted to an exact square. The decision and the published point are a deterministic function of the exact point and the candidate geometry.
- The absolute 1e-12 clamp on barycentric coordinates and the 1e-12 parameter merge of the earlier uniform producer are removed. The unit in the threshold covers both.

This is the Bounded class with one stated exception. A bounded decision here decides that a point coincides with a feature, which is an identity fact. It is allowed because the decision is the input's own representation error, the published point is exact, and the final verifier checks the output. A crossing between two exits within the rounding unit is not separated by the chart representation, and the final verifier checks the topology of the output.

## Field, transport and singularities

### An exact cross without normalized vectors

On oriented triangle `(a,b,c)` let `N = (b-a) × (c-a)`. For a supplied nonzero tangent representative `d` use the four rays

```text
d,   N × d,   -d,   -(N × d).
```

Ray scale is immaterial. A declared projection of a raw vector `u` uses `d = (N·N)u − (N·u)N` and rejects zero. An input claiming four exact rays must agree up to positive scale and cyclic order. For sampled, approximate frames, explicitly choose a representative and reconstruct the other rays under a recorded import policy, reporting discrepancies. Preserve or reject prescribed matching and singularity data explicitly. Do not silently infer them from a convenient representative.

For mesh-only generation a factorization-free proposal is a finite set of tangent rays per face from the incident edges, rail tangents and rational combinations in a face basis. Reduce equivalent crosses. Seed by hard constraints and a deterministic order, then perform bounded local sweeps that strictly decrease a declared exact energy, for example weighted squared sine mismatch across non-barrier hinges plus soft feature error. For neighboring candidates use the minimum squared sine over matched axes after hinge unfolding. Sum once per hinge. A change of candidate must update every incident term. Use rational weights and certified comparisons. A sweep produces a candidate, with no global optimality or realizability guarantee. Validate its matchings, indices, ports and final alignment just as for an imported field.

### Connection and holonomy

Across a regular shared edge, fix one directed tangent `e` on both faces. In face `f` compare directions in the oriented hinge frame `(e/|e|, (N_f × e)/|N_f × e|)`. Identifying these frames unfolds the hinge. Compare unit rays by dot products in this frame with certified radical comparisons. If matching is to be generated, choose the nearest oriented branch, resolving exact ties by a declared gauge-independent ordering of physical ray pairs on the canonically directed adjacency. Store the reverse as the inverse. A hard crease separates the two field domains unless an explicit transition is prescribed.

Let `r_fg` send branch label `i` in `f` to `i+r_fg mod 4` in `g`. Relabeling by `i'_f=i_f+s_f` changes it to `r_fg+s_g−s_f`. A loop sum is gauge invariant. Check reciprocal edges, contractible regular loops and a generating set on the punctured, cut surface, including handle and boundary cycles. Compare each with its declared monodromy. Nonzero monodromy around a singularity or handle is possible. Keep integer winding lifts separately, since reduction modulo four loses full turns. The field connection labels branches. It does not supply a translation or a globally integrable coordinate map.

If local lattice charts are used, their placement transitions are `T(p)=R^r p+t` with `R(x,y)=(-y,x)`, `r ∈ ℤ/4ℤ` and **`t ∈ ℤ²`**. Applying the right operand first,

```text
(r,t) ∘ (s,u) = (r+s mod 4, t + R^r u)
(r,t)^−1      = (−r mod 4, −R^(−r) t).
```

Check intermediate ranges including negation. Compare based cycle products in the same frame (or by conjugation under a frame change). A seam can have nonzero period. Two routes to the **same placement** must agree there, including any fixed-point constraint. Distinguish this from transporting a branch around a loop. Neither matching nor placement alone authorizes gluing.

### Index budget

Define `k` as the signed winding of the fourth-power field around a positive small loop in an oriented local trivialization extending over the disk. The cross index is `k/4`. Specify the interpolation across faces or the lifted branch turns that define that winding. Check it by counting signed ray crossings with a half-open endpoint convention, including the frame changes. Samples and residues alone do not determine a lift. In the convention that continuing a positive ray around the loop advances its label, require the returned label shift to equal `k mod 4`. Invert stored transitions first if an adapter uses the opposite convention. For a prescribed isolated quad singularity the target valence is `4−k`. Validate the actual cyclic port classes, branch transport and realizable fan. Index alone does not prove the sampled traces realize those ports.

For a quad surface let `q(v)` count incident quad corners. From `4F=2E_int+E_boundary`, `Σq=4F` and `V_boundary=E_boundary`,

```text
Σ_interior (4 − q(v)) + Σ_boundary (2 − q(v)) = 4χ,
χ = V − E + F = 2 − 2g − b    per connected orientable component.
```

Use the actual cut copies and their incident sectors when applying this to a patch. At a boundary vertex of graph degree `d_v`, `q=d_v−1`. On a closed component the prescribed numerators sum to `4χ` if all defects are prescribed. On a disk with one interior valence-three vertex the boundary contributes **3** quarter turns. Three quads around a triangle centroid realize this exactly. A regular four-corner grid would demand **4**. Declare and check any extra defects allowed by the field policy. Never infer them from a parity correction.

A signature check is a necessary consistency test for the requested layout. Existence results for seamless maps have their own hypotheses and do not certify a particular trace graph, feature schedule or embedding. See [Shen et al. on prescribed holonomy](https://cims.nyu.edu/gcl/papers/2022-Holonomy-Signature-Parametrization.pdf).

## Canonical domain model

These rules apply to both the phase-front and region constructions. Code names identify existing representations and their limits. Paths are relative to the repository root.

### Identity

- Typed semantic IDs are `authority::SemanticId<Tag>` (`include/directional/authority/AuthorityIds.h:173`). Aliases include `SourceVertexId`, `SourceFaceId` (:219), `SourceComponentId` (:222), `IsolationSheetId`, `TopologyRegionId`, `FieldChartId`, `NetworkNodeId`, `NetworkEdgeId`, `NetworkArcId` (:235), `SingularityPortId`, `TraceId`, `HardRailId` (:239), `CellId` (:240) and `QuotientClassId` (:291). Each has a fixed extent. Out-of-range construction yields a `DomainError` (:63, :73).
- Composite identities use dedicated classes such as `OccurrenceId` (`AuthorityIds.h:250`, built by `from_cell_corner(CellId, canonicalCornerRole)`), `SourceEdgeTopologyKey` (:331), `PeriodicRelationId` (:381), `SourceFaceTopologyKey` (:437, three sorted `SourceVertexId`s) and `ConformitySpanId` (`include/directional/geometry/GlobalConformityPlan.h:30`, wraps one `NetworkArcId`).
- Cross-domain conversion is a named, checked function, never numeric coincidence.
- **`SourceFaceId` is a row locator, not an identity.** It is a checked `SemanticId` built from a source-face row index with `from_index`. Its `index()` is a representation-leaf projection, "never a semantic identity" (`AuthorityIds.h:208-209`). `SourceTopologyRegions` keeps it "only as a checked matrix-row locator" and takes region, component and sheet identity from row-independent member authority (`include/directional/geometry/SourceTopologyRegions.h:125-127`). Face identity is `SourceFaceTopologyKey`. Authority APIs such as `FieldTransportAtlas::transport` (`include/directional/authority/FieldTransportAtlas.h:928`) still pass `SourceFaceId` row values. Identity comparisons use the member authority, never the row.

Semantic identity holds only source-invariant facts. Equality never reads handles, hashes, container order, addresses, storage rows or emission position.

| Entity | Semantic identity | Not identity |
|---|---|---|
| Occurrence | `(CellId, canonical corner role)` | storage row, coordinates, sheets, hashes, positions |
| Quotient class | sorted unique set of member `OccurrenceId`s | roots, smallest member, hashes, ordinals |
| Source face | `SourceFaceTopologyKey` | source row number |
| Source entity (wedge) | (component, oriented fan sector with side anchors, field chart) | face chart |
| Chart component | sorted unique typed members (source component, isolation sheet, source face topology key) | persisted ordinal, hash, representative face, first-member shortcut |
| Span | canonical oriented member sequence, stops and scope | first arc alone without a checked span map |
| Vertex (output) | certified quotient class with complete origins | source patch 0, positions |
| Stitch | canonical kind, values, topology regions, isolation sheets, support faces and scoped origins | hash alone |
| Periodic relation | carrier identity (kind, topology, interior id) | transports or action |

- Raw row indices, memory positions, feature-map integers, stage-local node ids, region ids (which depend on face order) and emitted vertex indices are distinct identity domains. Mapping between them requires proof of injectivity and scope.
- Labels such as `<row>/<sheet>` and hash values are locators or diagnostics only. Resolve collisions by comparing the full keys. Output hashes fold typed collection sizes and are not a canonical order.
- Identity survives copies, merges and renumbering. Derived caches reuse the owner or key constructors.

### Source support

- `authority::SourceSupport` is `std::variant<SourceVertexSupport, SourceEdgeSupport, SourceFaceInteriorSupport>` (`include/directional/authority/SourceSupport.h:35`). Support equality compares the typed payload, not coordinates.
- Validate rational barycentrics first, all nonnegative with sum exactly one. Two zeros give a vertex. One zero gives the opposite edge with endpoints in canonical order and parameter equal to the coefficient of the high endpoint. Three positive weights give a face interior, with weights permuted into the face key's order. Record orientation separately. Reverse an edge by `t ↦ 1−t`.
- A point requires the support **and** exact parameter or barycentric tuple. A support alone can contain infinitely many points. Matching points across faces additionally requires certified adjacency and compatible fan or sheet scope. Even point equality does not create an occurrence relation.
- `SurfaceTracePoint` is `{int face; Eigen::RowVector3d barycentric; optional<ExactSourceEdgePoint> exactEdgePoint}` (`include/directional/geometry/SurfaceCellTracing.h:91`). Its barycentrics are face-relative. This current double-based carrier needs an exact point for every case in the strict path. Never reconstruct one by a tolerance search.
- Exact paths are `authority::ExactSourcePath` (`include/directional/authority/ExactSourcePath.h:48`), a vector of pieces with a canonical-form predicate.
- `SurfaceSharedBoundaryInterval` (`SurfaceCellTracing.h:1767`) uses exact rational ordinals. Final front intervals are unit width. Piece-local breakpoints may be fractional.
- Source topology is owned by `SourceTopologyRegions`. Its `matches_source_faces` (`include/directional/geometry/SourceTopologyRegions.h:160`) is the row-to-topology predicate. A face count is not authority. A topology region tuple (region id, component, Euler characteristic, boundary-loop count, face and sheet membership, boundary edges, isolation seams) is compared whole, never by hash.

### Charts and transport

- `SourceProjectionChart {FieldChartId chart; SourceFaceTopologyKey face}` (`include/directional/geometry/SurfaceCellOwnership.h:122`). Two faces may share an inner chart id; the full chart is the pair.
- `CornerWedgeFaceBinding {face, sheet, chart}` (`include/directional/pipeline/RemeshPipeline.h:786`). Equality requires all three fields. A wedge binding carries no branch rotation.
- `LocalLatticeState::branchRotation` is source-local. It is bound per corner and never subtracted across regions.
- `CanonicalRoute` (`include/directional/authority/CanonicalRoute.h:64`) is one canonical sequence of `TransitionStep`s. It keeps the lexicographically smaller of the observed and reversed signed steps. `oriented_steps()` gives the observed traversal.
- A periodic relation id hashes the carrier identity and needs collision checks against the full carrier (`periodic_relation_id`, `CanonicalRoute.h:101`).
- Carrier route (reciprocal provenance) and placement transport are distinct values. Placement transport is the cut-domain map between paired endpoint placements.
- `SurfaceHardRailFieldTransition {edge, firstFace, secondFace, firstToSecond}` (`SurfaceCellTracing.h:1835`) is keyed by one source edge. It has no route-level tau.
- The current `SurfaceOccurrenceRelationKind {OrdinaryFront=0, HardRail=1, Periodic=2, SingularityPort=3}` (`RemeshPipeline.h:759`) maps edge-bearing relations into `SurfaceQuotientEdgeRelationKind {Ordinary, HardRail, Periodic}` (:1159). `OrdinaryFront` relations are owner-less. `HardRail`, `Periodic` and `SingularityPort` carry semantic owners. Keep feature protection independent of relation kind. Explicit trace and cut twins need their own carriers even within one region.

### Certificates and producer outcomes

- `ProducerOutcome<T, Failure>` = `std::variant<NotApplicable, Produced<T>, Rejected<Failure>>` (`include/directional/geometry/SurfaceCellTracing.h:2470`). A producer is exactly one of the three. Mutable success or attempt flags beside it are forbidden. Domain declines map to `NotApplicable`. All other failures, including admission refusals, map to `Rejected`, which keeps the stage, reason and record. A rejected outcome carries no partial payload.

Certificate, outcome and refusal-enum inventories with their locations are in [ARCHITECTURE.md](ARCHITECTURE.md#certificates-outcomes-and-refusal-enums).

### Occurrence and quotient

The existing phase-front path distinguishes products from their producers.

- `SurfaceOccurrenceComplex` (`RemeshPipeline.h:997`), built by `SurfaceOccurrenceComplexProducer` (:1032).
- `SurfaceQuotientProduct` (:1292), built by `SurfaceQuotientProducer` (:1356).
- Embedding and verification are further products. Verification derives geometry, field alignment, topology and quality from independent authority. Output hashes and emitted order are never the semantic oracle.

The quotient must obey these rules.

- **Single writer.** One producer owns each semantic fact. Downstream stages never repair upstream products.
- Occurrence-to-cell map is built only from actual cells, after unique-ID and region validation. Lookups happen only after the complete domain partition is checked.
- Checks are per occurrence. A `HardRail` quotient class may span regions. No check requires one region or one chart per class.
- Each occurrence's region is that of its actual cell. The expected map comes from the actual accepted cells and boundary plan, never from submitted occurrence records.
- The quotient builder rejects duplicate, conflicting, unowned or nonreciprocal relations, and requires each relation to be consumed exactly once.
- Each owned relation yields exactly one certificate and one consumption row, even when its endpoints are already joined. Each row is `Joining` (endpoints in different components when consumed) or `CycleClosing`. Joining rows form the deterministic selected forest.
- Classes are the equivalence closure of all validated adjacency and gluing pairs. Include ordinary adjacency even when there is no external owner. Each class roots its selected paths at its smallest member, as evidence only. Require a bijection between owned relations, certificates and consumption rows. Every joining row belongs to the forest.
- Within a common placement frame `OrdinaryFront` carries identity. `HardRail` is the exact selected placement transport. `Periodic` is the semantic action or its inverse.
- The quotient uses class IDs for nodes, classed quads for faces and sorted incident-side sets for edges so parallel edges do not collapse. Each side belongs to exactly one edge. A physical boundary edge has one side. Every other edge has two oppositely oriented sides.
- Arrangement nodes intern by `ScopedNodeKey = (node key, topology region, authority scope)` (`src/geometry/SurfaceArrangement.cpp:525`). Scope is the vertex fan for vertices and the sheet for face interiors.
- A chain joins two or more `Mandatory` arcs head-to-tail through two-incidence nodes with one rail id. Stops are singularity-port, feature corner and junction, hard-feature edge end, and corner-product nodes (`derive_mandatory_chain_stop_nodes`, `src/geometry/GlobalConformityBaselineSupport.cpp:537`).
- Seam certificates are keyed by (region, seam-edge key) and oriented from-sheet to to-sheet. No relation owns one.

Implementation gaps in this model are in [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps).

## Global topology and conformity

### Authority separation

Four authorities have separate identity domains even when their numeric labels agree.

| Authority | Owns | Does not decide |
|---|---|---|
| Source region | Connected component of the source dual graph with hard-feature edges omitted (`build_source_topology_regions`, `src/geometry/SurfaceCellTracing.cpp:11285`) | Sheets, charts |
| Isolation sheet | Local sheet label per face and reciprocal sheet certificates across seams | Region membership |
| Field chart | Transport domain of the cross field | Region or sheet identity |
| Quotient class | Membership in an equivalence class of occurrences | Anything by coordinate, hash, row or cache equality |

- Verify input component labels against connectivity before regional subdivision. Two faces join a region across any non-hard-feature two-face edge, regardless of sheet (`raw_share_component`, `SurfaceCellTracing.cpp:11360`). The sheet predicate (`raw_compatible`, `:11314`) is not used for merging.
- An inter-sheet edge inside a region is an internal isolation seam. It is recorded in `SourceTopologyRegions` (`include/directional/geometry/SourceTopologyRegions.h`, `internalIsolationSeamTopology_`), not as a cut arc, region boundary or plan edge.
- Hard rails and features are region and chart barriers. They are never isolation-sheet authority.
- Component labels are ingress authority. One component may span several regions. A nonseparating barrier can have both banks in the same region. Keep distinct boundary occurrences even then.
- Quotient equality across a seam is established only by the checked seam certificate. Coordinate, lattice, point, row, scheduler, representative-sheet, hash or cache equality never creates occurrence or class equality.
- A wedge never crosses a hard rail or region boundary.

### Curve network and region derivation

1. Insert boundary and hard-feature paths (`Mandatory`), including open ends, closed loops, bends, signed turns, junctions and all pinned vertices. Split at exact contacts. Keep rail identity and protection through every split. One-sided boundary edges have no opposite face transition. Require reciprocal carriers for two-sided creases.
2. Launch `Trace` arcs from the validated ports and declared seeds. At rational barycentrics `λ`, write the tangent ray as `d=Σ μ_i p_i` with `Σ μ_i=0` using a nonzero face minor. For a branch entering the face, the next exit occurs at `t=min{−λ_i/μ_i : μ_i<0}`. First classify zero-time exits at a starting side or vertex. Advance by `λ+tμ`. Equal minima give a vertex. A zero coordinate with zero derivative means travel along a side. Never nudge the point or round an interior hit onto an endpoint.
3. Find the earliest **positive** exact event on that segment, including prior traces and self-contact. Use a deterministic seed order and process all coincident events together. Split transverse crossings and T contacts on every incident arc. Represent collinear overlap as shared subintervals with explicit owners or refuse incompatible branches. Resolve a radial-edge slide once by exact along-edge direction and both incident sectors. A rail blocks crossing. At a vertex require a compatible outgoing wedge or a typed stop. Merge reverse traces only with a bijection of realized ports.
4. Store face, point, branch, direction and relevant event state. A proved periodic return can become a closed arc with a canonical anchor. A repeated face alone proves nothing. Spiral trajectories may never repeat exactly. Limit events, work and bit growth, returning an incomplete-layout diagnostic on exhaustion. Never close a gap by distance, except the coincidence rule in **Coincidence within rounding** and the exceptions in **Thin strips** and **Short connectors** below, or claim a field is impossible because tracing stopped. See [Coarse Quad Layouts](https://arxiv.org/abs/1905.09097) for the limit-cycle problem.
5. Construct the exact per-triangle arrangement and cyclic halfedge order. Reconcile reciprocal source-edge subdivisions, then enumerate complement components. Add paired `Cut` paths to connect boundary loops and open handles or closed, seedless components. A constructive upper bound is to triangulate the arrangement conformingly and glue triangles along a dual spanning tree in each component, retaining all other internal sides as cut pairs. Each tree attachment along a fresh side preserves a disk when other occurrences remain split. This can overconstrain alignment and sizing. Prefer fewer cuts and certify every retained cut as an actual scheduled mesh path.
6. Verify the disk property on the **cut complex** by connectivity, oriented manifold links, one simple boundary cycle and `χ=1`. Repeated original vertex IDs across cut copies do not imply a repeated cut vertex. Verify exact source coverage and restoration under the twin map. A source region can yield many disks. Corners may lie on any of the three arc kinds. Classify sectors from the rotation system, including through-junctions, and record the allowed fill family before assigning counts.

**Thin strips.** If a closed layout has no valid quad counts, two traced lines that join the same two irregular points and lie closer together than the requested quad size may be merged into one. Boundaries, sharp edges and irregular points are never merged, and the surface's topology never changes. Each merge is recorded and reported as a quality miss.

**Short connectors.** If a closed layout has no valid quad counts, two traced lines that stop on opposite sides of a third line, closer together than the requested quad size, may be joined into one crossing on that line. Boundaries, sharp edges and irregular points are never merged, and the surface's topology never changes. Each join is recorded and reported as a quality miss.

### Single-writer scheduling and hard rails

Use one canonical orientation per physical span `s`, a positive count `n_s` and one ordered exact path partition `P_s[0..n_s]`. Every incident occurrence reads this sequence forward or backward. Preserve mandatory stops as breakpoints, including every change of direction of a protected polyline. Chaining across collinear children must retain the ordered source subpaths. No chord may shortcut a bend. Keep distinct visits of a span on the same disk. A hanging node becomes a shared scheduled vertex before filling.

For example, with piecewise constant positive `h_j` a preferred count can be `max(1, round_even(Σ_j |p_{j+1}−p_j| / h_j))`, where `round_even` means nearest integer with ties to even. Sum before rounding. Compare with half-integers using certified signs. Split at prescribed stops first. A straight run with `n` subdivisions admits rational parameters `i/n`. For variable density use a declared rational cumulative weight per piece and interpolate monotonically, checking the actual size afterwards. Counting by child edges or rounding each piece changes the result under subdivision.

Let `m_rs` count complete uses of span `s` by disk `r` after consolidating child records. Two banks of a slit contribute twice. Let `B_r=Σ_s m_rs n_s`. Separate three problems.

| Requirement | Exact constraint | What it establishes |
|---|---|---|
| Unstructured disk | `B_r ≥ 4` and `B_r ≡ 0 mod 2` | Necessary boundary arithmetic from `4F_r=2E_int+B_r` |
| Tensor grid with four logical sides | With `L_i` the sum on side `i`, require `L_0=L_2` and `L_1=L_3` | A rectangular combinatorial grid with those sides |
| Other templates, prescribed fans, bounds and fixed counts | Explicit domain equations, inequalities and construction witness | Feasibility for that producer only |

**Parity solver.** For parity alone with independent positive preferred counts `p_s`, set `b_r=Σ_s m_rs p_s mod 2`. Build the dual multigraph on disks with one exterior vertex per open component. An adjustable span joins its two incident disks or a disk and exterior. Self-loops have zero parity effect. Include fixed spans in the demand but exclude them from the choices. Set exterior demand so the total is even. In each connected adjustable subgraph the demand set `T` must have even cardinality. A minimum-cardinality T-join selects the fewest parity flips. Under unit absolute deviation, a flip costs one (`p_s−1` if positive, otherwise `2`, with a canonical tie rule). This reduction assumes a feasible unit change and no coupled conditions besides parity. Check minimum perimeter and any other bounds independently. Use weighted edges for unequal independent flip penalties.

**Structured solver.** A parity optimum can violate a side equation. Counts `(3,1,1,1)` have even perimeter six but cannot form a tensor grid. An unrestricted hexagonal disk admits two quads along an opposite-vertex diagonal. That witness says nothing about required corner valences or a particular geometric hexagon. See [Takayama et al. on patch connectivity](https://igl.ethz.ch/projects/patch-quad/pattern-based-quadrangulation.pdf).

For one span per tensor side, contract opposite-count equalities, intersect bounds and choose the nearest permitted median for each independent absolute-deviation objective. For sums of spans, derive signed rows from actual side occurrences. Use an exact flow solver only with a verified reduction, including multiplicities, integrality and bounds. For example, unit opposite signs per column give a network incidence system. Coupled parity and template requirements must hold **simultaneously**. If no supported reduction exists, report an unsupported layout. A failed parity candidate does not prove that no other count vector works. No integer-coordinate integration, general integer program or branch-and-bound is required by this design. Among count vectors of least total deviation, the side balance takes the least sum of squared changes, which spreads the changes evenly over spans (two changes of two lose to four changes of one), then the lexicographically least counts in ascending arc order. It is one exact solve with no per-span cap; the solver's work limits can still stop it, and the baseline then records a work-limit outcome for that group.

Validate every selected count, side row, mandatory stop, reciprocal path and predicted producer domain together. Freeze the plan before any disk emits a cell. Admission and verifier checks include all banks and the interval union with multiplicities. A coverage counter alone misses a duplicate interval paired with a gap.

## Local construction and surface attachment

### Constructing a candidate

A disk is a triangulated piece of the source with an ordered rational boundary schedule. Direct constructions on a planar domain, tensor grids and explicit transition patterns are candidate generators. For equal opposite counts `m,n`, place grid vertices at `(i/m,j/n)` and use the `mn` elementary squares. For irregular patterns record the connectivity, valences, corner sectors, rational coordinates and edge labels. An unsupported pattern is a constructor limitation. It cannot justify a claim that the boundary is unfillable.

For an unconstrained even boundary with `B=2m ≥ 4` there is also a direct **connectivity** witness. Put `p_i=(i,i²)` in order on a strictly convex polygon for `0 ≤ i < B`. Pair consecutive triangles in a fan at `p_0` to form `(p_0,p_{2j+1},p_{2j+2},p_{2j+3})` for `0 ≤ j ≤ m−2`. This partitions the polygon into `m−1` quads. The fan can have poor angles, wrong boundary sectors or invalid identifications after sewing. Use it only within its declared domain. A production proposal must still satisfy all field and geometry checks.

**Orient the interior as well as the boundary.** For each candidate, propagate the two possible axis assignments from a seed quad along shared sides, applying the face matchings at each source crossing. Resolve cycle and sector constraints before comparing the surviving assignments by exact alignment error. For free chart vertices, a bounded improvement step can test rational offsets along the two mapped field axes from incident triangles. Recompute the affected overlays, scores and signs for every trial. Keep only strictly improving, valid moves with deterministic ties. This lets the field influence interior placement without a global parameter solve. A plan with no consistent assignment cannot pass by optimizing size alone.

Map the source disk and the candidate quad disk to the **same** rational polygon with matching boundary parameters. For a grid the polygon is the unit square. Intermediate source-boundary vertices between scheduled points receive strictly ordered positions along the corresponding side. A boundary triangle mapped to three collinear points collapses. Detect that obstruction, use a compatible refinement before commitment or decline the construction.

A factorization-free chart proposal fixes the boundary, initializes interior coordinates at a rational point and makes bounded synchronous sweeps

```text
u_i^(j+1) = Σ_{k adjacent to i} w_ik u_k^j / Σ_k w_ik,     w_ik > 0 rational.
```

Unit weights suffice for a proposal. Stop only on an explicit certificate or budget. No residual tolerance, convergence claim or solve is necessary. Strict positivity of the weights alone cannot certify a finite iterate. Prefer direct rational placements when available.

For **each** triangulated disk require a bijective, consistently oriented boundary onto the polygon and `det(u_b−u_a,u_c−u_a)>0` for every oriented triangle. The boundary has degree one inside and zero outside. Positive elements each contribute one preimage at a regular point. With the manifold and boundary hypotheses this gives a bijective piecewise-linear map, including the skeleton. See [Lipman, Bijective Mappings of Meshes with Boundary](https://arxiv.org/abs/1310.0955). This argument controls the chart, not the straight chords of the exported mesh.

### What the surface mesh represents

Keep two realizations and verify their correspondence.

- **Source realization.** Overlay the chart triangulations exactly, splitting at all intersections and overlaps. Locate each output corner in the source triangulation by determinant ratios and lift via barycentrics. Each edge lifts to a piecewise-linear path and each quad to a closed disk of source fragments. Record the incident face and exact parameters of every piece. Coincident chart edges require consistent incident ownership. Shared paths must reverse exactly, even where banks use different charts.
- **Export realization.** The quad has four straight edges in space. For a nonplanar face record one admissible diagonal, chosen deterministically before validating the induced pair of oriented triangles. This defines the piecewise-linear geometry used for intersection and distance tests. The diagonal is internal to a quad. Other interpretations, including a bilinear surface or a consumer choosing the other diagonal, require their own checks.

Triangulate the common refinement with this diagonal included. On every fragment both source position `S` and exported position `X` are affine in the same parameters. At barycentric coordinates `α`,

```text
‖X−S‖ ≤ Σ_i α_i ‖X_i−S_i‖ ≤ max_i ‖X_i−S_i‖.
```

Thus the maximum squared vertex displacement **over the overlay**, including crossings, bounds squared distance in both directions when coverage is bijective. Four corner samples cannot do this. Protected paths must coincide as ordered polylines in both realizations. If exact conformance of the entire straight mesh to the source is requested, require zero displacement throughout. Otherwise use an explicit approximation bound. Revalidate rounded exports for collapsed edges, changed contacts and geometric error, or label them approximate and keep the exact product separately.

## Validation and verification

Each producer validates its own inputs. A separate read-only verifier recomputes the following from immutable source data, the admitted field, plan, candidate and policy. It may share primitive exact arithmetic. It must derive expected sets independently of submitted certificates and refuse rather than weld, adjust or repair.

1. **Coverage and lineage.** Reconstruct the common refinement on each source face. Every open fragment belongs to exactly one quad, with compatible edge and vertex identifications. Check the reverse partition of each quad, the complete source and cell inventory, rail interval coverage, directed corners, singularity locations, port owners, cut twins, internal isolation seams and periodic actions. Equal total area can hide a hole and overlap.
2. **Topology.** Every face is a simple cycle of four distinct classes. Check reciprocal sides, opposite orientations, one disk or half-disk fan per vertex, no duplicate faces, no T-junctions and no unintended identifications. Match connected components, oriented boundary loops, genus, Euler characteristic and index budgets to the source **per component** after sewing. Equality of Euler totals cannot prove this.
3. **Embedding.** Check nonzero oriented export triangles, simplicity and consistent orientation of each quad, and all triangle contacts including adjacent, coplanar and cross-component pairs. The intersection must equal exactly the shared subcomplex. A conservative spatial index may prune disjoint boxes. For each paired overlay fragment compare its oriented area vectors by signed dot product and the declared normal bound. A Newell projection or a normal test alone cannot exclude global intersections.
4. **Field orientation.** Assign each regular quad the alternating axis labels `0,1,0,1` up to gauge, reversing directed opposite sides as appropriate. Transport labels along all path pieces and across regular twins. Check prescribed jumps, actual cone valences and cycle monodromy. Labels live in local frames and may change across a chart transition. Do not require a global two-coloring around an odd-valence singularity. For nonzero lifted segment tangent `v` and its **assigned** face ray `d` measure
   ```text
   e(v,d) = 1 − (v·d)² / ((v·v)(d·d)).
   ```
   This is squared sine error on an unoriented axis. Require the correct sign separately for directed travel. Minimizing independently over both axes would accept all four edges using one family. Verify both incident faces where applicable. For the straight export also compare the chord direction with the assigned rays along its full lifted path. A curved path can be well aligned while its chord is not. Keep intrinsic and export errors separate. Report rail and singular-sector exceptions separately with their explicit policy. Never omit them from coverage. Check maxima and distributions, with a nonempty regular sample set for any claim of regular alignment.
5. **Size and shape.** Check positive lengths and compare `ℓ²/h²` against squared ratio bounds using the declared path or chord metric. Check minimum and maximum corner angles with sign-aware dot products. For outgoing next and previous corner edges `a,b` and local oriented reference normal `N` require positive `J=(a×b)·N` and compare `J² / ((a·a)(b·b)(N·N))` with the squared scaled-Jacobian threshold. The sign of `J` is exact in the final verifier. Producer orientation tests use a declared margin. The ratios, angles and scaled-Jacobian threshold are soft measures. They may use binary64 with a declared error bound. Check all relevant source sectors. Report worst entities and profile thresholds alongside approximation, alignment, grading and extraordinary valences. Corner quality alone proves neither full coverage nor injectivity.

Topology, source ownership, feature fidelity and hard constraints have no quality waiver. A feature fidelity limit is a hard check. Its distance bound is declared and scale-relative, and a miss refuses the verdict. Version every metric, sampling convention, exemption and calibrated limit. A soft miss belongs in the disposition report. No producer can select its own passing threshold. Any optimization or materialization that changes geometry invalidates dependent certificates and must pass the final checks again.

## Determinism and complexity

- Order by full typed keys where the order becomes part of the output. Sort corners cyclically with winding, use exact orientation for angular ties and process components by stable identity.
- Required now: the same input gives the same product, report and digests on the same platform and build. Branch relabeling, thread count and retained intermediate data must not change the product. No output depends on the iteration order of an address-keyed or hash-keyed container. An exact tie uses a declared total rule or refuses.
- Deferred to a later refinement: invariance under face or vertex permutation of the input, canonical output numbering or a transported identity map, and bit-identical products and digests across platforms. Until then each is a diagnostic. Every permuted or cross-platform output still passes the exact verifier. The publish or refuse verdict must still agree across platforms.
- Use one request ledger, with deterministic reservations for parallel work. Check sizes, products and intermediate bit growth before allocation or arithmetic. Include rejected attempts, rational comparisons and reductions, trace events, matching, chart sweeps, overlays, seam storage, all-pairs checks, verification and export. Record peak live bytes and operand widths. A limb charge such as `(1+L(u))(1+L(v))` is a policy unit, not a proof of runtime. Distinguish work, width, memory, integer overflow and external timeout.
- Index source adjacency and reusable immutable geometry once. With `H` halfedges a sort-based incidence check takes `O(H log H)` key comparisons. One chart sweep is linear in its adjacency count in rational operations. Arrangement overlays and intersection tests can be quadratic in primitive count. Matching and repeated tie refinement have separate costs. No claim of linear total time or constant-cost rational arithmetic follows.
- Refuse before exceeding a bound. A local width limit, such as the existing 4096-bit continuation cap, cannot bound the entire run. Exhaustion never proves infeasibility or licenses a truncated edge. A timeout is a failed run.

For production gaps, migration boundaries and adversarial tests see [ARCHITECTURE.md](ARCHITECTURE.md#current-implementation-state-and-known-gaps).
