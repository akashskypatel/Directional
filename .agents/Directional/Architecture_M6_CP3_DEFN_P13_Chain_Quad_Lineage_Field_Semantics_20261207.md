# M6-CP3 DEFN-P13-CHAIN-QUAD-LINEAGE-FIELD-SEMANTICS (2026-12-07 UTC)

Runtime-free static census. Base `407f05a97` (`4571a234e` plus STATUS). Authority: [TB-REV-236](Architecture_M6_CP3_TB_REV_236_Chain_Vertex_Lineage_Producer_Independent_Review_20261207.md) AK-1..AK-4, AL-1..AL-3; TB-REV-235 AJ-4. No diff, CB, build or execution.

**Outcome: STOP, owner item B11.** No option gives the chain a gate-valid quad record without either a public enum change, a public struct change, or using an existing backend value (a falsifier). Options are recorded in section D; nothing is decided.

## A Reader census

`PureQuadFaceLineage` is `PureQuadCompletion.h:314-321`; `PureQuadMesh::sourcePatch` is `:372`. Writers are excluded (`PureQuadCompletion.cpp:1748-1784` patch completion; `:3776-3808` stitch; `RemeshPipeline.cpp:9206-9219` phase-front projection; `:11993`, `:12037` source-grid recovery; `PatchDescriptor.cpp:2397-2404`; aggregate hash writes `RemeshPipeline.cpp:17347`, `:17350`, `:17427-17429`). Readers ("P" product, "D" diagnostic, "B" benchmark):

| # | Site | Fields read | Requires | Kind |
|---|---|---|---|---|
| R1 | `PureQuadCompletion.h:320` `valid()` | outputQuad, sourcePatch, operationLocalQuad | all `>= 0` | P |
| R2 | `PureQuadCompletion.cpp:4335-4337` `validate_completed_output_lineage` (pipeline gate, `RemeshPipeline.cpp:14478`) | size, R1 | one valid record per quad row | P |
| R3 | `PureQuadCompletion.cpp:4356` `validate_pure_quad_output_lineage` | size, R1, sourcePatch | `sourcePatch == mesh.sourcePatch` | P |
| R4 | `RemeshPipeline.cpp:2836-2845` `hash_completion` | all eight fields | none (hashed) | P (identity hash) |
| R5 | `RemeshPipeline.cpp:2746` | mesh.sourcePatch | none (hashed) | P |
| R6 | `RemeshPipeline.cpp:15012-15015` | sourcePatch | copied to FirstInvalidProducerCell | D |
| R7 | `RemeshPipeline.cpp:17242` aggregate identity | output quad lineage size | one per face | P |
| R8 | `RemeshPipeline.cpp:17261-17264` | mesh.sourcePatch; patch quad lineage size | `sourcePatch >= 0`; one per quad | P |
| R9 | `RemeshPipeline.cpp:17386-17394` | outputQuad | in range, unique | P |
| R10 | `RemeshPipeline.cpp:18220` component merge | mesh.sourcePatch | `>= 0` | P |
| R11 | `RemeshPipeline.cpp:18962-18980` | outputQuad, sourcePatch | remapped by face/patch offsets | P |
| R12 | `RemeshPipeline.cpp:18989-18997` | mesh.sourcePatch | remapped by patch offset | P |
| R13 | `RemeshPipeline.cpp:19044-19050` | patch quad sourcePatch | remapped | P |
| R14 | `PureQuadCompletion.cpp:3060-3068` conflict identity | mesh.sourcePatch, operation, completionVariant | localQuad in range | D |
| R15 | `PureQuadCompletion.cpp:3105-3107`, `:3136-3142` conflict record | mesh.sourcePatch, operation, completionVariant | none | D |
| R16 | `PureQuadCompletion.cpp:3434` stitch | patch quad lineage size | one per quad | P |
| R17 | `PureQuadCompletion.cpp:3784` stitch copy | whole record | per-patch record exists | P |
| R18 | `PureQuadCompletion.cpp:1382`, `:1480` ownership validators | mesh.sourcePatch | vertex lineage sourcePatch equals it | P |
| R19 | `PureQuadCompletion.cpp:2589` `stable_patch_owner` | mesh.sourcePatch | `>= 0` else domain hash | P |
| R20 | `PureQuadCompletion.cpp:603`, `:806` failure records | mesh.sourcePatch | none | D |
| R21 | `PatchDescriptor.cpp:2327-2328` | front completionVariant | none | P (cache key) |
| R22 | `PatchDescriptor.cpp:3022-3024` | front completionVariant | none | P |
| R23 | `BenchmarkQuality.cpp:960` | output quad lineage size | one per face | B |
| R24 | `BenchmarkQuality.cpp:1060-1066` | outputQuad | in range, unique | B |
| R25 | `BenchmarkQuality.cpp:1336-1340` | operation, completionVariant, boundaryOnly, both cycle hashes | none (recorded) | B |
| R26 | `AssembledQuadMeshGeometry.cpp:526` vertex writer | mesh.sourcePatch | copied into vertex lineage | P |

**Count: 26 reader sites** (18 product, 5 diagnostic, 3 benchmark). **Optimizer: 0.** It reads no quad lineage. `RemeshPipeline.cpp:14817-14826` leaves `outputQuadSourceFaces` at -1 because "PureQuadFaceLineage::sourcePatch is an arrangement patch identity, not a source-triangle row". Grep over `src`, `include` and `python` for every field name; python: 0. Backend-name switches that a new enum value meets: `PureQuadCompletion.h:118`, `PatchDescriptor.cpp:923`.

On the pinned chain path today only R1, R2 (via tests) and R26 run. R4-R17 and R19 run only after wiring (65D/B7).

## B Output quad → (region, localQuad)

- Assembly emits quads by region in support order, `for r … for quad in supports[r].disc.quads` (`CertifiedQuadComplexAssembly.cpp:292-311`). `assembled_quad_mesh` copies them in order (`AssembledQuadMeshGeometry.cpp:116-139`).
- `certify_region_quad_separation` (`:342`) checks `mesh.quads[offset + q]` against `supports[r].disc.quads[q]` through vertex origins `{region, local vertex}` (`:360-385`), with `offset += local.size()` (`:405`). The chain completes only if this passes (`RegionQuadMeshChain.cpp:233-238`).
- So output quad `o` maps to `(supports[r].region, q)` with `o = Σ_{r'<r} |supports[r'].disc.quads| + q`. Supports are pushed in triangulation order (`RegionQuadMeshChain.cpp:192-206`).
- **Pinned sphere counts** (TB220 row 1050/1067, report `:37`): six discs of 985 quads and grid regions 2 and 4 of 32 quads each; 6·985 + 2·32 = 5974. Per-support **offsets are unknown statically**: the record gives counts by region, not the support order. An oracle must compute the offsets from `supports` at run time.

## C Per-field value a chain record could carry

| Field | Honest chain value | Note |
|---|---|---|
| outputQuad | `o` | no redefinition |
| sourcePatch | `mesh.sourcePatch`. Chain default -1 (`PureQuadMesh` default), or 0 if the chain adopts the single-patch convention of `project_verified_surface_products` (`RemeshPipeline.cpp:9128`, `:9213`) | Region in sourcePatch would redefine it (R3, R8-R13, R14 read it as patch identity). -1 fails R1. |
| operation | **none available**. The enum (`:107-114`) has no assembly value; default ClosedForm is a claim | Any existing value fabricates a backend. |
| operationLocalQuad | `o` (row within the single patch, as the stitch's local row) or `q` (row within the region) | `q` without a region field is ambiguous across regions. |
| completionVariant | 0 | No variant concept; 0 is the phase-front precedent (`:9217`). |
| boundaryOnly | false | Patch-completion notion; phase-front precedent `:9218`. |
| cycle hashes | leave 0 | Computing them hashes unset vertex identities (AL-3); forbidden. |
| mesh.sourcePatch | -1 or 0 (as above) | R26 copies it into vertex lineage; R18 requires that equality. |

## D Options (gate verdicts on the pinned sphere V5976/Q5974)

| Option | Public struct/enum change | Field meaning change | Reader effect | Gate (R2) prediction |
|---|---|---|---|---|
| A: existing fields, existing backend (ClosedForm as in `:9214`) | none | operation fabricated | R4/R25/R14 record a false backend | valid: vertices mapped (5976, TB236 row 14), quads mapped, paired false (AJ-5). **Excluded by falsifier.** |
| A0: existing fields, sourcePatch = mesh.sourcePatch = -1, operation unset | none | none | R1 false for every record | MissingOutputQuadLineage. Not a producer. |
| B: add a region field to `PureQuadFaceLineage` | struct (include/) | none | R4/R17/R21 copy or hash the new field only if updated | Still needs an operation value, so B alone falls into A; B+C as C |
| C: add a backend value (certified region assembly) | enum (include/) | none | R4/R25 hash the new value; switches `h:118`, `PatchDescriptor.cpp:923` need a case; R14/R15 record it | valid (as A) with sourcePatch 0, operationLocalQuad `o`; region from the B offset oracle |
| D: side vector of (region, localQuad) in `RegionQuadChainProducts` | struct (include/) | none | no lineage reader sees it | Does not supply operation; as A0 or A |
| E: no chain quad lineage | none | none | none | MissingOutputQuadLineage (TB236 row 14) |

Every gate-valid option either changes a public enum (C, B+C) or uses an existing backend value (A). A0, D and E leave the gate invalid. **STOP fires.**

## E Falsifiers

- Region stored in sourcePatch against R3/R8-R13.
- An existing backend value for the chain (option A).
- A gate-valid prediction without an independent per-quad oracle that recomputes `(region, q)` from `supports` and checks `mesh.quads[o]` origins.
- Computing cycle hashes from unset stitch/authoritative identities.
- A reader missed by section A.

## F Decision: owner item B11

**B11 (new):** the chain quad lineage backend/field contract. Options C, B+C, A and E are listed in NEXT_TURN; D does not solve the operation field. No option is chosen here. Single-patch `sourcePatch = 0` (precedent `:9128`/`:9213`) is part of C and A, and the owner should confirm it with the choice.

## G Residuals

- Per-support offsets on the sphere are unknown statically.
- Source-grid recovery sets sourcePatch to a source face (`:11994-11995`, `:12038`), which conflicts with the `:14822` comment. This is a pre-existing inconsistency, recorded, not fixed.
- Thin vertex identities (AK-3); phase-front gating (AH-4); AG-2; CA-4b; CA-5a/6a/6b; H; production V.

## H Adversarial self-review

- **Completeness.** Reader census by grep of each field name and `quadLineage`/`outputQuadLineage` over `src`, `include`, `python`; tests excluded (not product readers). A reader through a generic copy (e.g. vector assignment at `RemeshPipeline.cpp:15134`, `:19361`) passes records through without reading fields and is not counted.
- **Is A really excluded?** `project_verified_surface_products` already labels non-ClosedForm quads ClosedForm. That precedent exists, but the authority's falsifier names exactly this, so the agent cannot choose it.
- **Is C only an enum change?** Yes for type shape. `completion_variant_count` (`PatchDescriptor.cpp:921`) and the name switch need a case. That is behaviour in existing switches, which the owner must accept with C.
- **Gate predictions** for A and C rest on R1 and R2 reading only `valid()`. That is a vacuous structural pass (AL-2), so ownership needs the oracle in E.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-OWNER-HOLD-B11-CHAIN-QUAD-LINEAGE-FIELDS
Owner: owner decision B11 (no agent implementation turn until decided); runtime-free.
Authority: Architecture_M6_CP3_DEFN_P13_Chain_Quad_Lineage_Field_Semantics_20261207.md (sections C-F); TB-REV-236 AL-2/AL-3.
Do: owner chooses one B11 option: (C) add a PureQuadCompletionBackend value naming certified region assembly, chain records outputQuad=q, sourcePatch=0 with mesh.sourcePatch=0 (single-patch convention of project_verified_surface_products), operationLocalQuad=q, region/localQuad carried by the support offset order; (B+C) as C plus a region field on PureQuadFaceLineage; (A) reuse an existing backend value as project_verified_surface_products does (ClosedForm), accepting the fabricated-backend falsifier; (E) no chain quad lineage, chain stays MissingOutputQuadLineage until 65D.
Falsifiers: any agent turn choosing an option; region stored in sourcePatch; hashing unset vertex identities.
STOP: any diff, CB, build or runtime before the owner decision; insertion line/RemeshPipeline wiring; B8/B9/B10; CA-4b.
Then: DEFN chain quad lineage producer (exact diff per B11) -> CB -> TB-EXEC -> TB-REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; requires owner B8/B9/B10; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```


## F2 Owner decision (2026-12-07)

Decided under the owner delegation of 2026-12-07 (user): at a decision point, choose the design-conforming, production-quality option, record rationale and rejected options, and continue. Protected files and test strength are unchanged.

**B11 = B+C.**
- Add a `PureQuadCompletionBackend` value naming certified region assembly.
- Add a `region` field to `PureQuadFaceLineage`, default `-1` for every existing producer, so existing records are unchanged.
- Chain records: `outputQuad = o` (global), `sourcePatch = 0` (single-patch convention, precedent `RemeshPipeline.cpp:9128` and `:9213`), `operationLocalQuad = q` (region-local), `region = supports[r].region`.

Rationale: DESIGN requires pure quads, one cell to one quad, complete lineage (`DESIGN.md:804`), and A8 independent verification of lineage (`DESIGN.md:235`). B+C stores region and local quad in each record, so A8 and an oracle can check them directly. Nothing is inferred from support order, and no operation is fabricated.

Rejected:
- A: fabricates the backend (falsifier, section E).
- C alone: region is recoverable only from the unstored support-order offset, and `operationLocalQuad` would have to be global, so lineage is incomplete.
- E: no lineage; blocks the gate and production.
- D: does not supply the operation field.

Obligations for the producer DEFN: classify every reader in section A (copy, hash, merge, remap, backend switches at `PureQuadCompletion.h:118` and `PatchDescriptor.cpp:923`, benchmark records) as reads the new field, ignores it safely, or needs a remap. Existing producers' digests must stay unchanged; the producer DEFN must prove this (for example, the field enters a hash only when set).

## F3 Completion after B11

Runtime-free census at origin `56c2265a3`. `src` and `include` are unchanged since the §A base (`git diff 4571a234e HEAD -- src include` is empty), so every §A line number still holds. No diff.

### F3a Reader classification under B+C

The new field is `region`. The new backend value is called "NB" below.

| # | Site | Effect of `region` | Effect of NB | Producer obligation |
|---|---|---|---|---|
| R1 | `valid()` h:320 | no effect (not required) | no effect | none; F2 adds no region condition to `valid()` |
| R2 | `validate_completed_output_lineage` cpp:4335 | no effect | no effect | none |
| R3 | `validate_pure_quad_output_lineage` cpp:4356 | no effect | no effect | mesh.sourcePatch must equal 0 (F3c) |
| R4 | `hash_completion` RP:2836-2845 | **hashes** if added | hashed as int 6 | digest neutrality: hash `region` only when `>= 0` (F3d-2) |
| R5 | RP:2746 mesh.sourcePatch hash | no effect | no effect | none |
| R6 | RP:15012-15015 diagnostic cell | no effect | no effect | none (reports sourcePatch 0 for chain quads) |
| R7 | RP:17242 extent | no effect | no effect | none |
| R8 | RP:17261-17264 patch metadata | no effect | no effect | none |
| R9 | RP:17386-17394 outputQuad | no effect | no effect | none |
| R10 | RP:18220 merge reject | no effect | no effect | none |
| R11 | RP:18962-18980 merge remap | **copies** (record copied whole) | copies | region is component-local, not remapped (F3d-3) |
| R12 | RP:18989-18997 | no effect | no effect | none |
| R13 | RP:19044-19050 | **copies** | copies | as R11 |
| R14 | cpp:3060-3068 conflict identity | no effect | **reads** (`completionBackend = int(operation)`) | none; records 6 |
| R15 | cpp:3105-3107, 3136-3142 conflict record | no effect | **reads** | none |
| R16 | cpp:3434 stitch size | no effect | no effect | none |
| R17 | cpp:3784 stitch copy | **copies** | copies | none; stitch producers leave region -1 |
| R18 | cpp:1382, 1480 ownership validators | no effect | no effect | vertex lineage sourcePatch must equal mesh.sourcePatch, so set mesh.sourcePatch = 0 before the vertex writer (F3c) |
| R19 | cpp:2589 `stable_patch_owner` | no effect | no effect | none |
| R20 | cpp:603, 806 failure records | no effect | no effect | none |
| R21 | PatchDescriptor.cpp:2327-2328 | no effect | no effect | none |
| R22 | PatchDescriptor.cpp:3022-3024 | no effect | no effect | none |
| R23 | BenchmarkQuality.cpp:960 | no effect | no effect | none |
| R24 | BenchmarkQuality.cpp:1060-1066 | no effect | no effect | none |
| R25 | BenchmarkQuality.cpp:1336-1340 face record | **hashes/records** if added | recorded as 6 | append `region` only when `>= 0` (F3d-2) |
| R26 | AssembledQuadMeshGeometry.cpp:526 | no effect | no effect | copies mesh.sourcePatch (0) into vertex lineage |

**Switch.** `pure_quad_completion_backend_name` (h:116-133) needs a case for NB; without one, NB prints "unknown". `completion_variant_count` (PatchDescriptor.cpp:921) switches on the patch's expected backend, not on lineage, so the chain never reaches it with NB; it needs no case.

**Missed by §A** (flagged, now counted):
- **R27** `PureQuadCompletion.cpp:3224-3236`: conflict text, `pure_quad_completion_backend_name(conflict.*CompletionBackend)`, which reads `operation` through R15. Diagnostic. It **switches** on NB, so it is covered by the name-switch case above.
- **R28** `tests/support/SurfaceCellProductOracle.cpp:662-689`: output face lineage cardinality, validity, duplicates and missing faces. Test support only, not a product reader. No effect.
- **Positional brace initializers**: `RemeshPipeline.cpp:11993-11996` and `:12037-12040`, and tests `SurfaceCellTracingDisplayTests.cpp:7061`, `PureQuadCompletionPhase18Tests.cpp:1076` and `:1109`. These are writers, not readers, but they constrain where the field goes (F3d-1).

**Count:** 26 + 1 product-side diagnostic reader (R27) = **27 product/diagnostic/benchmark readers**, plus 1 test-support reader (R28). Of these, 4 copy or hash `region` (R4, R11, R13, R17, with R25 in the benchmark), 4 read NB (R14, R15, R27, and R25 as recorded data), 1 switch needs a case (name), and the rest are unaffected.

### F3b Per-field contract of a chain record (B+C)

| Field | Value | Justification |
|---|---|---|
| outputQuad | `o = Σ_{r'<r} |supports[r'].disc.quads| + q` | §B mapping |
| sourcePatch | 0, with `mesh.sourcePatch = 0` | F2 single-patch convention |
| operation | NB | F2 |
| operationLocalQuad | `q` (region-local) | F2 |
| region | `supports[r].region` index | F2 |
| completionVariant | 0 | The chain has no completion variants. 0 is the default and the `project_verified_surface_products` precedent (RP:9217). |
| boundaryOnly | false | In patch completion it marks a quad whose corners are all patch-boundary rows (cpp:1757, 1774-1775). The chain record's patch is sourcePatch 0, the whole closed sphere, which has no boundary rows. |
| canonicalStitchCycleHash, canonicalAuthoritativeCycleHash | 0 (unset) | The chain vertex records leave `stitchIdentity` and `authoritativeIdentity` unset (AK-3). Hashing them is forbidden (AL-3). The aggregate rebuild (RP:17347, 17427) would compute them from unset identities if the chain ever reached it; it cannot today (AG-3/CA-4b). |

### F3c Gate predictions on the pinned sphere (V5976, Q5974)

Each prediction is falsified unless the witness also checks every record's `(region, q)` against an independent oracle. The oracle recomputes `o` from `supports` order and checks the origins of `mesh.quads[o]` against `{region, supports[r].disc.quads[q][c]}`. A `valid()` pass alone is structural only (AL-2).

- **`validate_completed_output_lineage`: valid, failure empty.**
  - Vertices are mapped (5976 records, TB236 row 14).
  - Quads are mapped: 5974 records with outputQuad ≥ 0, sourcePatch 0 and q ≥ 0.
  - Paired is false. It reads only provenance, quads and F, which are unchanged from the TB236 witness (AJ-5).
- **`validate_pure_quad_output_lineage`: valid only if `mesh.sourcePatch == 0`.**
  - The chain mesh's sourcePatch is the `PureQuadMesh` default **-1** (h:372). `assembled_quad_mesh` (AssembledQuadMeshGeometry.cpp:116-139) does not set it, so as produced today R3 would fail every quad record.
  - **Producer obligation:** set `mesh.sourcePatch = 0` before the vertex writer runs, so R26 copies 0 into every vertex record. That keeps R18 and `SphereChainVerticesCarryTheirExactSourcePoints` (`tests/…:6862`, `lineage.sourcePatch == chain->mesh.sourcePatch`) consistent. With it, R3 is valid: vertex counts match, every record is valid with sourcePatch 0 == 0, and paired is false.
- **Rows that change** (the producer DEFN must state them):
  - **Row 14** asserts empty quad lineage and `MissingOutputQuadLineage`; both flip.
  - **Row 13** re-applies the writer to `chain->mesh`. The writer copies the whole mesh (`PureQuadMesh result = mesh`, AssembledQuadMeshGeometry.cpp:455), including quad lineage, so its `ASSERT_TRUE(mesh.quadLineage.empty())` flips.
  - **Row 12** uses the pre-writer mesh and is unchanged.

### F3d Decisions under the owner delegation (2026-12-07)

1. **Field position:** `int region = -1;` is appended as the **last** member of `PureQuadFaceLineage`, after `canonicalAuthoritativeCycleHash`. Positional brace initializers (F3a) keep their meaning. It stores `NetworkRegionId::index()` as an int, consistent with the struct's int identity fields and the F2 default of -1.
   - Rejected: inserting it next to `operationLocalQuad`, which silently shifts brace initializers.
   - Rejected: `std::optional<NetworkRegionId>`, which conflicts with F2's -1 default and the int-only struct.
2. **Digest neutrality:** `hash_completion` (R4) and the benchmark face record (R25) include `region` only when `region >= 0`. Every existing producer leaves it -1, so their digests and records stay byte-identical.
   - Rejected: always hashing it, which changes every existing digest.
   - Rejected: never hashing it, which would let two chain records differing only in region share a digest.
3. **Merge:** `region` is component-local, like `operationLocalQuad`. The component merge (R11, R13) copies it unchanged.
   - Rejected: remapping it now. No chain record reaches the merge (no aggregate product caller, AG-3). If one ever does, CA-4b must add a remap or a component-qualified region.
4. **Backend value:** NB is appended as integer 6, after `SourceGridRecovery = 5`, so existing values and their hashed ints are unchanged. It gets a name-switch case. Its exact identifier is left to the producer DEFN (semantic name, for example certified region assembly).
5. **Producer scope:** the NEXT_TURN authority now cites §A-§F3 so the producer DEFN consumes this classification. Its Do, falsifiers and chain are unchanged.

### F3e Verification

- Static only.
- Drift audit: 0 errors.
- No product, test, selector or protected-file change.
- The earlier `## NEXT_TURN` block (owner B11 hold) is superseded by F2 and by the block below.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-PRODUCER
Owner: runtime-free DEFN; freeze exact diff, manifest and TSV; no build or execution.
Authority: Field_Semantics DEFN §A–§F3 (owner decision B11 = B+C, 2026-12-07; F3 reader classification and producer obligations); TB-REV-236 AK/AL; DESIGN complete-lineage and A8; frozen CB277 manifest (rows 1-14).
Do: specify the new PureQuadCompletionBackend value and PureQuadFaceLineage region field (default -1); classify every census reader (copy/hash/merge/remap/switch/benchmark) and keep existing producers' digests unchanged (prove digest neutrality); chain Mesh stage writes 5974 quad records (outputQuad o, sourcePatch 0, new backend, operationLocalQuad q, region supports[r].region) after the vertex writer, refusal without partial products; freeze an exact diff and one witness row with an independent per-quad (region, q) oracle from supports order (counts 6x985 + 2x32); predict gate valid=true (vertices and quads mapped, paired false) and retarget nothing in rows 1-14 except where the frozen gate prediction changes (state each changed row and why).
Falsifiers: fabricated or default identity used as authority; hashing unset vertex identities; region/q mismatch with the oracle; changed digest for an existing producer; missed reader; partial products on refusal; weakened assertion.
Decision points: choose the design-conforming, production-quality option and record rationale (owner delegation 2026-12-07); never edit protected files or weaken tests.
Then: CB (compile only) -> TB-EXEC -> TB-REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 decided under owner delegation when reached; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```


## Adversarial review (AM)

Static review at origin `406383659`. Every citation below was re-verified against source before this section was written.

**Verified:** `RemeshPipeline.cpp:2841` (the only product reader of `operationLocalQuad`); `PureQuadCompletion.cpp:3229`, `:3235` (backend casts); `SurfaceCellTracingDisplayTests.cpp:7048` (ASSERT, row 13 `SphereChainLineageGateReadsVertexThenQuadLineage`, `:7035`); `:7099` (EXPECT, row 14 `SphereChainProductMeshCarriesReferenceVertexLineage`, `:7082`); `PureQuadCompletion.cpp:1725` and `:1735` (stitch identity writes); `RemeshPipeline.cpp:17283-17284` and `:17372-17373` (aggregate recompute); CB-277 record line 15 (row 12 pre-writer ruling; row 14 is a new product-path witness). No array sized by `PureQuadCompletionBackend` exists in `src`, `include` or `tests`.

**Correction to F3c.** The row-change list omits `:7099`. Row 14 also flips at that EXPECT. It is non-fatal, so it fails without aborting the test. S2 must state the new expected value for it.

**AM-1 (accept F3, with confirmations).**
- `operationLocalQuad` has one product reader (`RemeshPipeline.cpp:2841`), so a region-local q with sourcePatch 0 creates no key collision.
- Appending the new backend as 6 is safe. No count-sized arrays exist, and the only int-to-enum conversions are the diagnostic casts above.
- Row 13 must be retargeted to the pre-quad-writer mesh, as row 12 was under the CB-277 ruling. The ASSERT at `:7048` aborts the test if the writer runs, so the row's synthetic-control and gate-order claims would go unexecuted. The row keeps its name, its TSV row and every assertion.

**AM-2 (trajectory gap, accepted).** F3b leaves both cycle hashes at 0 and leaves chain vertex `stitchIdentity` and `authoritativeIdentity` unset. Completion producers set them (`:1725`, `:1735`), and the aggregate path recomputes them (`RemeshPipeline.cpp:17283`, `:17372`). DESIGN `:804` requires complete lineage and `:235` requires independent lineage checks. A gate-valid chain mesh with zero cycle hashes is therefore not complete lineage and must not be reported as complete. A chain vertex identity producer (S3) is added before 65D.

**AM-3 (realignment, accepted).** The monolithic producer turn is split into three slices, each a DEFN followed by CB, TB-EXEC and TB-REV.
- **S1** `M6-CP3-DEFN-P13-QUAD-LINEAGE-SCHEMA`: backend value and name case; `int region = -1` appended last; digest-neutral hashing at R4 and R25. Witnesses: an existing pinned digest is unchanged (named or frozen); a record with region set hashes differently from region -1.
- **S2** `M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER`: `mesh.sourcePatch = 0` before the vertex writer; 5974 quad records; refusal without partial products; independent (region, q) oracle; rows 13 and 14 retargeted, every claim preserved.
- **S3** `M6-CP3-DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER`: stitch and authoritative identities for chain vertices; quad cycle hashes; oracle.

Until S3 lands, chain output may report gate validity but not complete lineage.

**AM-4 (nit, delegated to S1).** Conditional hashing under F3d-2 appends a variable-length word per record. S1 decides whether to tag it, under the owner delegation. This review does not decide it.

**NEXT_TURN** (identical in the handoff Mandatory block and TODO.md):

```text
NEXT_TURN: M6-CP3-DEFN-P13-QUAD-LINEAGE-SCHEMA
Owner: runtime-free DEFN; freeze exact diff, manifest and TSV for the schema slice only (S1 of AM-3); no build or execution.
Authority: Field_Semantics DEFN §F2, §F3 (F3a R4/R25/R14/R15/R27, F3d-1..4) and adversarial AM-1..AM-4; DESIGN complete-lineage (:804) and A8 (:235); frozen CB277 manifest (rows 1-14).
Do: name the new PureQuadCompletionBackend value semantically (appended as 6) and add its pure_quad_completion_backend_name case; append `int region = -1` as the last PureQuadFaceLineage member; make hash_completion (R4) and the benchmark face record (R25) include region only when region >= 0 (decide tagging per AM-4); no chain writer, no sourcePatch change. Freeze witnesses: (a) an existing pinned completion digest or record row unchanged (name it, or freeze one from current behaviour before the diff), (b) a record with region set hashes differently from the same record with region -1, (c) NB name string; inherited rows 1-14 unchanged.
Falsifiers: any existing digest/record change; region inserted before existing members; enum value reordering; chain writer or sourcePatch change in this slice; weakened assertion.
Decision points: choose the design-conforming, production-quality option and record rationale (owner delegation 2026-12-07); never edit protected files or weaken tests.
Then: CB (compile only) -> TB-EXEC -> TB-REV -> DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER (S2: sourcePatch 0, 5974 records, (region,q) oracle, rows 13/14 retarget) -> CB/TB/REV -> DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3: stitch/authoritative identities, cycle hashes) -> CB/TB/REV -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
