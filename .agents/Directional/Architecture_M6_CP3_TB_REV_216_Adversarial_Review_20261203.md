# M6-CP3-TB-REV-216 — adversarial review (2026-12-03 UTC)

## Situation

Reviews the [TB-REV-216 independent review](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md) of the frozen 1119-row census gate (CB-257). Runtime-free. No product, test, selector or TSV bytes change.

## Verdict

The TB-REV-216 acceptance of the 1119/1119 frozen gate stands, and so does its arithmetic. 10 of 16 quality conjuncts are RED, 6 PASS, and the validity counts are zero. Route B is correct under the pre-registered CH3 rule.

But TB-REV-216 makes the successor the pair-intersection DEFN and sends the owner unattributed numbers. That is the wrong order: the census shows a failure at median and 95th-percentile level, which may reflect an architecture limit or a measurement-authority artifact, and that has to be attributed first.

## Findings

**QR1 (major) — Trajectory: the failures are not tails.**

- Field median 24.757° (P95 43.298°).
- Aspect P95 8.027.
- Angle P5 26.07° / P95 154.52°.
- sourceToOutput P95 1.124.

The per-edge field error lies in [0°, 45°], and orientation that ignores the field gives a median of about 22.5°. The measured 24.76° is no better, and in fact worse, than field-blind orientation. Only two explanations fit:

- **H-map:** the interior is field-blind by construction. The square map is a positive mean-value convex-combination map, which DESIGN §4.9 names an injectivity mechanism with no quality term.
- **H-auth:** the census measures in the wrong field or chart frame.

Neither has been excluded. TB-REV-216's "no cause established" is accurate, but it then moves on to a validity slice. Row 1083 already measured 0 pair hits on the positive map, so the pair slice is not the sphere's binding constraint.

- **Required:** attribute the failure before the pair DEFN.
- **Falsifier:** if edges lying on the field-aligned network arcs/seams show a field error comparable to interior edges, H-auth holds or the network is not field-aligned. Either way, the owner must not be asked to decide on these numbers.

**QR2 (major) — The census's own declared choice may inflate the distances.** The census set `vertexChartAuthority` by projecting chain lineage, a declared choice. Production's non-phase-front branches leave it empty. With it set, `quad_chart_authority` (`SurfaceMeshOptimizer.cpp:1024–1046`) restricts quadToSource projection to the compatible chart faces (`:2604–2622`); with it empty, the projection falls back to `nearest_source_point` over the scope.

Every output vertex is an exact source point, and quadToSource P95 is 0.048. Even so, the census reports quadToSourceMax 1.247, sourceToOutput P95 1.124 and max 1.311, with targetSize 0.0372. The 1344 reverse samples are 192 source triangles × 7 barycentrics (`:1232–1236`, `:2644–2683`), scoped by `bound_source_face_scope`.

On a 192-triangle sphere, polyhedral facet or cone effects at target scale cannot explain distances above one target size. The cause is either missing in-scope coverage or a scope/chart restriction that excludes the covering triangles.

- **Required:**
  - a sensitivity receipt: the same gate on the same mesh with `vertexChartAuthority` empty (production's non-phase-front value);
  - a list of the far reverse samples with their source face and scope, and the region and scope of the nearest output quads.
- **Falsifier:** if the distance values change materially between the two chart-authority choices, the census values depend on the authority choice, and the caller choice (R5) becomes decision-relevant.

**QR3 (accuracy) — Validity margin.** "No validity conjunct fails" is correct as stated, but the margins are near-degenerate:

- `scaledJacobianMin` 0.0016364763564114676;
- `angleMin` 4.199°, `angleMax` 178.284°;
- `warpageMax` 132.44°.

A 178° corner passes CB-256's exact positivity, because the certificate has no margin.

- **Required:** locate the worst quads (region, local quad) by SJ, angle and warpage, and state whether they sit at corners/singularities, at seams, or in interiors. Record this as a fact; no weakening and no new threshold.

**QR4 (cost).** Row 1119 took 329.60 s, against an estimate of 120–250 s (+32% over the upper bound). The single gate call costs about 225 s on top of the chain build.

- **Required:** every new census row is estimated from 1119's measured time, with a planned ceiling of 450 s. Split rows; never stack gate or overlay calls in one row.

**QR5 (owner-question scope).** Route B's owner question is wider than Certified-vs-D1. The options are:

- **(i)** add an in-producer quality stage to the chain: field-aware interior placement that preserves certified injectivity;
- **(ii)** make the chain-path pre-gate validity-only and rely on the optimizer. This is a DESIGN/policy change. The optimizer has no untangling and its line search rejects inverting trials, and its reach is unmeasured;
- **(iii)** D1/degraded admission. A field median of 25° is unlikely to be D1-eligible.

This review does not decide. Attach the attribution results to the owner packet. A counterfactual optimizer-reach measurement stays prohibited unless the owner authorizes it (it would inform option ii).

**QR6 (sequence).** `DEFN-P13-REGION-PAIR-INTERSECTION` stays required: it is validity on emitted geometry and independent of the producer. It moves after attribution. The owner decision does not block validity slices; it blocks 65D and any quality-stage DEFN.

## Carried

- CH1–CH5; AF/BG owners; the R5d lineage; A8 cross-region pairs; BG1 scaling; AC2/SA3/UU1/HH2; YY4/YY5.
- Owner items: Certified-vs-D1, AF4 confirmation, ORIENTATION move, REVIEW_TURN_POLICY §3.1 wording.
- The ROADMAP bloat warning.
- Stable 67/17/50, debt1/deferred81, CP2 491/491. No promotion.

## Realigned successor

`M6-CP3-DEFN-P13-SPHERE-CHAIN-QUALITY-ATTRIBUTION` is inserted before the pair DEFN. It defines receipt-only attribution rows (QR1–QR3, QR4 cost ceiling) and does not freeze any product or threshold change.

## Turn sequence

1. `M6-CP3-DEFN-P13-SPHERE-CHAIN-QUALITY-ATTRIBUTION` — **NEXT**. Definition only; attribution rows per QR1–QR4.
2. `M6-CP3-CB-258` (test-only exact diff), then `M6-CP3-TB-EXEC-217`, then `M6-CP3-TB-REV-217` (attributes H-map / H-auth / H-local and assembles the owner packet per QR5).
3. Owner route-B decision (options i / ii / iii). Blocks 65D and any quality-stage DEFN, not validity slices.
4. `M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION` → CB-259 → TB-EXEC-218 → TB-REV-218.
5. `M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-260 → TB-EXEC-219 → TB-REV-219.
6. `M6-CP3-DEFN-P13-QUAD-LINEAGE` (R5d).
7. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; reuse census constraint choices or re-run census).
8. Hard-feature scope DEFN.
9. Isolation-seam sheet authority.
10. `M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER` slices (hard pre-flip gate).
11. Owner Certified-vs-D1, then the 65D flip DEFN.
12. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-SPHERE-CHAIN-QUALITY-ATTRIBUTION
Owner: Review/DEFN; runtime-free; freezes exact test-only diff, TSV and manifest only.
Authority: Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md; Architecture_M6_CP3_TB_REV_216_Adversarial_Review_20261203.md (QR1-QR6); Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Production_Gate_Census_20261203.md.
Do: define receipt-only attribution rows on the row-1119 chain sphere mesh and constraints, one measurement per row (planned <=450 s each, estimated from row 1119's 329.6 s): (a) chart-authority sensitivity, i.e. the same production gate with vertexChartAuthority empty, every report field (QR2); (b) per-element attribution using only public product per-element functions (make_surface_optimization_overlay, evaluate_surface_quad_quality, or others found), with edges classed as network-arc/seam vs interior and quads as corner/singular-adjacent, seam-adjacent or interior, per region; order statistics only, no new metric or threshold in test code; worst-k quads (SJ, angle, warpage, quadToSource) and far reverse samples with region/local quad and scope (QR1-QR3); declare any difference between the overlay and gate field/scope rules. Pre-register predictions for H-map, H-auth and H-local and the route each implies; freeze CB-258 exact diff (test only), TB-EXEC-217 TSV and manifest.
Then: CB-258 -> TB-EXEC-217 -> TB-REV-217 (attributes H-map/H-auth/H-local, assembles owner packet per QR5) -> owner route-B decision (options i/ii/iii; blocks 65D and any quality-stage DEFN, not validity slices) -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-259 -> TB-EXEC-218 -> TB-REV-218 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-260 -> TB-EXEC-219 -> TB-REV-219 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; reuse census constraint choices or re-run census) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: build or run anything; reimplement metrics or thresholds in test code; assert gate or quality outcomes; change validator/optimizer/pipeline/thresholds/map/DESIGN; run a counterfactual optimizer without owner authorization; add product code (STOP if attribution needs it); decide the route-B option or tier; promote CP3/497/D0/H4/V5.
```
