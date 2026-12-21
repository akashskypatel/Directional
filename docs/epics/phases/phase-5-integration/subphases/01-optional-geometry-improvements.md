# 5.1 Recheck optional geometry improvements

Part of [Phase 5 — Integration](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E07-T19 — Recheck every optional improvement (M)

- **Purpose:** An improved placement must not inherit stale proof from its input candidate.
- **Depends:** E04-T04, E04-T10, E07-T18, E09-T03, and E09-T04.
- **Output / action:** Keep optimization optional. Create an immutable candidate with the same hard plan. Rebuild affected evidence and run the shared verifier again.
- **Test evidence:** Test a valid improvement, an inverted quad, a moved rail, and a disabled optimizer.
- **Acceptance:** Keep an improved candidate only when the verifier accepts it. Roll back to the previously valid candidate after a failed improvement. With optimization off, output identity stays unchanged.
- **Optimizer gradient inverse:** `source_triangle_scalar_gradient` in `src/geometry/SurfaceMeshOptimizer.cpp` solves with `gram.inverse() * difference` (~line 584). It is a floating solve outside the phase-front scope of E02-T12. This card owns the optional optimizer that calls it.
