# 1.1 Build and CI

Part of [Phase 1 — Foundation](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Test tiers

Every test belongs to one tier. Each tier has a trigger.

| Tier | Trigger | Roles | Contents |
|---|---|---|---|
| PR tier | Every commit, once per commit | `intent-smoke`, `contract-required`, `oracle-mutation`, `metamorphic`, `fuzz-replay` | Requirement checks, negative controls, and crash replays. Each platform runs this tier. |
| Heavy tier | Commit message token `[ci heavy]` | `quality-benchmark` | Long measurement tests. The measurement output is kept. |
| Sanitizer runs | Commit message token `[ci sanitize]` | Runs the PR-tier selection | AddressSanitizer and UndefinedBehaviorSanitizer on Linux. |
| Parallel-mode sanitizer | Every PR-tier run | Runs the parallel-mode subset | ThreadSanitizer on Linux. |
| Deferred | The deferral trigger in [the plan](../../../README.md#assumptions-and-open-decisions) | `corpus-nightly`, scheduled fuzzing | See the deferred items below. |

The tier triggers read the message of the head commit of a push. No label or manual dispatch starts a tier. A commit runs each tier once, even when it has an open pull request.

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
**Test evidence:** A pull request runs configure, build, the CTest configure and version checks, and the PR-tier gtest selection from E01-T09 on Linux.  
**Accept:** Any required build or test failure fails the job. CI stores the test report with the run. Known failures of PR-tier tests stay recorded through the known-failure ratchet. They do not block this foundation task.

### E01-T04 — Add macOS and Windows pull-request CI

**Depends on:** E01-T01, E01-T03.  
**Test evidence:** The PR-tier selection from E01-T09 runs on macOS and on Windows with MSVC. Each platform has its own known-failure list.  
**Accept:** Both jobs build with GMP. Both jobs run the PR-tier selection through the known-failure ratchet. Windows links GMP through the documented toolchain.

### E01-T05 — Enable strict project warnings

**Depends on:** E01-T03.  
**Test evidence:** CI builds project sources with GCC, Clang, and MSVC warning flags.  
**Accept:** Project targets report zero warnings. Third-party code keeps its own warning settings.

### E01-T06 — Add sanitizer jobs

**Depends on:** E01-T03, E01-T09.  
**Test evidence:** When the head commit message contains `[ci sanitize]`, Linux runs the PR-tier selection under AddressSanitizer and UndefinedBehaviorSanitizer. The selection is split across parallel runners. Every PR-tier run also runs the parallel-mode subset under ThreadSanitizer. The parallel-mode subset is the set of tests whose body sets `parallelizeComponents = true`. A test that reaches the parallel path only through a helper function is outside the subset.  
**Accept:** Each sanitizer job reports zero sanitizer findings. The report names every selected test that did not run and every test that was skipped. The known-failure ratchet applies in each job. One sanitizer run started by the `[ci sanitize]` token passes on the final design before the card closes.

### E01-T07 — Add input fuzz targets

**Depends on:** E01-T03, E01-T09.  
**Test evidence:** Fuzz the OBJ reader, the OFF reader, and InputConditioner. Replay every saved crash through CTest on every PR-tier run.  
**Accept:** Every saved crash becomes a `fuzz-replay` test on the PR tier. Malformed input returns a typed refusal or a documented parser error.  
**Deferred:** Scheduled fuzzing runs for each fuzzer at its approved time limit. Trigger: the deferral trigger in the plan. Until the trigger, each fuzzer runs by a documented local command.

### E01-T08 — Match CTest labels to the test plan

**Depends on:** E01-T03.  
**Test evidence:** CTest list and selection checks for the roles in the test strategy (`tests/TESTING_STRATEGY.md` §11): `intent-smoke`, `contract-required`, `oracle-mutation`, `metamorphic`, `fuzz-replay`, and `quality-benchmark`. Negative controls carry the `oracle-mutation` label.  
**Accept:** Every PR-tier role selects at least one test. If a role is empty, add a test for it. Each test has one tier (E01-T09). Negative controls stay separate from positive corpus gates.  
**Deferred:** The `corpus-nightly` role. Trigger: the deferral trigger in the plan. The product-corpus tests keep this label. They stay out of the PR tier until the trigger.

### E01-T09 — Split tests into PR and heavy tiers

**Depends on:** E01-T03, E01-T08.  
**Test evidence:** A selection check lists every gtest of every executable. It checks that each test belongs to exactly one tier. A tier-restricted known-failure check fails on any listed test that no tier runs. The PR-tier test step is timed on each platform.  
**Accept:** Each test belongs to one tier. Requirement checks belong to the PR tier. Measurement-only tests belong to the heavy tier. The heavy tier runs when the commit message contains `[ci heavy]`. A pushed commit runs each tier once, even when it has an open pull request. The known-failure ratchet checks each listed test in the tier that runs it. Each listed test belongs to exactly one tier per platform. The PR-tier test step on each platform takes at most 15 minutes.  
**Deferred:** The scheduled census workflow (`.github/workflows/linux-full-test-census.yml`). It runs every test once a day and has no known-failure ratchet, so it cannot gate. Trigger: the deferral trigger in the plan.

### E01-T10 — Remove measurement-only and silently passing tests from the PR tier

**Depends on:** E01-T09.  
**Test evidence:** For each measurement-only test (name ending in `Receipt`, `Census`, `Published`, `NonGating`, `Observable`, or `Attribution`), name the covering test that asserts the same object. Confirm that each early-return receipt test fails when its fixture is missing.  
**Accept:** A removed test has a named covering test. `SphereChainMeshFinalSurfaceGateWithoutChartAuthorityReceipt` needs either a named covering test or one added assertion in an existing test, before it is deleted. An early-return receipt test either fails when its fixture is missing, or it is deleted after its covering test is named. Other measurement-only tests move to the heavy tier with their printed output. The four red measurement tests stay on the PR tier with their ratchet entries. No test returns before its assertions without failing.

### E01-T11 — Share pipeline fixtures across tests

**Depends on:** E01-T03.  
**Test evidence:** Count the pipeline runs for each fixture in one test process, before and after the change. Time the producer test executable on Linux before and after.  
**Accept:** Each fixture runs once in each test process. A test that changes a fixture works on its own copy. Every assertion in a test that uses a shared fixture stays. The producer test step on Linux gets faster by a measured amount.

### E01-T12 — Cut setup and build time on every platform

**Depends on:** E01-T04.  
**Test evidence:** Step timings from two consecutive runs of each job on each platform.  
**Accept:** Linux, macOS, and Windows jobs reuse a compiler cache for project and dependency builds. The Windows job reuses the GMP install with a cache keyed on the vcpkg baseline. Each job completes within its job budget: Linux 20 minutes, macOS 35 minutes, Windows 60 minutes.

### E01-T13 — Rename milestone-named test suites

**Priority:** Low. This card does not block a phase exit.  
**Depends on:** E01-T09.  
**Test evidence:** A name map from each old suite name to its new name. The test list before and after the change is equal except for names. The known-failure lists change in the same commit.  
**Accept:** No phase, milestone, or plan identifier names a test suite. The ratchet passes with the new names.

### E13-T01 — Route library diagnostics through one sink

**Depends on:** E01-T03.  
**Test evidence:** Sink tests, disabled-sink tests, and a source scan.  
**Accept:** Library code outside applications and benchmarks has no direct standard-output call. A caller can set or disable the sink. Tests check that a disabled sink writes no text.

### E13-T02 — Move request state into explicit options

**Depends on:** E01-T03.  
**Test evidence:** Sequential and parallel runs with different limits and environment values.  
**Accept:** Mutable tolerance, environment reads, and validator tallies belong to a request or explicit option. One run cannot change another run's result.

### E13-T07 — Triage unbuilt historical test files

**Depends on:** E01-T08.  
**Test evidence:** A record for each unbuilt test file. The record gives its intent, its oracle, and its disposition, as `tests/TESTING_STRATEGY.md` §11 requires.  
**Accept:** Each unbuilt test file is either migrated with a named intent or deleted. No unbuilt test file lacks a recorded disposition.
