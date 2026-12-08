# M6-CP3-CB-288 / TB-EXEC-247: chain isolation-sheet reachability, exact manifest (2026-12-08 UTC)

Base `ce46b8721`, which carries the CB-287 post blobs.

**What changes.** Tests only. One new test runs the committed torus's production products (source authority, network, plan, baseline) through `build_region_quad_mesh`. Those products hold a topology region that spans two isolation sheets across an internal isolation seam. The test pins that the chain stops at its schedule or corner-side stage, before any stage reads source sheets, and that the failure equals the one its own stage producer reports. No product source, header or build file changes.

The premise proof and the decisions are in the [DEFN](../Architecture_M6_CP3_DEFN_P13_Chain_Isolation_Sheet_Reachability_20261208.md).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB288_P13_Chain_Isolation_Sheet_Reachability_Exact.diff` | `ccc4db3bdfd36c429aea724b08373b0fbf063ddc96a58420ab33ba133f2bd1c1` | 5231 |
| Slice TSV `gates/Architecture_M6_CP3_CB288_TB247_Chain_Isolation_Sheet_Reachability_Slice_Case_Manifest.tsv` | `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0` | 18788 |

The TSV header and rows 1–81 are byte-equal to the CB-287 TSV (`fdd4cd1a…b984`). `cmp` on its leading 18518 bytes confirmed this. Row 82 is appended, so the TSV has 82 rows.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | Lines | +/− |
|---|---|---|---|---|---|---|---|
| `tests/FieldAlignedCurveNetworkTests.cpp` | `e64c38b7032a6efd08edc10049fc0b55fa69f6a5` | `b3e77c9efbf9b4f952708da78fda3dbf8d500f37` | `c4534806…0ef6` | `b7887303…1c50` | 1158608 → 1162943 | 24709 → 24793 | +84/−0 |

The only addition outside the new test is one include, `<directional/geometry/RegionQuadMeshChain.h>`.

**Diff checks.**
- On a clean scratch worktree at the base, `git apply --check` and `git diff --check` pass, and applying the diff reproduces the post blob.
- No other path changes, including build files.
- No plan IDs appear in code.
- No added test name matches a `cmake/DirectionalTests.cmake` contract identity.
- Every added line is at most 100 columns.

**Syntax check.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`) passes with 0 errors on the changed TU. A negative control (one injected member typo in the new test) gave exactly that one error, so the new test was parsed. No header changes, so no other TU is affected.

**Targets.** All compile-only in CB-288:

| Target | What it builds | TSV rows it runs |
|---|---|---|
| `directional_surface_cell_producer_tests` | `tests/FieldAlignedCurveNetworkTests.cpp` (changed) | 18, 27, 28, 50, 80, 82 |
| `directional_compiled_api_tests` | no changed source | 1–17, 19–23, 29–49, 51–72, 81 |
| `directional_surface_cell_completion_tests` | no changed source | 24–26, 73–79 |

All three are compiled, so that the TB-247 package carries all three executables from one exact source.

## Predictions

**Carried rows 1–81** keep their TB246 observed normalized hashes. No product source changes, no existing assertion changes, and no existing print site changes.

**Row 82 has no byte prediction.** Its log cannot be derived statically:
- the cached torus fixture runs the full production pipeline, whose atlas, tracing and plan stages print per singularity and per diagnostic (`std::clog`/`std::cerr`); the torus field's prints are not known here;
- the test prints one receipt line, `ISOLATION_SHEET_CHAIN_RECEIPT …`, whose values (sheet, region, seam and Cut-arc counts; stage, reason, region, completed count, outcome) are what this row establishes.

TB-247 records the observed normalized SHA-256 (script `dac283ac…b819`) and the receipt line verbatim. TB-REV-247 then pins the exact stage, reason and region. No bytes are invented here.

**Prediction confidence for row 82's verdict** (DEFN §C):
- refused, at Schedules or CornerSides, with no admission and no products: proven statically;
- equal to the direct stage producer's failure: proven by the chain source (`RegionQuadMeshChain.cpp:111-124`);
- which of the two stages, and the reason: not proven. CornerSides with `unsupported-arc-kind` is likely but unproven (DEFN §C3).

## Risks and routing

- **Row 82, a non-vacuity or premise assertion fails** (`:8389`–`:8421`). Fewer than two sheets or no multi-sheet region contradicts `SurfaceCellsPhase10.ExactCommittedTorusDoesNotTreatIsolationSeamAsBoundedDiskBoundary` (the same options apart from a diagnostics flag). No Cut arc on a region walk contradicts the genus-one cut proof. Either is a fixture finding: STOP and route it to a DEFN amendment. Do not relax the row.
- **Row 82, the chain publishes products or the relational assertions fail** (`:8425`–`:8446`). That contradicts the static proof: semantic STOP.
- **Rows 1–81 change verdict or hash.** STOP.
- **Any other FAIL:** a STOP.
- **Cost:** row 82 runs the torus pipeline once (the fixture is cached per process) plus one chain call that stops at its first or second stage. A row over 600 s is a cost STOP.

**Membership.** `directional_surface_cell_producer_tests` gains one test. Nothing is registered.
