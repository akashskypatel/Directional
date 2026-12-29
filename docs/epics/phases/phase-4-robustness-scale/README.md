# Phase 4 — Robustness and scale

[Back to the plan](../../README.md)

**Epics and tasks:** E08, E09, finish E03-T08–T12, E04-T11/T12, then E04-T10. Finish E07 production activation.

## Entry checks

Phase 3 passes. Owners approve tiers and resource limits. Every quality gate for D0 has valid data or an approved external basis.

## Test set

Six strict cases on Linux, macOS, and Windows: Plane, MultiFaceSeam, CloseSheets, Cylinder, BunnyRandom, and Vase. Torus, sphere chain, genus-2, noisy scans, and large meshes. Keep defective inputs and mismatches in a separate negative-control suite.

## Exit checks

Each strict case returns D0 in three clean runs on every supported platform. A refusal, D1–D4 result, timeout, fallback, skip, or missing run fails. Other cases reach their approved tier. E07 dispatch and D2 use checked shared budgets.

## Execution order

1. Phase 3 must complete the E09-T03/T04 budget interface.
2. Start this phase with E07 production dispatch and D3 checks.
3. Run E08-T01 through E08-T07 and E08-T09 after production dispatch.
4. Run E09-T05 through E09-T09 after the E08 general-input cases.
5. Run E08-T08, the six-case D0 gate, only after E09-T09 passes.

## Subphases

- [4.1 Production dispatch and D3](subphases/01-production-dispatch-and-d3.md)
- [4.2 General input](subphases/02-general-input.md)
- [4.3 Scale and resources](subphases/03-scale-and-resources.md)
- [4.4 Strict D0 corpus gate](subphases/04-strict-d0-corpus.md)
