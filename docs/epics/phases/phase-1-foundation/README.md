# Phase 1 — Foundation

[Back to the plan](../../README.md)

**Epics and tasks:** E01, E02. Start E13-T01 and E13-T02 after E01-T03.

## Entry checks

Use the revised documents and the evidence report at the named commit.

## Test set

CMake with GMP present, absent, and disabled. Linux, macOS, and Windows build jobs. Small exact-arithmetic, field, permutation, branch-relabel, and thread-count fixtures.

## Exit checks

CI checks the required build and test roles. Exactness tests pass on their declared fixtures. Current remesh failures remain recorded. No census case must pass in this phase.

## Subphases

- [1.1 Build and CI](subphases/01-build-ci.md)
- [1.2 Exact numerics](subphases/02-exact-numerics.md)
