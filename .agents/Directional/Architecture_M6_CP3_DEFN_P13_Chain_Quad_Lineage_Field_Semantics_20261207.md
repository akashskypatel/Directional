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
