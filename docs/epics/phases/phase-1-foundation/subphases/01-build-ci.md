# 1.1 Build and CI

Part of [Phase 1 — Foundation](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Test tiers

Every foundation CI job proves that the job works. It configures, builds only the targets it needs, and runs a small named smoke selection through the known-failure ratchet. Foundation jobs run on every push, once per commit, and each one fits the 30-minute job budget. No CI job runs longer than 30 minutes. A job that does not fit stays disabled until measured runs show that it fits. No pull-request label starts a job.

Until the deferral trigger in [the plan](../../../README.md#assumptions-and-open-decisions) is met, a change is verified by targeted tests. Targeted tests are the tests of the code the change touches, plus the tests of code upstream or downstream of it on the path to a pipeline output. The full gate applies when the pipeline produces outputs. It is the whole PR-tier selection on any platform, and it does not run until that trigger is met. The heavy tier and full-suite sanitizer runs are deferred with it. The foundation smoke jobs keep running on every push, except the macOS job. The macOS CI job is DEFERRED until it is picked up and succeeds. When the macOS CI job does not run, a local macOS run is acceptable implementation evidence. Report it as a local run, never as a CI pass. Cards marked "Needed before the full gate runs" must finish before the full gate runs.

| Tier | Trigger | Roles | Contents |
|---|---|---|---|
| Foundation smoke | Every push, once per commit | `intent-smoke`, configure and version checks | Linux, macOS, Windows, and sanitizer jobs: AddressSanitizer with UndefinedBehaviorSanitizer, and ThreadSanitizer on Linux. Each job builds its smoke targets and runs a named smoke selection through the known-failure ratchet. Fuzz replay joins this tier with E01-T07. |
| Deferred | The deferral trigger in [the plan](../../../README.md#assumptions-and-open-decisions) | Full gate: `contract-required`, `oracle-mutation`, `metamorphic`, `fuzz-replay`. Also `quality-benchmark`, `corpus-nightly`, scheduled fuzzing | The whole PR-tier selection, the heavy tier, full-suite sanitizer runs, the corpus tier, and scheduled fuzzing. The heavy tier's intended trigger is the commit message token `[ci heavy]`. See the deferred items below. |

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
**Test evidence:** A pushed commit runs configure, build, the CTest configure and version checks, and a smoke selection on Linux.  
**Accept:** Any required build or smoke failure fails the job. CI stores the test report with the run. Known failures of smoke tests stay recorded through the known-failure ratchet. They do not block this foundation task.  
**Suspended:** The Linux job is disabled until E01-T14 converts it to the smoke selection. It runs again after that.  
**Deferred:** The full PR-tier gate on Linux. The job stays disabled until E01-T14 converts it to the smoke selection. Trigger: the deferral trigger in the plan.

### E01-T04 — Add macOS and Windows pull-request CI

**Depends on:** E01-T01, E01-T03.  
**Test evidence:** Each of the macOS and Windows (MSVC) jobs configures with GMP, builds its smoke targets, and runs a smoke selection through its own known-failure list.  
**Accept:** Both jobs build with GMP and run their smoke selection on every push within the 30-minute job budget. Windows links GMP through the documented toolchain.  
**Suspended:** The Windows job stays disabled until E01-T12 makes it fit.  
**DEFERRED:** The macOS job, and the full PR-tier gate on macOS and Windows. Unblock: the macOS CI job is picked up and succeeds. Trigger for the full gate: the deferral trigger in the plan.

### E01-T05 — Enable strict project warnings

**Depends on:** E01-T03.  
**Test evidence:** CI builds project sources with GCC, Clang, and MSVC warning flags.  
**Accept:** Project targets report zero warnings. Third-party code keeps its own warning settings.

### E01-T06 — Add sanitizer jobs

**Depends on:** E01-T03.  
**Test evidence:** Linux builds the project library and a small smoke test executable with AddressSanitizer and UndefinedBehaviorSanitizer, and again with ThreadSanitizer. Each build runs a small, named smoke selection. The ThreadSanitizer selection includes at least one test that runs work in parallel.  
**Accept:** Each sanitizer job builds and runs on every push within the 30-minute job budget. Each job reports zero sanitizer findings. A sanitizer finding fails the job. The job report names the selected tests.  
**Deferred:** Sanitizer runs over the full PR-tier selection. Trigger: the deferral trigger in the plan.

### E01-T07 — Add input fuzz targets

**Depends on:** E01-T03.  
**Test evidence:** Fuzz the OBJ reader, the OFF reader, and InputConditioner. Replay every saved crash through CTest on every push.  
**Accept:** Every saved crash becomes a `fuzz-replay` test on the PR tier. Malformed input returns a typed refusal or a documented parser error.  
**Deferred:** Scheduled fuzzing runs for each fuzzer at its approved time limit. Trigger: the deferral trigger in the plan. Until the trigger, each fuzzer runs by a documented local command.

### E01-T08 — Match CTest labels to the test plan

**Depends on:** E01-T03.  
**Test evidence:** CTest list and selection checks for the roles in the test strategy (`tests/TESTING_STRATEGY.md` §11): `intent-smoke`, `contract-required`, `oracle-mutation`, `metamorphic`, `fuzz-replay`, and `quality-benchmark`. Negative controls carry the `oracle-mutation` label.  
**Accept:** Every PR-tier role selects at least one test. If a role is empty, add a test for it. Each test has one tier (E01-T09). Negative controls stay separate from positive corpus gates.  
**Deferred:** The `corpus-nightly` role. Trigger: the deferral trigger in the plan. The product-corpus tests keep this label. They stay out of the PR tier until the trigger.

### E01-T09 — Split tests into PR and heavy tiers

**Needed before the full gate runs.**


**Depends on:** E01-T03, E01-T08.  
**Test evidence:** A selection check lists every gtest of every executable. It checks that each test belongs to exactly one tier. A tier-restricted known-failure check fails on any listed test that no tier runs. The PR-tier test step is timed on each platform.  
**Accept:** Each test belongs to one tier. Requirement checks belong to the PR tier. Measurement-only tests belong to the heavy tier. The heavy tier is deferred. Its intended trigger is a commit message containing `[ci heavy]`. A pushed commit runs each foundation job once. The known-failure ratchet checks each listed test in the tier that runs it. Each listed test belongs to exactly one tier per platform. The full-gate test step takes at most 15 minutes on each platform when the full gate runs. Heavy-tier jobs also fit the 30-minute job budget.  
**Deferred:** The scheduled census workflow (`.github/workflows/linux-full-test-census.yml`). It runs every test once a day and has no known-failure ratchet, so it cannot gate. Trigger: the deferral trigger in the plan.

### E01-T10 — Remove measurement-only and silently passing tests from the PR tier

**Needed before the full gate runs.**


**Depends on:** E01-T09.  
**Test evidence:** For each measurement-only test (name ending in `Receipt`, `Census`, `Published`, `NonGating`, `Observable`, or `Attribution`), name the covering test that asserts the same object. Confirm that each early-return receipt test fails when its fixture is missing.  
**Accept:** A removed test has a named covering test. `SphereChainMeshFinalSurfaceGateWithoutChartAuthorityReceipt` needs either a named covering test or one added assertion in an existing test, before it is deleted. An early-return receipt test either fails when its fixture is missing, or it is deleted after its covering test is named. Other measurement-only tests move to the heavy tier with their printed output. The four red measurement tests stay on the PR tier with their ratchet entries. No test returns before its assertions without failing.
- **Requirement conflict (E02-T28 slice 2a-1):** `SurfaceCellsPhase10.StrictValidatorOverheadStaysBelowFivePercent` is a deliberate known-failure entry on the macOS list, not a pass. It compares one wall-clock sample of `validate_surface_mesh` with a synthetic remesh (about 59 µs, so the limit is about 3 µs). The design requires exact orientation by determinant sign (`docs/DESIGN.md`, "Orientation and order"); measured on macOS, the exact validator takes 19.1 ms without the orient3d static filter and 0.383 ms with it. This test becomes a counted-work invariant or moves to the heavy tier; its known-failure entries (macOS, Linux, Windows) are removed when it does. Decision (exactness relaxation): the gate counts work, not wall-clock time (ARCHITECTURE.md, "Quality and performance": prefer deterministic work counters for gated checks). Before any timing gate is considered, a certified floating filter in front of the exact predicates is the first performance route. The exact predicate stays the decision.

### E01-T11 — Share pipeline fixtures across tests

**Needed before the full gate runs.**


**Depends on:** E01-T03.  
**Test evidence:** Count the pipeline runs for each fixture in one test process, before and after the change. Time the producer test executable on Linux before and after.  
**Accept:** Each fixture runs once in each test process. A test that changes a fixture works on its own copy. Every assertion in a test that uses a shared fixture stays. The producer test step on Linux gets faster by a measured amount.

### E01-T12 — Cut setup and build time on every platform

**Depends on:** E01-T04 (DEFERRED, so this card is BLOCKED).  
**Test evidence:** Step timings from two consecutive runs of each job on each platform.  
**Accept:** Linux, macOS, and Windows jobs reuse a compiler cache for project and dependency builds. The Windows job reuses the GMP install with a cache keyed on the vcpkg baseline. Each job completes within its job budget: Linux 20 minutes, macOS 30 minutes, Windows 30 minutes. The Windows foundation job (the reduced target set in `.github/ci/windows-build-targets.txt`) runs within the 30-minute budget on two consecutive runs, the first of them with a cold cache or with a documented cache-warming step that itself fits the budget. Once it fits, the Windows job is re-enabled.  
**DEFERRED (macOS):** The macOS cache and the macOS two-run budget check. Unblock: the macOS CI job is picked up and succeeds.

### E01-T13 — Rename milestone-named test suites

**Needed before the full gate runs.**


**Priority:** Low. This card does not block a phase exit.  
**Depends on:** E01-T09.  
**Test evidence:** A name map from each old suite name to its new name. The test list before and after the change is equal except for names. The known-failure lists change in the same commit.  
**Accept:** No phase, milestone, or plan identifier names a test suite. The ratchet passes with the new names.

### E01-T14 — Run smoke selections in foundation CI jobs

**Depends on:** E01-T04 (DEFERRED on its macOS job; the Linux line below is unaffected).  
**Test evidence:** The Linux, macOS and Windows jobs build only the smoke targets. Each job runs a small named smoke selection that covers each built test executable with a few fast tests, through the platform's known-failure ratchet. Each job also runs the targeted tests that the pushed commit selects. The selection comes from the commit's changed paths through a maintained map from source areas to test selections. The map covers upstream and downstream impact along the path to a pipeline output. Each job's wall time is measured on two consecutive runs. The Windows GMP install reuses a cache if the job needs one to fit (E01-T12). The smoke selection maps to the `intent-smoke` role that E01-T08 formalizes.  
**Accept:** The Linux job is green within the 30-minute job budget on two consecutive runs. Each report names its smoke selection and each targeted test, with the reason it was selected. A deliberately failing smoke test fails its job (negative proof). A commit that touches a mapped area runs its targeted tests. A commit that touches no mapped area, or a change outside the map, runs the smoke selection only, and its report says so. The Windows job's smoke build (library plus `directional_compiled_api_tests`) is re-enabled by E01-T12.  
**DEFERRED (macOS):** The macOS green runs and the macOS job re-enable. Unblock: the macOS CI job is picked up and succeeds.

### E01-T15 — Run new and directly changed tests ahead of the budget cut

**Depends on:** E01-T14.  
**Test evidence:** A self-contained CI check of the selection rules. It covers four cases. A new test is kept over an older measured test at the budget boundary. The tests of a changed test file are kept. Smoke is always kept. The order is the same for any input order. The check fails on the previous ordering. A replay of the E02-T08 push range, through `plan` and `expand`, shows its added tests kept.  
**Accept:** Tests that the push adds, and tests of each changed test source file, run before the budget cut. If those tests alone exceed the budget, the report says so. A push that adds a test that was residual before now runs that test (negative proof). The smoke selection still runs on every push. The report names why each test was kept.

### E01-T16 — Refresh measured test durations from CI reports

**Depends on:** E01-T15.  
**Test evidence:** A unit test in `.github/scripts/test_ci_selection.py` checks the rule that combines runs. A test measured in two runs takes its larger time. A test that no run executed is not written to the file. The file regenerates from the named green runs, and the result equals the committed file. The replay of the E02-T13 push range, through `plan` and `expand` with and without the budget, is reported before and after the refresh.  
**Accept:** The durations come only from the test reports of completed green runs on this branch. Linux values come from Linux runs. macOS values come from macOS runs. The file header names each source run and its commit. A test that no source run executed keeps the 30-second estimate. The file header says how to regenerate the file.  
**DEFERRED (macOS):** Refreshing the macOS column from macOS CI runs. Unblock: the macOS CI job is picked up and succeeds.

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

**Known breakage:** `tests/MilestoneGP24Tests.cpp` does not compile after E02-T28: it calls the removed bool-parameter signatures of `surface_cell_validation_failure_count` and `hash_surface_cell_validation`, and asserts the withdrawn timing gate. Triage decides whether to delete it or update it.

**Known breakage (T16c2):** `tests/SurfaceCellPipelinePhase20Tests.cpp` `LiveTracingUsesFamilySwapMatchingAcrossSourceEdge` supplies matching 1 where its rays give the exact label 3, and `ConnectedCloseSheetsKeepDistinctLocalSheetLabels` supplies rays normal to its vertical sheets; the strict route now refuses both inputs (matching mismatch; zero projection), so triage must fix their data or record them as refusal contracts. The file has not compiled at HEAD, so neither case has been run.

**Known breakage (E02-T20 S2):** `tests/SurfaceArrangementPhase16Tests.cpp` declares the old arrangement identity helper signature (`diagnostic_source_entity_identity` without the canonical order argument). Triage must add the `SourceCanonicalOrder` argument, or delete the file's duplicate coverage, when it is triaged; the built permutation test is in `tests/SurfaceArrangementRowIdentityTests.cpp`.
