# Phase 1 — Foundation

[Back to the plan](../../README.md)

**Epics and tasks:** E01, E02. Start E13-T01 and E13-T02 after E01-T03.

## Entry checks

Use the revised documents and the evidence report at the named commit.

## Test set

CMake with GMP present, absent, and disabled. Linux, macOS, and Windows build jobs. The PR tier runs on every commit. Heavy tests and sanitizer runs start from commit message tokens. Small exact-arithmetic, field, permutation, branch-relabel, and thread-count fixtures are PR-tier tests. A new test stays on the PR tier unless it is measurement-only. Each PR-tier test step stays within its time budget.

## Exit checks

CI checks the required build and test roles. Exactness tests pass on their declared fixtures. Current remesh failures remain recorded. No product-corpus case must pass in this phase. Deferred checks do not block this phase.

## Subphases

- [1.1 Build and CI](subphases/01-build-ci.md)
- [1.2 Exact numerics](subphases/02-exact-numerics.md)
