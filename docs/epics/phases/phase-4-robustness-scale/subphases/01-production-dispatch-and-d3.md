# 4.1 Production dispatch and D3

Part of [Phase 4 — Robustness and scale](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E03-T12 — Publish the integrated nightly report

**Depends on:** E04-T10, E07-T11, E09-T03, E09-T04.  
**Test evidence:** Two same-platform runs and one nightly run of every scheduled corpus case.  
**Accept:** The report records D0–D4, refusal, stage, raw measures, limits, resources, and missing cases. It replaces the stale summary. A refusal, timeout, or absent case remains visible and cannot count as a pass.  
**Deferred:** The nightly run of every scheduled corpus case and the report built from it. Trigger: the deferral trigger in the plan. Until the trigger, the report comes from a documented local run.

### E04-T10 — Guard product publication

**Depends on:** E03-T08–T09, E04-T02–T09, E04-T11–T12.  
**Test evidence:** Tests for each tier, verifier refusal, partial permission, missing receipt, and uncalibrated limits.  
**Accept:** A publisher requires a verifier result bound to the exact candidate and policy. D4 publishes no mesh. An uncalibrated required limit blocks D0. Strict mode publishes D0 only. D1–D3 need explicit extended permission and their required evidence.

### E04-T11 — Record an explicit D3 omission

**Depends on:** E04-T02, E04-T06.  
**Test evidence:** A multi-region input with one named infeasible region and one retained region.  
**Accept:** The request names each omitted region. The record lists every owner and relation in each omitted region. Each exposed side becomes a new subset boundary with its own owner. The retained region stays nonempty. No omitted region disappears without a record.

### E04-T12 — Reverify the retained D3 domain

**Depends on:** E04-T07–T09, E04-T11, E09-T03–T04.  
**Test evidence:** Valid retained subset, missing boundary record, bad retained rail, and a hard defect inside the retained region.  
**Accept:** The verifier rebuilds links, coverage, topology, embedding, field, rails, and lineage for the induced retained domain. It accepts D3 only when every retained hard check passes. A hard failure cannot become D3 by omission. A global budget stop is D4.

### E07-T11 — Add the opt-in production route (M)

- **Purpose:** Integrators need a controlled route to test the completed chain.
- **Depends:** E03-T08, E04-T01, E04-T07 through E04-T10, E06-T08/T09, E07-T09/T10/T18, and E09-T03/T04.
- **Output / action:** Add an opt-in selector to SurfaceCells. Keep it off by default. Pass its exact product to the shared verifier.
- **Test evidence:** Use the public entry point with the option off and on. Set fallback to Fail and source-grid recovery off. Check Plane, MultiFaceSeam, CloseSheets, Cylinder, BunnyRandom, and Vase against the main plan's manifest.
- **Acceptance:** Option-off output stays unchanged. Each expected D0 case passes its producer and verifier gates. Strict failure returns no mesh. No legacy, input, or source-grid substitute runs.

### E07-T12 — Approve a bounded D2 design before implementation (M)

- **Purpose:** The degraded producer has no approved algorithm.
- **Depends:** E03-T01/T09, E04-T01/T02/T07/T08/T09/T10, E07-T02/T03/T18, and E09-T03/T04.
- **Output / action:** Define its input domain, unchanged schedule, construction, work cap, refusal, and certificate.
- **Test evidence:** Review an eligible disk, unsupported disk, hard-rail conflict, and work-limit stop.
- **Acceptance:** The design preserves structural and hard gates. It calls the substitute once and never recursively. The independent owner approves it before implementation.

### E07-T13 — Implement and check the D2 producer (L)

- **Purpose:** An eligible local constructor failure may produce a truthful extended mesh.
- **Depends:** E07-T12/T08/T09/T18/T23/T24, E04-T07/T08/T09/T10, and E09-T03/T04.
- **Output / action:** Implement only the approved constructor. Keep source and schedule immutable. Attach one degradation certificate to each substituted region.
- **Test evidence:** Test an eligible decline, hard conflict, recursive retry attempt, and work-limit stop.
- **Acceptance:** The eligible case returns a complete structural D2 product. The hard conflict returns no substitute. The producer runs once. The verifier never assigns D0 to substituted output.
