# 3.5 Maintainability file splits

Part of [Phase 3 — Construction](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E13-T03 — Split the remesh pipeline by stage

**Depends on:** E05 and E06 changes to RemeshPipeline.cpp.  
**Test evidence:** Unit suite, CLI tests, and corpus report comparison.  
**Accept:** Each new source file has one stage role. No production source file in the split exceeds 4,000 lines. Output identity and corpus reports stay unchanged.

### E13-T04 — Split tracing code by producer

**Depends on:** E05 and E06 changes to SurfaceCellTracing.cpp.  
**Test evidence:** Trace tests, metamorphic tests, and corpus report comparison.  
**Accept:** Each phase-front producer has a separate source file. No production source file in the split exceeds 4,000 lines. Trace decisions and refusal details stay unchanged.
