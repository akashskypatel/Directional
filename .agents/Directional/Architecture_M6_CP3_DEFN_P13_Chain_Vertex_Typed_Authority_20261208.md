# M6-CP3 DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY (2026-12-08 UTC)

Runtime-free definition of slice S3a-1.

**Authority:**
- TB-REV-239 AQ-1..AQ-4;
- TB-REV-238 AP-2 and AP-4;
- the [S2 writer DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Quad_Lineage_Writer_20261207.md) (format);
- the [chain chart-set DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Chart_Set_20261206.md) (rule B3, owner-check conditions 1–5);
- DESIGN single typed authority and A8.

**Frozen:**
- diff `Architecture_M6_CP3_CB281_P13_Chain_Vertex_Typed_Authority_Exact.diff` (`107fe298…e76e`, +267/−14);
- the [manifest](gates/Architecture_M6_CP3_CB281_TB240_Chain_Vertex_Typed_Authority_Exact_Manifest.md) (`06f2bded…91ef`);
- the TSV, 46 rows (`bf7ce044…cd11`).

No build or runtime was run. `-fsyntax-only` gave 0 errors.

**Outcome.** The chain vertex writer publishes typed region, sheet and chart authority by calling the codebase's single closure. It adds no new derivation. A closure refusal is a typed, transactional writer refusal. Identities and cycle hashes stay unset; they belong to S3a-2.

## A Census (origin `cbbdb40c4`)

1. **The single closure.** `pure_quad_detail::close_completion_lineage_source_authority` is documented as "the single region/sheet/chart closure implementation shared by patch completion and authoritative phase-front completion" (`include/directional/geometry/PureQuadCompletion.h:522-536`).
   - Its adapter for materialized meshes is `validate_materialized_completion_domain_ownership` (`h:552-563`; `src/geometry/PureQuadCompletion.cpp:1352-1400`).
   - The adapter checks owners, re-resolves each support from provenance and requires it to equal the lineage's exact `sourceSupport` (`cpp:1391-1397`). It then closes each vertex.
   - In the non-occurrence branch (`cpp:1037-1061`): regions = `{region_for_row(provenance row)}`, sheets = `{sheet_for_row(provenance row)}`, charts = `chart(f)` for every incident face f with that region and sheet that rebinds. Charts are then sorted and deduplicated, and an empty chart set is refused as `CompletionOwnershipMissingPublishedSourceChart` (`cpp:1314-1321`).
2. **The chain already passes this closure.** TB221/TB239 row 39 (`SphereChainLineagePassesTheOwnershipValidator`) runs it on the chain product mesh with no hard-feature edges, and asserts at least one chart and exactly one region and sheet, those of the provenance row. The final-validation inputs run it too (`tests/…:7366` ff.). It is the validated authority. The writer today leaves the three lists empty for it (`AssembledQuadMeshGeometry.h` doc; `.cpp:520-528`).
3. **The validated chart-set rule.** Rows 1–11 build rule B3 in test code, `chain_vertex_chart_set_lineage` (`tests/…:10804`): charts of every row containing the support, with those rows' regions and sheets. `canonical_authoritative_identity` accepts B3 for all 5976 vertices (row 1).
   - B3 and the closure agree whenever all rows incident to the support share one region and sheet, and each of them rebinds.
   - The writer already refuses `AmbiguousSourceSheet` when the incident rows differ in region or sheet (`AssembledQuadMeshGeometry.cpp:496-503`).
   - So on any vertex the writer accepts, the region and sheet sets are singletons in both, and the chart sets differ only if a rebind fails. Row 41 tests exactly that.
4. **Sheet meaning for chain vertices.**
   - The isolation sheet is `sheet_for_row` of the rows incident to the vertex's exact support. That sheet is unique, because ambiguity is refused.
   - `owner_validated_typed_authority_certificate` (`cpp:2687`) requires that the claimed sheets equal the set of `sheet_for_row` over the claimed charts' rows (condition 5, chart-set DEFN §A).
   - The closure takes charts only from rows of that sheet, so condition 5 holds by construction.
   - `typed_lineage_stitch_identity` (`cpp:2819-2836`) needs all three lists non-empty plus `sourceSupport` (`:2828`). The closure guarantees this, so S3a-2 can consume the lists unchanged.
5. **Hard-feature edges.**
   - The chain receives no rails. Its domain refuses every non-Trace arc at CornerSides (`src/geometry/RegionCornerSides.cpp:111-114`).
   - Rows 1–11, row 39 and the chart-set DEFN all use the empty hard-feature set (chart-set DEFN §B "Scope").
   - The writer therefore passes `nullptr`, which the adapter treats as the empty set.
6. **Readers affected.**
   - Row 38's three empty-list assertions (`tests/…:6865-6867`) encode the old "left for the closure" behaviour. They are replaced by stronger value assertions (manifest, Predictions).
   - Row 39 and the final-validation inputs re-run the closure. In the non-occurrence branch the closure recomputes all three lists from source authority (`cpp:1037-1061`), so a second run gives the same result.
   - Rows 13 and 14 do not read the lists. The row-14 hash pins (`:7182-7183`) are untouched.
   - Tally windows in rows 3–8 open after the chain is built (`:10984`, `:11056`, `:11121`; row 7 and row 8 bodies), so their counts are unchanged.
   - No other reader exists: `build_region_quad_mesh` has only test callers, as in S2 §A1.

## B Contract

`assembled_mesh_source_provenance` behaves as before through its per-vertex loop, including all existing refusals at the first offending vertex. It then calls `validate_materialized_completion_domain_ownership(result, sourceFaces, &sourceAuthority, nullptr, failure)`:
- **Success:** the result's lineage carries the closure's regions, sheets and charts. Stitch and authoritative identities remain unset.
- **Refusal:** the writer returns `{UnclosedSourceAuthority, vertex: nullopt}`. The partially closed local copy is discarded. The input is const and the result variant holds only the failure.
- **Unchanged:** quad lineage, backend, source patch, provenance, sourcePoint, sourceSupport, vertex count and order.
- **Chain:** the chain maps the new reason through the existing Mesh-stage refusal (`RegionQuadMeshChain.cpp:247-249`).

## C Decisions (owner delegation)

1. **Reuse the materialized-mesh adapter as is.**
   - Rejected: writing B3 into production. That would be a second derivation path, contrary to the single-closure contract at `h:522-529`.
   - Rejected: calling `close_completion_lineage_source_authority` per vertex in the writer to report a vertex index. That would duplicate the adapter's loop, graph and resolver set-up for a diagnostic.
   - Rejected: publishing the lists in the chain stage after the writer. That would put two writers on the same lineage.
2. **Add the typed reason `UnclosedSourceAuthority = 3`**, appended to the writer's own enum. Existing values stay unchanged; no backend, gate or digest enum is touched.
   - Rejected: reusing `MissingSourceFace` or `AmbiguousSourceSheet`, which would mistype the refusal.
   - Rejected: carrying the closure's string, which would add a field to the failure for diagnostics only.
3. **Use no hard-feature edges** (A5).
   - Rejected: a new hard-feature parameter on the writer and chain, which the chain has no source to fill. That belongs to the hard-feature scope slice.
4. **The sheet is the incident rows' unique sheet** (A4).
   - Rejected: the provenance row's raw `SurfacePoint::sheet`. That is a representation leaf the chart graph never trusts (`SourceChartTransitions.h:229-236`), and reading it would be row-derived.
5. **Use B3, test-local, as the oracle for row 41.** It is the owner-validated rule and is independent of the closure's code path.
   - Rejected: re-running the closure in the test, which would be the writer's own predicate.

## D Witnesses (rows 41–46; predictions in the manifest)

| Row | Claim | Fails if |
|---|---|---|
| 41 | All 5976 lineages' lists equal B3's sorted sets. A copy keyed with B3's placeholder stitch identity passes `canonical_authoritative_identity`. Own identities are unset. | a chart is missing, non-incident or extra; a region or sheet differs; an identity is published |
| 42 | Mesh vertices, quads and positions equal `assembled_quad_mesh`; the 5974 records equal `assembled_mesh_quad_lineage`'s field for field; per-vertex reference fields hold (output and local vertex, kind, sourcePatch 0, provenance bit for bit, exact support, no quotient, occurrence, equivalence or relation path) | the closure reorders or rewrites any of them |
| 43 | Same-direction shared edge → graph unavailable → `UnclosedSourceAuthority`, no vertex, failure only, input lineage empty. The consistently oriented control is accepted with the row's region and sheet and non-empty charts. | lineage without a published chart is returned; the control is refused or lacks typed authority |
| 44 | Two sheets on the shared edge → `AmbiguousSourceSheet` at vertex 2, after vertices 0 and 1 were written; failure only | ambiguity is settled by choosing a row; a partial mesh is returned |
| 45–46 | TB221 synthetic provenance rows, whose positive controls now pass the closure | the closure refuses an in-scope single-face or two-face input |

Rows 1–40 are carried byte-identical. Row 38's body is strengthened, with its hash unchanged.

## E Falsifiers

- Authority read from position, row index, hash or the raw provenance sheet.
- A second closure or encoding.
- A change to S2 records or vertex reference fields (row 42).
- A change to the row-14 pins.
- A weakened or lost guard.
- An identity or cycle-hash write.

## F STOP conditions and residuals

**STOP:** none fired. The authority owner is resolved (A1–A2, C1). There is no gate, backend enum, digest or RemeshPipeline change, and no identity work.

**Residuals:**
- **AQ-2:** `sourcePatch = 0` is a fabricated owner. S3a-2 must not key identities on it. Its honesty goes to CA-4b/65D.
- **AQ-3:** the row-14 cycle-hash pins are replaced in S3a-2.
- **Hard-feature scope:** the chain's typed authority uses the empty set until that slice runs.
- **Row 41 rebind risk:** see the manifest.
- **Carried unchanged:** P1 to S3b, the `:2898` reuse witness, CA-4b.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-281-P13-CHAIN-VERTEX-TYPED-AUTHORITY
Owner: compile-only CB; apply the frozen chain vertex typed-authority diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Typed_Authority_20261208.md; gates/Architecture_M6_CP3_CB281_TB240_Chain_Vertex_Typed_Authority_Exact_Manifest.md (sha256 06f2bdedadbfb26cf13fb6eabef9ee5a4f0e80d7b57c3960fc8b472c569391ef); diff 107fe298906c50d51454373bd2b49ca63139d2806add6de5fc8519414295e76e.
Do: verify diff sha and pre blobs 29f4672a, 7817eb7b, 3fb5d1ff, 0818db58; apply; verify post blobs f08a18e9, 792a90c1, aab92869, 9e50b882, only those four files; compile directional_compiled_api_tests, directional_surface_cell_producer_tests, directional_surface_cell_completion_tests; no runtime.
STOP: blob/sha mismatch, edit beyond diff, compile failure (report, do not fix), gate/enum/digest/RemeshPipeline change.
Then: TB-EXEC-240 (TSV rows 1-46)/TB-REV-240 -> DEFN-P13-CHAIN-VERTEX-IDENTITY-AND-CYCLE-HASH (S3a-2; reuse the existing derivations and encoding; no sourcePatch key) -> CB/TB/REV -> DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b incl. P1) -> CB/TB/REV -> DEFN-P13-DEFAULT-PATH-CYCLE-HASH -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 delegated; CA-4b and sourcePatch honesty if aggregate caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review verification

Independent Haiku check: PASS.
- Diff sha `107fe298…` is +267/−14 and applies cleanly; four pre and four post blobs match; only those files change.
- Manifest sha `06f2bded…91ef`.
- TSV header and rows 1–40 are byte-identical to TB239. Rows 41–44 are new, at `tests` :11812, :11863, :11957, :12011. Rows 45–46 are pre-existing, at :6884 and :7223.
- The row-41 oracle is test-local (:10757–10827) with no closure call.
- No identity, cycle-hash, gate, digest or RemeshPipeline change.

Production change: the vertex-typed authority calls the existing `pure_quad_detail::validate_materialized_completion_domain_ownership` (`src/geometry/PureQuadCompletion.cpp:1352`) once, after the per-vertex loop.

Notes (not weakening):
- Row 38 checks only that charts are non-empty; row 41 pins the exact sets.
- Row 43's no-partial-write follows from the variant result; its empty-lineage check is on the input.
- The closure's failure string is dropped. This is diagnostic only; a residual.
- Passing no hard-feature edges is valid only while the chain refuses non-Trace arcs. Revisit in the hard-feature scope slice (CA-6b).
