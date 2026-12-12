# M6-CP3 DEFN-P13-CHAIN-CHART-SET (2026-12-06 UTC)

Runtime-free definition. Base `15e9ea75c`. This is slice S3 of the [DISPATCH DEFN](Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_20261205.md), moved first per CA-3.

Authority:
- `PureQuadCompletion.cpp` `owner_validated_typed_authority_certificate`;
- the [CHAIN-VERTEX-LINEAGE DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Lineage_20261205.md) V2/B3;
- [CHAIN-PATCH-IDENTITY](Architecture_M6_CP3_DEFN_P13_Chain_Patch_Identity_20261205.md) BA-1.

**Outcome:** one test-only diff is frozen ([manifest](gates/Architecture_M6_CP3_CB270_TB229_Chain_Chart_Set_Exact_Manifest.md)).

## A Acceptance conditions (exact)

The public entry point is `pure_quad_detail::canonical_authoritative_identity` (`PureQuadCompletion.cpp:3265-3280`, declared at `.h:765`). It builds a `SourceChartTransitionGraph` with the given hard-feature edges (empty if null) and returns a valid identity only if **both** of these hold:
- `owner_validated_typed_authority_certificate(lineage, …)` succeeds;
- `lineage.stitchIdentity.valid()` is true.

`canonical_typed_authority_identity` (`:2793-2817`) adds no condition beyond these for vertex, edge or face supports.

**Pre-normalization** (`typed_lineage_authority_certificate`, `:2618-2639`): regions, sheets and charts are sorted and deduplicated. All three must be non-empty, and `sourceSupport` must be present.

**Owner check** (`:2686-2752`; conditions at the lines below):
1. **Inputs.** `F` has 3 columns, `sourceAuthority.matches_source_faces(F)` holds, and the graph is `available()` (`:2692-2697`).
2. **Chart canonicality.** For every claimed chart c:
   - `source_face_row(c)` resolves (`:2704-2708`), which itself requires `chart(row) == c` (`SourceChartTransitions.h:254-264`);
   - and `chart(face) == c` holds again (`:2713-2716`).
3. **Incidence** (`source_support_is_incident_to_face`, `:2641-2684`, checked at `:2709-2712`). Face f must contain the support's vertex set:
   - for a vertex support, f contains that vertex;
   - for an edge support, f contains both ends;
   - for a face-interior support, f's sorted vertices equal the key's.
4. **Authority consistency** (`:2717-2738`), with r = `region_for_row(f)` and s = `sheet_for_row(f)`:
   - region r's member face exists, and its sheet is s;
   - the graph's region and sheet for c equal r and s.
5. **Set equality** (`:2741-2751`). The normalized set of r over all claimed charts must equal the claimed `topologyRegions`, and likewise the set of s must equal `isolationSheets`.

**Consequence.** Any non-empty set of canonical charts of faces incident to the support passes, if the regions and sheets are exactly those faces' regions and sheets. Conditions 2 and 4 are authority facts and are not choices made by the lineage. A single non-incident chart refuses at condition 3.

## B Rule B3 (exact)

For a chain vertex with exact point p (`AssembledVertex::point`, an `ExactSourcePoint`):

- **sourceSupport.** `SourceVertexSupport{v}` when p is a vertex v; `SourceEdgeSupport{e}` when p is an `ExactSourceEdgePoint` on edge e; `SourceFaceInteriorSupport{k}` when p is an `ExactSourceFacePoint` in face k. The canonical constructors (`ExactSourcePath.h:50-58`) make an edge point at parameter 0 or 1 a vertex, so a face point lies strictly inside its face.
- **sourceCharts.** `{ chart(f) : f a row of F that contains the support's vertex set }`, with the graph built from (F, sourceAuthority, hard-feature edges).
- **topologyRegions / isolationSheets.** `{ region_for_row(f) }` and `{ sheet_for_row(f) }` over the same faces.

How B3 meets each condition, per support kind:

| Condition | Vertex v | Edge e | Face k |
|---|---|---|---|
| 2 canonicality | every chart is `chart(f)` by construction; it exists iff the graph assigns f a chart (the test asserts this for all faces used) | same | same |
| 3 incidence | the faces chosen are exactly those containing v (the fan) | those containing both ends | the single row whose vertex set equals k |
| 4 consistency | authority fact for each f (the test is the falsifier) | same | same |
| 5 set equality | regions and sheets are computed from the same faces | same | same |

Non-emptiness holds because every support has at least one incident face on a closed triangle mesh. The test asserts this through acceptance.

**Scope.**
- On the sphere, the hard-feature edge set is empty, which matches R1 (no rails) and the call with `nullptr`. Hard-feature scope stays with the hard-feature scope DEFN.
- B3 uses only `SourceSupport`, `SourceChartTransitionGraph::chart` and `region_for_row`/`sheet_for_row`. It needs no new authority.

## C Frozen slice (test-only; CB-270)

The diff adds two tests and test-local helpers to `tests/SurfaceCellTracingDisplayTests.cpp`:
- It builds the chain via `sphere_region_quad_chain(kQuadAssemblyResourceBudget)` (`:6188`).
- It builds each vertex's lineage per B3. The stitch identity is a fixed valid placeholder that is not under test; it is identical in the control.
- **Positive test.** `canonical_authoritative_identity` accepts all vertices, and the accepted count equals 5976 and equals `complex.vertices.size()`.
- **Control.** Vertex 0's accepted set gets one extra canonical chart, of the first face not containing its support, together with that face's region and sheet. Only condition 3 then changes, so the control must be refused.

Hashes, blobs, the TSV, the template derivation and its controls are in the [manifest](gates/Architecture_M6_CP3_CB270_TB229_Chain_Chart_Set_Exact_Manifest.md):
- diff `be531a9e…5682d`;
- TSV `598eed25…bd83dd`;
- manifest SHA-256 `48f642e0215f242ec0f28c1c6acf8789e962f2b77d00351027de934efe4dc65e`.

**Falsifiers.**
- Row 1 RED means B3 fails the owner check on the sphere: some face lacks a chart, or condition 4 fails. Route that to a B3 revision, never to a relaxation of the owner check.
- Row 2 RED means the incidence check does not discriminate, and the control is invalid.

## D Carried

- **B1**: backend name (owner).
- **B3**: rule defined here; it is still to be wired at the flip.
- **B4**: wrong-owner validator plus C1–C7.
- **B5**: scope.
- **B6**: quad-origin list.
- **B7**: chain authority validator on every insertion.
- **B8**: production sizes.
- **B9**: aggregate admission cap and budget merge.
- **B10**: R5(a) verifier.

TB213 RED and the accepted selector are preserved. There is no product, production, validator or tier change.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-270-P13-CHAIN-CHART-SET
Owner: compile-only CB; apply the frozen test-only diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Chart_Set_20261206.md; gates/Architecture_M6_CP3_CB270_TB229_Chain_Chart_Set_Exact_Manifest.md (sha256 48f642e0215f242ec0f28c1c6acf8789e962f2b77d00351027de934efe4dc65e); diff be531a9e20d2223297affbe33dbd7727f51e49ddeecce7a25037e5bbb265682d.
Do: verify diff sha and pre blob c2b79d3b; apply; verify post blob 9e905b5e and that only tests/SurfaceCellTracingDisplayTests.cpp changed; compile directional_compiled_api_tests; no runtime.
STOP: any blob/sha mismatch, any edit beyond the diff, product/production change, compile failure (report, do not fix), gate hiding TB213 RED, validator relaxation, tier decision.
Then: TB-EXEC-229 slice (TSV 598eed255157e21082b225c0e3c9b04dcd83d7da29f516b64cf3643356bd83dd, 2 rows, template pins per manifest) -> TB-REV-229 -> DEFN S1 chart-authority census (count-only, CA-1/CA-2) -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review verification (2026-12-06)

- **Independent verifier (reported).** An independent Haiku verifier ran with its own script; the script and its output are not in the repository. Per its report, it reproduced the diff sha `be531a9e…`, the pre blob `c2b79d3b`, the post blob `9e905b5e` (+160/−0, tests only), the manifest sha `48f642e0…` and the TSV sha `598eed25…`. It reproduced the predicted hashes for row 1 (`4ca8b531`) and row 2 (`774895c2`) from TB228 `raw/33.log`, and, as controls, the observed TB228 rows 34 and 35.
- **Closing check (repository artifacts).** The closing agent confirmed: diff sha256 `be531a9e20d2…`; manifest sha256 `48f642e0215f…`; TSV sha256 `598eed255157…`; manifest rows 1 and 2 carry `4ca8b5312f8a…` and `774895c2b0e2…`. Applying the diff to a temporary index (no working-tree change) gave post blob `9e905b5ee5f4…`, one changed file, +160/−0. The closing agent did not re-read the raw TB228 logs or rows 34 and 35.
- **Residual DC-1.** The control asserts only that `valid()` is false, not the refusal reason. The added chart, region and sheet are all read from authority, so conditions 2, 4 and 5 hold by construction and only incidence (condition 3) can fail. This was accepted. TB-REV-229 must confirm, by reading the code, that no other refusal path applies.
- **Residual DC-2.** The silence premise was checked for the added lines. The helper's callees were checked statically only; TB-EXEC-229 itself confirms it.

