# 5.4 Backend switch

Part of [Phase 5 — Integration](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E10-T01 — Publish the default-switch rules

**Depends on:** E03-T08–T12, E04-T10, E08-T08–T09, E09-T09.  
**Test evidence:** Release-gate review against the latest report and open issue list.  
**Accept:** Rules cover every required corpus tier, platform parity, hard constraints, resource limits, and known defects. D0 cases pass without a degraded producer.

### E10-T02 — Compare both backends on the corpus

**Depends on:** E03-T12, E08-T08–T09, E09-T09.  
**Test evidence:** Two complete runs for each backend on the approved corpus.  
**Accept:** The report lists tier, quality measures, refusal, time, and memory by case. It identifies cases that have no comparable output.

### E10-T03 — Stop legacy tracing in SurfaceCells

**Depends on:** E04-T03, E07 production dispatch, E10-T01.  
**Test evidence:** Force every strict producer to return NotApplicable or Rejected.  
**Accept:** NotApplicable permits the next declared producer. Rejected ends strict dispatch. The run returns a typed refusal or a permitted extended result. No legacy whole-surface trace runs inside SurfaceCells.  
**Admission discrepancy (from E02-T12):** The strict route admits the whole-surface tracer when the input has no hard-feature edges (`src/pipeline/RemeshPipeline.cpp` ~14187-14213). `docs/ARCHITECTURE.md` requires a domain and plan-consumption proof before strict admission. Add that proof, or stop the admission.

### E10-T04 — Decide chained rim schedule support

**Depends on:** E03-T08, E07, E09-T09.  
**Test evidence:** Interior size-transition tests and MultiFaceSeam quality results.  
**Accept:** Enable the option only when grading works and MultiFaceSeam meets the approved P5 size limit. Otherwise, document the reason and keep the option off.

### E10-T05 — Change the default after app and package checks

**Depends on:** E10-T01–T04, E10-T07–T08, E11-T03–T10, E12-T03, E12-T05.  
**Test evidence:** C++ API, CLI, GUI, Python, and installed-package tests with default options.  
**Accept:** SurfaceCells is the default in every application and the installed package. LegacyInteger stays explicit during one documented deprecation period. Remove TryLegacy only after that period.

### E10-T06 — Publish a migration guide

**Depends on:** E10-T05.  
**Test evidence:** Follow the guide in clean C++ and Python examples.  
**Accept:** The guide lists changed defaults, removed options, tier rules, and the explicit LegacyInteger setting. Both examples build and run.

### E10-T07 — Keep the strict core free of integer and solver adapters

**Depends on:** E02-T11, E02-T14, E04-T03.  
**Test evidence:** Inspect the SurfaceCells target link graph. Run strict mesh-only, raw-field, and prescribed-field fixtures with call traps for LegacyInteger integration and numerical solver adapters. Include one valid candidate and each typed refusal path.  
**Accept:** The strict core does not link to LegacyInteger integration or numerical solver adapters. Every call trap records zero calls. The explicit LegacyInteger route remains separate.

**Legacy tolerance owners (E02-T09):** `NFunctionMesher::segment_arrangement` in `src/meshing/GenerateMesh.cpp` (R4 outer face, `sfa < -100.0 * tolerance`) and the approximating `ENumber(double, tol)` conversion in `include/directional/numerics/ExactNumber.h`, which `src/meshing/GenerateMesh.cpp` calls with `coordinateTolerance`. Both sit on the LegacyInteger route only. They are replaced or retired there, not on the SurfaceCells route.

### E10-T08 — Prove the boundary on every public route

**Depends on:** E10-T07, E11-T03–T10, E12-T03.  
**Test evidence:** Exercise the C++ mesh-only, raw-field, and prescribed-field APIs, plus the CLI, GUI, Python, and installed C++ consumer routes. Use one valid fixture and failures for NotApplicable, Rejected, hard refusal, cancellation, and requested fallback.  
**Accept:** Every exposed strict route uses SurfaceCells, fallback Fail, and source-grid recovery off. Call traps record zero LegacyInteger or numerical solver calls on success and failure. A strict success returns D0. Each failure returns a typed result with no mesh. A requested input-mesh or legacy fallback cannot publish a product.
