# M6-CP3-DEFN-P13-FOUR-SIDED-DISC-EMBEDDING-SHAPE-CENSUS — definition (2026-12-03 UTC)

## Situation

Two receipt-only rows are defined, and CB-259 (test only) is frozen with the TB-EXEC-218 contract. The rows measure the unit-square embedding of the sphere chain's eight discs, and the TB217 worst quads in square space and on the lifted mesh. The turn was runtime-free: nothing was built, linked or run, and `-fsyntax-only` is not compile evidence. The diff is stored, never applied.

Authority:
- the [TB-REV-217 adversarial review](Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md), whose TR1–TR7 and NEXT_TURN are binding;
- the [TB-REV-217 independent review](Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md);
- [TB-EXEC-217](Architecture_M6_CP3_TB217_Sphere_Chain_Quality_Attribution_Execution_Report_20261203.md), result `15758614626`: the comparator. Its row 1121 `region=all` lines and worst lists are the derivation targets;
- TB-REV-195/196/197 (DD5, UC4) and DESIGN §4.9.

F is `src/geometry/FourSidedDiscQuadrangulation.cpp`, H is `include/directional/geometry/FourSidedDiscQuadrangulation.h`, C is `src/geometry/RegionQuadMeshChain.cpp`, and T is `tests/SurfaceCellTracingDisplayTests.cpp` (post-image line numbers).

## Design

### D1 Rows: one measurement each

| Row | Test | The one measurement |
|---|---|---|
| 1124 | `SphereChainDiscSquareEmbeddingShapeReceipt` (T:8908) | The eight discs exactly as the chain's disc stage embeds them. Per disc: counts, class, rotation, spoke parameters g1–g5, hg, hu, hv, and hub vertices. Per block: dimensions, then rank lines of edge ratio, minimum angle and aspect. Per disc: rank lines over all quads and over the bulk blocks. Over all discs: minimum angle, for all quads and for bulk-block quads. |
| 1125 | `SphereChainWorstQuadsSquareAndLiftedShapeReceipt` (T:8985) | For 14 local quads in each of the six large discs, one line each. Square space: block, dimensions, the block's minimum angle, rings from hub5 and hub3, minimum angle, aspect, and longest edge with its ratio. Lifted: the gate's minimum angle and aspect, and the longest edge with its size ratio. |

Row 1125 also prints the lifted minimum angle and aspect over all quads, in the `region=all place=all` form, for the derivation check against row 1121 (D4).

**Only product functions are used.**
- **Square positions** come from `embed_four_sided_disc_in_unit_square` (H:113–129). This is the function the disc stage calls (C:174–189), with the same counts and the same default budget. The test calls `embed_four_sided_disc_in_unit_square` once more per disc, with the chain's counts, and asserts that the result equals `chain.discs[r]` exactly. That is a product call used as a premise check, not a re-implementation: the test implements no part of the embedding or the construction.
- **Quality** on both sides is `evaluate_surface_quad_quality`. In square space it runs on the exact positions converted to `double` with z = 0, against the square's normal (0, 0, 1). The minimum angle and aspect are then the same metric definition the gate uses, applied to the planar quad.
- **Lifted values** use row 1121's per-quad step: `quad_reference_surface_point`, `local_source_normal` and `evaluate_surface_quad_quality` on the gate checkpoint. The size ratio is `effective_edge_target_size` with the gate's `1e-12` floor, as row 1121 computes it per edge.

**Block membership, spoke parameters, rotation and hub roles are not exposed by the public API.**
- `EmbeddedFourSidedDisc` (H:102–108) holds the quads, the boundary, the side starts, the irregular vertices with their valences, and the exact positions.
- Row 1124 derives the remaining layout from these data with a stated proof (D2). It does not compute any of it from the construction's formulas.
- If the derivation cannot be completed, it reports a premise failure: STOP. It cannot produce a wrong label silently (D2, "Soundness").

### D2 Layout derivation from observable data

`derive_four_sided_disc_layout` (T:8526) uses only the documented contracts:
- the disc contract (H:55–71): boundary walk order, `sideStarts`, valences, and `irregularVertices`;
- the embedding contract (H:113–125): side k runs from square corner k to corner k + 1; the glued side is a straight chord; each hub sits at the centroid of its spoke ends; every spoke end lies strictly inside a side; blocks are filled bilinearly;
- the family's documented layout (F:17–40 and F:228–232).

**Steps:**
1. **Class.** No irregular vertex means the grid class, and the counts must have equal opposite sides. The grid is one block of a × b quads. Otherwise there must be exactly two irregular vertices, one of valence 5 (`hub5`) and one of valence 3 (`hub3`), as F:337 lists them.
2. **Grid lines.**
   - **The step rule.** In a quad disc every interior vertex except the hubs has valence 4 (H:62–63). At such a vertex the grid line arriving along edge (p, v) continues along the unique edge at v that shares no quad with (p, v) (`straight_on`, T:8387). A block side with both ends excluded is a sequence of valence-4 vertices, and the line crosses block sides without turning.
   - **Each hub's lines.** `grid_line` (T:8417) follows a hub's neighbour edges until it reaches a boundary vertex or a vertex without four neighbours.
   - **Spokes.** By F:301 and F:317–319, each spoke is the first piece of such a line. A spoke whose end lies on the boundary (F:263–279) is the whole line, since the line stops at the boundary.
3. **Spoke ends by the centroid contract** (`hub_spokes`, T:8473).
   - **Setup.** Each hub has exactly one interior spoke end: spoke 5 ends at `glued[g1]` and spoke G at `glued[hv]`, both interior (F:281–283). Its line continues through that end, which has valence 4.
   - **The equation.** The hub's position is the exact rational mean of its spoke ends (F:284–296; H:118–120). So the test looks for line j and index k such that n · hub equals the exact sum of the other lines' boundary ends plus `line_j[k]`.
   - **Uniqueness is a premise.** The true spoke end is one solution. Any count of solutions other than exactly one is STOP.
   - **Further premises.** The solution must be interior, and every other line must end on the boundary.
4. **Rotation and spoke roles,** from the sides the boundary spoke ends lie strictly inside (`strict_side_of`, T:8454). F:263–279 places these ends as follows, in canonical sides A = 0 to D = 3, with walk side = (rotation + canonical) mod 4 (F:335):

   | Spoke end | Canonical side |
   |---|---|
   | hub5 spoke 1 | D |
   | hub5 spoke 2 | A |
   | hub5 spoke 3 | B |
   | hub5 spoke 4 | C |
   | hub3 U | C |
   | hub3 V | D |

   - **Rotation.** hub3's two boundary ends lie on consecutive walk sides C and D. The first of the two is C, so rotation = (walk side of C + 2) mod 4.
   - **Labels.** hub5's boundary ends must then occupy D, A, B and C once each, which labels spokes 1–4. The interior one is spoke 5, and hub3's interior one is G.
   - **Parameters.** g_i, hg, hu and hv are the derived spoke lengths, in edges.
5. **Glued side.** By F:281–282 it is the straight path X1 to X5 through spoke 5's end, across spoke 5.
   - The test follows the two grid lines leaving spoke 5's end on the two edges that are neither spoke 5 nor its continuation.
   - **Premises:** both lines end on the boundary, and hub3's spoke G ends on the glued side.
6. **Blocks.** The test cuts along the eight spokes and the glued side and takes the connected components of quads joined across the uncut interior edges.
   - **Naming.** Each component is named by its quad at the hub between two consecutive spokes. F:312–314 builds pentagon block i between spokes i and next(i); F:324–326 builds the triangle blocks between G and U, U and V, and V and G.
   - **Premises:**
     - every quad lies in a named component, and no two names share one;
     - each component is a w × h grid. This is checked by its vertex incidences: 4 vertices in one quad, none in three, 2(w + h) − 4 in two, and (w − 1)(h − 1) in four, with w · h equal to its quad count;
     - its dimensions equal its two spokes' derived lengths (F:313, F:324–326).
7. **Family identities.** The derived parameters must satisfy the header identities (F:28–30):
   - A = g1 + g3, B = g2 + g4, C = g3 + g5 + hg + hv, D = hu + hg + g5 + g2;
   - the gluing equation g1 + g4 = hu + hv = the glued side's edge count (F:22–25);
   - the domain inequalities (F:37–38) for the derived rotation.
8. **Rings.** BFS over quads that share a vertex. Ring 0 is the quads incident to the hub.

**Soundness.**
- **Steps 1–3** read only the contracts.
- **Steps 4–6** assign labels by the documented placements and then check every label against independent data:
  - the block shapes, from the quads;
  - the block dimensions against the spoke lengths;
  - the four side identities, against the chain's counts;
  - the gluing identity, against the glued side's measured length.
- **A wrong role assignment** would break at least one of these exact integer equalities. Any break is a premise failure (STOP). A wrong label is therefore reported, never printed.
- **What the derivation does not prove** is that the construction chose its parameters by the formulas at F:241–245. It measures what the construction built, which is the census's purpose.

**Fit to the pinned counts.** This is arithmetic from the header formulas, not a premise. It shows the steps apply.
- **(30, 35, 35, 32).** Rotation 3: g = (31, 1, 1, 29, 1), hg = 3, hu = hv = 30, and 121 + 1080 = 1201 quads.
- **(31, 35, 35, 31).** Rotation 3: g = (30, 1, 1, 30, 1), hg = 3, hu = hv = 30.
  - Here g1 = hv. So spoke 5's end coincides with spoke G's end, and the line from hub5 through spoke 5 runs into hub3 and stops there.
  - Step 3 still has a solution, and step 5 still has its two transverse lines, because that vertex has valence 4.
  - The uniqueness premise decides at run time.
- **(1, 32, 1, 32).** Grid class, one 1 × 32 block.

### D3 Square-space measures

- **Minimum angle, maximum angle and aspect** are the product's `evaluate_surface_quad_quality` on the planar quad (D1). Aspect is longest over shortest edge.
- **Edge ratio** (four per quad, the gate's edge order (c, c + 1)) is the edge length times n_k. Here k is the relevant square side: of the two sides the edge is closer to parallel with (0 and 2 when |dx| ≥ |dy|, else 1 and 3), the one nearer the edge's midpoint, with ties to the lower index.
  - Ratio 1 is the uniform boundary spacing 1/n_k.
  - Side k runs from corner k to k + 1, with corners (0,0), (1,0), (1,1), (0,1) (F:91–93).
- **Longest edge** of a quad: the first of its longest edges, with its length and ratio.
- **Bulk blocks:** both dimensions at least 2. On the pinned counts these are the three triangle blocks; every pentagon block is one quad thick (D2 fit).
- **Ranks.** Rank lines use row 1121's `print_rank_line`, which uses the gate's `percentile`. No threshold is asserted.

**Reading caveat.** Square-space shape is measured against the unit square, which maps every side to length 1 whatever its count.
- For the six large discs (counts 30–35 per side), side spacings differ by at most 35/30 ≈ 1.17.
- For the two strips (1, 32, 1, 32), square-space aspect is 32 by their counts alone, while TB217's lifted strip aspect is at most 5.27 (TR6). They are lift controls, not square-space shape controls.

### D4 Lifted values and derivation checks

Row 1125 uses `build_sphere_chain_attribution_inputs` and `chain_mesh_places` unchanged, which gives the same gate inputs and the same quad join as rows 1121–1123.
- **Per-quad values.** Its per-quad lifted minimum angle and aspect are row 1121's per-quad step, with the same calls on the same inputs and a fresh `SourceProjectionCache` and label support, as row 1121 builds them.
- **Derivation checks.** These are comparisons of logs, not assertions in the code; they cannot be asserted in code, because gate rows run in separate processes. TB-EXEC-218 performs them from the raw logs, per the exact manifest's derivation table, as TB-EXEC-217 did for CB-258:
  - the two `region=all place=all` lines of row 1125 must equal row 1121's lines from the same gate run, field for field;
  - for the 20 entries of TB217's minimum-angle and aspect worst lists, row 1125's `quad=` and lifted value must equal TB217's.
- **What a mismatch would mean.** It would be a join error or a non-pure cache. Either way it is a derivation STOP.
- **Inside the test,** the only checks are the premise assertions (D1, D2 and the manifest's premise list).
- **Not checked.** The lifted longest-edge size ratio is the size ratio of one edge. TB217's `sizeRatioHigh` list ranks edges, so its entries are not checked against it.

**The local quad list** is 0, 1, 29–33, 211, 212, 213, 241, 244, 271, 302. This is exactly the union of the local quads in TB217's worst lists for minimum angle, warpage, aspect and high size ratio (raw `1121.log`). Every large region prints every listed local quad; the predictions use only the (region, local) pairs that TB217 listed.

### D5 Inherited rows stay byte-identical

The diff is one appended hunk after old line 8352. No existing line changes:
- no helper that rows 1–1123 call changes;
- no static initializer is added;
- gate rows run one GoogleTest filter per process.

TB-EXEC-218 compares all 1123 inherited rows, 1119–1123 included, byte for byte with TB217 under N1/N2. Any difference is a STOP.

### D6 Pre-registered predictions, falsifiers and routes

All predicates are read from the row-1125 lines of the pairs TB217 listed, and from row 1124's bulk lines. The constants are the NEXT_TURN's; none is new.

**P1 — aspect and size defects sit in one-quad-thick spoke blocks.**
- **Pairs** (TB217 `aspect` ∪ `sizeRatioHigh`, 14): (0,0), (0,31), (0,32), (0,33), (1,30), (1,31), (3,0), (3,29), (5,31), (5,32), (6,0), (6,1), (6,29), (6,30).
- **Holds** when every pair has `block=pentagon-*`, `dims=1x<h>` and `squareAspect` ≥ 10.
- **Falsified** by any pair with block width ≥ 2, a triangle block, or `squareAspect` < 10.

**P2 — angle and warpage defects sit near a hub or are sheared in square space.**
- **Pairs** (TB217 `minimumAngleDegrees` ∪ `warpageDegrees`, 20): (0,211), (1,211), (3,211), (5,211), (6,211), (7,211), (0,31), (6,29), (0,241), (6,212), (0,213), (1,213), (5,213), (7,213), (1,271), (3,271), (6,271), (7,271), (0,244), (6,302).
- **Holds** when every pair has min(`ring5`, `ring3`) ≤ 2 or its own `squareMinimumAngleDegrees` < 30.
- **Falsified** by any pair with both rings > 2 and its own `squareMinimumAngleDegrees` ≥ 30.
- `blockSquareMinimumAngleDegrees` is recorded only and has no role in any prediction. The minimum of a block holding up to 900 quads would make P2 true for every quad of a block with one sheared quad.

**P3 — the bulk is already sheared in square space.**
- **Holds** when, for every pentagon-triangle disc, `SphereDiscSquare region=<r> blocks=bulk minimumAngleDegrees` has p5 < 35.
- **Falsified** by p5 ≥ 35 in any of them.
- The `region=all blocks=bulk` line is printed for the record.

**Routes (TB-REV-218 decides; TB-EXEC-218 claims none):**
- **P1 and P2 hold:** the next step is DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING, the construction fix.
- **The worst quads are well shaped in square space:** the defect is in the lift, and a lift-attribution DEFN replaces the fix. "Well shaped" uses per-quad measures only: every P1 pair has its own `squareAspect` < 10, and every P2 pair has its own `squareMinimumAngleDegrees` ≥ 30.
- **Neither outcome:** TB-REV-218 assigns each family on its own. The aspect and size family follows P1, the angle and warpage family follows P2, and a family that fits neither is recorded as unattributed, not forced into one.
- **P3 decides the interior angle and field failure (TR3):**
  - P3 holds: it is attributed to the construction and re-measured after the fix;
  - P3 is falsified: it is attributed to the lift and carried as residual into the region-map scaling census;
  - a split across discs is recorded per disc.

**Further reading:**
- Row 1125 prints square and lifted values side by side for every listed quad, so the lift's change of shape is recorded per quad. It is not judged.
- If the premises fail (D2), no prediction is read.

### D7 Cost

These are estimates from TB217's measured times, not measurements. Planned ceiling 450 s per row; over 600 s is a cost STOP with no rerun.

| Row | Work | Estimate | Upper bound |
|---|---|---|---|
| 1124 | The sphere chain (row 1112: 54.09 s, chain plus a mesh check), eight more exact disc embeddings, derivation over at most 1201 quads per disc, 7270 planar quality evaluations | 55–110 s | ≤ 2 × 54.09 s plus the linear derivation, ≈ 110 s |
| 1125 | Rows 1121–1123's builder and places (row 1120's 54.71 s includes them and a gate call), row 1121's per-quad step without its per-edge loop, row 1124's discs on the cached chain (`sphere_chain_products` is a static), 84 target sizes | 60–155 s | 1121 (99.13 s) + 1124 (≤ 110 s) ≈ 210 s |

- **Derivation cost.**
  - Centroid search: at most 8 lines × about 60 vertices × 8 exact additions per hub.
  - Blocks: one union-find over the edges.
  - Rings: two BFS passes.
  - All of it is linear in the disc size.
- **Expected gate-run increase:** about 115–265 s, and at most 2 × 450 s.

### D8 STOP rules for this definition and its successors

- **Scope STOP.** Any need for product code, a CMake change, a threshold or a DESIGN change in CB-259 or TB-EXEC-218 is a STOP, reported to Review.
- **Premise failures** (D2, manifest), an inherited-row difference, or a failed derivation check are a STOP. There is no rerun and no adaptation.
  - A D2 premise failure means the layout cannot be read from observable data. The smallest product option would be a public layout descriptor from `embed_four_sided_disc_in_unit_square`: class, rotation, spoke lengths, hub ids and per-quad block. That is a product change, and only Review can define it.
- **Cost.** Over 600 s per row is a cost STOP with no rerun.

### D9 Deviations and not established

**Deviation, local quad 212 added.**
- NEXT_TURN lists 0, 1, 29–33, 211, 213, 241, 244, 271, 302.
- TB217's minimum-angle worst list also holds region 6 local 212 (rank 9, 5.513°), which is needed to evaluate P2 over the whole list.
- The row's list is the brief's list plus 212. Every listed quad is still covered.

**Review correction, P2 narrowed.** At the DEFN stage, before the freeze, Review narrowed P2 and the "well shaped" route from the NEXT_TURN's block-level clause ("in blocks with square-space minimum angle < 30 degrees") to the quad's own `squareMinimumAngleDegrees`, because the block clause could not be falsified inside a large block; the diff, TSV and manifest are unchanged by it.

**Not established:**
- **Compilation and linking.** Only clang `-fsyntax-only` was run, and GCC was not. Linking was not tested.
- **The derivation premises** (unique centroid solution, block grids, identities) are argued in D2 and checked at run time, not proven by execution here. The g1 = hv coincidence of the (31, 35, 35, 31) discs is the case most likely to expose a gap. It is handled by the step rules, but not exercised.
- **Costs** are estimates. The cost of a disc embedding inside the chain is unmeasured.
- **Bitwise reproduction** of row 1121 by row 1125 is expected and checked at run time, not proven here.
- **Region-type to local-index mapping.** TB217's worst lists name local 31 in regions 0 and 5 and local 29 in regions 6 and 3 for the same rank band. Whether the two count types put the same block at different local indices is exactly what row 1125 records. It is not assumed.

## Sequence

CB-259 → TB-EXEC-218 → TB-REV-218, which reads P1–P3 and routes.

Then DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING, or a lift-attribution DEFN if the worst quads are well shaped. That DEFN fixes within the certified pentagon-triangle family, keeping:
- the theorem domain;
- the A3 counts;
- the boundary positions;
- the exact strict-convexity certificate;
- the resource bound.

It registers every changed inherited UC4/chain row and re-measures gate rows 1119–1123. Then CB-260 → TB-EXEC-219 → TB-REV-219, and the rest of the handoff's successor list.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-259-P13-FOUR-SIDED-DISC-EMBEDDING-SHAPE-CENSUS
Owner: implementation; compile-only; apply exact diff only.
Authority: Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md; Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md (TR1-TR7); gates/Architecture_M6_CP3_CB259_TB218_Four_Sided_Disc_Embedding_Shape_Census_Exact_Manifest.md (sha256 bd7ef41ac96f8a0a445015878603a004bdcf2da3245755a92ad5b7e95bf8dc58).
Do: verify Architecture_M6_CP3_CB259_P13_Four_Sided_Disc_Embedding_Shape_Census_Exact.diff sha256 0b9ab7d3bc98dc9120f02b0fa547873d1654377e12334d75ecd4b311ee616218 (37,233 B, +730/-0, 1 path); git apply --check then apply on base blob tests/SurfaceCellTracingDisplayTests.cpp 4f642125; confirm post blob 296b86c0; compile all gate binaries with CI flags; commit exactly the diff. STOP on hash/apply/blob mismatch or compile/link error; do not edit the diff.
Then: TB-EXEC-218 (TSV cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3, 1125 rows, membership 1206; comparator TB217 result 15758614626 under N1/N2 only; all 1123 inherited rows incl. 1119-1123 byte-equal; rows 1124-1125 PASS with complete receipts, values recorded not judged; row 1125 region=all minimum-angle and aspect lines must equal row 1121's same-run lines and its listed worst quads must reproduce TB217's quad ids and values, else derivation STOP; premise failure (disc stage, layout derivation, 8 regions, 1201/32 quads, quad join) is STOP; elapsed >600 s per row is a cost STOP, no rerun) -> TB-REV-218 (reads P1/P2/P3 and routes per DEFN D6) -> DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING (or lift-attribution DEFN; fix within the certified pentagon-triangle family; keep the theorem domain, A3 counts, boundary positions, the exact strict-convexity certificate and the resource bound; register every changed inherited UC4/chain row; re-measure gate rows 1119-1123) -> CB-260 -> TB-EXEC-219 -> TB-REV-219 (re-attribute the residual; re-assemble the owner QR5 packet only for the residual) -> owner route-B decision if a residual remains -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-261 -> TB-EXEC-220 -> TB-REV-220 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-262 -> TB-EXEC-221 -> TB-REV-221 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; TR5 chart-authority cost) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: run tests or the gate in the CB turn, edit diffs/tests/TSV, change product code/validators/optimizer/pipeline/thresholds/map/tier, assert gate or quality outcomes, add a caller or option field, choose a QR5 option, start 65D or a quality-stage DEFN, promote CP3/497/D0/H4/V5.
```

## Carried

- CH1–CH5;
- AF/BG owners;
- R5d lineage;
- A8 cross-region pairs;
- BG1 scaling;
- AC2/SA3/UU1/HH2;
- YY4/YY5;
- O52 (the strips, TR6);
- TR5 (chart-authority cost, to DEFN-P13-DISPATCH-COMPONENT-CALLER);
- the owner items (Certified-vs-D1, AF4 confirmation, the ORIENTATION move, REVIEW_TURN_POLICY §3.1 wording);
- the ROADMAP bloat warning;
- stable 67/17/50, debt1/deferred81 and CP2 491/491.

No promotion.
