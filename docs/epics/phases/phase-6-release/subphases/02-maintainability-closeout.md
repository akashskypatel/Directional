# 6.2 Maintainability closeout

Part of [Phase 6 — Release](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E13-T05 — Remove dead and ownerless code

**Depends on:** E01-T05.  
**Test evidence:** Build and tests for each removed public or internal symbol.  
**Accept:** Remove the commented deprecated header. Give each unreferenced operator header a keep or remove decision. Fix each TODO or FIXME, or link it to an issue with an owner.

### E13-T06 — Keep architecture notes aligned with verified code

**Depends on:** E02, E03-T12, E05–E10.  
**Test evidence:** Review each architecture claim against source or a current named test report.  
**Accept:** Each corpus claim cites a current report. Each tolerance follows its approved decision. Keep DESIGN.md as the target contract. Record implementation gaps instead of weakening the contract to match incomplete code.
