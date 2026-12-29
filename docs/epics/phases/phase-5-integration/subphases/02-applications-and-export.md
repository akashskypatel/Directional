# 5.2 Applications and export

Part of [Phase 5 — Integration](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E11-T01 — Keep CLI help and options in sync

**Depends on:** E01-T03.  
**Test evidence:** Compare parsed option definitions with help output and the README.  
**Accept:** Help lists every public remesh option, including neurcross input. A test fails when an option appears in only one list.

### E11-T02 — Report CLI outcomes as stable data

**Depends on:** E04-T01, E04-T06.  
**Test evidence:** CLI tests for usage, invalid input, refusal, D0, permitted D1–D3, and internal error.  
**Accept:** Each outcome has a documented exit code. JSON reports tier, refusal, stage, detail, location, quality measures, and whether a mesh exists.

### E11-T03 — Test CLI commands end to end

**Depends on:** E11-T01–T02.  
**Test evidence:** Run info, cross-field, convert-field, compare-fields, simplify, and remesh on small fixtures.  
**Accept:** Tests check output files, exit codes, and report fields. The strict remesh test uses SurfaceCells, fallback Fail, and source-grid recovery off.

### E11-T04 — Select SurfaceCells in the GUI

**Depends on:** E01-T03, E04-T01.  
**Test evidence:** GUI logic tests and one viewer interaction test.  
**Accept:** The remesh panel can select SurfaceCells and an extended policy. A cancelled run leaves no partial viewer mesh. Tests select SurfaceCells directly and do not depend on the default switch.

### E11-T05 — Show GUI disposition and refusal location

**Depends on:** E04-T06, E11-T04.  
**Test evidence:** GUI tests for each tier and for refusals with and without an entity location.  
**Accept:** The panel shows tier, refusal code, stage, and detail. The viewer shows an entity when the result supplies its location.

### E11-T06 — Bind remesh options and results in Python

**Depends on:** E01-T03, E04-T01.  
**Test evidence:** Python checks for each supported option and result field.  
**Accept:** Python can set the backend, surface-cell policy, and solve strategy. RemeshResult exposes the tier, refusal details, and product evidence. Tests select SurfaceCells directly.

### E11-T07 — Test Python on supported platforms

**Depends on:** E11-T06.  
**Test evidence:** Pytest on Linux, macOS, and Windows.  
**Accept:** Tests cover every bound function, option, and result field. CI reports all failures and skips.

### E11-T08 — Build and install Python wheels

**Depends on:** E01-T01, E11-T06–T07, E12-T05.  
**Test evidence:** Install each wheel in a clean supported Python environment and remesh one fixture.  
**Accept:** CI builds Linux, macOS, and Windows wheels for each supported Python version. Each wheel passes the remesh smoke test. All build files use the same GMP option name.  
**DEFERRED (macOS):** The macOS wheel build in CI. Unblock: the macOS CI job is picked up and succeeds.

### E11-T09 — Serialize verified product evidence

**Depends on:** E04-T10, E12-T01.  
**Test evidence:** Round-trip a valid result, a D3 result, a refusal, and malformed or incomplete JSON.  
**Accept:** A versioned schema preserves typed IDs, exact rational values, disposition, verifier report, and D3 omission records. Round-trip values match the original. The deserializer rejects invalid or incomplete data. Serialization cannot create or upgrade a certificate.

### E11-T10 — Disclose evidence lost by mesh export

**Depends on:** E11-T04–T06, E11-T09.  
**Test evidence:** Export the same verified result to OBJ or OFF through each supported application. Remove or corrupt the evidence sidecar.  
**Accept:** Each application states that OBJ and OFF store geometry only. A certified export saves geometry and its checked evidence sidecar as one operation. A sidecar failure stops the certified export. A caller can request geometry-only output and receives a clear loss report. The GUI and Python result retain the typed report. No app presents a bare mesh file as a complete certificate.
