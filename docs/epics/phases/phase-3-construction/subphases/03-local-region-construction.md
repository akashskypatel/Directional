# 3.3 Local region construction

Part of [Phase 3 — Construction](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E07-T01 — Preflight each disk before count selection (L)

- **Purpose:** A schedule must satisfy fill constraints before any producer consumes it.
- **Depends:** E02-T17, E05-T09, E06-T07, and E04-T02.
- **Output / action:** Derive oriented boundary walks, logical sides, sector counts, and allowed fill families before the shared count schedule. Separate parity, tensor-grid, and producer-specific constraints.
- **Test evidence:** Test an admitted disk, (3,1,1,1), a slit used twice, and a proved parity conflict.
- **Acceptance:** An admitted domain has a complete preflight record before count selection. A proved conflict has a witness. An unsupported fill returns NotApplicable. No failed producer changes a frozen schedule.

### E07-T02 — Build one schedule per physical span (M)

- **Purpose:** All disks must consume the same ordered path for a shared span.
- **Depends:** E07-T01, E07-T20, and E02-T02.
- **Output / action:** Build one canonical orientation, count, and exact path partition per span. Preserve every protected bend, corner, stop, and repeated bank.
- **Test evidence:** Reorder child arcs, use one span on two disks, and tamper with an interval or bend.
- **Acceptance:** Every occurrence reads the same intervals forward or backward. A duplicate, gap, or bend shortcut returns a typed plan failure.

### E07-T03 — Preserve boundary and hard-feature rails (L)

- **Purpose:** The fill must preserve every hard rail as an ordered mesh path.
- **Depends:** E02-T06, E05-T09, E06-T04, and E07-T02.
- **Output / action:** Accept one-sided boundaries and two-sided creases with typed owners. Keep rail bends and pinned vertices as schedule stops.
- **Test evidence:** Use a boundary rail, bent CAD rail, wrong-owner rail, and two-owner rail.
- **Acceptance:** Valid rails appear as ordered mesh edges with full interval coverage. Wrong or ambiguous owners refuse. A one-sided boundary has no fabricated twin.

### E07-T04 — Fill an interior crease with two banks (M)

- **Purpose:** A crease must remain a protected path after sewing.
- **Depends:** E07-T03 and E06-T07.
- **Output / action:** Give each crease bank separate occurrences and orientation. Keep the source crease as mesh edges after assembly.
- **Test evidence:** Use a two-region crease fixture. Tamper with one bank owner or direction.
- **Acceptance:** Both banks map to the same ordered source crease with reciprocal direction. Each interval appears once per bank. A wrong pairing refuses.

### E07-T05 — Consume isolation seams and cuts once (L)

- **Purpose:** A seam or cut can join local charts without merging unrelated sheets.
- **Depends:** E05-T09 and E06-T03, E06-T06, and E06-T07.
- **Output / action:** Give trace seams and artificial cuts distinct relation carriers. Consume each seam certificate once. Keep chart, sheet, region, disk, and quotient identity separate.
- **Test evidence:** Use two isolation sheets, two disks in one region, and close unrelated sheets. Remove or duplicate one seam certificate.
- **Acceptance:** Valid seam banks pair with exact source and orientation evidence. Unrelated sheets stay distinct. Missing or duplicate evidence refuses.

### E07-T06 — Classify the four-sided tuple range (M)

- **Purpose:** A constructor limit must not claim mathematical infeasibility.
- **Depends:** E07-T01, E07-T14, and E04-T06.
- **Output / action:** Extend the independent oracle to all positive side tuples from 1 through 10. Add the existing larger sphere schedules. Classify each tuple as produced, proved infeasible, unsupported, or resource-limited.
- **Test evidence:** Check all 10,000 tuples in the bounded box. Include (3,1,1,1), (2,2,1,1), (4,1,2,1), odd perimeter, and large sphere schedules.
- **Acceptance:** Every tuple has one justified outcome. Infeasibility includes a proof. OutsideConstructionDomain never maps to infeasible. The oracle rejects a wrong classification.

### E07-T07 — Map the scheduled boundary to a rational square (M)

- **Purpose:** Boundary points must keep their order and exact schedule positions.
- **Depends:** E02-T10, E05-T09, E07-T02, E07-T15, and E07-T21.
- **Output / action:** Map each scheduled boundary interval to its exact position on the rational square boundary. Keep corner order and every breakpoint.
- **Test evidence:** Test a regular grid, variable interval lengths, a repeated breakpoint, and a collapsed boundary triangle.
- **Acceptance:** Every mapped interval stays ordered and every corner keeps its role. A repeated or collapsed boundary returns a typed refusal.

### E07-T08 — Build exact source overlays (M)

- **Purpose:** Corner samples cannot prove full surface coverage.
- **Depends:** E02-T10, E06-T01, E06-T08, E07-T07, E07-T16, and E07-T22.
- **Output / action:** Record exact source fragments for each output edge and quad. Keep the source path and cell owner on every fragment.
- **Test evidence:** Test complete coverage, a duplicate fragment with a gap, a bent rail, and a reversed shared path.
- **Acceptance:** Every source fragment belongs to one output quad. Shared paths reverse exactly. A gap, duplicate, or rail shortcut fails the source-coverage check.

### E07-T09 — Check chain lineage before return (S)

- **Purpose:** The region chain must use the shared lineage gate.
- **Depends:** E06-T08, E07-T08, and E07-T17.
- **Output / action:** Call the source-derived lineage validator before the chain returns Produced.
- **Test evidence:** Check one valid chain output. Tamper with one origin, quad cycle, seam identity, and hash.
- **Acceptance:** Valid output passes. Each semantic tamper refuses. A matching hash cannot hide a wrong identity.

### E07-T10 — Dispatch each cut disk once (M)

- **Purpose:** One unsupported disk must not stop other disks from reaching an applicable producer.
- **Depends:** E05-T09, E06-T07, E07-T01 through E07-T09, E07-T14 through E07-T18, and E07-T20 through E07-T24.
- **Output / action:** Iterate cut disks. Use one span-schedule lookup. Advance only after NotApplicable. Stop on Rejected. Aggregate without changing owner records.
- **Test evidence:** Use two disks where one producer declines one disk and produces the other. Add a rejection and a missing schedule.
- **Acceptance:** Each disk has one final outcome. Rejected is terminal. No disk gets a second schedule or hidden whole-mesh retry.

### E07-T14 — Compute one preferred count per span (M)

- **Purpose:** A span count must not depend on child-arc splits.
- **Depends:** E07-T01, E02-T02, and E02-T15.
- **Output / action:** Sum the declared path metric over the full span. Round once with ties to even. Keep fixed counts and protected stops. The side balance of E07-T20 measures its changes from these counts.
- **Test evidence:** Split one straight span into one and several children. Test variable size, an exact half-integer, and a fixed rail count.
- **Acceptance:** Child splits give the same preferred count. A half-integer follows the even rule. A non-positive size returns a typed refusal.

### E07-T15 — Build regular tensor-grid disks (M)

- **Purpose:** Equal opposite side counts have a direct grid fill.
- **Depends:** E07-T06 and E07-T20.
- **Output / action:** Build a rational tensor grid for equal opposite side counts. Emit oriented quads with exact boundary interval use.
- **Test evidence:** Test a 3-by-2 grid, a one-cell grid, unequal opposite counts, and one missing boundary interval.
- **Acceptance:** Each admitted grid has simple quads and exact boundary use. Unequal counts return NotApplicable. A missing interval refuses.

### E07-T16 — Orient interior quads with the field (M)

- **Purpose:** A positive chart does not prove field-aligned quad orientation.
- **Depends:** E05-T11, E07-T15, E07-T21, and E02-T17.
- **Output / action:** Propagate the two axis labels from a seed quad through each face transition. Check cycle and sector constraints before any placement proposal.
- **Test evidence:** Test a regular grid, a valence-three singularity, a declared nonzero action, and an inconsistent orientation cycle.
- **Acceptance:** Every regular quad has alternating assigned axes and directed sides. The valid singularity passes. An inconsistent cycle returns a typed refusal.

### E07-T17 — Assemble one source component (M)

- **Purpose:** Local fills must sew to the intended component.
- **Depends:** E06-T07, E07-T03 through E07-T05, E07-T08, E07-T15, E07-T16, and E07-T21.
- **Output / action:** Assemble physical boundaries, hard rails, cut twins, and isolation seams inside one source component.
- **Test evidence:** Test an open disk, a slit whose banks belong to one region, and two isolation sheets. Tamper with one twin or rail owner.
- **Acceptance:** Physical boundaries remain one-sided. Every intended twin pairs once. A wrong pair or owner returns a typed refusal.

### E07-T18 — Check the complete candidate with the shared verifier (L)

- **Purpose:** A local chain check cannot prove a valid published surface.
- **Depends:** E03-T03 through E03-T06, E04-T07 through E04-T09, E07-T09, E07-T23, and E07-T24.
- **Output / action:** Pass the assembled region product to the shared coverage, lineage, topology, embedding, field, feature, and geometry checks.
- **Test evidence:** Check one valid disk. Then remove a source fragment, duplicate a fragment, invert one quad, create a cross-component intersection, mislabel one field axis, and omit one rail interval.
- **Acceptance:** The valid product passes each hard check. Each mutation fails with the matching verifier code. A local producer certificate cannot override a verifier failure.

### E07-T20 — Solve parity and side equations together (L)

- **Purpose:** A parity-only solution can violate a fill's side equations. The baseline equalizes periodic strips whose rims belong to no other region, then solves each connected group whose four-sided regions still have an unequal opposite pair. Other groups keep their parity counts.
- **Depends:** E07-T01, E07-T14, E02-T02, E02-T13, and E02-T17.
- **Output / action:** Solve parity, opposite-side equalities, fixed counts, bounds, and repeated-span multiplicities together. Use only a declared exact solver reduction. Among count vectors of least total deviation, choose the least sum of squared changes (even spacing), then the lexicographically least counts in ascending arc order. The solve has no per-span cap; its work limits can still stop it, and the baseline then records a work-limit outcome for that group.
- **Test evidence:** Test a feasible tensor disk, several spans on one side, fixed rail counts, and a slit used twice. For (3,1,1,1), check that the perimeter is even but opposing-side counts differ.
- **Acceptance:** A produced count vector satisfies every equation. A proved conflict has a witness. An unsupported reduction returns NotApplicable and does not freeze counts.

### E07-T21 — Build declared irregular fills (M)

- **Purpose:** Some valid side tuples need a non-grid connectivity pattern.
- **Depends:** E07-T06 and E07-T20.
- **Output / action:** Implement only the approved transition and unstructured even-boundary patterns. Keep each pattern's side tuple and corner-sector domain explicit.
- **Test evidence:** Test one approved irregular tuple, an unconstrained six-edge disk, and a tuple outside every implemented pattern.
- **Acceptance:** In-domain tuples produce oriented quad cycles. The six-edge connectivity control produces two quads when no tensor-grid constraint applies. An unsupported tuple returns NotApplicable, not infeasible.

### E07-T22 — Place and certify chart interiors (M)

- **Purpose:** A boundary map does not prove an interior chart is valid.
- **Depends:** E02-T10, E02-T17, E07-T07, E07-T15, and E07-T16.
- **Output / action:** Use direct rational placements or bounded rational sweeps. Do not solve the dense rounded-weight system. Check every oriented source triangle by an exact determinant.
- **Test evidence:** Test a regular grid, an irregular convex disk, a folded iterate, and a local work limit.
- **Acceptance:** Every accepted triangle has positive orientation and the boundary map has degree one. A fold or limit returns a typed refusal with no partial chart.

### E07-T23 — Build and check the export realization (M)

- **Purpose:** The emitted straight quad can differ from its exact source realization.
- **Depends:** E02-T10, E06-T01, E07-T08, and E07-T22.
- **Output / action:** Select one diagonal per quad before checking the exported triangles. Record the view conversion separately from exact source points.
- **Test evidence:** Test a planar quad, a nonplanar quad, both diagonal choices, and a binary export that collapses two distinct exact points.
- **Acceptance:** The selected export passes its declared geometry checks. The exporter labels a lossy export approximate or refuses it. It cannot reuse the exact product's report.

### E07-T24 — Aggregate multiple components without merging (M)

- **Purpose:** Separate source components must stay separate after assembly.
- **Depends:** E06-T06, E06-T07, E07-T17, and E07-T23.
- **Output / action:** Aggregate component products by typed identity. Run the shared intersection check across all components.
- **Test evidence:** Test two distant components, two close sheets, coincident unrelated points, and two components with a crossing export.
- **Acceptance:** Component and point identities stay distinct. A forbidden intersection refuses with both component keys. A disjoint valid pair preserves both components.
