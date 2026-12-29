# 3.1 Routes and traces

Part of [Phase 3 — Construction](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E05-T01 — Check both sides of every periodic route (M)

- **Purpose:** A periodic product needs one complete route on each paired side.
- **Depends:** E02-T02, E02-T10, E02-T16, and E02-T17.
- **Output / action:** Build a route-selection manifest from the periodic producer. Check both directions and every selection.
- **Test evidence:** Use the cylinder fixture and every manifest row. Source-face permutation runs are a diagnostic until E14-T03.
- **Acceptance:** Every periodic edge has one relation owner and a non-empty reciprocal route. The product has two rim loops and cylinder topology. A missing route or duplicate owner refuses.

### E05-T02 — Give bad periodic routes distinct refusals (S)

- **Purpose:** A wrong cut occurrence and an invalid fan are different faults.
- **Depends:** E05-T01.
- **Output / action:** Add typed checks for cut occurrence, fan completeness, route reciprocity, and route owner.
- **Test evidence:** Tamper one cut occurrence, one fan, and one route owner.
- **Acceptance:** Each fault returns its own code and source location. A valid route remains unchanged.

### E05-T03 — Reverse path intervals correctly (S)

- **Purpose:** A reversed path must preserve adjacent interval transport.
- **Depends:** E02-T02 and E02-T10.
- **Output / action:** Reverse segment order. Move each entry route to the adjacent reversed interval. Invert direction and endpoint data.
- **Test evidence:** Reverse a three-interval path twice. Compare each reversed interval with its original neighbor.
- **Acceptance:** Double reversal reproduces points, edge parameters, branches, and routes. Same-segment route assignment fails.

### E05-T04 — Set entry data after path clipping (S)

- **Purpose:** A clipped route needs valid data at each new endpoint.
- **Depends:** E05-T03.
- **Output / action:** Rebuild entry and exit data when a clip creates a start or end point.
- **Test evidence:** Clip at the start, end, and both ends. Include an edge hit and a vertex hit.
- **Acceptance:** Each new endpoint has the exact support and route from its adjacent interval. A skipped or duplicate transition refuses.

### E05-T05 — Prove side-transition completeness (M)

- **Purpose:** An empty route must not pass when the plan expects a transition.
- **Depends:** E02-T10, E02-T17, and E05-T01.
- **Output / action:** Compare expected transitions from each scheduled span with observed ordered transitions. Check counts per span and across the product.
- **Test evidence:** Test an empty route with one expected event, ordered events, a missing middle event, and a duplicate event.
- **Acceptance:** The complete sequence passes. Missing, duplicated, or reordered events return a typed refusal with the span and event index.

### E05-T06 — Check declared nonzero monodromy (M)

- **Purpose:** A valid field can have nonzero rotation around a handle or singularity.
- **Depends:** E02-T02, E02-T13, and E05-T01.
- **Output / action:** Compare branch labels in the declared gauge. Compare route composition with declared monodromy. Keep existing valid mismatch rejection tests.
- **Test evidence:** Keep the current quarter-turn and half-turn mismatch negatives. Add a matching nonzero route, the inverse route, a wrong action, and an omitted branch rotation.
- **Acceptance:** Declared matching monodromy passes. Each mismatch still refuses with the relation and route step.

### E05-T07 — Assign one owner to each co-traced pair (S)

- **Purpose:** A co-traced reverse pair must not create two port owners.
- **Depends:** E02-T02 and E05-T05.
- **Output / action:** Select one port owner from canonical source keys. Include a separatrix on a radial edge.
- **Test evidence:** Reorder input rows and reverse the pair order. Compare the owner and port set.
- **Acceptance:** Both row orders select the same owner. A pair with no unique owner returns a typed ambiguity.

### E05-T08 — Order and split crossing events (M)

- **Purpose:** Trace contacts must split every incident path at the same exact point.
- **Depends:** E02-T09, E02-T17, and E05-T05.
- **Output / action:** Order multiple events exactly. Split transverse crossings and T contacts on every incident path.
- **Test evidence:** Test a vertex hit, two events less than 2^-52 apart, an exact tie, a reversed shared edge, and a T contact.
- **Acceptance:** Each event appears once on every incident path with exact parameters. Conflicting branches or unresolved order return typed refusals. No proximity merge changes an event.

### E05-T09 — Certify each cut disk (M)

- **Purpose:** Each local fill needs a checked disk with one boundary.
- **Depends:** E05-T11, E05-T12, and E05-T14.
- **Output / action:** Check connectivity, oriented manifold links, one simple boundary cycle, and Euler value one on each cut complex.
- **Test evidence:** Use a disk, annulus, cylinder, and torus after cut construction. Tamper with one twin, face link, and boundary cycle.
- **Acceptance:** Each valid cut disk passes the four checks. Each tamper returns a typed refusal. A physical boundary has no invented twin.

### E05-T10 — Close the control-case trace gate (M)

- **Purpose:** Control cases must reach a valid trace product before local fill work can claim progress.
- **Depends:** E02-T14, E05-T01 through E05-T09, and E05-T11 through E05-T13.
- **Output / action:** Fix each trace cause after a test shows it. Keep every case in the direct matrix.
- **Test evidence:** Run Plane, MultiFaceSeam, CloseSheets, and Cylinder through the declared SurfaceCells trace stage. Keep case-specific witnesses.
- **Acceptance:** Each expected case reaches the next stage with complete routes and events. A refusal names its case and invariant. This gate does not claim final D0 output.

### E05-T11 — Check field index and port sectors (M)

- **Purpose:** A field index alone does not prove that a trace fan has the required ports.
- **Depends:** E02-T10, E02-T16, and E02-T17.
- **Output / action:** Check lifted branch winding, declared monodromy, singularity valence, and boundary-sector turns before a producer runs.
- **Test evidence:** Join the three edge midpoints of one triangle to its centroid. Check three oriented quads, one interior valence-three point, and boundary index contribution three. Add a wrong port count and branch shift.
- **Acceptance:** The construction has the expected index and ports. Each wrong count or branch shift returns a typed refusal with the vertex and expected values.

### E05-T12 — Stop traces without inventing a cycle (S)

- **Purpose:** A stopped trace does not prove that the field has no valid layout.
- **Depends:** E02-T17.
- **Output / action:** Close an orbit only when the complete exact state repeats. Report a bounded stop as an incomplete layout.
- **Test evidence:** Test one exact repeated state and one non-repeating spiral that reaches its work limit.
- **Acceptance:** The repeated state closes at its canonical anchor. The spiral returns a typed budget stop with no fabricated endpoint or infeasibility claim.

### E05-T13 — Resolve overlaps and radial slides (M)

- **Purpose:** A collinear overlap or radial slide must not create duplicate ownership.
- **Depends:** E02-T17, E05-T07, and E05-T08.
- **Output / action:** Represent an overlap as shared exact subintervals with explicit owners. Resolve a radial slide from its exact direction and incident wedges.
- **Test evidence:** Test one compatible overlap, two conflicting owners, one radial slide, and a slide with an incompatible branch.
- **Acceptance:** Compatible uses share one interval. A conflict returns a typed refusal with the source edge and owners. No path crosses a hard rail.

### E05-T14 — Build paired cut carriers (M)

- **Purpose:** A cut must open a region without changing its physical boundary or feature authority.
- **Depends:** E02-T10, E02-T17, E05-T08, and E05-T13.
- **Output / action:** Store both ordered banks of each artificial cut and the exact restoration map. Keep cut carriers distinct from hard rails. A paired cut is a PeriodicCut bank whose owner is a periodic relation with the reversed twin as its cut route; carrier identity, not relation kind, keeps it distinct.
- **Test evidence:** Cut an annulus, open one handle, and use one nonseparating path in a single region. Tamper with a reverse bank and a source interval.
- **Acceptance:** Each paired cut restores the source exactly. A one-sided physical boundary stays unpaired. Missing or nonreciprocal cut evidence refuses.
