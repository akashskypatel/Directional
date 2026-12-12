# M6-CP3 DEFN-P13-PATCH-CYCLE-HASH-VALIDITY (2026-12-08 UTC)

Runtime-free definition of the default-path cycle-hash validity slice (AU-3, AS-1a).

**Status: frozen (runtime-free).** Base `13405e494`. Nothing was built or run.

The first pass stopped before freezing. A literal AU-3 refusal at the per-patch writer would have refused every completed patch (§A2). The coordinator then ruled on the refined AU-3 (§B). The reader census came back clean (§C), so there is no STOP.

**What this changes.**
- **Per-patch writer** (`validate_completion_domain_ownership`). It hashes a cycle only when all four corner identities are valid; otherwise the hash is 0 (unset). So:
  - every per-patch authoritative hash is 0;
  - a topology-only patch's stitch hash is 0;
  - every other stitch hash is unchanged.
- **Stitch writer** (`stitch_pure_quad_patches`). It refuses an invalid corner identity through `result.failure = "InvalidStitchedQuadCornerIdentity"`. This is defensive: the public API cannot reach it (§A3).
- **Header.** The `canonical_stitch_cycle_hash` contract comment now says that 0 means unset.

**Syntax.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`) was run on 65 TUs: the 2 changed TUs and all 63 transitive includers of `PureQuadCompletion.h`. See §G.

| Item | SHA-256 | Bytes |
|---|---|---|
| Exact diff `Architecture_M6_CP3_CB286_P13_Patch_Cycle_Hash_Validity_Exact.diff` | `fe8da78f215e3d6f0a50fd462c81c30eccff09a1a3c0533ebe67ca67223d25f9` | 16939 |
| Exact manifest `gates/Architecture_M6_CP3_CB286_TB245_Patch_Cycle_Hash_Validity_Exact_Manifest.md` | `474c698534580e2d6ded382813e5f5c47eda259a8ab5b75fbae351affd60e2c4` | 6669 |
| Slice TSV `gates/Architecture_M6_CP3_CB286_TB245_Patch_Cycle_Hash_Validity_Slice_Case_Manifest.tsv` (79 rows; rows 1–72 byte-equal to TB244 `0a8fadec…c56b`) | `a2c5268ba47e4291afc3131f45cb45989aeef19174881587efbaeeb9a185d70c` | 18069 |

| Path | Pre blob | Post blob | +/− |
|---|---|---|---|
| `include/directional/geometry/PureQuadCompletion.h` | `766d27c56d61a53099bff0fc6ffccb4890134f93` | `3f10660a47b8c740fdf891239f62fa136a4168dc` | +5/−3 |
| `src/geometry/PureQuadCompletion.cpp` | `6ebd34d89d544f1ac54c37d324c6b5055b5f1f49` | `ec9bfbd15678ebc6b07d76a3e26a30cdf476b8f3` | +22/−3 |
| `tests/PureQuadCompletionPhase18Tests.cpp` | `34f763d31c890e64563b3677eb9ca80be8c4e4e7` | `d598f1c31d2a5e35b97e09e30fcbf252ea66299e` | +270/−0 |

**Authority:**
- the handoff, "Mandatory next turn";
- the TB-REV-244 record, "Adversarial review (AX)", AX-1 to AX-4;
- TB-REV-242 AU-3 (record line 81);
- TB-REV-241 AS-1a (record line 30);
- the S3a-2a shared-encoding contract (`canonical_stitch_cycle_hash`, `h:574`);
- the coordinator's ruling on the refined AU-3 (§B).

## A Writer census and reachability (base `13405e494`, re-read)

1. **Writers.**
   - Per-patch: `validate_completion_domain_ownership` (`PureQuadCompletion.cpp:1412`, declared at `h:564`). Its hashes are at `:1782-1784`; its failure channel is `std::string &failure` plus return false.
   - Stitch: `stitch_pure_quad_patches` (declared at `h:842`). Its hashes are at `:3803-3806`; its failure channel is `result.failure` plus `return result`.
   - Callers of the per-patch writer:
     - `complete_pure_quad_patch` (`:2530`), which maps a failure to `TopologyValidationFailed`;
     - `PatchDescriptor.cpp:2888`;
     - tests at `PureQuadCompletionPhase18Tests.cpp:1418`, `:1461`.
   - Confirmed.
2. **Per-patch reachability.** An invalid identity reaches the writer on every input.
   - Every non-failing path through the vertex loop clears `authoritativeIdentity`:
     - `:1521`, the topology-only branch, taken when `patch.sourceFaces` is empty;
     - `:1731`, the exact arrangement-boundary branch;
     - `:1741`, the typed branch.
   - The value seeded at `:377` is cleared by these. So each per-patch authoritative hash was the fold of four invalid identities: a single constant on every quad, which is the AU-3 defect.
   - Stitch identities are invalid exactly in the topology-only branch, where every row is invalid. The `:1515-1517` comment documents that branch as available to non-publishing callers and "unstitchable".
   - A refusal through `failure` would have rejected every completion. That is the first-pass STOP.
3. **Stitch reachability.** An invalid identity cannot reach the writer through the public API.
   - Every `result.mesh.vertexLineage` row is pushed at `:3773`.
   - Its `stitchIdentity` is `pending.stitchIdentity`. That is a key admitted only when `key.valid()` holds (`:3463`, refused as `MissingTypedStitchIdentity`).
   - Its `authoritativeIdentity` is checked at `:3608` (`InvalidAuthoritativeStitchIdentity`) and again at `:3761` (`MissingTypedStitchIdentity`).
   - Typed authority is refused earlier, at `:3471` and `:3515` (`InvalidTypedStitchAuthority`), and at `:3478` (`InvalidAuthoritativeStitchIdentity`).
   - Quad corners index those rows and are bounds-checked (`UnknownPatchVertex`).
   - So a caller-tampered patch lineage is refused before the hash site. The new check is defensive. Its witnesses are the earlier refusals, each with its exact reason (rows 77–79).

## B Refined AU-3 (coordinator ruling under the standing rule)

**Rule:** never hash an invalid identity. Refuse where the function's contract makes the identity mandatory (the stitch). Store unset (0) where the identity does not exist by design (per-patch).

1. **Per-patch authoritative hash: store 0.** By design, a completed patch has no authoritative identity; the stitch first assigns one, from the owner-validated typed authority (`:3605`).
2. **Per-patch stitch hash:** 0 when any corner stitch identity is invalid (only in the topology-only case); otherwise the fold.
3. **Stitch writer:** a defensive refusal through `result.failure`, documented as unreachable through the public API.

**Implementation.** One rule covers 1 and 2: `validCycleHash` in the writer (post `:1786`) hashes a cycle only when all four identities are `valid()`. The stitch check (post `:3809-3816`) refuses before either hash is computed.

**Rejected options:**
- refusing every per-patch quad (it breaks all default-path completions);
- keeping the constant hash of invalid identities (that is the AU-3 defect);
- refusing topology-only completion (it breaks the documented non-publishing callers);
- returning 0 from `canonical_stitch_cycle_hash` for invalid cycles (it would change the shared encoding and the aggregate rewrite, both out of scope).

## C Reader census (storing 0 changes a stored value)

`rg` of `canonicalStitchCycleHash` / `canonicalAuthoritativeCycleHash` in `src/`, `include/`, `tests/`, `benchmarks/` and `python/`. `benchmarks/` and `python/` have no readers. For each reader, can it observe a per-patch value before the stitch or the aggregate rewrites it?

| Reader | What it reads | Observes per-patch value? |
|---|---|---|
| `hash_completion` (`RemeshPipeline.cpp:2848-2849`) | the mesh it is given | No `src` caller (only the declaration at `RemeshPipeline.h:1769`). Test callers hash synthetic meshes (`SurfaceCellTracingDisplayTests.cpp:11523-11537`, rows 15–16; `SurfaceCellPipelinePhase20Tests.cpp:741`, `minimal_completion_mesh`, historical target), product output (`SurfaceCellsPhase10Tests.cpp:6554`) or phase-front materializations (`SurfaceCellTransitionQuotientTests.cpp:7984-10575`, `materialize` returns `AuthoritativePhaseFrontMeshResult`). **No.** |
| `benchmark_output_semantic_hash` (`BenchmarkQuality.cpp:1338-1340`) | `result.product().outputQuadLineage` (`:1058-1066`) | Product lineage comes from the stitched assembly mesh (`RemeshPipeline.cpp:14406`, `:14454`) or the phase-front mesh. Stitch hashes are unchanged (§A3: all corners valid). **No.** |
| Certified gate (`PureQuadCompletion.cpp:4397-4403`) | only a `CertifiedRegionAssembly` mesh | Per-patch backends are never certified. **No.** |
| Stitch (`:3803-3806`), aggregate rebuild (`RemeshPipeline.cpp:17326-17328`, `:17405`) | none: they overwrite | They copy the record and recompute both hashes without reading the old value. **No.** |
| Chain writer (`AssembledQuadMeshGeometry.cpp:726`) | writes its own | **No.** |
| `SurfaceCellsPhase10Tests.cpp:6789`, `:6837-6838`, `:6933`, `:6964`, `:6990` (rows 28, 50) | aggregate `productSnapshots.completedPatches` and product | `remesh_surface_cell_components_from_cross_field` with two components goes through the aggregate (`:19202`, rebuilt at `:17326`), and the snapshot is assigned at `:19225`. **No.** |
| `SurfaceCellsPhase10Tests.cpp:12100`, `:12398` | product, equality between two runs | Product; relational. **No.** |
| `SurfaceCellTransitionQuotientTests.cpp:6650-6651` | phase-front | Unchanged (0). **No.** |
| `SurfaceCellTracingDisplayTests.cpp` (85 references) | chain output and synthetic meshes | It calls no completion or stitch. **No.** |
| `PureQuadCompletionPhase18Tests.cpp` before this diff | — | No hash reads. **No.** |

**Exposed but unread.** In the single-component pipeline path, `productSnapshots.completedPatches` (`RemeshPipeline.cpp:14382`, `:14395`) and `PatchDescriptor` `completedPatches` carry the per-patch writer's records as they are. There, the authoritative hash changes from the invalid-identity constant to 0, and a topology-only stitch hash changes likewise. No `src` code, digest, benchmark or pinned test reads these values (table above). This is the ruled stored-value change, not a behaviour change: no control flow depends on it.

**Equality relations.** Every test that compares two per-patch-derived values compares outputs of the same writer, so `==` and `!=` are preserved.

**Census result: clean.** No digest, benchmark or pinned test value observes a per-patch hash, and no production behaviour changes.

## D Witnesses (TSV rows 73–79, all `directional_surface_cell_completion_tests`)

**Reference.** The reference is hand-rolled in the test file's anonymous namespace (`:2891-3026`), as in row 59, with no product hash function:
- `reference_identity_hash` unrolls `SurfaceCellCanonicalIdentity::hash()`;
- `reference_cycle_fold` takes the least forward rotation and folds kind and canonical hash with FNV from offset 1469598103934665603, prime 1099511628211;
- `expected_cycle_hash` is the fold when all four identities are valid, else 0.

**Helpers.**
- `quad_corners` (`:2964`) reads corner identities in emitted order: by local vertex id for patch meshes, and by row for stitched meshes.
- `quads_matching_expected_hashes` (`:2985`) counts the records that are row-aligned and match on both hashes. Each row uses it as the discriminator that a deliberately wrong stored value must fail.

Line numbers are in post blob `d598f1c3`.

| Row | Test | Claim | Non-vacuity, asserted in the row's own body |
|---|---|---|---|
| 73 | `PatchCycleHashes.OwnershipStoresStitchFoldAndLeavesAuthorityUnset` | AS-1a, per-patch, immediately after the writer. The real default-path generated-plane completion is run again through `validate_completion_domain_ownership`, with its hashes pre-set to a sentinel. Every quad's stitch hash equals the independent fold, and every authoritative hash is 0. The completion product carries the same values (nothing after ownership touches `quadLineage`: base `PureQuadCompletion.cpp:2530-2571`). | produced, nonempty `:3038-3039`; ownership succeeds `:3050`; quad counts equal `:3055`; per quad (via `expect_patch_stitch_fold_and_unset_authority` `:3005`): row-aligned, 4 valid stitch and 0 valid authoritative identities `:3014-3015`, stitch hash nonzero `:3018`; all quads checked `:3056`, `:3058`; wrong stitch value fails `:3067`; storing the invalid-authoritative fold (the old value) fails `:3071-3072` |
| 74 | `PatchCycleHashes.CompletedCylinderPatchesStoreStitchFoldAndUnsetAuthority` | The same on the 8 real default-path cylinder patches, observed as complete returns them. | 8 patches `:3079`; each nonempty `:3082`; per-quad checks as in row 73; checked ≥ 8 `:3085`; wrong value fails `:3089` |
| 75 | `PatchCycleHashes.TopologyOnlyCompletionLeavesBothCycleHashesUnset` | The topology-only completion (`patch({2,2,2,2})`, no source faces) still succeeds; both hashes of every quad are 0. | produced `:3097`; nonempty, row-aligned `:3099-3100`; 0 valid stitch and 0 valid authoritative identities per quad `:3105-3106`; all checked `:3111`; storing the invalid-stitch fold (the old value) fails `:3120-3121` |
| 76 | `PatchCycleHashes.StitchStoresForwardFoldsOfStitchAndAuthoritativeCorners` | AS-1a at the stitch, immediately after `stitch_pure_quad_patches` on the 8 cylinder patches: both hashes of every quad equal independent folds. | success, 8 quads, row-aligned `:3136-3137`; 4 valid stitch and 4 valid authoritative identities per quad `:3142-3143`; both nonzero `:3148-3149`; all match `:3151`; wrong stitch `:3155` and wrong authoritative `:3158` values fail |
| 77 | `PureQuadCompletionPhase18.ExactBoundaryIdentityWithoutTypedLineageIsNotPublished` (existing, unchanged) | A topology-only patch's invalid stitch identity is refused before the hash site: `MissingTypedStitchIdentity` (`:3464`). | its own body (`:1954-1976`) |
| 78 | `PureQuadCompletionPhase18.UnownedRegionCertificatePublishesNothing` (existing, unchanged) | A tampered typed authority is refused: `InvalidTypedStitchAuthority` (`:3471`). | its own body (`:2199-2219`) |
| 79 | `PureQuadCompletionPhase18.UnderQualifiedAuthoritativeIdentityFailsClosed` (existing, unchanged) | A tampered authoritative identity is refused: `InvalidAuthoritativeStitchIdentity`. | its own body (`:1786-1818`) |

**Existing behaviour.**
- No existing assertion changes, and no existing test is adapted.
- Rows 24–26, and every existing Phase18 completion, still succeed: no refusal was added to the per-patch writer.

## E Decisions

1. Refined AU-3 per §B (the coordinator's ruling), with the rejected options listed there.
2. **One validity rule at the per-patch writer, not hard-coded zeros.** The rule stays correct if per-patch identities ever become valid. Rows 73–75 pin its current outcome.
3. **New refusal reason string** `InvalidStitchedQuadCornerIdentity`, through the existing string channel. No new type.
4. **Rows 77–79 register three existing tests** rather than add new tamper tests. They already pin, on real default-path patches, the exact reasons that make the stitch check unreachable. A new tamper could only reach one of these same early refusals.
5. **Tests go in `PureQuadCompletionPhase18Tests.cpp`.** It already holds the default-path fixtures (`generated_plane_patch`, `completed_cylinder_patches`), and its target builds the changed test TU. The fold reference is re-hand-rolled there, because the row-59 helpers are file-local to `SurfaceCellTracingDisplayTests.cpp`.
6. **The header contract comment is corrected.** It said every stored hash is the fold; that was already false for the phase-front producer (0).

## F Residuals

1. **The stitch check is defensive.** It has no direct runtime witness, because the public API cannot reach it (§A3).
2. **The aggregate rebuild** (`RemeshPipeline.cpp:17326`) still hashes whatever identities it rebuilds, without a `valid()` check. It is out of scope here (AX-1); route it with the degraded-producers step.
3. **Phase-front and source-grid identities and hashes** go to the degraded-producers step (AX-2).
4. **Default-path hashes are still not gate-checked.** The certified gate covers only `CertifiedRegionAssembly`.
5. **64-bit collision assumption** in the wrong-value discriminators.
6. **Row 73 assumes a successful ownership rerun on the completed plane mesh.** The existing test at `:1418` reruns the same fixture successfully. A RED here is a premise STOP (manifest).

## G Syntax

All 65 TUs were checked: the 2 changed TUs and all 63 transitive includers of `PureQuadCompletion.h`.
- **54 are clean:** the 2 changed TUs and 52 includers.
- **11 fail, but none because of this diff.** Each failing TU was recompiled on a clean base worktree at `13405e494`, and the error signatures are identical:
  - 7 historical or legacy test sources that the CB targets do not build (MilestoneB/F/FP19/GP26/GP27, SurfaceCellPipelinePhase20, SurfaceCellProductOracle);
  - 3 GUI sources, which fail on missing local GUI headers;
  - `python/src/bindings.cpp`, because pybind11 is not installed.

## H STOP

CB-286 applies the exact diff and compiles the targets only. Any apply, blob or compile mismatch is a STOP. CB-286 does not run anything and does no gate, registration, promotion or docs closeout.

## I NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-286-P13-PATCH-CYCLE-HASH-VALIDITY
Owner: compile-only CB; apply frozen diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Patch_Cycle_Hash_Validity_20261208.md; manifest 474c6985; diff fe8da78f.
Do: verify diff sha, pre blobs 766d27c5 6ebd34d8 34f763d3; apply; post blobs 3f10660a ec9bfbd1 d598f1c3, only those three; compile directional_surface_cell_completion_tests, directional_compiled_api_tests, directional_surface_cell_producer_tests; no runtime.
STOP: blob/sha mismatch, edit beyond diff, compile failure (report, do not fix).
Then (each step CB/TB/REV): TB-245 -> CA-6b -> isolation-seam -> degraded producers (AX-2) -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```

## Review verification

Independent check passed (Haiku verifier, runtime-free):

- Full sha256: diff `fe8da78f215e3d6f0a50fd462c81c30eccff09a1a3c0533ebe67ca67223d25f9`; manifest `474c698534580e2d6ded382813e5f5c47eda259a8ab5b75fbae351affd60e2c4`; TSV `a2c5268ba47e4291afc3131f45cb45989aeef19174881587efbaeeb9a185d70c` (79 rows; rows 1–72 cmp-identical to TB244).
- Blobs: pre `766d27c5`/`6ebd34d8`/`34f763d3` → post `3f10660a`/`ec9bfbd1`/`d598f1c3`; only those files changed.
- C++20 `-fsyntax-only`: 0 errors on both changed TUs.
- Test diff +270/−0. Rows 77–79 are pre-existing, unchanged tests. Rows 73–76 use a test-local fold that reimplements the identity hash and calls no product hash function.

Review ruling (standing rule). AU-3 is refined to: never hash an invalid identity; refuse where the contract makes the identity mandatory (stitch); store unset 0 where it does not exist by design (per-patch: the authoritative identity is first established at the stitch, and topology-only patches have no stitch identity).

- Rejected: refusing every quad (breaks all default-path completions); keeping the constant hash of invalid identities (the AU-3 defect, present on every per-patch quad); refusing topology-only completion; returning 0 from the shared encoding.
- The author's STOP that exposed this is recorded as correct.

Reader census clean: no digest, benchmark, pinned test or production flow observes per-patch hashes. `hash_completion` has no src caller. The aggregate and stitch overwrite without reading.

Correction to the author's residual: the aggregate rebuild hashes (`RemeshPipeline.cpp:17326`/`:17405`) are reached only after the identity validity fail-returns at `:17257-17268` and `:17350-17357`. Invalid identities therefore cannot reach them; there is no AU-3 issue there. Whether a fail-return leaves partial writes is not verified and remains a residual.

Verifier qualifications (residuals):

- (a) The stitch defensive refusal returns with earlier quads still in `result.mesh`. This is the same convention as the existing `UnknownPatchVertex` early return; caller discard is not traced; the path is unreachable through the public API (rows 77–79 pin the earlier refusals); no runtime witness.
- (b) Row 74 counts with `EXPECT_GE`, but its per-quad helper is exact.
- (c) The BenchmarkQuality face-list source is only partly traced.

Other residuals: the 64-bit collision assumption; default-path hashes not gated (AV-5); phase-front and source-grid identities belong to AX-2 and the degraded producers.

11 TUs fail syntax on base and patched alike (legacy tests, GUI, bindings), outside the CB targets. Runtime-free.
