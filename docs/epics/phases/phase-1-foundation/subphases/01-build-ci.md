# 1.1 Build and CI

Part of [Phase 1 — Foundation](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E01-T01 — Require GMP at configure time

**Depends on:** None.  
**Test evidence:** CMake configure tests with GMP present, absent, and disabled. Link inspection for supported toolchains.  
**Accept:** Configure rejects missing or disabled GMP with a clear error. The supported build links both GMP libraries. The build record states `exactArithmeticBackend=GMP`.

### E01-T02 — Read one version value

**Depends on:** None.  
**Test evidence:** A packaging check compares the CMake, Python, and public-header versions.  
**Accept:** One tracked file owns the major, minor, and patch values. All build files read that file. A mismatch fails CI.

### E01-T03 — Add Linux pull-request CI

**Depends on:** E01-T01.  
**Test evidence:** A pull request runs configure, build, and current default CTest groups on Linux.  
**Accept:** Any required build or test failure fails the job. CI stores the test report with the run. Product corpus failures remain recorded and do not block this foundation task.

### E01-T04 — Add macOS and Windows pull-request CI

**Depends on:** E01-T01, E01-T03.  
**Test evidence:** The same project test groups run on macOS and Windows with MSVC.  
**Accept:** Both jobs build with GMP and run the required tests. Windows links GMP through the documented toolchain.

### E01-T05 — Enable strict project warnings

**Depends on:** E01-T03.  
**Test evidence:** CI builds project sources with GCC, Clang, and MSVC warning flags.  
**Accept:** Project targets report zero warnings. Third-party code keeps its own warning settings.

### E01-T06 — Add sanitizer jobs

**Depends on:** E01-T03.  
**Test evidence:** Linux runs selected tests with AddressSanitizer and UndefinedBehaviorSanitizer. Thread tests run with ThreadSanitizer.  
**Accept:** Each job reports zero sanitizer findings. The test report names skipped tests.

### E01-T07 — Add input fuzz targets

**Depends on:** E01-T03.  
**Test evidence:** Fuzz the OBJ reader, OFF reader, and InputConditioner. Replay every saved crash through CTest.  
**Accept:** Each fuzzer runs in the scheduled job for its approved time limit. Every crash becomes a fuzz-replay test. Malformed input returns a typed refusal or a documented parser error.

### E01-T08 — Match CTest labels to the test plan

**Depends on:** E01-T03.  
**Test evidence:** CTest list and selection checks for intent-smoke, metamorphic, fuzz-replay, corpus-nightly, quality-benchmark, and negative-control.  
**Accept:** Every required role selects at least one meaningful test. Add a test when a role is empty. Keep every approved role. Keep negative controls separate from positive corpus gates.

### E13-T01 — Route library diagnostics through one sink

**Depends on:** E01-T03.  
**Test evidence:** Sink tests, disabled-sink tests, and a source scan.  
**Accept:** Library code outside applications and benchmarks has no direct standard-output call. A caller can set or disable the sink. Tests check that a disabled sink writes no text.

### E13-T02 — Move request state into explicit options

**Depends on:** E01-T03.  
**Test evidence:** Sequential and parallel runs with different limits and environment values.  
**Accept:** Mutable tolerance, environment reads, and validator tallies belong to a request or explicit option. One run cannot change another run's result.
