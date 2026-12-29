# Phase 7 — Exactness refinement (deferred)

[Back to the plan](../../README.md)

**Epics and tasks:** E14. Every card is DEFERRED. Phase 7 does not gate Phases 1 to 6 or the release.

## Entry checks

Phase 6 passes. Each card names its trigger. A card starts only when its trigger holds, or when the owners decide to start it early.

## Test set

Permutation oracles on full routes. Cross-platform comparison of semantic digests and product bytes. Measured-budget runs for any bounded carrier that a trigger activates.

## Exit checks

Each card records its result or its trigger status. No release gate depends on this phase. The cards keep the checks that Phases 1 to 6 demoted to diagnostics, so the later refinement is not lost.

## Subphases

- [7.1 Exactness refinement](subphases/01-exactness-refinement.md)
