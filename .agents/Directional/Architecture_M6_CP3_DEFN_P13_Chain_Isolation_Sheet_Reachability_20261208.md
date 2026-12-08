# M6-CP3 DEFN-P13-CHAIN-ISOLATION-SHEET-REACHABILITY (2026-12-08 UTC)

Runtime-free definition of ISO-1 (TB-REV-246 BB-1 to BB-4).

**Status: frozen (runtime-free).** Base `ce46b8721`. Nothing was built or run.

**Finding.** Isolation sheets and seams never reach the network, cut graph or plan as structure (§A1–A3). A pipeline-produced multi-sheet topology region does build all chain inputs: the committed torus. The chain refuses it at Schedules or CornerSides, before any stage reads source sheets (§C). ~~The sheet premise of the chain is therefore not reachable on any real fixture today.~~ **TB-REV-247-R1 BD-3 correction:** this census proves only the selected torus cannot reach sheet access. Other authentic multi-sheet inputs, including genus-zero/no-hard-feature candidates, remain unestablished; see [review](Architecture_M6_CP3_TB_REV_247_R1_Adversarial_Review_20261208.md). Outcome (a): refused. ISO-2 moves after HF-2 (BB-2), next to the chain's general-input work.

**Correction to BB-1.** BB-1 said chain identities "likely carry empty `isolationSheets` (unverified)". That is wrong: chain identities carry exactly the provenance face's sheet (§A5). The writer is the shared lineage closure (`PureQuadCompletion.cpp:1046-1048`), not only `:429`.

**Syntax.** clang `-fsyntax-only` passes with 0 errors on the changed TU, with a negative control. No header changes.

| Item | SHA-256 | Bytes |
|---|---|---|
| Exact diff `Architecture_M6_CP3_CB288_P13_Chain_Isolation_Sheet_Reachability_Exact.diff` | `ccc4db3bdfd36c429aea724b08373b0fbf063ddc96a58420ab33ba133f2bd1c1` | 5231 |
| Exact manifest `gates/Architecture_M6_CP3_CB288_TB247_Chain_Isolation_Sheet_Reachability_Exact_Manifest.md` | `7f62862af3d2b54149a7d8b23a2067916fd8774f8bc20ce630a70496abaae9cd` | 5241 |
| Slice TSV `gates/Architecture_M6_CP3_CB288_TB247_Chain_Isolation_Sheet_Reachability_Slice_Case_Manifest.tsv` (82 rows; rows 1–81 byte-equal to CB-287 `fdd4cd1a…b984`) | `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0` | 18788 |

| Path | Pre blob | Post blob | +/− |
|---|---|---|---|
| `tests/FieldAlignedCurveNetworkTests.cpp` | `e64c38b7032a6efd08edc10049fc0b55fa69f6a5` | `b3e77c9efbf9b4f952708da78fda3dbf8d500f37` | +84/−0 |

**Authority:**
- the handoff, "Mandatory next turn";
- the TB-REV-246 record, "Adversarial review (BB)", BB-1 to BB-4;
- DESIGN: sheets, regions and face charts are separate domains (`:112`); exact-once certificates (`:42`);
- Frozen Definitions G4-B004 (`:4850`: a pipeline-produced region can be multi-isolation) and R5 (`:5537`).

## A Static trace (base `ce46b8721`)

Line numbers are base-blob lines, except those of the new test, which are post-blob lines. In `FieldAlignedCurveNetworkTests.cpp`, base lines after `:8377` move by +84 in the post blob.

1. **Sheets are classifier labels.**
   - `classify_source_surface_labels` (`SurfaceCellTracing.cpp:9165`) floods sheets inside a component. Its only splits are barrier edges, sharp bends when `traverseUnmarkedSharpBends` is false (default true, `SurfaceCellTracing.h:2644`), and close opposing faces (`:9416`–`:9450`; radius 2.5 mean edges, `SurfaceCellTracing.h:2647-2652`).
   - The pipeline passes an empty barrier set (`RemeshPipeline.cpp:12776-12783`) and copies the labels into the tracing options (`:12807-12808`).
2. **Topology regions ignore sheets.** `build_source_topology_regions` (`SurfaceCellTracing.cpp:11260`) joins faces across every edge inside one component that is not a hard feature (`:11335-11343`). A region can therefore span sheets, which is G4-B004's multi-isolation region. An interior edge between different sheets of one region is recorded as an internal isolation seam (`:11482-11486`), not as a boundary.
3. **No network, atlas, cut-graph or plan stage reads sheets.**
   - Atlas non-traversable edges come from hard features or region/component change only (`FieldTransportAtlas.cpp:2397-2408`).
   - Zero `sheet`/`isolation` references in `FieldTransportAtlas.cpp`, `SurfaceCutGraph.cpp`, `EmbeddedGraphTopology.cpp`, `GlobalTopologyPlan.cpp`, `GlobalConformityBaseline.cpp`, `RegionCornerSides.cpp`, `RegionFillFragments.cpp`, `RegionFillTriangulation.cpp`, `RegionSquareMap.cpp`, `RegionQuadSupport.cpp`, `SeamReciprocityCertificate.cpp`, `CertifiedQuadComplexAssembly.cpp`, `QuadAssemblyResourceAdmission.cpp`, `FourSidedDiscQuadrangulation.cpp` or `RegionQuadMeshChain.cpp`.
   - Sheets enter the network only as digest input: the network binding hashes each region (`SurfaceCellTracing.cpp:5838-5898`), and the region hash consumes face sheets and isolation seams (`:11619-11646`).
   - `GlobalTopologyArcKind` is Mandatory/Trace/Cut. Cut arcs come only from cut-graph edges (`EmbeddedGraphTopology.cpp:1878`).
   - **Answer: an isolation seam is neither a Cut arc nor a region boundary. It is absent from the network, cut graph and plan.** It can coincide with a Cut arc only by accident of the cut-graph choice, which does not read sheets.
4. **First chain observation is the Mesh stage.** `assembled_mesh_source_provenance` (`AssembledQuadMeshGeometry.cpp:539-546`) refuses `ambiguous-source-sheet` when a vertex's support rows span sheets or regions. It sets the provenance sheet from the chosen row (`:552`). The chain maps that refusal to stage Mesh (`RegionQuadMeshChain.cpp:246-249`).
5. **Typed `isolationSheets` in chain identities: populated (yes).**
   - The chain writes no occurrence bindings, so provenance closure (`AssembledQuadMeshGeometry.cpp:573` → `PureQuadCompletion.cpp:1403`) takes the non-occurrence path. That path sets `sourceIsolationSheets = {sheet_for_row(selected face)}` (`PureQuadCompletion.cpp:1046-1048`).
   - The stitch identity copies it (`AssembledQuadMeshGeometry.cpp:443`). The authoritative identity requires a non-empty sheet set equal to the support-owned sheets (`PureQuadCompletion.cpp:2645`, `:2759-2761`, `:2809`). Otherwise the chain refuses `uncertified-vertex-identity` (`AssembledQuadMeshGeometry.cpp:582-587`).
   - The sphere chain completes (row 81), so each of its vertex identities carries one sheet. This is per-vertex selection, not ISO-2's exact-once seam certificate: G4-B004's M6 half and R5 stay open.

## B Fixture census

| Fixture | Sheets in one region | Builds chain inputs | Chain on it |
|---|---|---|---|
| `split_isolation_fixture` (`SurfaceCellTransitionQuotientTests.cpp:841`) | yes (injected labels) | no: legacy `build_surface_cell_network` only (`:583`); no atlas/network/plan/baseline | — |
| square topology fixture (`GlobalConformityBaselineTests.cpp`) with split labels | possible via labels | yes | refused at CornerSides by its boundary rails (row 80), a hard-feature reason; it would witness HF-1 again, not sheets |
| `close_sheets`, hairpin, connected close sheets (`SurfaceCellPipelinePhase20Tests.cpp`) | classifier-produced | open meshes (24 boundary edges for `close_sheets`) | boundary rails → the HF-1 decline |
| **committed torus, plain options** | **yes, classifier-produced: `SurfaceCellsPhase10.ExactCommittedTorusDoesNotTreatIsolationSeamAsBoundedDiskBoundary` (`SurfaceCellsPhase10Tests.cpp:5421-5518`)** | **yes: `cp4c_torus_fixture` (`FieldAlignedCurveNetworkTests.cpp:8372`) retains network, cut graph, plan and baseline (`:8381`)** | **refused before sheets (§C)** |
| sphere (rows 59–72, 81) | unknown; no evidence of a second sheet | yes | completes |

The torus is chosen because it is the only real fixture with a classifier-produced multi-sheet region and a full set of chain inputs. `cp4c_remesh_options()` equals the Phase10 torus options except `preserveDebugArtifacts`, which only selects diagnostics (`RemeshPipeline.cpp:12329-12337`). No network or plan is synthesized.

## C Witness (TSV row 82) and prediction

`RegionQuadMeshChainIsolationSheets.TorusMultiSheetRegionIsDeclinedBeforeAnySheetIsRead`, in `directional_surface_cell_producer_tests` (post blob `:8385`–`:8460`).

1. **Non-vacuity** (`:8395`–`:8410`): at least two sheets, and at least one region with at least two sheets and an internal isolation seam.
2. **Premise** (`:8412`–`:8421`): at least one Cut arc on a region walk.
   - The torus cut graph is non-empty (`FieldAlignedCurveNetworkTests.cpp:15690-15692` on the same fixture builder). The plan gives every cut edge Cut arcs (`GlobalTopologyPlan.cpp:1059-1080`) whose interior darts lie in region orbits (`:1086-1095`).
3. **Verdict.**
   - The chain's first two stages are the schedule and corner-side producers, with no admission before them (`RegionQuadMeshChain.cpp:111-124`).
   - If schedules bind, every walk arc is a schedule side (`GlobalConformityBaseline.cpp` schedule builder), and `build_region_corner_sides` checks every side's kind or fails earlier (`RegionCornerSides.cpp:85-115`). So some region fails.
   - **Proven:** refused; at Schedules or CornerSides; no admission; no products; completed `{}` or `{Schedules}`; the same stage, reason and region that the direct producer call returns (`:8423`–`:8446`).
   - **Not proven:** which stage, which reason, which region. CornerSides `unsupported-arc-kind` is likely: the baseline binds arcs without reading their kind. But torus same-region double occurrences (`:8378` test) may stress schedule incidences, and an earlier region may fail turning first. These are TB-247 observations, read from the receipt line (`:8449`–`:8459`), and TB-REV-247 pins them.
4. **Sheets are never read on this input.** Every sheet-reading chain site is at Mesh (§A4), which is unreachable once stage ≤ CornerSides.

## D Decisions

1. **Outcome (a), not (b).** No multi-sheet chain input accepted through Mesh was established by this fixture census; this is not a proof that none exists. Injecting split labels into the sphere's producers would mix a relabelled authority with products bound to the classifier's labels (the region hash covers sheets, §A3). That is synthesis, so it is rejected.
2. **The test pins the classification relationally** instead of guessing literal bytes or reasons (prediction honesty). The literal stage, reason and region are TB observations.
3. **Placement:** `FieldAlignedCurveNetworkTests.cpp`, which owns the cached torus fixture builder. Reusing the cache adds no pipeline run.
4. **No new sphere row for the identity answer.** §A5 follows from code plus the already-accepted row 81. A sphere row could not show more than one sheet.
5. **Routing (BB-2):** refusal → ISO-2 after HF-2, next to the chain's general-input (cut/genus and hard-feature) work. ~~The chain must first accept a non-disc or creased input before sheet authority is reachable.~~ **BD-3 correction:** HF-2 is scheduling order only. ISO-2 requires a real producer-built multi-sheet input reaching the relevant stage; hard features or non-disc support are neither proved necessary nor sufficient.

## E STOP check

- No synthetic network or plan: the torus products are the pipeline's own (§B).
- Reachability is not assumed: the test asserts the premise and the non-vacuity.
- No sheet-authority implementation; no weakened check; the sphere chain and rows 1–81 are unchanged.

## F Residuals

1. **Exact stage, reason and region of row 82** are open until TB-247 (§C3).
2. **The Mesh-stage `ambiguous-source-sheet` guard is unwitnessed** on a real input. No fixture both reaches Mesh and spans sheets.
3. **The sphere's sheet count is unrecorded.**
4. **G4-B004's M6 half and R5's OrdinaryFront isolation-seam identity stay open** (BB-3). Per-vertex single-sheet selection (§A5) is not an exact-once seam certificate.
5. **Row 82 log bytes are unpredicted** (manifest).

## G STOP

CB-288 applies the exact diff and compiles the targets only. Any apply, blob or compile mismatch is a STOP. CB-288 does not run anything and does no gate, registration, promotion or docs closeout.

## H NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-288-P13-CHAIN-ISOLATION-SHEET-REACHABILITY
Owner: compile-only CB; apply frozen diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Isolation_Sheet_Reachability_20261208.md; manifest 7f62862a; diff ccc4db3b.
Do: verify diff sha, pre blob e64c38b7; apply; post blob b3e77c9e, only that path; compile directional_surface_cell_producer_tests, directional_compiled_api_tests, directional_surface_cell_completion_tests; no runtime.
STOP: blob/sha mismatch, edit beyond diff, compile failure (report, do not fix).
Then (each step CB/TB/REV): TB-247 -> degraded producers (AX-2) -> HF-2 (CA-6b) -> ISO-2 -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```

## Review verification

Independent check passed (Haiku verifier, runtime-free). The NEXT_TURN in section H replaces the author's draft.

- Full sha256: diff `ccc4db3bdfd36c429aea724b08373b0fbf063ddc96a58420ab33ba133f2bd1c1`; manifest `7f62862af3d2b54149a7d8b23a2067916fd8774f8bc20ce630a70496abaae9cd`; TSV `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0` (82 rows; the first 18518 B are cmp-identical to CB-287).
- Blob `e64c38b7` → `b3e77c9e`, only that file changed. +84/−0, tests only.
- C++20 `-fsyntax-only`: 0 errors.

Trace claims confirmed in source:

- Regions merge across non-hard-feature edges regardless of sheet (`SurfaceCellTracing.cpp:11336-11343`); inter-sheet edges become internal isolation seams (`:11482-11486`), not boundaries.
- The atlas has no sheet term (`src/authority/FieldTransportAtlas.cpp:2398-2409`; the DEFN path/line is off by one).
- The chain's closure takes the non-A5 fallback and sets one sheet per vertex (`PureQuadCompletion.cpp:1036-1048`).
- Cut arcs lie on region walks (`GlobalTopologyPlan.cpp:1059-1095`, with `:1602-1608`).

Oracle assessment: non-vacuous. Producing products fails the row, and so does both direct stages succeeding. The receipt line is printed, not asserted.

Critical limitation, accepted and recorded: row 82 does NOT discriminate on sheets. The refusal comes from a non-Trace walk arc, most likely Cut (torus genus); the body neither identifies the refusing arc nor asserts that Mandatory arcs are absent. It proves only that multi-sheet torus input is declined before any sheet is read. Still unknown:

- whether a genus-0 multi-sheet region without Cut/Mandatory arcs exists and reaches the Mesh stage;
- whether the `AmbiguousSourceSheet` guard (`AssembledQuadMeshGeometry.cpp:539-546`) handles such input correctly.

Decision under the standing rule: accept the decline witness as ISO-1. The outcome is refusal. ISO-2 (sheet authority, G4-B004 exact-once, R5) was scheduled after HF-2, but TB-REV-247-R1 BD-3 corrects the implied dependency: only an authentic reachable multi-sheet witness establishes its entry premise. BD-4 additionally requires independent seam inventory and occurrence consumption, not only a Mesh-guard witness. Rejected: strengthening row 82 to a sheet discriminator (no real genus-0 multi-sheet chain fixture is known); synthesizing a relabelled sphere (fabrication).

Residuals:

- Row 82's exact stage, reason, region and log bytes are unpredicted; TB-247 records them from the receipt and TB-REV-247 pins them.
- The Mesh-stage ambiguous-source-sheet guard is unwitnessed.
- The sphere's sheet count is unrecorded.
- G4-B004's M6 half and R5 stay open.

Runtime-free.
