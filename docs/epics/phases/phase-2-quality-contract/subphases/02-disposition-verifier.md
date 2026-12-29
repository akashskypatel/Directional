# 2.2 Disposition and hard checks

Part of [Phase 2 — Quality and contract](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E04-T01 — Add verifier-owned disposition types

**Depends on:** E03-T01.  
**Test evidence:** Unit tests for each disposition and its allowed fields.  
**Accept:** RemeshResult exposes D0, D1, D2, D3, and D4. Only verifier code can set a tier. A tier can only move to a worse tier during one run.

### E04-T02 — Enforce strict and extended result rules

**Depends on:** E04-T01, E03-T09.  
**Test evidence:** Tests for producer outcomes and caller policy.  
**Accept:** Each producer returns NotApplicable, Produced, or Rejected. Only NotApplicable advances strict dispatch. Strict mode accepts D0 only. Extended mode requires explicit permission for D1–D3. D4 has no mesh.

### E04-T03 — Stop unauthorized fallback publication

**Depends on:** E04-T01–T02.  
**Test evidence:** Tests for ReturnInputMesh, legacy dispatch, source-grid recovery, and strict and extended D3 callers.  
**Accept:** No triangle, legacy, source-grid, or unverified mesh appears as a SurfaceCells result. A strict refusal keeps the D3 diagnosis and cause but returns no mesh. An extended caller can receive D3 geometry only when it permits D3 and the retained subset passes independent checks.

### E04-T04 — Disclose optimizer rollback

**Depends on:** E04-T01, E03-T09.  
**Test evidence:** Force an optimized candidate to fail and inspect the completed checkpoint result.  
**Accept:** The result names the rollback, failed checks, and checks for the published candidate. The verifier assigns the tier from the published candidate only.

### E04-T05 — Report every failed measure

**Depends on:** E03-T01.  
**Test evidence:** A fixture that fails two or more checks.  
**Accept:** Each failed measure has a typed code, observed value, threshold, and affected entity. The report lists all failures.

### E04-T06 — Add typed refusal details and locations

**Depends on:** E04-T01.  
**Test evidence:** Trigger each refusal at input, rails, tracing, completion, and verification.  
**Accept:** Each refusal names stage, code, detail, affected keys, expected and observed facts, and a bound when relevant. No location uses a sentinel where an entity exists. Rail refusals name the rails stage.

### E04-T07 — Check source coverage and lineage

**Depends on:** E03-T04, E04-T01.  
**Test evidence:** Valid overlays and products with a missing source fragment, duplicate owner, bad rail interval, or changed lineage.  
**Accept:** The independent verifier rebuilds coverage and source ownership from input. Each tamper fails with the matching code. Producer certificates do not decide the result.

### E04-T08 — Check topology and embedding

**Depends on:** E03-T05, E04-T01.  
**Test evidence:** Valid patches and products with a bad fan, T-junction, duplicate face, inverted quad, or forbidden intersection.  
**Accept:** The verifier checks cycles, reciprocal sides, vertex links, boundary loops, topology, and contacts. Each changed property fails with its named code.

### E04-T09 — Check field labels and hard constraints

**Depends on:** E03-T03, E04-T01.  
**Test evidence:** Regular field paths, singularity paths, hard rails, allowed nonzero monodromy, and a mismatched monodromy.  
**Accept:** The verifier checks assigned axes, path direction, transported labels, rail coverage, and declared cycle actions. A matching nonzero action passes. A mismatch fails. A quality waiver cannot hide a hard failure.
