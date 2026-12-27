# Geometry epics: E02, E05, E06, and E07

**Purpose.** This index records geometry scope, current behavior, task links, and handoffs. It covers exact numerics, surface-cell routes and traces, semantic identity and lineage, and the region fill chain. Canonical task cards live in the phase files.

**Target authority.** The working copies of [DESIGN.md](../DESIGN.md) and [ARCHITECTURE.md](../ARCHITECTURE.md) define the target and source audit. Treat the supplied backlog as reference data. Its old runtime claims are not current results.

The integrated plan is [Implementation plan](README.md). The current source and test evidence is [Implementation-evidence.md](Implementation-evidence.md).

**Evidence note.** Test source shows intended coverage. It does not prove a pass. This index does not claim runtime acceptance. See [Implementation evidence](Implementation-evidence.md) for current source and historical results.

## Scope and terms

| Epic | Owns | Depends on |
| --- | --- | --- |
| E02 | Exact or checked decisions, same-input determinism, and numeric limits on strict geometry paths | E01-T01, E01-T03, and E01-T04 |
| E05 | Exact routes, trace events, periodic paths, and cut-disk certificates | E02-T02, E02-T10, E02-T13, and E02-T17 |
| E06 | Typed semantic identity, occurrence and quotient records, and lineage checks | E02-T06, E05-T04, E05-T09, and E04-T07 |
| E07 local | Fill-domain admission, region construction, and shared schedules | E04-T02, E05-T09, E06-T07, and E06-T08 |
| E07 production | Opt-in dispatch and D2 publication | E04-T01, E04-T07 through E04-T10, E06-T08/T09, E09-T03, and E09-T04 |

E01-T01, E01-T03, and E01-T04 supply GMP builds and platform CI to E02. E02 supplies exact point and event decisions to E05. E05 supplies complete routes and cut disks to E06 and E07. E06 supplies checked identities and lineage validation to E07. E03-T01, E03-T08, and E03-T09 own quality measures and thresholds. E04 owns disposition and verifier policy. E09-T03 and E09-T04 own the request-wide ledger and admission checks. E10 owns the default-backend change.

A small E09 interface must precede E07 production activation. E07 fill work can proceed before E09. Per-disc retries and D2 construction cannot prove a request-wide limit without the E09 ledger.

| Term | Meaning |
| --- | --- |
| Route | An ordered list of source-edge transitions between two points or regions |
| Trace | A field-aligned path that crosses source triangles |
| Occurrence | One use of a cell corner or edge in a local mesh |
| Quotient class | A set of occurrences with one verified output identity |
| Lineage | Records that connect an output point or face to its source |
| Cut disk | A disk made by splitting a surface region along paired paths |
| Preflight | A check of the fill domain before the schedule becomes fixed |
| Branch | A local label from 0 through 3 for one field axis |
| Gauge | A choice of branch labels on faces. A label change does not change the physical field |
| Monodromy | The declared net field action after a route closes around a loop |
| Fan | The cyclic order of source faces around a source vertex |
| Wedge | One face sector at a source vertex |
| Bank | One side of a crease or cut |
| Factorization | A matrix-solve method that can use floating-point decisions |
| FMA | Fused multiply-add, which can change floating-point rounding |
| Hard feature | A protected boundary or rail that the output must keep as ordered edges |
| Singularity | A field point where branch direction turns by a non-regular amount |
| Parity | Whether an integer is odd or even |
| Tensor grid | A quad grid that needs equal counts on each pair of opposite sides |
| Quad | A mesh face with four corners |
| Span | One protected source path with one shared edge count |
| Child arc | One stored segment of a longer source path |
| Exact dyadic | An exact rational value whose denominator is a power of two |
| Euler characteristic | The number of vertices minus edges plus faces |
| SourceFaceId | A face-row locator. It is not a semantic face identity |
| Producer outcome | NotApplicable, Produced, or Rejected, as defined in DESIGN.md |
| D0–D4 | The disposition tiers that DESIGN.md defines |

E02-T15 preserves exact coordinate values. E08-T01 owns source-topology admission for invalid meshes.

## Present behavior and target path

The current public path defaults to LegacyInteger. SurfaceCells is opt-in. Some mesh-only entry points extract a floating field before backend selection. The SurfaceCells route has field, trace, arrangement, completion, lineage, and optimization stages. A separate ten-stage region chain exists in compiled source and has test callers. The SurfaceCells route calls it only inside its declared domain (`src/pipeline/RemeshPipeline.cpp:15143-15147`).

The region chain schedules boundaries before it derives corner sides. It supports a limited four-sided construction domain. Its square map uses rounded weights and dense rational elimination. The chain builds lineage records and cycle hashes, but it does not call the completed-output lineage validator.

The target path resolves the request before field generation or backend dispatch. It admits exact source geometry and hard rails. It imports or generates a checked field. It traces on the source and builds paired cuts. It certifies cut disks. It checks fill domains before it freezes shared counts. It builds one candidate per disk. It assembles typed occurrences and relations. It checks exact source overlays, export geometry, topology, field, features, and lineage. It publishes a permitted product or a typed failure.

| Current path | Target path | Geometry work |
| --- | --- | --- |
| Mesh-only field extraction may run before backend selection | Resolve strict SurfaceCells before field extraction | E02-T11 through E02-T14 supply geometry. E10 owns selector order |
| Trace points use double barycentrics with an optional exact edge witness | Carry bounded source points through tracing, with exact order where two events on one edge collide | E02-T10, E02-T15, and E02-T17 |
| Route reversal assigns a reversed route to the same segment | Move each entry route to the adjacent reversed interval | E05-T03 |
| Periodic products exist and one cylinder test checks a non-empty route | Prove each route, event, owner, and declared monodromy | E05-T01 through E05-T14 |
| Occurrence and quotient products exist, but lineage can trust stored records and hashes | Derive expected identities from source and cell authority | E06-T01 through E06-T09 |
| The region chain schedules before it derives corner sides | Preflight each cut disk and solve count constraints before one shared schedule freezes | E07-T01, E07-T02, and E07-T14 |
| The chain accepts a narrow disc family and omits fill, assembly, and verifier cases | Add declared disk fills, field orientation, complete assembly, lineage, and shared verification | E07-T06 through E07-T10 and E07-T14 through E07-T24 |
| The pipeline calls the chain only inside its declared domain: closed, one component, four corner sides per region, and positive side balance | Extend the route beyond that domain after the listed E03, E04, E06, and E09 task gates | E07-T11 |
| No bounded degraded-region producer exists | Design and implement one single-shot D2 producer under the shared ledger | E07-T12 and E07-T13 |
| Optional optimization can change geometry before final acceptance | Recheck each immutable candidate against the same hard plan | E07-T19 and E04-T04 |

Strict product acceptance uses the public path with SurfaceCells, fallback Fail, and source-grid recovery disabled. A stage test does not close the full product gate. E07 cannot claim D0 until E03 supplies approved thresholds and E04 binds the independent verifier result to the exact output.

## Current source findings

These findings guide the tasks. They do not report test results.

| Area | Current evidence | Plan consequence |
| --- | --- | --- |
| Trace point | SurfaceTracePoint stores double barycentrics and an optional exact edge point in SurfaceCellTracing.h:91-95 | Carry exact vertex, edge, and face-interior points |
| Trace exit | The same header set a 4096-bit cap and a 2^52 dyadic exit grid at lines 1246-1268. The grid was removed in 7f5d0b66a. The cap stays | Exact exit. The 4096-bit cap stays. A bounded grid is an E14 trigger only (E02-T10, E14-T05) |
| Point support | SurfacePointSupport.h:101-168 uses a 1e-8 default tolerance | Replace tolerance decisions with exact zero sets and typed keys |
| Point insertion | SurfaceCellTracing.cpp:19883-19904 uses UV proximity and clears a conflicting exact witness | Preserve distinct nearby points. Refuse only conflicting witnesses for the same binding |
| Turn detection | AdaptiveFeatureMap.h:778-804 uses acos(abs(dot)) | Preserve the full oriented turn |
| Periodic annulus | SurfaceCellTracing.cpp builds periodic routes. SurfaceCellsPhase10Tests.cpp:1979-2046 checks a non-empty route and materialization | Keep this regression. Add a full receiver-side selection manifest |
| Nonzero monodromy | SurfaceCellsPhase10Tests.cpp:4737-4790 checks quarter-turn and half-turn rejection cases | Keep those mismatch negatives. Add a declared-match positive case |
| Route reversal | SurfaceCellTracing.cpp:12250-12259 reverses a segment's entryRoute in place | Map the reversed entry route to the adjacent interval |
| Region chain | RegionQuadMeshChain.cpp:177-332 runs schedules, corner sides, fragments, maps, discs, support, seams, assembly, and mesh | Move fill checks before count selection |
| Corner sides | RegionCornerSides.cpp:33-167 rejects unsupported arcs and contacts | Add checked hard-feature, cut, seam, and singular-sector domains |
| Region chart | RegionSquareMap.cpp:316-424 uses rounded weights and dense rational elimination | Use a rational proposal or direct placement. Certify every oriented triangle |
| Chain lineage | RegionQuadMeshChain.cpp builds lineage and hashes but does not call the shared validator | Check lineage before a chain product can publish |
| Stored lineage check | PureQuadCompletion.cpp:4445-4482 checks records and cycle hashes | Recompute expected identities from source authority |
| Existing tests | Tests cover periodic routes, authority, exact cells, and bounded four-sided fills | Keep useful tests and add only the missing target cases |

## Phases and dependencies

| Phase | Work | Exit condition | Handoff |
| --- | --- | --- | --- |
| G1. Exact numerics | E02-T01 through E02-T17. E02-T18 through E02-T31 close under the same policy | Strict topology decisions are exact or checked by the accept path. A finite limit returns a typed refusal | E05 consumes exact point, event, and ordering APIs |
| G2. Routes and cuts | E05-T01 through E05-T14 | Route, event, monodromy, index, port, termination, and cut-disk checks pass positive and tamper cases | E06 and E07 consume immutable products |
| G3. Identity and lineage | E06-T01 through E06-T09 | Identity keys do not depend on row order. Current producers pass source-derived checks | E07 uses one identity and validation contract |
| G4. Region geometry | E07-T01 through E07-T10, E07-T14 through E07-T18, and E07-T20 through E07-T24 | The chain solves counts, fills disks, orients and assembles candidates, then checks them | Local work uses the Phase 2 contracts |
| G5. Pipeline integration | E07-T11 and E07-T19 | The chain route runs inside its declared domain. Its extension beyond that domain and optional improvement use strict routing and shared checks | E07-T11 waits for E04-T01, E04-T07 through E04-T10, E06-T08/T09, and E09-T03/T04. E07-T19 also waits for E09-T03/T04 |
| G6. Degraded product | E07-T12 and E07-T13 | One bounded D2 producer preserves the fixed plan and never receives D0 | E04 assigns the disposition |

Complete G1 before E05 route fixes. Complete G2 before E06 producer identity changes. E07 local construction may proceed after Phase 2. E07 production activation and optional improvement wait for E04-T01 and E04-T07 through E04-T10, E06-T08/T09, and E09-T03/T04. E03-T08 gates D0. Local candidate generation does not wait for calibrated quality thresholds.

## Epic E02 — Deterministic and exact numerics

**Goal.** Make every validity decision on the strict geometry path exact, or check it with the exact accept path before publication. Keep bounded-precision values as proposals, soft measures, or view data. Keep same-input determinism and bounded work.

**Current-to-target change.** Some exact types and event checks exist. Strict tracing still uses floating barycentrics, proximity rules, and tolerance decisions. The dyadic exit grid was removed in 7f5d0b66a. Mesh-only field generation and local placement also use numerical factorization. This epic closes those paths and preserves typed failure when exact work reaches its bound.

The linked phase files hold the canonical task cards. Each card gives its purpose, dependencies, action, test evidence, and acceptance.

## Epic E05 — Surface-cell route and trace correctness

**Goal.** Build complete exact routes, trace events, periodic relations, and cut disks.

**Current-to-target change.** The source builds periodic routes and a cylinder test checks a non-empty route. Route reversal keeps an entry route on the same segment. Existing tests include nonzero-rotation rejection cases. Keep valid mismatch cases as negatives. Add a positive case for declared matching monodromy.

## Epic E06 — Surface-cell identity and lineage correctness

**Goal.** Make semantic identity independent of rows, positions, container order, and hashes. Bind each output point and face to verified source authority.

**Current-to-target change.** Typed IDs, occurrence products, quotient products, and lineage records exist. SourceFaceId is a row locator, not semantic identity. Some lineage checks compare submitted records and cycle hashes without rebuilding expected identity from source authority. The region chain needs the same checks.

## Epic E07 — Region chain completion and integration

**Goal.** Build each admitted cut disk with exact source support, shared schedules, checked seams, and complete lineage. Extend the production route beyond its declared domain. Keep fallback and disposition policy in E04.

**Current-to-target change.** CMake compiles the chain, tests call it, and the SurfaceCells route calls it inside its declared domain. It schedules before it derives corner sides. CornerSides rejects hard-feature and cut arcs. The four-sided constructor supports a limited domain. The square map uses rounded weights and dense rational elimination. The chain does not call the shared lineage validator. New local work must pass the geometry gates in Phase 3. Public dispatch and D2 wait for E09-T03/T04.

## Epic exit criteria

### E02

**Epic exit.** Every strict topological decision is exact, or the exact accept path checks it and refuses a wrong outcome. Each declared tie has a total rule. A finite resource limit returns a typed refusal. Row-permutation and cross-platform bit identity are deferred to Phase 7. E03 and E04 still own quality and disposition approval.

### E05

**Epic exit.** Every expected route and event has one owner and one exact or checked path. Cut disks pass topology checks. An incomplete trace never claims field infeasibility.

### E06

**Epic exit.** Every producer uses typed identity. Every current output passes source-derived lineage checks. Hashes do not decide equality. E07 adds the chain to the same validator.

### E07

**Epic exit.** Each admitted disk receives a verified candidate or typed outcome. The chain uses exact source and export evidence. Production activation stays opt-in. D2 stays unavailable until its design and verifier contract pass review.

## Backlog story crosswalk

| Backlog story | Plan task | Revised disposition |
| --- | --- | --- |
| E02-S01 | E02-T01 | Keep one compiler-wide contraction policy |
| E02-S02 | E02-T03 | Compare semantic stage digests on three platforms. Cross-platform equality is deferred to E14-T04 |
| E02-S03 | E02-T01, E02-T05 | Add relief tie coverage and preserve the FMA policy |
| E02-S04 | E02-T04 | Reproduce the legacy failure before changing code |
| E02-S05 | E02-T02, E02-T14 | Cover each tie. Row-permutation rebuilds are deferred to E14-T03 |
| E02-S06 | E02-T06 | Replace tolerance-based support selection |
| E02-S07 | E02-T07 | Refuse conflicting exact witnesses |
| E02-S08 | E02-T08 | Measure the full turn and define threshold equality |
| E02-S09 | E02-T09, E02-T10, E02-T12, E02-T17 | Inventory topology tolerances; replace a tolerance with an exact rule only on a named defect |
| E05-S01 | E05-T01 | Keep a full receiver-side periodic route regression |
| E05-S02 | E05-T02 | Use separate codes for route faults |
| E05-S03 | E05-T03 | Move reversed entry routes to adjacent intervals |
| E05-S04 | E05-T04 | Rebuild route data after clipping |
| E05-S05 | E05-T05 | Prove route completeness per span and in aggregate |
| E05-S06 | E05-T06 | Add a declared nonzero match while keeping mismatch negatives |
| E05-S07 | E05-T10 | Keep four control cases in the trace gate |
| E05-S08 | E05-T07 | Select one deterministic owner per reverse pair |
| E06-S01 | E06-T01 | Bind corners and sides to exact source points |
| E06-S02 | E06-T02 | Project lineage from checked equivalences |
| E06-S03 | E06-T03 | Publish phase-front identities and cycles |
| E06-S04 | E06-T05 | Include seams and occurrences in eligibility |
| E06-S05 | E06-T06, E06-T08 | Compare typed values and check source authority |
| E06-S06 | E06-T04 | Replace raw rail rows with typed source-edge keys |
| E06-S07 | E06-T07 | Check orientation across producer boundaries |
| E06-S08 | E06-T08, E07-T09 | Check lineage for every producer |
| E07-S01 | E07-T03 | Preserve hard-feature identity in the chain |
| E07-S02 | E07-T04 | Preserve both banks of an interior crease |
| E07-S03 | E07-T05 | Add a reachable multi-sheet fixture |
| E07-S04 | E07-T05 | Consume seam evidence once |
| E07-S05 | E07-T01, E07-T06, E07-T15, E07-T20, E07-T21 | Classify tuples and separate unsupported from infeasible |
| E07-S06 | E07-T02, E07-T14 | Count each chained span once |
| E07-S07 | E07-T09, E07-T18 | Check lineage and the complete candidate |
| E07-S08 | E07-T10 | Dispatch each disk with one schedule lookup |
| E07-S09 | E07-T11 | Extend the route beyond its declared domain after shared gates and E09 |
| E07-S10 | E07-T12, E07-T13 | Approve the algorithm before implementation |

The revised design adds E02-T15 through E02-T17 for source decoding, field import, and event order. It adds E05-T11 through E05-T14 for index and port checks, termination, overlap rules, and cut carriers. It adds E07-T14 through E07-T24 for preferred counts, constrained count solving, disk fills, field orientation, charting, assembly, shared verification, and optional improvement.


## Canonical task-card locations

| Epic | Phase documents |
| --- | --- |
| E02 | [1.2 Exact numerics](phases/phase-1-foundation/subphases/02-exact-numerics.md) |
| E05 | [3.1 Routes and traces](phases/phase-3-construction/subphases/01-routes-traces.md) |
| E06 | [3.2 Identity and lineage](phases/phase-3-construction/subphases/02-identity-lineage.md) |
| E07 | [3.3 Local region construction](phases/phase-3-construction/subphases/03-local-region-construction.md), [4.1 Production dispatch and D3](phases/phase-4-robustness-scale/subphases/01-production-dispatch-and-d3.md), [5.1 Recheck optional geometry improvements](phases/phase-5-integration/subphases/01-optional-geometry-improvements.md) |

## Cross-epic handoffs

| Handoff | Required evidence | Receiver |
| --- | --- | --- |
| E01 to E02 | GMP policy, compiler flags, and Linux, macOS, and Windows CI | E02-T01 through E02-T04 |
| E02 to E05 | Exact points, field import, event order, total ties, and typed numeric limits | E05-T01 through E05-T14 |
| E05 to E06 | Immutable route inventory, port owners, cuts, and certified disks | E06-T01 through E06-T09 |
| E06 to E07 | Typed keys, exact occurrence relations, and source-derived lineage check | E07-T01 through E07-T10 and E07-T14 through E07-T24 |
| E03 and E04 to E07 | Approved quality metrics, dispositions, and shared verifier | E07-T11 through E07-T13 |
| E09 to E07 | Request-wide operation and memory ledger for disks and producer attempts | E07-T11 through E07-T13 |
| E02 to E10 | Numeric call traps for mesh-only, raw-field, and prescribed-field modes | E10 repeats the traps through every public route |
| E07 to E10 | Opt-in product and direct evidence with fallback disabled | Future default-backend review |

E03 owns threshold approval. E04 owns D0–D4 assignment and strict publication. E09 owns aggregate resource policy. E07 must not duplicate those authorities.

## Acceptance rules for the integrated plan

1. Use the public entry point for product acceptance.
2. Request SurfaceCells and record the executed backend.
3. Set fallback to Fail.
4. Disable source-grid recovery.
5. Keep invalid, unsupported, infeasible, indeterminate, and budget outcomes distinct.
6. Require an independent oracle for identity, topology, geometry, and lineage.
7. Keep stage tests separate from full-product acceptance.
8. Treat all historical and planned run results as unverified until a report records them.



