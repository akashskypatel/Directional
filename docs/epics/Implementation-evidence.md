# Directional implementation evidence

**Date:** 2026-12-15  
**Source baseline:** `3a1e0f4e4` on `agent/surface_cell_quad/p5-recover-bridge-healing`  
**Working changes:** None. Commits `92b177ba2` and `3a1e0f4e4` contain the edits to `docs/DESIGN.md` and `docs/ARCHITECTURE.md`.  
**Purpose:** Record source evidence for the 13-epic production plan. All repository paths start at the repository root.  
**Target documents:** [DESIGN.md](../DESIGN.md) and [ARCHITECTURE.md](../ARCHITECTURE.md).  
**Related plan:** [Implementation plan](README.md).

## Scope and limits

This is a source and Git-history audit. I did not build, run tests, benchmark, or start an application. This audit gives no current pass result.

## Current baseline

- `LegacyInteger` is the default backend. `SurfaceCells` remains experimental and opt-in. Evidence: `include/directional/pipeline/RemeshPipeline.h:259-260`.
- The SurfaceCells path returns typed failures and implements many stages. Several branches still return `NotProductionReady`. Evidence: the SurfaceCells helpers and `remesh_from_raw_cross_field_impl_with_stage_products` in `src/pipeline/RemeshPipeline.cpp`.
- `ReturnInputMesh` remains a valid SurfaceCells fallback. It returns a produced item with kind `InputMeshFallback`. Evidence: `include/directional/pipeline/RemeshPipeline.h:181, 618-626`, `src/pipeline/RemeshPipeline.cpp:12939-12961`.
- Git lists both region-chain files. CMake lists the source in `directional_core`. Tests call the builder. The SurfaceCells route calls it inside `inside_region_quad_chain_domain`. Evidence: `CMakeLists.txt:198`, `src/geometry/RegionQuadMeshChain.cpp:34-54, 177-332`, `src/pipeline/RemeshPipeline.cpp:15147`, tests at `tests/GlobalConformityBaselineTests.cpp:2453`, `tests/FieldAlignedCurveNetworkTests.cpp:8423`, and `tests/SurfaceCellTracingDisplayTests.cpp:6213, 10570, 11918`.

## Evidence by epic

| Epic | Current implementation evidence | Baseline status |
|---|---|---|
| E01 Build and CI | CMake uses C++20 and turns tests off by default. Configure requires GMP and GMPXX. This checkout has no `.github/` directory. CTest has no fuzz or nightly quality labels. Three build files set version 1.0.0. Evidence: `CMakeLists.txt:5-30, 377-417`, `cmake/DirectionalTests.cmake:592-635`, `pyproject.toml:13`, `setup.py:721`. | CI, strict warnings, sanitizers, fuzzing, and one version source remain open. |
| E02 Deterministic and exact numerics | Exact rational predicates and trace limits exist. The mesh-only path calls extract_cross_field before backend dispatch. That solve uses Eigen::SimplicialLDLT and floating complex roots. The raw-field path accepts a supplied matrix. The SurfaceCells tracer also uses a floating barycentric derivative solve and a floating sparse chart solve. Support, point merge, and corner code use tolerances. Evidence: src/pipeline/RemeshPipeline.cpp:20411-20501, src/fields/CrossField.cpp:359-435, src/geometry/SurfaceCellTracing.cpp:7272-7289, 19628-19636, 19883-19904, include/directional/geometry/SurfacePointSupport.h:101-168, include/directional/geometry/AdaptiveFeatureMap.h:778-804, include/directional/geometry/SurfaceCellTracing.h:1251-1268. | Strict exactness must address field generation and later identity decisions. |
| E03 Quality definition and measurement | The final validator measures geometry, field, size, angles, and shape. It uses fixed numeric acceptance limits. Optimizer tests assert accepted and rejected outcomes. Design-acceptance tests print metric receipts. Evidence: `src/geometry/SurfaceMeshOptimizer.cpp:2779-2799, 2933-2940`, `tests/SurfaceMeshOptimizerPhase22Tests.cpp:505-580`, `tests/SurfaceCellDesignAcceptanceTests.cpp:230-249`. | No fresh corpus run calibrates the limits. No current runtime result establishes acceptance. |
| E04 Fail-closed output contract | Typed refusals and the default `Fail` policy exist. Callers can select `ReturnInputMesh`. The CLI writes any result for which `is_produced()` returns true. Evidence: `include/directional/pipeline/RemeshPipeline.h:91-94, 181, 618-626`, `src/pipeline/RemeshPipeline.cpp:12939-12961`, `src/cli/RemeshCommand.cpp:419-433`. | No verifier-assigned disposition tier exists. The fallback can cross the product boundary as a produced result. |
| E05 Surface-cell route and trace correctness | The default LegacyInteger path calls integration and the legacy mesher. The mesh-only API extracts a field before dispatch. The raw-field API accepts a caller field and skips that extraction. It still reaches floating solves in the SurfaceCells tracer. Some code paths return NotProductionReady. Evidence: include/directional/pipeline/RemeshPipeline.h:260, src/pipeline/RemeshPipeline.cpp:15915-15998, 20195-20258, 20411-20501, src/geometry/SurfaceCellTracing.cpp:7272-7289, 19628-19636. | The route has implementation and test code. No current runtime result establishes end-to-end acceptance. |
| E06 Surface-cell identity and lineage | Typed source, occurrence, quotient, lineage, and cycle-hash checks exist. The main completion path calls `validate_completed_output_lineage`. Evidence: `src/geometry/PureQuadCompletion.cpp:4445`, `src/pipeline/RemeshPipeline.cpp:15000`. | These checks do not establish correctness on every route. The region chain runs on the SurfaceCells route only inside its declared domain. |
| E07 Region chain completion and integration | The chain has distinct parity, chart, and assembly limits. The pipeline calls the builder only inside its declared domain: closed, one component, four corner sides per region, and positive side balance. Details follow below. | Tests call the chain. Production dispatch calls it inside that domain and runs ordinary completion outside it. |
| E08 General-input robustness | Input conditioning uses typed refusals and a production identity policy. The current adapters use that policy. Evidence: `src/pipeline/InputConditioner.cpp:471-500`, `src/pipeline/RemeshPipeline.cpp:20207-20233, 20296-20318`. | Static source does not prove broad input acceptance. General corpus behavior and resource limits need current runs. |
| E09 Performance and scale | The region chain uses staged `QuadAssemblyResources` admission for one assembly. It counts vertices, quads, triangles, and exact-number records. It adds prior stages and scratch before it admits the next stage. It counts rational objects, not operand bit widths. This budget covers the region chain. The checked pipeline API has no shared whole-request budget for field extraction, trace attempts, verification, or export. The admission does not measure whole-run time or peak bytes. Evidence: `include/directional/geometry/QuadAssemblyResourceAdmission.h:29-46, 300-311`, `src/geometry/RegionQuadMeshChain.cpp:107-213`. | The chain uses staged admission. Whole-request resource accounting and current performance remain unverified. |
| E10 Default-backend switch | `LegacyInteger` remains the default. Evidence: `include/directional/pipeline/RemeshPipeline.h:259-260`. | Switch after quality, output contract, input coverage, and resource acceptance. |
| E11 Applications | The CLI accepts backend and fallback flags. Normal GUI remeshing uses default options. A separate GUI path selects SurfaceCells for diagnostics. Python's `RemeshOptions` binding omits backend and SurfaceCells fields. Its CLI wrapper forwards arguments to the native CLI. Evidence: `src/cli/RemeshCommand.cpp:161-215, 419-433`, `src/gui/GuiRemesh.cpp:13-60`, `python/src/bindings.cpp:348-364`, `python/directional/cli.py:24-29`. | Application exposure is partial. CTest has no dedicated target for the GUI adapter, Python option surface, or CLI route. |
| E12 API, package, and release | CMake defines install and export rules. Three build files set version 1.0.0. The checkout has no root `CHANGELOG.md`. No local Git tags appeared in the inspected tag list. The root `data/` directory is absent, and no commit tracks it. Evidence: `CMakeLists.txt:5-8, 719-740`, `pyproject.toml:13`, `setup.py:721`, `tutorial/tutorial_data_path.h:5`. | Release metadata and version ownership remain open. The backlog's claim that the data directory is absent is correct. The tutorial data path points at untracked data. |
| E13 Maintainability | Large pipeline and tracing files remain. Library code writes diagnostics to standard output and error streams. A field method keeps a function-static tolerance. The topology planner reads an environment variable. The deprecated directory contains a commented-out header. Evidence: src/geometry/SurfaceCellTracing.cpp:3342-3512, src/integration/Integrate.cpp:176-1767, src/fields/PolyVectorIteration.cpp:160, src/geometry/GlobalTopologyPlan.cpp:142, include/directional/Deprecated/IntrinsicFaceTangentBundle.h:1-12, source backlog, E13 section (Directional production readiness epic backlog.md, lines 925–979). | The backlog calls for file splits, one diagnostics sink, dead-code review, state removal, and design-code alignment. |

### E07 chain limits

- **Parity and disc counts.** The baseline uses minimum T-join flips to make region perimeters even. It does not enforce all disc-family constraints during parity selection. The disc constructor requires positive sides and an even total. It supports equal opposite sides or one pentagon-triangle family. Evidence: src/geometry/GlobalConformityBaseline.cpp:580-706, src/geometry/RegionQuadMeshChain.cpp:113-191, src/geometry/FourSidedDiscQuadrangulation.cpp:362-389, include/directional/geometry/FourSidedDiscQuadrangulation.h:80-91.
- **Chart precision.** The square map rounds mean-value weights and square roots to 32 leading bits. It solves the rounded system exactly over rationals. The exact solve certifies that rounded system. It does not certify the unrounded mean-value weights. Evidence: src/geometry/RegionSquareMap.cpp:135-138, 367-422.
- **Boundary and components.** Assembly requires two oriented uses per edge and one connected component. It rejects physical boundaries and disconnected output. CornerSides refuses Mandatory and Cut arcs. Evidence: src/geometry/CertifiedQuadComplexAssembly.cpp:313-330, src/geometry/RegionCornerSides.cpp:108-114.

## Historical evidence

A 2026-12-15 pre-prune project handoff said production acceptance was false. It said no Directional runtime ran. It named an immutable-package test and benchmark as the next work. This is historical state and does not establish current acceptance.

The tracked benchmark summary says `updatedUtc=2026-08-08`. It ties results to artifact 9024549134 and implementation commit `7f486632b154a303789df6c4dd44f602c8c71281`. It reports Plane, MultiFaceSeam, CloseSheets, and Cylinder as deterministic 3/3. All four failed at `tracing/phase-front` with `InvalidFrontBoundaryAuthority`. Each report records no fallback and no source-grid recovery. This report does not describe current HEAD.

Commit `34e6b536a` removed 1,149 process records. Its message says it removed ten agent-only workflow files and that no ordinary build or test CI workflow existed. It also removed root status, todo, and changelog records.

Commit `92b177ba2` consolidated the mined design and architecture into `docs/`. Commit `3a1e0f4e4` revised those files. Treat the revised files as the target contract. They do not prove that the target behavior works.

## Claims to refresh

- The epic backlog cites line numbers in the prior architecture document. Its `docs/ARCHITECTURE.md:257` citation no longer points to the same claim.
- The backlog's 1,729 test count is not verified here. Sixty C++ test files is a file count, not a discovered test count.
- The backlog says the root `data/` directory is absent. The claim is correct. The repository has no `data/` directory, and no commit tracks one. `tutorial/tutorial_data_path.h:5` points tutorials at `../data`, which no tracked data backs.
- The backlog records conflicts among old runtime reports. Keep those results historical until a new run resolves them.
- Source facts do not establish a successful build, test, application flow, or production mesh.

## Runtime evidence still needed

- Build and run the required CTest groups with GMP on Linux, macOS, and Windows.
- Run the reference corpus on current source. Record typed outcome, product kind, per-stage identity, quality metrics, time, and peak memory.
- Exercise CLI, GUI, Python API, and Python CLI behavior. Check backend selection, fallback handling, and output-kind reports.
- Check each accepted product with the independent product oracle. Keep failed and incomplete runs in the report.



