# M6-CP3-CB-287 / TB-EXEC-246: chain hard-feature decline, exact manifest (2026-12-08 UTC)

Base `fae6c002a`, which carries the CB-286 post blobs.

**What changes.** Tests only. The chain already refuses hard-feature input. `build_region_corner_sides` declines any region walk node that joins a non-Trace arc (`unsupported-arc-kind`). The CornerSides stage of `build_region_quad_mesh` runs this check before fragments, a mesh, provenance or identities exist. This slice witnesses that refusal on a real rail input and asserts that the sphere chain's input has no rail. No product source, header or build file changes.

The premise proof and the decisions are in the [DEFN](../Architecture_M6_CP3_DEFN_P13_Chain_Hard_Feature_Decline_20261208.md).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB287_P13_Chain_Hard_Feature_Decline_Exact.diff` | `e86c98071310c9ae104d60bf21fc8d9af34fb493ca67cc885a94664f86f4d60b` | 7223 |
| Slice TSV `gates/Architecture_M6_CP3_CB287_TB246_Chain_Hard_Feature_Decline_Slice_Case_Manifest.tsv` | `fdd4cd1afba0e26b8b49214ec9bb9b851b3eb7fd4ad89660fe4f79968c80b984` | 18518 |

The TSV header and rows 1–79 are byte-equal to the accepted TB245 TSV (`a2c5268b…d70c`). `cmp` on its leading 18069 bytes confirmed this. Rows 80–81 are appended, so the TSV has 81 rows.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | Lines | +/− |
|---|---|---|---|---|---|---|---|
| `tests/GlobalConformityBaselineTests.cpp` | `34448f5e3ca9d3502b0f9cdea819144669ec5763` | `b73e98a329962ee65e2034241a6f69c076c86858` | `f2af8991…f47b` | `cb791d48…ac87` | 106265 → 111250 | 2380 → 2467 | +87/−0 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `01a7d302f488bb24a62fb0276ea9917b6b17bad8` | `1f8945dca01a19fb00e44cc77b420f8edd27c823` | `ddd72289…52d1` | `92266540…f6cf` | 669250 → 670238 | 13343 → 13362 | +19/−0 |

Total: +106/−0. The only addition outside the two new tests is one include, `<directional/geometry/RegionQuadMeshChain.h>`, in `GlobalConformityBaselineTests.cpp`.

**Diff checks.**
- On a clean scratch worktree at the base, `git apply --check` and `git diff --check` pass, and applying the diff reproduces both post blobs.
- No other path changes, including build files.
- No plan IDs appear in code.
- No added test name matches a `cmake/DirectionalTests.cmake` contract identity.
- Every added line is at most 100 columns.

**Syntax check.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`) passes with 0 errors on both changed TUs. No header changes, so no other TU is affected.

**Targets.** All compile-only in CB-287:

| Target | What it builds | TSV rows it runs |
|---|---|---|
| `directional_surface_cell_producer_tests` | `tests/GlobalConformityBaselineTests.cpp` (changed) | 18, 27, 28, 50, 80 |
| `directional_compiled_api_tests` | `tests/SurfaceCellTracingDisplayTests.cpp` (changed) | 1–17, 19–23, 29–49, 51–72, 81 |
| `directional_surface_cell_completion_tests` | no changed source | 24–26, 73–79 |

Only the first two build a changed TU. The third is compiled too, so that the TB-246 package carries all three executables from one exact source.

## Predictions

The normalization script is `dac283ac…b819`. The template is the TB245 result `16187046585` (ZIP `a163fd23…a6ef`, downloaded fresh). Two logs from it serve as templates; each, renamed to itself, reproduces its row's ledger value:
- `raw/18.log` (`directional_surface_cell_producer_tests`, silent) reproduces `12b109ab…6722`;
- `raw/59.log` (sphere chain, with the sphere's atlas prints) reproduces `d80c34c3…71cb`.

**Carried rows 1–79** keep their TB245 observed normalized hashes. No product source changes, no existing assertion changes, and no print site is added.

**New rows:**

| Row | Test | Template | Predicted normalized SHA-256 |
|---|---|---|---|
| 80 | `RegionQuadMeshChainHardFeatures.BoundaryRailSquareIsDeclinedAtCornerSides` | `raw/18.log` | `3bf0f591a67841bbb48888aa27302779bf76c7979cc298e9cbcf75683b972081` |
| 81 | `RegionQuadMeshChain.SphereChainInputHasNoMandatoryEdgeAndCompletes` | `raw/59.log` | `c7e6c0265f11efe30ee1db0c43b6db0e58e496c2ffd7dff764cff1765c62fc99` |

Row 80's prediction assumes that the square's zero transport field has no singularity. The atlas's `std::clog` partition prints are per singularity, so with none the log is silent. A PASS with a log-only mismatch on row 80 is a prediction defect, not a semantic one; record it, and do not re-pin silently.

## Risks and routing

- **Row 80, a premise assertion fails** (`:2395`–`:2437`). The square fixture does not carry the expected rails or plan. That is a fixture finding: STOP and route it to a DEFN amendment. Do not relax the row.
- **Row 80, a reason, stage or region assertion fails** (`:2443`–`:2466`). The chain's refusal differs from the static proof. That is a semantic STOP.
- **Row 81 fails.** The sphere input carries a rail or a non-Trace arc. STOP.
- **Any other FAIL:** a STOP.
- **Cost:** row 80 is a four-vertex square; row 81 reuses the sphere chain. A row over 600 s is a cost STOP.

**Membership.** `directional_surface_cell_producer_tests` and `directional_compiled_api_tests` each gain one test. Nothing is registered.
