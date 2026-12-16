# 4.3 Scale and resources

Part of [Phase 4 — Robustness and scale](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E09-T05 — Index face intersections

**Depends on:** E03-T05, E09-T01.  
**Test evidence:** Compare indexed results with brute force on small fixtures and corpus cases.  
**Accept:** The spatial index finds the same contacts as brute force. A growing separated-mesh series shows sub-quadratic candidate checks.

### E09-T06 — Index region support queries

**Depends on:** E07 local construction, E09-T01.  
**Test evidence:** Compare indexed point locations and certificates with the reference method on small fixtures.  
**Accept:** The code builds one index per immutable region. Every lookup matches the reference result. Candidate checks grow below the measured O(Q × T) baseline.

### E09-T07 — Measure and bound exact-number width

**Depends on:** E02, E09-T02.  
**Test evidence:** Width report by stage and adversarial rational inputs.  
**Accept:** The report gives maximum operand width per stage. Each exact operation checks its approved width or work limit before it continues. A width stop gives a typed refusal, never a truncated value.

### E09-T08 — Replace timing assertions with operation counts

**Depends on:** E09-T01–T07.  
**Test evidence:** Existing performance assertions and deterministic counter tests.  
**Accept:** No correctness test passes or fails from wall-clock time alone. Each timing assertion that a counter replaces has a deterministic counter or a separate performance benchmark.

### E09-T09 — Close the resource gate on the corpus

**Depends on:** E08-T01–T07, E09-T01–T08.  
**Test evidence:** Full reference-machine corpus run with the approved limits.  
**Accept:** Each completed case meets its time, peak-memory, and work limits. Each refusal names its bound. The report lists timeouts and missing results as failures.
