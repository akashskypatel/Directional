# M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN — exact breakpoints and region fill fragments (2026-11-28 UTC)

## Situation

This turn defines A4D2 part 3, the fill domain, narrowed by [TB-REV-197 adv.](Architecture_M6_CP3_TB_REV_197_Adversarial_Review_20261128.md) JJ2–JJ5.

It freezes two compile-only CBs, both pure functions with no production caller, and one shared test gate:
- CB-223 turns every A3 breakpoint into an exact source point;
- CB-224 builds the exact fragment polygons of every region and adds an independent exact coverage check.

Triangulation, breakpoint insertion and the region-to-square map are left to later turns. This turn is runtime-free: nothing was built or run, and no product, test or selector byte changes on the branch.

## FD1 — CB-223: breakpoint source point (A3 module)

- **Function.** `breakpoint_source_point(support, location)` and `breakpoint_source_point(baseline, span, ordinal)` turn a `ConformityBreakpointLocation` into a canonical exact `ExactSourcePoint`.
  - On a face piece the barycentric coordinates are interpolated exactly. This is exact because a piece is straight in its face's barycentric coordinates.
  - On an edge piece the edge parameter is used.
  - Typed failures: `SpanNotScheduled`, `OrdinalOutOfRange`, `SupportPieceUnreadable`.
- **Why the A3 module owns it.** A4D3 puts schedule lookups in the A3 module. `edge_arc_schedule` (`SurfaceCellTracing.cpp:14852–14935`) handles edge pieces only and is left untouched. It is the O50 duplicate, removed later by the dispatch slice.
- **Guards**, run on every span of the sphere and genus_two plans:
  - ordinals 0 and n equal the span's ends exactly;
  - points lie on their support piece, strictly in order;
  - edge pieces agree with an independent edge-parameter calculation, because `edge_arc_schedule` cannot be called from tests;
  - the reversed span maps ordinal j to n−j at the same point (D7b).
- **How the D7b check works.** It re-derives the span's runs from the fixture mesh and `metricField.targetSize`. It first asserts that the forward re-derivation reproduces the plan's own breakpoints. This guards against a bug in the test's own re-derivation.
- **Typed-failure guard:** an out-of-range ordinal and an unknown span.

## FD2 — CB-224: region fill fragments (A4)

- **Function.** `build_region_fill_fragments(F, nV, sourceAuthority, plan)` returns, for each A2b region, one fragment per source face it lists. A fragment holds:
  - the face;
  - the face's oriented corners;
  - a CCW ring of exact vertices, each an `ExactSourcePoint` plus its face barycentrics, with no doubles.
- **How rings are assembled.**
  - The plan arcs' `sourcePath` pieces (`GlobalTopologyPlan.h:44–62`) are combined with the face's edge intervals into a face-local planar graph. This follows the method of `actual_complement_component_count` (`EmbeddedGraphTopology.cpp:3528–3940`).
  - Each fragment is assigned to the region whose walk runs along its pieces on the left, using the face-walk rule at `:3364–3389`.
  - Crossings and contacts already appear as exact ends of the pieces, so `CutCrossingBinding` is not re-read.
- **Eight typed refusals:**
  - the source index is unavailable;
  - a piece point is off its carrier;
  - the face graph is not planar;
  - the face graph is disconnected;
  - a fragment is not simple;
  - a fragment's region is ambiguous;
  - a fragment's face is not listed by its region;
  - a region lists a face in which it has no fragment.
- **Independent coverage oracle**, test-side code that never calls the builder's internals.
  - For every source face, the exact barycentric shoelace areas of all its fragments, summed over all regions, equal the face's area.
  - Every ring is closed, CCW and simple.
  - **TB-REV-198 correction (KK1):** these checks are necessary, not sufficient for disjoint complete coverage. Two copies of a half-face ring pass the area sum while leaving a hole. Keep all checks, add independent exact oriented incidence and no overlap/gap before accepting triangulation. KK2 exact face local fraction and KK3 occurrence multiplicity/edge-piece binding also remain required; see [TB-REV-198](Architecture_M6_CP3_TB_REV_198_Region_Fill_Domain_Independent_Review_20261128.md).
- **Walk check.**
  - Each region's fragment faces must equal its listed faces exactly.
  - The face pieces along its rings must equal its walk's face pieces, in the walk's direction.
  - Limit: edge pieces (slides, rails, cuts) are not compared. Global coverage still covers them, and this limit is carried to the triangulation DEFN.
- **Receipt**, printed and not asserted, for each fixture:
  - fragments in total and per region;
  - zero-area fragments;
  - fragments whose vertices are all collinear;
  - fragments touching a slide;
  - walk nodes in a face interior.

  Degenerate fragments are measurements for the next DEFN (JJ5).
- **Determinism:** repeated builds are equal.

## FD3 — Placement and boundary

- **Test placement.** All seven tests live in `tests/SurfaceCellTracingDisplayTests.cpp` (binary `directional_compiled_api_tests`).
  - That is where the default-options sphere and genus_two fixtures used by the corner-sides tests already live.
  - The producer binary's cp4c fixture uses a different plan (`lengthRatio` 0.2).
  - The new tests are separate gtest cases, so row 858's log is unaffected.
- **Not included:**
  - no triangulation, breakpoint insertion, side binding or map;
  - no writes into earlier-stage objects;
  - `edge_arc_schedule` unchanged.

## FD4 — Frozen successors

The exact identities are in the [exact manifest](gates/Architecture_M6_CP3_CB223_CB224_TB198_Region_Fill_Domain_Exact_Manifest.md).

| CB | Diff | SHA-256 | Size | New gate rows |
|---|---|---|---|---|
| CB-223 | [`…CB223_P13_Breakpoint_Source_Point_Exact.diff`](Architecture_M6_CP3_CB223_P13_Breakpoint_Source_Point_Exact.diff) | `9ab98904f22c13729e851f8aa4c3aaf40e756e5728a248194418ed22742c2269` | 20,627 B, +375/−0 | 1024–1025 |
| CB-224 (on CB-223) | [`…CB224_P13_Region_Fill_Fragments_Exact.diff`](Architecture_M6_CP3_CB224_P13_Region_Fill_Fragments_Exact.diff) | `f2fd0b31e69ea5c6d27423d7f79e57e4360720c6a0e655470ce960fe50843aa2` | 41,891 B, +899/−0 | 1026–1030 |

**TB-EXEC-198:**
- All 1030 rows must pass.
- Rows 1–1023 must be N1–N3-equal to TB197 result `15273792349`.
- The row 1029 receipt is recorded verbatim.

**Falsifiers:**

| Failing row | What it falsifies |
|---|---|
| 1024 | The evaluator. Record which check failed. |
| 1026 | Fragments could not be built. The typed refusal is the finding. |
| 1027 | The exact partition. Record the face. |
| 1028 | The region/walk binding. |

**Authoring and review.** An Opus sub-agent wrote both diffs against FD1–FD3 with no stop. I reviewed:
- the API and its refusals;
- the oracle's independence, since it sums exact barycentric areas in test code;
- that degenerate fragments are counted, not hidden.

**Verification** (independent Haiku pass, syntax only; this is not compile evidence):
- Both diffs apply in order on `89066d390` and reverse-apply in order exactly. Their hashes, sizes and line counts match.
- Every pre- and postimage hash matches the manifest.
- `-fsyntax-only` gives 0 errors at every step.
- The location-stripped warning lists for existing files are unchanged (20 and 24). `RegionFillFragments.cpp` has 19 warnings, all from existing headers.
- No plan identifier appears in the code. The one "A3" in a comment is the DESIGN stage name, which I accept.
- The CMake change only adds `RegionFillFragments.cpp`.
- The test file belongs to `directional_compiled_api_tests`, the binary of row 858.
- No existing test body changes. The new code adds four function-local fixture caches, and the existing cache and `run_fixture` signature are unchanged.
- There is no production caller.

**Gate manifest:** 1030 rows, SHA-256 `af860db7ef04a17ce93a3d523f2b1488c104a2f698bcf3ca04d0d0317852d4f2`. Its header plus rows 1–1023 equal TB197's `775b7662…a433`, and membership is 1111.

**Risks:**
- A face piece collinear with a face edge would be refused as a non-planar face graph.
- Ownership orientation is checked by row 1028 only.
- Uniqueness of the sphere's fragments is inferred; TB-EXEC-198 measures it.

## Turn sequence

1. CB-223 — NEXT. Compile only.
2. CB-224. Compile only.
3. TB-EXEC-198, then TB-REV-198.
4. DEFN fill-domain triangulation and boundary binding. No single-side triangle; uses the TB198 receipt.
5. DEFN region composition. Exact uniform-weight solve under a work budget (JJ4).
6. DEFN 65B.
7. DEFN four-sided domain completion (O53, HH1, HH2).
8. DEFN sphere region construction.
9. Rail/cut corners → Vase → 65D → O41 and the switch.

Steps 4 to 7 each run CB, then TB, then review.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | JJ3: the evaluator now exists in the A3 module; O50's removal of the duplicate is carried. JJ5: the coverage oracle and receipt are frozen. JJ2: the side-assignment and no-single-side-triangle premises are carried to the triangulation DEFN. JJ4, HH1, HH2 and O53 are carried. |
| Owner questions | None. |
| Boundary | Runtime-free. Definition, frozen diffs and manifest only. |
