# Phase 1 — Foundation

[Back to the plan](../../README.md)

**Epics and tasks:** E01, E02. Start E13-T01 and E13-T02 after E01-T03.

## Entry checks

Use the revised documents and the evidence report at the named commit.

## Test set

CMake with GMP present, absent, and disabled. Linux, macOS, and Windows build jobs. Foundation smoke jobs run on every push: build, smoke selection, and sanitizer smoke on each platform, each within the 30-minute job budget. The full gate, the heavy tier, and full-suite sanitizer runs are deferred. Small exact-arithmetic, field, branch-relabel, thread-count, and repeat-run fixtures are PR-tier tests. Row-permutation and cross-platform identity fixtures are deferred to Phase 7. A new test stays on the PR tier unless it is measurement-only. Each PR-tier test step stays within its time budget.

## Order of work

E01-T14, E01-T15, E01-T16, then E01-T06, E01-T07, E01-T08, E13-T01, E13-T02, then E02. The full-gate cards (E01-T09, E01-T10, E01-T11, E01-T13) come before the deferral trigger.

## Exit checks

CI checks the required build and test roles. Exactness tests pass on their declared fixtures. Current remesh failures remain recorded. No product-corpus case must pass in this phase. Deferred checks do not block this phase.

## Subphases

- [1.1 Build and CI](subphases/01-build-ci.md)
- [1.2 Exact numerics](subphases/02-exact-numerics.md)
