# Phase 5 — Integration

[Back to the plan](../../README.md)

**Epics and tasks:** E10, E11. E11 can start after E01 and E04.

## Entry checks

Phase 4 passes for the six strict cases. The C++ install consumer and application option tests pass.

## Test set

CLI commands and JSON round trips. GUI success, refusal, cancellation, and export. Python option and certificate tests. Forbidden-call traps on every public route, including failure and fallback paths. Installed C++ consumer and wheel tests. Backend comparison report.

## Exit checks

SurfaceCells becomes the default only after forbidden-call checks, app bindings, evidence serialization, and package checks pass. Each app shows the same outcome. Geometry-only exports disclose lost evidence. LegacyInteger stays available for the approved migration period.

## Execution order

1. Run the late E07-T19 gate after E04-T10 and E09-T03/T04.
2. E11 application work can start after E01/E04. E12-T01–T05 can start after E01.
3. Complete E11-T03–T10 and E12-T03/T05 before the switch.
4. Complete E10-T01–T04 and E10-T07/T08. The route checks need the application and package results.
5. Change the default at E10-T05 only after all listed gates pass.
6. Complete E10-T06 migration guidance after the switch and before release.

## Subphases

- [5.1 Recheck optional geometry improvements](subphases/01-optional-geometry-improvements.md)
- [5.2 Applications and export](subphases/02-applications-and-export.md)
- [5.3 Package prerequisites for the switch](subphases/03-package-switch-prerequisites.md)
- [5.4 Backend switch](subphases/04-backend-switch.md)
