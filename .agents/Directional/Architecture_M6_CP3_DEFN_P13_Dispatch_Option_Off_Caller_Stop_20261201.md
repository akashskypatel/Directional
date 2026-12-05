# M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER — design stop (2026-12-01 UTC)

**STOP:** region-only disposition (DESIGN §5.2) cannot be met by the current chain without new seam and assembly authority. That is a frozen STOP condition of this DEFN ([TB-REV-210 adversarial AC3](Architecture_M6_CP3_TB_REV_210_Adversarial_Review_20261201.md)). No CB, diff or manifest was frozen. Runtime-free; nothing was built or run.

## Findings (citations at `3d6c7909b`)
1. **No disposition machinery exists in the product.** `DispositionTier`, `DegradationCertificate` and `OutputDisposition` do not occur in `src/` or `include/`. No D1/D2/D3 tier is recorded anywhere. What exists today:
   - the per-producer `SurfaceCellProducerDisposition` (`SurfaceCellTracing.h:2237–2241`), stored only as a diagnostic string (`RemeshDiagnostics.h:623`);
   - the §6.5 types `ProducerOutcome`, `NotApplicable`, `Produced` and `Rejected` (`SurfaceCellTracing.h:2457–2468`).
2. **No degraded region producer exists.** DESIGN §5.3 (`:259–267`) declares one: it emits pure quads that conform exactly to the fixed A3 breakpoints and a `DegradationCertificate`. It is not implemented, so D2 is impossible.
3. **D3 needs new authority.** Omitting a region breaks each seam it shares: `certify_seam_reciprocity` refuses with `MissingReciprocalOccurrence` (`SeamReciprocityCertificate.cpp:201`). Assembly requires every edge in exactly two quads (`CertifiedQuadComplexAssembly.cpp:315`), so the omitted region's rails cannot become boundary loops.
4. **Existing producers do not substitute for D2.**
   - They dispatch per *source-topology* region, trying uniform, then annulus, then bounded-disk (`SurfaceCellTracing.cpp:20463–20474`), and any Rejected aborts the whole state (`:20489–20493`).
   - Their A3 coverage check only reports (`SurfaceCellTracing.h:2450–2455`).
   - They emit phase-front cells, not `RegionQuadSupport`.
5. **Budget exhaustion** during region construction routes to D3 (DESIGN `:847`), so it hits the same block.
6. **Second blocker for option-on replacement:**
   - The component product needs output provenance and lineage: `staged.outputVertexProvenance` is read at `RemeshPipeline.cpp:19274` and `:17595`.
   - The chain's `PureQuadMesh` (`AssembledQuadMeshGeometry.cpp:65–87`) carries neither, and no mapping is defined.

## Established facts usable after resolution
- The call point lies between the baseline (`RemeshPipeline.cpp:13087–13089`) and `build_surface_cell_network` (`:13114`). All chain inputs are available there: V/F `:12243`, source authority `:12799`, network `:12964`, plan `:13004`.
- `SurfaceCellOptions` (`RemeshPipeline.h:142–195`) is never hashed, serialized or measured with `sizeof`. A bool at offset 19 fits in existing padding; this is inferred, not measured.
- Outcome table, in summary:
  - Rejected and global, so no disposition is permitted: Schedules; CornerSides plan/network/port mismatches; Seams; Assembly; Mesh; admission CountOverflow/InputMismatch.
  - NotApplicable and region-local: CornerSides unsupported-arc-kind / unsupported-contact-node / turning-not-four-quarter-turns; Triangulation no-corner-sides; Discs outside-construction-domain / odd-boundary / non-positive-side / side-beyond-size-bound.
  - Rejected and region-local, which would need D2/D3: the other Fragments, Triangulation, SquareMaps, Discs and QuadSupports reasons.
  - BudgetExceeded: a disposition input.
- The sphere's component path reaches the plan and baseline, and the chain produces from them (row 1097). No typed-decline fixture has been identified yet.
- The Amendment-19 flags (`RemeshPipeline.cpp:13310–13312`) are all set from a single reason. O50 is `edge_arc_schedule` (`SurfaceCellTracing.cpp:14852`, `:14975`).

## Options for Review / owner
- **(a) Component-level dispatch now.** Chain NotApplicable falls through to the existing route, which DESIGN §6.5 permits. Chain Rejected stops the component and is recorded as a typed product failure, with no substitution. Region-level D2/D3 is recorded as an explicit §5.2 gap, carried to a degraded-producer DEFN that must exist before the flip.
- **(b) Degraded-producer first.** Define the §5.3 degraded producer, `DegradationCertificate`, disposition tiers, and boundary-loop seam/assembly authority before any caller.
- **Either way:** define the provenance/lineage mapping from the chain mesh to the component product before an option-on caller.
