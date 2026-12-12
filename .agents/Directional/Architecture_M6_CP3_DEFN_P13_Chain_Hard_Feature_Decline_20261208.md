# M6-CP3 DEFN-P13-CHAIN-HARD-FEATURE-DECLINE (2026-12-08 UTC)

Runtime-free definition of HF-1 (TB-REV-245 AZ-1 to AZ-4).

**Status: frozen (runtime-free).** Base `fae6c002a`. Nothing was built or run.

**Premise finding: the refusal exists and is complete** (§A). The chain cannot publish products for a valid bound plan whose network has a mandatory (rail) edge. CornerSides refuses the non-Trace arc with `unsupported-arc-kind` unless an earlier guard refuses the input first (§A3, Review verification). Row 80 pins the exact CornerSides refusal before fragments, a mesh, provenance or identities exist. Clarified by TB-REV-246 BA-1; frozen diff, manifest and assertions unchanged.

So HF-1 reduces to witnessing that refusal. This slice freezes tests only: no product source, header or build file changes. The TB-REV-237 note "passing no hard-feature edges is valid only while the chain refuses non-Trace arcs" is now verified in code, and pinned by row 80.

**Syntax.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`) passes with 0 errors on both changed TUs. No header changes, so no includer is affected.

| Item | SHA-256 | Bytes |
|---|---|---|
| Exact diff `Architecture_M6_CP3_CB287_P13_Chain_Hard_Feature_Decline_Exact.diff` | `e86c98071310c9ae104d60bf21fc8d9af34fb493ca67cc885a94664f86f4d60b` | 7223 |
| Exact manifest `gates/Architecture_M6_CP3_CB287_TB246_Chain_Hard_Feature_Decline_Exact_Manifest.md` | `fa25b75ccb659120506b27abf1b866487c5e5f172fba6ef4f23e3304ac7c1c73` | 5290 |
| Slice TSV `gates/Architecture_M6_CP3_CB287_TB246_Chain_Hard_Feature_Decline_Slice_Case_Manifest.tsv` (81 rows; rows 1–79 byte-equal to TB245 `a2c5268b…d70c`) | `fdd4cd1afba0e26b8b49214ec9bb9b851b3eb7fd4ad89660fe4f79968c80b984` | 18518 |

| Path | Pre blob | Post blob | +/− |
|---|---|---|---|
| `tests/GlobalConformityBaselineTests.cpp` | `34448f5e3ca9d3502b0f9cdea819144669ec5763` | `b73e98a329962ee65e2034241a6f69c076c86858` | +87/−0 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `01a7d302f488bb24a62fb0276ea9917b6b17bad8` | `1f8945dca01a19fb00e44cc77b420f8edd27c823` | +19/−0 |

**Authority:**
- the handoff, "Mandatory next turn";
- the TB-REV-245 record, "Adversarial review (AZ)", AZ-1 to AZ-4;
- the TB-REV-237 typed-authority note;
- TB-REV-212 step 5;
- TB-REV-231/232/233 (CA-6b);
- DESIGN §6.5 (a domain decline is a closed producer outcome).

## A Premise proof (base `fae6c002a`, static)

**Census facts, re-read.**
- `FieldAlignedMandatoryEdge` carries a `HardRailId` (`SurfaceCellTracing.h:550-564`). Mandatory edges are built from the input rails at `SurfaceCellTracing.cpp:5704-5750`; the boundary rails are included.
- The chain omits hard-feature edges in three places:
  - the closure gets `nullptr` (`AssembledQuadMeshGeometry.cpp:575`);
  - the chart graph gets `empty_hard_feature_edges()` (`:579`);
  - `canonical_authoritative_identity` gets `nullptr` (`:585`).
- `build_region_quad_mesh` (`RegionQuadMeshChain.cpp:102-106`) takes no hard-feature argument.
- The chain stages are at `RegionQuadMeshChain.h:33-44`; `RegionQuadChainFailure` is at `:69-75`.
- The default path passes the real rail set (`RemeshPipeline.cpp:12626-12628`).

The census lines shifted slightly from AZ-1 (`:583-590` → `:575`, `:579`, `:585`); the content is as stated there.

**Proof that the chain cannot complete with a mandatory edge.**

1. **Every mandatory edge lies on a Mandatory arc of some region's walk.**
   - `build_regions` (`GlobalTopologyPlan.cpp:1017-1049`) runs for each `network.mandatory_edges()` entry. With no arc of kind Mandatory for the edge (`mandatory_arc_indices`, `:441-452`), it refuses `MandatoryEdgeNotOnAnyRegionBoundary`.
   - Otherwise, for each incident face it adds the arc's interior-side dart orbit to that face's fragment orbits.
   - Every fragment orbit must have a region draft, or the plan refuses `SourceFaceFragmentOrbitHasNoRegionDraft` (`:1602-1608`).
   - Drafts are exactly the non-exterior orbits (`:1100-1104`), and each region's `boundary` is its orbit's dart walk (`:1626-1628`).
   - So that interior dart, and with it the Mandatory arc, is on some region's walk.
   - The plan's final validation also checks this directly (`GlobalTopologyPlan.cpp:2874-2905`). It refuses `MandatoryEdgeNotOnAnyRegionBoundary` unless every Mandatory arc piece of every mandatory edge appears in some region's `boundary`.
2. **Every walk arc becomes a schedule side, in walk order.**
   - `build_region_boundary_schedules` (`GlobalConformityBaseline.cpp:978-1050`) emits one schedule per `topology.regions()` entry, in order.
   - It pushes one side per walk ordinal, or refuses (`ArcNotScheduled`, `IncidenceNotFound`).
3. **CornerSides checks every walk node of every schedule before it succeeds.**
   - `build_region_corner_sides` (`RegionCornerSides.cpp:84-114`) visits every `outgoing` side of every schedule.
   - At each node it refuses `UnsupportedArcKind` when the incoming or outgoing arc is not `Trace` (`:110-115`). The enum documents this: "A walk node joins a mandatory or cut arc" (`GlobalConformityBaseline.h:444-445`).
   - It succeeds only after every node passed. So a schedule side on a Mandatory arc always prevents success. The refusal is `UnsupportedArcKind` at the first non-Trace node, unless an earlier region or node is refused first for another reason; either way it is a refusal.
4. **The network and the plan are bound.** CornerSides first checks `network_binding_digest(network) == topology.network_digest()` (`:37-41`, `NetworkMismatch`). The digest covers the semantic digest, which hashes every mandatory edge (`SurfaceCellTracing.cpp:5867-5868`). So a rail network cannot be paired with a rail-free plan.
5. **The refusal comes early.**
   - `build_region_quad_mesh` runs Schedules (`:111-117`) and then CornerSides (`:119-126`) before any admission, fragment, triangulation, map, disc, support, seam, complex or mesh (`:128` ff.).
   - A failure returns `RegionQuadChainFailure{CornerSides, nullopt, "unsupported-arc-kind", region, {Schedules}}` and no products.
   - `classify_region_quad_chain_failure` maps it to `NotApplicable`, a domain decline (`:84-86`): the chain publishes nothing and a dispatcher may try the next declared producer.
6. **No other carrier of rails.** The network carries rail authority only in `mandatory_edges()`; candidate traces carry no rail. Cut arcs are refused by the same check.

**Result: complete.** No new product refusal is needed. AZ-1's "no guard on the chain path refuses hard-feature input" is corrected: the guard is the CornerSides arc-kind check. It was not named as a hard-feature guard and was never witnessed on a rail input. That witness is what this slice adds.

## B Stage and predicate (standing rule)

1. **Stage: CornerSides, reason `unsupported-arc-kind`.** These already exist and already run before any mesh or identity work.
   - Rejected: a dedicated chain-entry check on `network.mandatory_edges()`. It would duplicate a complete existing refusal, add a reason and a classification entry, and change the failure shape for an input that already fails closed.
2. **Predicate: a non-Trace arc on a region walk.** This is the existing predicate, and by §A1 it is implied by every mandatory edge. It is broader, because Cut arcs are also refused.
   - Rejected: "network has a mandatory edge" as a separate predicate. By §A1 it adds nothing that the plan and CornerSides do not already enforce.
3. **Outcome: NotApplicable (domain decline), kept.** The chain has no rail authority (HF-2), so a rail input is outside its construction domain. Refusing it as NotApplicable lets the default path, which passes the real rails, own that input (DESIGN §6.5).
4. **No signature change, no new caller and no rail threading.** HF-2 owns those.

## C Witnesses (TSV rows 80–81)

Line numbers are in the post blobs.

| Row | Binary | Test | Claim | Non-vacuity, asserted in the row's own body |
|---|---|---|---|---|
| 80 | `directional_surface_cell_producer_tests` | `RegionQuadMeshChainHardFeatures.BoundaryRailSquareIsDeclinedAtCornerSides` | A real rail input, built through the real producers, is declined exactly at CornerSides. The input is the existing square fixture: `make_source_authority`, the zero transport atlas, `rails_from_atlas` (the source-boundary rails), `FieldAlignedCurveNetwork::make`, `SurfaceCutGraph::make`, `GlobalTopologyPlan::make`, and the baseline with `make_per_arc_baseline_input(…, 0.5)`, as in the accepted schedule test `:388`. It is refused at CornerSides with `unsupported-arc-kind`, at the first region, with completed stages `{Schedules}`, no admission, no products, and the outcome NotApplicable. Discriminator: the direct `build_region_corner_sides` refusal names a schedule side whose incoming or outgoing arc is Mandatory, so the refusal reacts to the mandatory arc itself. | rails nonempty `:2395`; plan built `:2403`; baseline `:2407`; mandatory edges nonempty `:2412`, each carrying an input rail `:2415`; Mandatory arcs > 0 `:2421`; premise that the first walk node joins a non-Trace arc `:2433`; schedules bind `:2437`; reason `:2443`; the refused side touches a Mandatory arc `:2448`; no products `:2455`; stage, reason, admission, region, completed, outcome `:2458-2466` |
| 81 | `directional_compiled_api_tests` | `RegionQuadMeshChain.SphereChainInputHasNoMandatoryEdgeAndCompletes` | The sphere chain's input has no mandatory edge and only Trace arcs, and the chain completes. The refusal never applies to the accepted fixture. | network has 0 mandatory edges `:13352`; arcs nonempty `:13354`, all Trace `:13356`; chain products present `:13359`; corner sides and mesh quads nonempty `:13360-13361` |

**Sphere chain unchanged.** No product source changes. Rows 1–79 are carried, with byte-identical predictions.

**Existing assertions:** none changed. The only addition outside the new tests is one include of `RegionQuadMeshChain.h` in `GlobalConformityBaselineTests.cpp`.

## D Decisions

1. Witness, not re-implement (§A result, §B 1–2).
2. **The fixture is the existing square topology fixture** from `GlobalConformityBaselineTests.cpp`. It is the one existing fixture that builds network, topology and baseline through the real producers with rails. Its rails are source-boundary rails, which are real `HardRailId` mandatory edges.
   - No existing fixture builds the chain inputs with interior hard-feature rails, so an interior crease witness belongs with the HF-2 fixture.
3. **The test is placed in `GlobalConformityBaselineTests.cpp`**, whose file-local fixture helpers it needs. Its target `directional_surface_cell_producer_tests` builds that TU.
4. **The discriminator is the side-level arc kind**, taken from the direct `build_region_corner_sides` refusal.
   - The counterfactual (the same square with its rails removed through the rails argument) is not used. Without boundary rails the plan's exterior orbits change, and whether the network, plan and baseline still build cannot be shown statically. It is recorded as residual F1.

## E STOP check

- No silent acceptance of rails: §A proves the refusal, and row 80 pins it.
- No empty-set identity on rail input: the chain refuses before identities exist (§A5).
- No weakened check, and no rail-authority work (HF-2).

## F Residuals

1. **No rails-removed counterfactual.** Row 80's discriminator is side-level only (§D4).
2. **Boundary rails only.** No interior hard-feature (crease) chain input is exercised. That belongs to HF-2 and its accepted hard-feature fixture.
3. **Rejected, not just declined, is not required.** A rail input is a NotApplicable decline, not a terminal rejection. If DESIGN later requires terminal rejection for rail inputs, that is a classification change.
4. **Row 80's log prediction assumes no singularity on the square.** A log-only mismatch with a PASS is a prediction defect (manifest).
5. **AZ-1's three `nullptr`/empty hard-feature arguments remain.** They are unreachable with rails by §A. HF-2 threads the real set.

## G STOP

CB-287 applies the exact diff and compiles the targets only. Any apply, blob or compile mismatch is a STOP. CB-287 does not run anything and does no gate, registration, promotion or docs closeout.

## H NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-287-P13-CHAIN-HARD-FEATURE-DECLINE
Owner: compile-only CB; apply frozen diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Hard_Feature_Decline_20261208.md; manifest fa25b75c; diff e86c9807.
Do: verify diff sha, pre blobs 34448f5e 01a7d302; apply; post blobs b73e98a3 1f8945dc, only those two; compile directional_surface_cell_producer_tests, directional_compiled_api_tests, directional_surface_cell_completion_tests; no runtime.
STOP: blob/sha mismatch, edit beyond diff, compile failure (report, do not fix).
Then (each step CB/TB/REV): TB-246 -> isolation-seam -> degraded producers (AX-2) -> chain hard-feature authority (HF-2, CA-6b) -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```

## Review verification

Independent check passed (Haiku verifier, runtime-free), including the premise below. The NEXT_TURN in section H replaces the author's draft.

- Full sha256: diff `e86c98071310c9ae104d60bf21fc8d9af34fb493ca67cc885a94664f86f4d60b`; manifest `fa25b75ccb659120506b27abf1b866487c5e5f172fba6ef4f23e3304ac7c1c73`; TSV `fdd4cd1afba0e26b8b49214ec9bb9b851b3eb7fd4ad89660fe4f79968c80b984` (81 rows; rows 1–79 cmp-identical to TB245).
- Blobs: `34448f5e`/`01a7d302` → `b73e98a3`/`1f8945dc`; only those files changed. +106/−0, tests only.
- C++20 `-fsyntax-only`: 0 errors on both changed TUs.

Premise confirmed in source:

- CornerSides refuses any non-Trace in or out arc (`RegionCornerSides.cpp:111-115`) over every schedule and side.
- Every mandatory edge becomes a Mandatory arc on a region boundary, or the plan is refused (`GlobalTopologyPlan.cpp:1017-1026`; `validate_candidate_structure` `:2874-2905`, which runs on every plan via make → `make_from_candidate` `:3010`). An edge wholly inside a region therefore never reaches the chain.
- The `GlobalTopologyArcKind` enum is closed: Mandatory/Trace/Cut (`GlobalTopologyPlan.h:31-35`).
- Schedules (`:111-117`) then CornerSides (`:119-126`) run before admission (`:128`).
- The network/plan binding digest is checked (`RegionCornerSides.cpp:38-39`).
- A Mandatory arc the baseline does not bind is refused even earlier, at Schedules (`ArcNotScheduled`), which is also fail-closed.

Decision accepted: witness the existing refusal (CornerSides / unsupported-arc-kind, a NotApplicable decline) rather than add a duplicate. Rejected: a chain-entry mandatory-edge check, as redundant.

Residuals:

- Boundary rails only; interior crease witnesses go to HF-2.
- No rails-removed counterfactual.
- The row 80 rail membership check is a weak `any_of`.
- Row 81's name says "completes", but its body asserts products, sides and quads, not every stage.
- Decline rather than terminal rejection is a DESIGN classification question.
- The row-80 log prediction assumes a square with no singularity.
- The null and empty hard-feature arguments are unreachable with rails; HF-2 replaces them.

Runtime-free.
