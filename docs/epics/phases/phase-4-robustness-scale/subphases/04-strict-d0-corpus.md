# 4.4 Strict D0 corpus gate

Part of [Phase 4 — Robustness and scale](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E08-T08 — Require D0 for the six strict cases

**Depends on:** E03-T12, E04-T10, E09-T09, E08-T02–T07.  
**Test evidence:** Plane, MultiFaceSeam, CloseSheets, Cylinder, BunnyRandom, and Vase. Run each case three times on every supported platform with SurfaceCells, fallback Fail, and source-grid recovery off.  
**Accept:** Every run returns D0. A D1–D4 result, refusal, timeout, fallback, skip, or missing run fails. A producer result without final verification does not count.
