# 4.2 General input

Part of [Phase 4 — Robustness and scale](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E08-T01 — Check input before field setup

**Depends on:** E04-T06, E05, E06.  
**Test evidence:** Fixtures for duplicate simplices, repeated corners, zero-area faces, unused vertices, bad edge multiplicity, invalid links, non-orientability, and nonincident intersections.  
**Accept:** Each invalid fixture returns a typed result with a witness and no mesh. No test fixes input silently.

### E08-T02 — Preserve open boundaries and hard rails

**Depends on:** E05, E06, E07.  
**Test evidence:** Open disks and meshes with source boundary and interior hard rails.  
**Accept:** Every required source path appears in the output with exact interval coverage. Conflicting hard constraints return a refusal with the conflicting keys.

### E08-T03 — Complete multiple sheets and close sheets

**Depends on:** E06, E07.  
**Test evidence:** CloseSheets and a multi-component mesh with independent IDs.  
**Accept:** The test preserves each sheet and component. No source points or faces cross between sheets. The expected tier matches the approved matrix.

### E08-T04 — Handle torus cuts and slit generators

**Depends on:** E05–E07.  
**Test evidence:** Torus and all 216 single-edge barrier variants from the source backlog. Include periodic route selection and receiver-side checks.  
**Accept:** Matching declared cycle actions pass, including allowed nonzero monodromy. Mismatched actions refuse. Each barrier case completes with genus 1 or returns a design-permitted refusal. Matched banks use typed identities.

### E08-T05 — Align open-surface fields and finish Vase

**Depends on:** E03-T08, E05, E07.  
**Test evidence:** Vase field labels, rim paths, topology, Jacobian, and quad-shape checks.  
**Accept:** Rim error stays within the approved limit. Vase returns D0 in the strict corpus run. No bad fan, inverted quad, or non-convex quad passes a hard gate.

### E08-T06 — Resolve singularity ports and BunnyRandom

**Depends on:** E05, E06, E07.  
**Test evidence:** A fixture for source vertex 49 and the full BunnyRandom corpus case.  
**Accept:** The port rule assigns the required classes. BunnyRandom returns D0 in the strict corpus run within the E09 limit. A refusal or timeout fails the test.

### E08-T07 — Complete genus regions

**Depends on:** E05–E07.  
**Test evidence:** A genus-2 fixture with a region crossing each required generator.  
**Accept:** The run cuts each supported region to disks or returns a typed refusal for the named unsupported condition. One region cannot hide failure in another.

### E08-T09 — Keep negative controls outside the strict corpus

**Depends on:** E04-T06, E04-T12, E08-T01.  
**Test evidence:** Defective input, mismatched monodromy, unsupported fill, conflicting hard rails, and an invalid retained D3 region.  
**Accept:** Each case returns its expected typed refusal and no mesh. These cases do not appear in the six-case D0 acceptance set. A negative control cannot satisfy a positive corpus result.
