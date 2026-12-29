# 7.1 Exactness refinement

Part of [Phase 7 — Exactness refinement](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes. The rules for each class are in [DESIGN.md](../../../../DESIGN.md), Exactness policy.

## Task cards

### E14-T01 — Make semantic selections and source order row-free (M)

- **Status:** DEFERRED.
- **Purpose:** Output must not depend on the row order of the input.
- **Depends:** E02-T18 (vertex-row acceptance), E02-T19, and the rest of E02-T20.
- **Output / action:** Order source vertices and faces by canonical ranks in each selection, cyclic start, queue, node, trace-id, singularity, and FlowRepStrands key that still reads a row. Record each replaced site.
- **Test evidence:** Fixed-seed row permutations of the plane, cylinder, and arrangement fixtures. Compare the canonical product, digests, and verdict.
- **Acceptance:** Permuted inputs give the same canonical product. An exact tie that cannot be ordered still refuses.
- **Trigger:** Phase 6 passes, or the owners start the card earlier.

### E14-T02 — Canonicalize output numbering or carry an identity map (M)

- **Status:** DEFERRED.
- **Purpose:** Output numbers should not depend on emission order.
- **Depends:** E02-T21 (moved here), E14-T01.
- **Output / action:** Choose one canonical numbering, or carry an explicit identity map between representations. Record the decision in ARCHITECTURE.md.
- **Test evidence:** Compare outputs under fixed-seed permutations up to isomorphism. Check the map on each fixture.
- **Acceptance:** Numbering does not change the semantic result. Arrangement, simplification, completion, and optimization digests become comparable across platforms.
- **Trigger:** The same as E14-T01.

### E14-T03 — Run full-route permutation oracles (M)

- **Status:** DEFERRED.
- **Purpose:** Show on full routes that semantic output does not depend on input row order.
- **Depends:** E14-T01 and E14-T02.
- **Output / action:** Rebuild each arrangement, quotient, and assembled product after fixed-seed face and vertex permutations. Compare typed products and output correspondence. Include the source-face permutation runs listed on E05-T01 and the rail rebuild listed on E06-T04.
- **Test evidence:** Seeded permutations of the six strict cases and the representative matrix.
- **Acceptance:** Semantic identities, relations, and the verdict stay equal after permutation. Row dependence fails the oracle.
- **Trigger:** Phase 6 passes. This card must pass before any claim of row-invariant output.

### E14-T04 — Compare products and digests bit for bit across platforms (S)

- **Status:** DEFERRED.
- **Purpose:** Locate the first platform split at the stage level, and compare products exactly.
- **Depends:** E01-T12 (Windows job), E02-T03, and E02-T04.
- **Output / action:** Compare semantic stage digests on Linux, macOS, and Windows. Compare product bytes after canonical serialization. Report the first differing stage and case.
- **Test evidence:** The six strict cases and the small exact fixtures on all three platforms.
- **Acceptance:** Digests and product bytes match. A difference names the first stage. The publish or refuse verdict must agree on every platform. Phase 4 already requires that agreement, so this card does not relax it.
- **Trigger:** The Windows job is re-enabled (E01-T12), and Phase 6 passes.

### E14-T05 — Replace a tolerance site on a named defect (M)

- **Status:** DEFERRED. Bounded sites stay bounded until a witness names a defect (exactness policy, E02-T25 to E02-T31).
- **Purpose:** Replace one bounded comparison with an exact rule, only where a witness shows that its wrong outcome changes a valid output. This covers the arrangement key and the predicate tolerances of E02-T18 and E02-T27, and the event and rail tests of E02-T25 and E02-T26.
- **Depends:** E02-T28 (the exact accept path that checks the result).
- **Output / action:** Replace the named site with an exact comparison, or with a bounded enclosure that refines only when two values overlap. Charge refinement to the request budget. Refuse a value that stays undecided at the local limit. Never snap an event to a grid.
- **Test evidence:** The witness that names the defect, which must fail before the change and pass after it. The sphere witness of E02-T10 is one example, and it is run only on a site that it names.
- **Acceptance:** The witness passes. The final verifier gives the same verdict on the strict cases. No other site changes.
- **Trigger:** A witness test shows an invalid or merged output at a named site. Without a witness this card does not start. A bounded trace exit grid (E02-T10) starts only when a measured exit cost on a named strict case exceeds its declared budget, and only with a collision rule that does not depend on publication order.

### E14-T06 — Replace the bounded orientation of a lineage-less quad (M)

- **Status:** DEFERRED. The bounded floating orientation check (E02-T30) stays until the trigger holds.
- **Purpose:** Decide the orientation of a quad with a lineage-less corner exactly, only if a named fold defect passes the bounded margin.
- **Depends:** E02-T30 and E06-T08.
- **Output / action:** Decide the orientation of the quad exactly. Compare it with the exact source normals of its known corners. Use exact comparison on binary64 corners, with certified signs for square roots.
- **Test evidence:** The turned-square witnesses of `PureQuadCompletionPhase18Tests.cpp` with a lineage-less corner. The witness that names the fold defect must fail before the change and pass after it.
- **Acceptance:** Each lineage-less corner is decided exactly, or refused with a typed reason. The witnesses of E02-T30 keep their expectations.
- **Trigger:** A named fold defect that the bounded margin accepts in a strict case, or a measured case where the margin rejects valid output.

### E14-T07 — Compute quality measures in exact arithmetic where a verdict is close (M)

- **Status:** DEFERRED.
- **Purpose:** Make a soft quality verdict exact when the measure sits close to its threshold.
- **Depends:** E03-T01 and E03-T08.
- **Output / action:** Compute the angles, ratios, scaled Jacobian, and alignment error in exact arithmetic where a threshold comparison is ambiguous in binary64. Keep the binary64 value as a display view.
- **Test evidence:** Hand-computed measures at a threshold, and one binary64 step away from it.
- **Acceptance:** Each threshold comparison gives the exact answer. The disposition report names each soft miss.
- **Trigger:** A threshold verdict changes between binary64 and exact arithmetic on a strict case.
