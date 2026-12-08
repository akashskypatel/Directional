# M6-CP3-CB-282 / TB-EXEC-241: shared quad cycle encoding, exact manifest (2026-12-08 UTC)

Base `89e071a41`. `pure_quad_detail::canonical_stitch_cycle_hash` is declared once in `PureQuadCompletion.h` and defined in `PureQuadCompletion.cpp` as `stitch_cycle_hash(canonical_quad_cycle(cycle, false).values)`. Every stored-hash writer now calls it:
- the per-patch writer (`PureQuadCompletion.cpp:1777-1783` at the base);
- the stitch writer (`:3802-3806`);
- both aggregate rebuild writers (`RemeshPipeline.cpp:17357-17362`, `:17437-17440`).

The RemeshPipeline copies `canonical_aggregate_quad_cycle` and `aggregate_stitch_cycle_hash` (`:17195-17225`) are deleted. The file-local template and its reversed-capable comparison and diagnostic uses (`:2993-2994`, `:3021-3023`) are unchanged.

Unchanged: stored hash values, the completion digest and its format, gates, enums, chain code and identities. Contract, equivalence proof and decisions: [DEFN](../Architecture_M6_CP3_DEFN_P13_Shared_Quad_Cycle_Encoding_20261208.md).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB282_P13_Shared_Quad_Cycle_Encoding_Exact.diff` | `db389930619af11bc2b870a7ea47cdcad7eb5bbffc6e2a0cae149728df1c7baa` | 18849 |
| Slice TSV `gates/Architecture_M6_CP3_CB282_TB241_Shared_Quad_Cycle_Encoding_Slice_Case_Manifest.tsv` | `27882bd14825e0529e38def5430e627e58e0ffe436c88d6589728b31570021e2` | 11504 |

The TSV header and rows 1–46 are byte-equal to the TB240 TSV (`bf7ce044…cd11`); this was checked with `cmp` on the leading 10537 bytes. Rows 47–50 are appended. No carried row or carried test body changes.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | Lines | +/− |
|---|---|---|---|---|---|---|---|
| `include/directional/geometry/PureQuadCompletion.h` | `1c07b56f6f7ede8e93e3288f07b051102e1646e7` | `775835fa217c3407b6e7196ef9bbc6e97f9cb0a1` | `5394cb52…77b1` | `b59361b4…b95d` | 34669 → 35309 | 889 → 901 | +12/−0 |
| `src/geometry/PureQuadCompletion.cpp` | `deb653aff4c480679bfcf1ec3a2049369d03dbca` | `bcd1f5692141396e3895543fd4899a23fce21f24` | `104c55a7…aa1b` | `18662d3f…ac76` | 183876 → 183750 | 4395 → 4394 | +10/−11 |
| `src/pipeline/RemeshPipeline.cpp` | `bf9d6d1a9e1db551cdac79dbc4c8ec1447a5706b` | `649343f5fd19ebeb7481b9ee4dff534e5b8e6617` | `e6cabf2a…a033` | `7932358e…e1a0` | 935698 → 934629 | 20041 → 20010 | +8/−39 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `9e50b8829b14102ac553c2f175f3e41b35344723` | `36752adbfcdb06d64fdc7d9fcfdc8f22f74e35fe` | `dcaffaa4…5171` | `d52c1ac4…bc24` | 602889 → 607121 | 12026 → 12128 | +102/−0 |
| `tests/SurfaceCellsPhase10Tests.cpp` | `f0daa98646dca0d08cc922d43d0d380815a6c1c3` | `e3ad8c72b221fc9f119291818cfffa78b66ae9ad` | `a33d8881…171f` | `0aee0b7a…d109` | 592398 → 599421 | 12410 → 12556 | +146/−0 |

Total: +278/−50.
- The `SurfaceCellTracingDisplayTests.cpp` pre blob is the CB-281 post blob. The other four pre blobs are the base blobs.
- On a clean scratch worktree at the base, `git apply --check` and `git diff --check` pass. Applying the diff reproduced all five post blobs.
- No other path changes, including build files.
- Added lines are at most 100 columns. There are no plan IDs in the code.
- No added test name matches any `directional_require_default_packaged_test_contract` identity in `cmake/DirectionalTests.cmake`, so the configure-time single-definition checks are unaffected.

**Syntax check.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`, `/opt/homebrew/include`) on the four patched TUs (`PureQuadCompletion.cpp`, `RemeshPipeline.cpp`, `SurfaceCellTracingDisplayTests.cpp`, `SurfaceCellsPhase10Tests.cpp`) gave 0 errors. The only warnings come from existing headers (GMP literal operators, `PCFaceTangentBundle.h` override). This is a sanity check only.

**Targets.**
- `PureQuadCompletion.cpp` is in `directional_core` (`CMakeLists.txt:148-211`), and `RemeshPipeline.cpp` is in `directional_pipeline` (`:267-277`).
- Every test executable links `Directional::directional`, which links `Directional::pipeline` and through it `Directional::core` (`cmake/DirectionalTests.cmake:33-36`; `CMakeLists.txt:307-309`).
- `directional_compiled_api_tests` compiles `SurfaceCellTracingDisplayTests.cpp` and runs rows 1–17, 19–23, 29–49.
- `directional_surface_cell_producer_tests` compiles `SurfaceCellsPhase10Tests.cpp` and runs rows 18, 27, 28 and 50.
- `directional_surface_cell_completion_tests` runs rows 24–26. It includes no changed test file but links both changed library sources.
- All three are compile-only in CB-282. Any other executable that links the libraries recompiles nothing of its own.

## Predictions

Normalization uses script `dac283ac…b819`, the same script as CB-275 to CB-281. Templates come from the TB240 result `16123684390`, whose ZIP was downloaded fresh and matched `206daebf…84be`.

**Rows 1–46** keep their TB240 observed normalized hashes, as listed in the TB240 execution report. The changed code adds no print site. `PureQuadCompletion.cpp` has none, and the one in `RemeshPipeline.cpp` (`:15245`) is gated by `options.verbose`, which no selected row sets. Stored hashes are bit-identical (DEFN §B), so no assertion on a stored hash or the completion digest changes outcome:
- row 15 (`CompletionDigestOfFaceLineageWithoutRegionIsUnchanged`, a digest pin);
- row 42 (field-for-field quad records);
- rows 24–28 (per-patch, stitch and aggregate writers).

**Rows 47–50:**
- Rows 47–49 use the TB240 `raw/30.log` silent compiled-API template. Renamed to row 30, that template reproduces row 30's observed `0027ebd5…8818`.
- Row 50 uses TB240 `raw/28.log`, the same fixture and the same silent path. Renamed to row 28, it reproduces row 28's observed `3697a6b8…6736`.

| Row | Test | Predicted normalized SHA-256 |
|---|---|---|
| 47 | `PureQuadCycleEncoding.ForwardCanonicalCycleHashIsTheLiteralFnvOfTheSmallestRotation` | `c816a5c4753a66d87839a1ba0d3a08e77bdb345fe5d16dabd868b1831cac2c8f` |
| 48 | `PureQuadCycleEncoding.ForwardCanonicalCycleHashIsRotationInvariant` | `c24aedf4988d4582482f7aebde816871065502fb9d6e878c0f3e41a8b9337a06` |
| 49 | `PureQuadCycleEncoding.ForwardCanonicalCycleHashSeparatesAnAsymmetricReversal` | `8a9625dfc2ca697c4962391e8fb46d6669686fdbc898f4ff57f7f2480b46baeb` |
| 50 | `SurfaceCellAuthorityContractCutover.DisconnectedAggregationStoresForwardCanonicalCycleHashes` | `0f39aaa701e790b0ab7ef539e50c549e49fb10f28d4ef08b42d4b7e9e3072b55` |

**Literals.** `0x0d7e0cf525b8285e` (forward cycle) and `0x42d339d97d5ff7b6` (its reversal) were derived offline from a Python model of the same steps with 64-bit wrap-around. Neither literal comes from calling product code. Each test also recomputes its literal by hand-unrolled FNV steps in C++.

**Risks.**
- **Row 50** asserts that the published product faces, `outputVertexLineage` and `outputQuadLineage` are those the aggregate writer hashed. The code after the rebuild (`RemeshPipeline.cpp:19253-19422` at the base) copies them unchanged. It also asserts that the snapshot patches are the rebuilt `aggregateCompletedPatches`, and that `stitch_pure_quad_patches` does not alter vertex lineage after writing its hashes (`PureQuadCompletion.cpp:3808-3956`, which does not touch `vertexLineage`). If a row-50 assertion fails while rows 47–49 pass, that is product evidence about a post-write mutation, routed to a review. It is never answered with a weaker oracle.
- If any row passes with a different hash, the print premise has failed; report the raw log.
- Any FAIL is a STOP.

**Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** `directional_compiled_api_tests` is projected to go from 1272 to 1275, and `directional_surface_cell_producer_tests` to gain one test. Nothing is registered in this turn.
