# 3.4 Calibration and budget prerequisites

Part of [Phase 3 — Construction](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E03-T08 — Approve quality thresholds

**Depends on:** E03-T07, E04-T07–T09, and E07-T08, E07-T09, and E07-T18 candidate reports.  
**Test evidence:** Review valid candidate measures against published references and downstream needs.  
**Accept:** Each approved threshold has a value, reason, source, and named approver. Approve a limit only when valid candidate data or an external basis supports it. Mark every unsupported limit uncalibrated. Refusals and invalid candidates cannot calibrate a limit. A threshold change requires a new report. Record the optimizer time-gate decision.

### E03-T10 — Report measures without assuming acceptance

**Depends on:** E03-T01–T09.  
**Test evidence:** Benchmark output for a refusal, an incomplete candidate, and a verified fixture.  
**Accept:** The report gives P5, P50, P95, P99, and max where the measure supports them. It marks unavailable measures. Before E04 assigns tiers, the benchmark reports producer and verifier states without a success flag.

### E03-T11 — Add quality regression tests

**Depends on:** E03-T03, E03-T08, E03-T10.  
**Test evidence:** Small valid and invalid fixtures for each producer that reaches the quality stage.  
**Accept:** Tests compare every reported quality measure with the independent oracle. Each test names its metric and approved limit. CTest selects these tests with quality-benchmark.

### E09-T01 — Approve scale targets

**Depends on:** E03-T07.  
**Test evidence:** Measurements on the named reference machine at 10,000, 100,000, and 1,000,000 faces.  
**Accept:** The product owner approves runtime and peak-memory limits for each size. The record names hardware, OS, compiler, and test flags.

### E09-T02 — Profile each available corpus case

**Depends on:** E03-T07.  
**Test evidence:** Profile report for every licensed corpus mesh, including runs that refuse.  
**Accept:** The report names runtime, peak live memory, failure stage, available output, and the five most expensive stages. It records operation counts separately from wall time.

### E09-T03 — Add one request-wide work ledger

**Depends on:** E09-T01, E01-T03.  
**Test evidence:** Unit tests that charge, reserve, release, and exhaust one request ledger.  
**Accept:** The ledger counts producer attempts, worker tasks, verification, and output. It enforces shared work and memory limits. It returns a typed budget refusal before the next operation. It does not assign D3 for global budget exhaustion.

### E09-T04 — Check stage demand before allocation

**Depends on:** E09-T03.  
**Test evidence:** Boundary tests for schedule counts, side counts, exact arithmetic, seam storage, and quad assembly.  
**Accept:** Each stage checks demand and integer overflow before allocation. The 65,536-side case refuses before quad storage. E07 dispatch can charge the same ledger before it starts a producer.
