# M6-CP3-CB-286 / TB-EXEC-245: patch and stitch cycle-hash validity, exact manifest (2026-12-08 UTC)

Base `13405e494`, which carries the CB-285 post blobs.

**What changes.**
- The per-patch writer in `validate_completion_domain_ownership` stores a cycle hash only when all four corner identities are valid. Otherwise it stores 0 (unset). As a result:
  - the authoritative hash of every completed patch is 0, because a patch has no authoritative identities before stitching;
  - the stitch hash of a topology-only patch (no source faces) is 0;
  - every other stitch hash is unchanged.
- `stitch_pure_quad_patches` refuses, through `result.failure = "InvalidStitchedQuadCornerIdentity"`, any quad that has a corner with an invalid stitch or authoritative identity. This check is defensive: the public API cannot reach it.
- The header contract comment of `canonical_stitch_cycle_hash` now states that 0 means unset.

**What does not change:** the encoding, the gates, the aggregate rewrite (`RemeshPipeline.cpp:17326`, `:17405`), the phase-front and source-grid producers, any signature, enum or caller, and the pipeline order.

The reader census, the decisions and the witnesses are in the [DEFN](../Architecture_M6_CP3_DEFN_P13_Patch_Cycle_Hash_Validity_20261208.md).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB286_P13_Patch_Cycle_Hash_Validity_Exact.diff` | `fe8da78f215e3d6f0a50fd462c81c30eccff09a1a3c0533ebe67ca67223d25f9` | 16939 |
| Slice TSV `gates/Architecture_M6_CP3_CB286_TB245_Patch_Cycle_Hash_Validity_Slice_Case_Manifest.tsv` | `a2c5268ba47e4291afc3131f45cb45989aeef19174881587efbaeeb9a185d70c` | 18069 |

The TSV header and rows 1–72 are byte-equal to the accepted TB244 TSV (`0a8fadec…c56b`). `cmp` on its leading 16446 bytes confirmed this. Rows 73–79 are appended, so the TSV has 79 rows.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | Lines | +/− |
|---|---|---|---|---|---|---|---|
| `include/directional/geometry/PureQuadCompletion.h` | `766d27c56d61a53099bff0fc6ffccb4890134f93` | `3f10660a47b8c740fdf891239f62fa136a4168dc` | `cf0c25c0…7cb9` | `4b116025…ff0c` | 36131 → 36309 | 913 → 915 | +5/−3 |
| `src/geometry/PureQuadCompletion.cpp` | `6ebd34d89d544f1ac54c37d324c6b5055b5f1f49` | `ec9bfbd15678ebc6b07d76a3e26a30cdf476b8f3` | `5cea6747…8ebd` | `df7e49a4…e907` | 187460 → 188502 | 4465 → 4484 | +22/−3 |
| `tests/PureQuadCompletionPhase18Tests.cpp` | `34f763d31c890e64563b3677eb9ca80be8c4e4e7` | `d598f1c31d2a5e35b97e09e30fcbf252ea66299e` | `f728585d…cb23` | `b029e67b…65aa` | 124959 → 137706 | 2889 → 3159 | +270/−0 |

Total: +297/−6.

**Diff checks.**
- On a clean scratch worktree at the base, `git apply --check` and `git diff --check` pass, and applying the diff reproduces all three post blobs.
- No other path changes, including build files.
- No plan IDs appear in code.
- No added test name matches a `cmake/DirectionalTests.cmake` contract identity.
- Every added line is at most 100 columns.

**Header change.** Comments only; no declaration changes.

**Syntax check.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`) was run on all 65 TUs that changed or include the changed header. The results are in the DEFN header.

**Targets.** All compile-only in CB-286:

| Target | What it builds | TSV rows it runs |
|---|---|---|
| `directional_core` | `PureQuadCompletion.cpp` | linked by every test executable |
| `directional_surface_cell_completion_tests` | the changed test file | 24–26, 73–79 |
| `directional_compiled_api_tests` | — (relinks the changed core) | 1–17, 19–23, 29–49, 51–72 |
| `directional_surface_cell_producer_tests` | — (relinks the changed core) | 18, 27, 28, 50 |

## Predictions

- **Normalization script:** `dac283ac…b819`.
- **Template:** TB244 result `16172236637` (ZIP `cd52f44f…3092`, downloaded fresh). Its `raw/24.log`, renamed to itself, reproduces row 24's ledger value `0cb07754…5170`. That log is from `directional_surface_cell_completion_tests` and is silent. `PureQuadCompletion.cpp` and `SurfacePoint.cpp` have no print site, and the new tests add none.

**Carried rows 1–72** keep their TB244 observed normalized hashes:
- No existing test assertion changes, and no print site is added.
- Rows 24–26 do not read cycle hashes.
- Every other carried row that reads a cycle hash reads one of the following, none of which carries a per-patch value:
  - stitched or aggregate output, where the stitch hashes are unchanged because every stitched corner identity is valid;
  - chain output, which is not changed;
  - phase-front records, which are already 0.

  The census is in the DEFN.

**New rows 73–79** are each TB244 `raw/24.log` renamed:

| Row | Test | Predicted normalized SHA-256 |
|---|---|---|
| 73 | `PatchCycleHashes.OwnershipStoresStitchFoldAndLeavesAuthorityUnset` | `57dab18367300790dff005cafa82a7efa2799f4185efb9d5b560c9f1f458c777` |
| 74 | `PatchCycleHashes.CompletedCylinderPatchesStoreStitchFoldAndUnsetAuthority` | `16c340d5608bf957e61b6641802cf6b145af5796c6675859623978a1f4097e0c` |
| 75 | `PatchCycleHashes.TopologyOnlyCompletionLeavesBothCycleHashesUnset` | `824b5e85d05fd98e3d65fbf4d7b2bba725c065d349baba5f6cd081f3377e4532` |
| 76 | `PatchCycleHashes.StitchStoresForwardFoldsOfStitchAndAuthoritativeCorners` | `8b9b52f7186c9494ce83d4b1066c89c4666bf294f34edc2f95bffbb1d8cef016` |
| 77 | `PureQuadCompletionPhase18.ExactBoundaryIdentityWithoutTypedLineageIsNotPublished` | `4fb004eee53c704665c99b49106228b35ad19f82ea9c7186fd79a7654f8524ef` |
| 78 | `PureQuadCompletionPhase18.UnownedRegionCertificatePublishesNothing` | `c97883582e42a52461559684e36fa044611cbfe036a768020dec3c49b139f669` |
| 79 | `PureQuadCompletionPhase18.UnderQualifiedAuthoritativeIdentityFailsClosed` | `23c5c48a9b4d5d376d8b04ae5de33d823f7a3b97c60f1b2c4dfc4b9d3de52f04` |

Rows 77–79 are existing tests, unchanged, registered here as the unreachability witnesses for the stitch writer's defensive check.

## Risks and routing

- **Row 73 fails at its ownership rerun** (`:3050`). The completed plane mesh does not re-validate. This is a fixture premise failure; STOP and route it to a DEFN amendment. Do not relax the row.
- **Any row 73–76 per-quad hash mismatch:** a writer or encoding defect. STOP.
- **Any carried row changes:** a reader of per-patch values that the census missed. STOP; do not re-pin.
- **Any other FAIL:** a STOP.
- **Cost:** small fixtures only, at most 8 patches. A row over 600 s is a cost STOP.

**Membership.** `directional_surface_cell_completion_tests` gains four tests. Nothing is registered.
