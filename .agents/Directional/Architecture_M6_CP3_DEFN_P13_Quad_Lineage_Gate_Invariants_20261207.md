# M6-CP3 DEFN-P13-QUAD-LINEAGE-GATE-INVARIANTS (2026-12-07 UTC)

**Authority:**
- [TB-REV-237 review](Architecture_M6_CP3_TB_REV_237_Quad_Lineage_Schema_Independent_Review_20261207.md), AO-1..AO-4;
- DESIGN A8 (`:235`, independent lineage checks) and `:804` (one cell to one quad, complete lineage);
- [S1 schema DEFN](Architecture_M6_CP3_DEFN_P13_Quad_Lineage_Schema_20261207.md) and its CB-278/TB-237 manifest and TSV (format precedent).

Base `cb8d69bdd`. Runtime-free: no build or run. The only local check was `-fsyntax-only` in a scratch worktree.

**Outcome.** The exact diff, manifest and TSV are frozen for CB-279 / TB-EXEC-238. No STOP fired: every gate input already satisfies the three invariants (§A), so the checks reject no current product path.
- Diff `Architecture_M6_CP3_CB279_P13_Quad_Lineage_Gate_Invariants_Exact.diff`, `7c8d8e89…80ff`, 10288 B, +137/−3 over three files.
- Manifest `gates/…CB279_TB238_Quad_Lineage_Gate_Invariants_Exact_Manifest.md`, `65177cba…375f`.
- TSV `gates/…CB279_TB238_Quad_Lineage_Gate_Invariants_Slice_Case_Manifest.tsv`, `b363604c…eda1`: rows 1–18 byte-equal to TB237, plus rows 19–26.

## A Census (origin `cb8d69bdd`)

**Gates.** Both are in `src/geometry/PureQuadCompletion.cpp`:
- `validate_completed_output_lineage` at `:4323`;
- `validate_pure_quad_output_lineage` at `:4356`.

**Gate callers.**

| Caller | Gate | Input |
|---|---|---|
| `src/pipeline/RemeshPipeline.cpp:14488` (product; result read at `:14740` `completionAccepted` and `:14802` failure reason) | completed | `aggregateLineageMesh` lineage against `completedQuads` rows (`:14450-14464`) |
| `src/geometry/PatchDescriptor.cpp:2898` (product; reused-completion rebind) | pure-quad | `reused` after retarget (`:2882`) and ownership (`:2888`) |
| `tests/SurfaceCellTracingDisplayTests.cpp:7019`, `:7050`, `:7144` (rows 12, 13, 14) | completed | chain mesh: no quad lineage; row 13 control `{q,0,Pattern,q}` (`:7061`) |
| `tests/PureQuadCompletionPhase18Tests.cpp:1079`, `:1113`, `:1129` | pure-quad | one `{0,9,Pattern,0}` record; a completed patch with its lineage cleared |

**`valid()` readers.** `PureQuadFaceLineage::valid()` (`PureQuadCompletion.h:329`) has exactly two readers:
- the completed gate's lambda (`:4336-4338`);
- the pure-quad gate's lambda (`:4356`).

The test oracle (`tests/support/SurfaceCellProductOracle.cpp:672-676`) checks the field domain itself and does not call `valid()`. No other reader exists in `src`, `include`, `python` or test support.

**Writers that reach a gate.** For each, outputQuad == row holds:

| Writer | Reaches | Row proof | Region / backend |
|---|---|---|---|
| `project_verified_surface_products`, `RemeshPipeline.cpp:9216-9229` | `:14402` (phase-front path; also `:13995`) | fresh result (`:9137`); `quads.push_back` (`:9220`) and lineage push (`:9229`) in one loop with `outputQuad` the loop index (`:9222`) | ClosedForm; region -1 (default) |
| `stitch_pure_quad_patches`, `PureQuadCompletion.cpp:3775-3808` (via `PatchDescriptor.cpp:3074`, `:3250`) | `:14406-14408` | `outputQuad = quads.size()` before each push (`:3778-3785`); one lineage push per quad (`:3808`) | copies the patch record whole; region is that record's |
| per-patch records: `validate_completion_domain_ownership`, `PureQuadCompletion.cpp:1740-1786` (sole `return true` `:1786`; called at `:2529` and `PatchDescriptor.cpp:2888`) | stitch input; `PatchDescriptor.cpp:2898` | `clear()` (`:1740`), then `outputQuad = localQuad` over `mesh.quads` (`:1752`) | `operation = mesh.backend` (0–5; no writer sets 6); fresh record, region -1 |
| `recover_unique_field_aligned_source_quads`, `RemeshPipeline.cpp:11995-12006`, `:12043-12050` | `:14441` | `outputQuad = quads.size()` immediately before each `emplace_back`; the only quad pushes in the function | SourceGridRecovery; 4-value initializer, region -1 |

The census finds:
- **No `CertifiedRegionAssembly` writer.** The value appears only in the enum, the name switch and `PatchDescriptor.cpp:932`.
- **No region writer.** Region is set only in tests: S1 rows 16–18 (digests, not gates) and the new rows.

So every gate input satisfies all three invariants. The uniqueness check is vacuous today and binds from S2 on.

**Merge offset (`RemeshPipeline.cpp:18968-18990`; AO cited `:18983`).** Verdict: it is not a gate input, and it preserves the invariant.
- **When it runs.** The component aggregation runs after every component's pipeline gate. It never calls a gate; it feeds the aggregate identity rebuild, whose permutation check is at `:17394-17401`.
- **The outputQuad offset is unconditional.** `outputQuad += faceOffset` (`:18980`) runs for every record that passes the range guard (`:18973-18979`, which rejects `outputQuad < 0` and overflow).
- **Only the `sourcePatch` offset is conditional.** It applies when `sourcePatch >= 0` (`:18981-18990`).
- **Why row equality survives.** `faceOffset = staged.faces.rows()` (`:18055`) is taken before `append_polygon_faces` (`:19073`) and the lineage append (`:19083`). A component whose lineage has `outputQuad == row` therefore keeps `outputQuad == row` in the merged mesh.
- **Region is not remapped** (F3d-3). Merged `CertifiedRegionAssembly` records from two components may therefore share `(region, q)`. Uniqueness is a per-gate-input (per-component) invariant by design; see §F.

## B Contract

Both gates keep their existing order:
- completed gate: vertex, quad count + `valid()`, paired (always rejected);
- pure-quad gate: vertex, quad count + `valid()` + `sourcePatch`, paired only when `rejectPaired`.

Only when all of these pass do they run `quad_lineage_record_failure`, a file-local function in `PureQuadCompletion.cpp`. It makes three passes and returns the first failing one:

| Order | Invariant | Failure |
|---|---|---|
| 4 | every record's `outputQuad == row` | `OutputQuadLineageRowMismatch` |
| 5 | `operation == CertifiedRegionAssembly` ⇒ `region >= 0`; otherwise `region == -1` | `QuadLineageRegionBackendMismatch` |
| 6 | `(region, operationLocalQuad)` unique among `CertifiedRegionAssembly` records | `DuplicateCertifiedRegionQuadLineage` |

`valid` equals the returned failure being empty. `allVerticesMapped`, `allQuadsMapped` and `solelyPairedSourceTriangleBoundaries` keep their meaning. The header comments of both gates state the full order.

Unchanged: `valid()`, the struct and enum, both digests, all writers, `sourcePatch`, `RemeshPipeline.cpp`, and positional initializers (no member added).

## C Decisions (owner delegation 2026-12-07)

1. **Coupling goes in the gates, not `valid()`.**
   - Census: `valid()` has only the two gate readers, so placing the check in `valid()` would gain no other enforcement point.
   - Putting it in `valid()` would merge a violation into `allQuadsMapped` and `MissingOutputQuadLineage`, losing the typed failure required here and changing what "mapped" means.
   - Row equality and uniqueness are mesh-level checks and cannot live in a per-record predicate; one site keeps all three together.
   - Rejected: coupling in `valid()` (no typed failure; redefines the existing failure).
   - Rejected: coupling in both places (two owners of one rule).
2. **Region is exactly -1 off `CertifiedRegionAssembly`,** not merely `< 0`. This is the S1 header contract ("-1 for every other producer"). On the domain {-1} ∪ ℕ it is equivalent to the NEXT_TURN's "iff region >= 0", and it also rejects stray negatives.
   - Rejected: plain iff, which accepts region -7 on Pattern.
3. **One shared function for both gates.** Both gates are DESIGN `:804` completed-lineage checks, and `PatchDescriptor.cpp:2898` gates the same records that later reach the pipeline. A single definition avoids drift.
   - Rejected: completed gate only, which leaves the reused-patch gate weaker than its consumer.
   - Rejected: a public helper, a new API with no other caller.
4. **Failures are reported by invariant priority, not record index.** The three passes make the reported failure independent of which record violates first. It is the same failure for every permutation of violations.
   - Rejected: one fused loop, whose reported failure would depend on record order.
5. **Witnesses go in the compiled API binary's `AssembledQuadMeshProvenance` suite**, which already holds gate rows 12–14. The existing Phase 18 pure-quad gate rows are carried as unchanged-behaviour guards. This needs the completion binary; row 18 needs the producer binary.
   - Rejected: dropping rows 24–26, which would leave the pure-quad gate's existing rows unwitnessed after its body changes.

## D Witnesses and gate-order predictions

**Fixture.** `region_quad_lineage()` builds four records, one per row:

| Row | Backend | Region | q |
|---|---|---|---|
| 0 | CertifiedRegionAssembly | 0 | 0 |
| 1 | CertifiedRegionAssembly | 0 | 1 |
| 2 | CertifiedRegionAssembly | 1 | 0 |
| 3 | Pattern | -1 | 0 |

Rows 2 and 3 show that q may repeat across regions and backends.

**Gates.** `region_quad_lineage_gates()` runs both gates on a four-quad mesh with `sourcePatch` 0, no vertices, and empty `sourceFaces`. With empty `sourceFaces`, `output_is_only_paired_source_triangle_boundaries` returns false (`F.cols() != 3`). Every negative asserts, on both gates:
- `allVerticesMapped` and `allQuadsMapped` are true;
- the output is not solely paired;
- `valid` is false;
- the failure is the named one.

Each negative violates exactly one invariant.

| Row | Test | Mutation | Predicted outcome |
|---|---|---|---|
| 19 | `LineageGatesAcceptRowAlignedRegionQuadRecords` | none | valid, empty failure |
| 20 | `LineageGatesRejectAPermutedOutputQuad` | swap `outputQuad` of rows 0/1 (still a permutation, so the aggregate check would pass) | `OutputQuadLineageRowMismatch`; after dropping a record, `MissingOutputQuadLineage` (order) |
| 21 | `LineageGatesRejectADuplicateRegionQuad` | row 2 region 0 | `DuplicateCertifiedRegionQuadLineage` |
| 22 | `LineageGatesRejectRegionAssemblyWithoutARegion` | row 1 region -1 | `QuadLineageRegionBackendMismatch` |
| 23 | `LineageGatesRejectARegionOnAnotherBackend` | row 3 region 2 | `QuadLineageRegionBackendMismatch` |
| 24–26 | Phase 18 pure-quad gate rows | — | unchanged: `PairedSourceTriangleBoundaryOutput`; valid with paired diagnostic; `MissingOutputQuadLineage` |
| 12–14 | inherited | — | unchanged: `MissingOutputVertexLineage`; `MissingOutputQuadLineage`, then valid for `{q,0,Pattern,q}`; row 14 `MissingOutputQuadLineage` |

**Non-vacuity.**
- Each negative fails if its check is missing, misordered or retyped.
- Row 19 fails if a check over-rejects (q reused across regions or backends).
- Row 20's tail fails if the record checks run before the count check.

Predicted normalized hashes are in the manifest (silent template TB227 `raw/1.log`, script `dac283ac…`; controls reproduce TB237 rows 15 and 18).

## E Falsifiers

- Any change to an existing gate outcome (rows 12–14, 24–26, or any pipeline acceptance).
- A record check before the vertex, count or paired checks.
- A typed failure shared between row equality and uniqueness.
- A change to `valid()`, the enum, a digest, a writer, `sourcePatch` or `RemeshPipeline.cpp`.
- A member added to `PureQuadFaceLineage`.
- A weakened or removed assertion.

## F STOP conditions and residuals

**STOP (CB/TB):**
- a blob or sha mismatch;
- an edit beyond the diff;
- a compile failure in any of the three targets (report it, do not fix it);
- a FAIL on any row;
- rows 1–18 outside their observed normalized hashes;
- more than 600 s on a row.

A PASS with a different hash on rows 24–26 alone is a premise miss (manifest).

**Residuals:**
- **Merged output and uniqueness.** Merged multi-component output is not gated. Because regions are component-local, `(region, q)` uniqueness holds per component only. If 65D gives the chain a multi-component caller, the aggregate check needs a component-qualified key (`CA-4b`).
- **Three targets, not two.** The CB compiles three targets, because inherited row 18 is in the producer binary and rows 24–26 are in the completion binary.
- **Rows 24–26 framing premise.** Their hashes are predicted, not yet observed.
- **AM-2 stands.** Gate validity is not complete lineage until S3 sets the cycle hashes and vertex identities.

## G Adversarial self-review

- **Could a current product path now fail?** Only through a writer outside §A. A grep for `quadLineage` writes, `outputQuad =`, `CertifiedRegionAssembly` and region assignments in `src` found none.
- **Could the empty `sourceFaces` mask a paired failure?** Paired detection is not under test in rows 19–23. Rows 24–25 cover it on real triangles.
- **Positional initializers.** Unchanged. The new fixture uses four-value initializers, so region defaults to -1 before it is set explicitly.
- **Protected files.** DESIGN.md, ORIENTATION.md, ROADMAP.md, the policy files, agent-dispatch-request.json, STATUS, the handoff, TODO and CHANGELOG are untouched.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-279-P13-QUAD-LINEAGE-GATE-INVARIANTS
Owner: compile-only CB; apply the frozen gate-invariants diff exactly (both completed-output lineage gates check outputQuad == row, CertifiedRegionAssembly iff region >= 0 (else -1), unique (region, operationLocalQuad) among CertifiedRegionAssembly records, each a typed failure after the existing vertex/quad/paired order; five witnesses).
Authority: Architecture_M6_CP3_DEFN_P13_Quad_Lineage_Gate_Invariants_20261207.md; gates/Architecture_M6_CP3_CB279_TB238_Quad_Lineage_Gate_Invariants_Exact_Manifest.md (sha256 65177cbae97b4de2635a11ac7fa8ff067e54d3cc8d160a9addc127112798375f); diff 7c8d8e89a58e70aaadd1ce672145d85c6dbc0ebd7bc4a6b047427106e64a80ff.
Do: verify diff sha and pre blobs f8280ad5 (PureQuadCompletion.h), cfbd3653 (PureQuadCompletion.cpp), ef5559e4 (SurfaceCellTracingDisplayTests.cpp); apply; verify post blobs 1c07b56f, deb653af, dead214b and that only those three files changed; compile directional_compiled_api_tests, directional_surface_cell_completion_tests and directional_surface_cell_producer_tests (inherited row 18); no runtime.
STOP: any blob/sha mismatch, edit beyond the diff, compile failure (report, do not fix), valid()/enum/digest/writer/sourcePatch/RemeshPipeline change, chain writer.
Then: TB-EXEC-238 -> TB-REV-238 -> DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER (S2: sourcePatch 0; 5974 records; region int<->NetworkRegionId in one place; origin-based (region,q) oracle, not offset sum; rows 13/14 retarget; gate valid=true under invariants) -> CB-280 -> TB-EXEC-239 -> TB-REV-239 -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
