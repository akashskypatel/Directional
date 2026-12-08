# M6-CP3-CB-284 / TB-EXEC-243: chain face cycle hash, exact manifest (2026-12-08 UTC)

Base `0845fde46`, which carries the CB-283 post blobs. The new writer `assembled_mesh_face_cycle_hashes(mesh)` writes both cycle hashes of every quad lineage record:
- **Inputs:** the vertex identities already published on the mesh's vertex lineage, with each quad's corners taken in emitted order (`mesh.quads[o]`).
- **Encoding:** `pure_quad_detail::canonical_stitch_cycle_hash`.
- **Placement:** `build_region_quad_mesh` calls it as a separate step right after `assembled_mesh_source_provenance`.
- **Refusals** (typed reason `AssembledMeshFaceCycleHashFailureReason`):
  - a quad with any corner whose stitch or authoritative identity is invalid is refused, never hashed, as `UncertifiedCornerIdentity` (quad and vertex named);
  - misaligned input is refused as `InputMismatch`.
  - A refusal publishes nothing.

**Unchanged:**
- the S2 quad lineage writer and its zero-hash contract;
- the S3a-1 closure and the S3a-2b-i vertex identities;
- the encoding, digest format and gates;
- `RemeshPipeline.cpp`, pipeline insertion and default-path writers.

Placement decision, contract and residuals: [DEFN](../Architecture_M6_CP3_DEFN_P13_Chain_Face_Cycle_Hash_20261208.md).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB284_P13_Chain_Face_Cycle_Hash_Exact.diff` | `b8c4a377e597d826a448e37dd9bc31e82bcf2d9120c87b1140a57c9cb53c928f` | 28000 |
| Slice TSV `gates/Architecture_M6_CP3_CB284_TB243_Chain_Face_Cycle_Hash_Slice_Case_Manifest.tsv` | `832e0b422a873dee214737c2f8dced1b16101a3d36cba4cfc0e4772f1eb7663b` | 14326 |

The TSV header and rows 1–58 are byte-equal to the accepted TB242 TSV (`f673b33d…ffd6`); `cmp` on its leading 13388 bytes confirmed this. Rows 59–62 are appended.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | Lines | +/− |
|---|---|---|---|---|---|---|---|
| `include/directional/geometry/AssembledQuadMeshGeometry.h` | `99ab7ccb1d4d281a84a549d01e64c42405083e27` | `b064110fc2c4a3a9c2135331d5fe75476a8fd070` | `4f457516…9643` | `90cdf65f…26a6` | 14137 → 16290 | 286 → 330 | +44/−0 |
| `include/directional/geometry/RegionQuadMeshChain.h` | `792a90c14e5b17799a9147036392df9c1d09ba5a` | `5c85b039fc05fa33e342d19bdfc1eff2d8b89cb5` | `b81afa0f…2dcb` | `1f909d62…805f` | 6351 → 6575 | 146 → 149 | +5/−2 |
| `src/geometry/AssembledQuadMeshGeometry.cpp` | `0fe1d38a0221ab1299e56b859b2e680d38981cc3` | `624cb3802b57eb24c462ea5e85e3d828b12dad30` | `b86710dd…7f36` | `154d7f0c…0af9` | 30742 → 33070 | 685 → 733 | +48/−0 |
| `src/geometry/RegionQuadMeshChain.cpp` | `c1fa5834869a3efd6c788074253dc9168656d379` | `e1c08e64b52abb1238f8ddaf6410d5e5216f93b6` | `0d06c4cb…94fc` | `72cefb79…3c52` | 11547 → 11859 | 256 → 261 | +6/−1 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `61a0e6131b6f1b83ad35c77347c556a337c39eeb` | `b074bb26c12b38f35afcfb36b89d0b4b49d5bb39` | `895b73bd…99b9` | `0805e59d…b1da` | 632184 → 646926 | 12625 → 12923 | +314/−16 |

Total: +417/−19.
- **Diff checks:** on a clean scratch worktree at the base, `git apply --check` and `git diff --check` pass, and applying the diff reproduced all five post blobs. No other path changes, including build files.
- **Code hygiene:** every added line is at most 100 columns, the code contains no plan IDs, and no added test name matches a `directional_require_default_packaged_test_contract` identity.

**Syntax check.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`) gave 0 errors on every TU that includes a changed header or is changed:
- `AssembledQuadMeshGeometry.cpp`
- `RegionQuadMeshChain.cpp`
- `RegionQuadSupport.cpp`
- `RegionSquareMap.cpp`
- `SurfaceCellTracingDisplayTests.cpp`

**Targets.** These are compile-only in CB-284:

| Target | Notes | Rows |
|---|---|---|
| `directional_core` (both source files) | linked by every test executable | — |
| `directional_compiled_api_tests` | compiles the changed test file | 1–17, 19–23, 29–49, 51–62 |
| `directional_surface_cell_producer_tests` | | 18, 27, 28, 50 |
| `directional_surface_cell_completion_tests` | | 24–26 |

## Predictions

Normalization script `dac283ac…b819`. The template is the TB242 result `16146857356` (ZIP `8d9f81f7…b237`, downloaded fresh). Its `raw/54.log` (`AssembledQuadMeshProvenance.SphereChainVerticesCarryValidDistinctMinimumOriginIdentities`), renamed to itself, reproduces row 54's observed `d05341f0…c103`. It runs one sphere chain, and its writers are silent.

**Rows 1–58** keep their TB242 observed normalized hashes. The new writer prints nothing and no print site is added. Two carried test bodies change, and both stay silent:
- **Row 14 (the flip):** its pins `canonicalStitchCycleHash == 0U && canonicalAuthoritativeCycleHash == 0U` become `!= 0U` (`tests/…:7212-7213` post), and its comment now says "nonzero cycle hashes".
- **Row 42 (a necessary consequence; DEFN §D3):** it compared the chain's hashes with the S2 writer's zeros.
  - It now checks that source provenance keeps the S2 records field for field, hashes included (`:12406`).
  - It also checks that the chain's records equal the S2 records except for the two hashes, which must equal `assembled_mesh_face_cycle_hashes` of the provenance mesh (`:12410`).

The row-29 S2 zero-hash pins (`:11715-11716`) are untouched.

**Rows 59–62** each use TB242 `raw/54.log` renamed:

| Row | Test | Predicted normalized SHA-256 |
|---|---|---|
| 59 | `AssembledMeshFaceCycleHashes.SphereChainFaceHashesEqualAnIndependentForwardFold` | `d80c34c3fe208fc4f76ebc6b0dd79472057c4e40510e5d3c2388b211e53a71cb` |
| 60 | `AssembledMeshFaceCycleHashes.SphereChainStitchAndAuthoritativeHashesDifferWhereCyclesDiffer` | `21a49856f52ddcabc6e596650c99738b76207fa71fb666e5b88bdb785bb7475e` |
| 61 | `AssembledMeshFaceCycleHashes.DiscriminatesAWrongStoredHashARotationAndAReversal` | `cd61da02119f017bc02bfcb2e7cb50e17fe2b3a96a8d74ecbd3014df86c09693` |
| 62 | `AssembledMeshFaceCycleHashes.RefusesAQuadWithAnInvalidCornerIdentity` | `b06c1b48c7ada29a7ebc5b32cd1e432cabd9f767e31e3b727bbbfbdacd12acd2` |

**Risks and routing.**
- **A RED on row 59** means one of three things: the writer hashes another corner order or other identities, the shared encoding diverges from the unrolled reference, or (for the nonzero count) a hash came out zero. The row's own lines show which.
- **A RED on row 60** means a stitch hash equals its authoritative hash where the cycles differ. That is a 64-bit collision or a writer mix-up.
- **A RED on row 61:**
  - for rotation: the hash depends on the first corner;
  - for reversal: the reversed cycle hashed as the forward one. With pairwise-distinct corner identities (row 54) that should be impossible except by collision.
- **Any other RED** in rows 1–58, or on rows 14 or 42 beyond the pins listed above, is a STOP that goes to review. Never patch a test to match.
- **Cost:** each sphere chain build now copies the mesh once and computes 2 × 5974 cycle hashes, so cost grows linearly. Rows 42 and 61 run the writer once and twice more, respectively. There is no wall-clock prediction. A row that takes more than 600 s is a cost STOP, with no rerun.
- **Any FAIL is a STOP.**

**Membership.** `directional_compiled_api_tests` is projected to go from 1283 to 1287. Nothing is registered in this turn.
