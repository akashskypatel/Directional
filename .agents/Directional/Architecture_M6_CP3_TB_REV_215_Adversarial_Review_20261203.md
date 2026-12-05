# M6-CP3-TB-REV-215 — adversarial review (2026-12-03 UTC)

## Situation

Reviews the [TB-REV-215 independent review](Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md) of the frozen 1118-row certificate gate (CB-256). Runtime-free. No product, test, selector or TSV bytes change.

## Verdict

The TB-REV-215 acceptance of the 1118/1118 frozen gate and of certificate slice 1 **stands**. I confirmed the certificate's crossing-family mapping: a projected bowtie has cyclically adjacent turn signs (+,+,−,−); darts and reversed quads fall to NotPositive.

TB-REV-215's successor specification is incomplete in two ways that would allow a vacuous or non-production census (CH1, CH2), and it does not pre-register routing (CH3). The trajectory is realigned below.

## Findings

**CH1 (major) — The census inputs have no authority.** Production assembles the pre-optimizer gate's constraints inline at `src/pipeline/RemeshPipeline.cpp:14831–14983`, with choices that depend on the branch taken. The final validator reads `sourceFaces`, `sourceVertices`, `sourceAuthority`, `sourceHardFeatureEdges`, `featureVertices`, boundary targets and loops, `requiredSingularityValenceTargets`, `vertexChartAuthority` and `missingFeatureRailIds`. It also reads the field through `local_source_cross` (`best_source_field_alignment`, `SurfaceMeshOptimizer.cpp:505`) and the size through `localTargetSize`. If a test builds these by hand, it becomes a second writer, and several conjuncts pass vacuously. For example, empty `requiredSingularityValenceTargets` gives mismatch 0, and a wrong `localTargetSize` makes the size ratios meaningless.

- **Required:** the DEFN pins every constraint field to the production product it comes from:
  - `sourceVertices` / `sourceFaces` / `sourceNormals`: the prescribed sphere run's mesh;
  - `sourceFieldX` / `Y`: the snapshot crossField `primaryDirections` / `secondaryDirections` (`RemeshPipeline.cpp:12739–12742`);
  - `sourceAuthority`: the snapshot `sourceTopologyRegions`;
  - hard-feature edges: from the snapshot `authoritativeRails` (`:12614–12618`), with "empty on the sphere" as a premise;
  - `localTargetSize`: `targetSize.targetSize`, which is the vector that `make_global_conformity_baseline_input` passes into `baseline.targetSize` (`:13074–13075`). The DEFN must verify this is the sphere's branch;
  - `vertexProvenance`: `assembled_mesh_source_provenance`;
  - required singularity targets: `fill_required_singularity_valence_targets` (`SurfaceMeshOptimizer.cpp:1668`), fed the snapshot crossField `singularCycles` / `singularIndices`;
  - source adjacency: filled as at `:14848–14862`.
- Production sets `constrainVerticesToProvenanceEntities`, `vertexChartAuthority`, `outputQuadSourceFaces` and `options.targetSize` only on the recovery or phase-front branches, which the chain has no equivalent of. The DEFN must declare a choice for each with its reason, and the caller DEFN (R5) must reuse those choices or re-run the census. If an input needs a new product function, STOP and route it to the caller DEFN; no product code.
- **Falsifier:** any constraint field whose source is not a named product or a declared choice.

**CH2 (major) — Threshold list instead of the real gate.** TB-REV-215 retyped a subset of the thresholds. The acceptance conjunction at `SurfaceMeshOptimizer.cpp:2933–2950` also contains:

- `quadToSourceMax` / `sourceToOutputMax`, `warpageMax`, `aspectP99`, and `scaledJacobianMin > 0`;
- `boundaryValenceMismatchCount`, `requiredSingularityValenceMismatchCount`, `tJunctions`, `nonManifold`, `degenerate`, `inverted` and `selfIntersecting`;
- `topologyHashFixed`, `featureParametersOrdered`, `projectionStayedOnComponents`, and the optimizer time gate.

- **Required:**
  - Call `validate_source_authoritative_final_surface_mesh` with the arguments of `RemeshPipeline.cpp:14998–15001`: a default `SurfaceOptimizationResult` carrying the vertices and quads, `0.0` and `infinity`.
  - Receipt every `SurfaceFinalValidationReport` field plus every strict issue (code and face). Join faces to (region, local quad) only where an existing product order allows it; otherwise list face ids and carry them to R5d.
  - No threshold or metric arithmetic in test code, and no assertion on accepted or on any threshold.
  - Assert only the non-vacuity premises:
    - the chain returns Produced, and its mesh is identical to row 1110's mesh;
    - provenance succeeds;
    - `strictValidationUsed && provenanceValidationUsed`;
    - `requiredSingularityValenceTargetCount` equals the snapshot singular-cycle count (the fill silently skips cases at `:1682–1713`);
    - metric sample counts > 0;
    - rails and boundary loops are empty on the sphere.
- **Falsifier:** a census row that still passes when the targets, field or size are emptied.

**CH3 (architecture) — Routing must be pre-registered.** Production's pre-optimizer gate is the full final gate, including calibrated quality (`RemeshPipeline.cpp:14998–15053`). The optimizer, which is DESIGN §4.9's separate quality mechanism, only runs on meshes that already pass. Pre-register these outcomes:

- **(A) Accepted** → `DEFN-P13-REGION-PAIR-INTERSECTION`.
- **(B) Only calibrated quality conjuncts fail** (distance, normal, field, size, angle, warpage, aspect, scaled Jacobian P5):
  - record the values and escalate to the owner: either the full-threshold pre-gate stays on the chain path (a DESIGN/policy change, owner only) or the owner decides Certified-vs-D1;
  - validity slices continue, and 65D stays blocked;
  - no optimizer-before-gate, no threshold change, no counterfactual optimizer run.
- **(C) Any validity conjunct fails** (`nonConvex`, `inverted`, `selfIntersecting`, `scaledJacobianMin <= 0`, `tJunctions`, `nonManifold`, `degenerate`, singularity/boundary valence, provenance or authority):
  - this is a producer defect; STOP before the pair slice;
  - open a producer-defect DEFN on the joined region and quad.

**CH4 (accuracy) — The certificate's convexity is not production's convexity.** The validator counts `nonConvex` through `evaluate_surface_quad_quality` against `local_source_normal` at a single quad reference point, in doubles (`SurfaceMeshOptimizer.cpp:2722–2734`). CB-256 uses exact turn signs against `n_q`, the sum of the face-point corners' face normals. Neither criterion implies the other. Certified quads with `nonConvex > 0` route to (C) and reopen the certificate's normal criterion. Neither predicate may be weakened.

**CH5 (own correction).** In the DEFN-REGION-LIFT-CERTIFICATE closeout I described the certificate as "the production validity rule". That overstates it. It is the same property class (convex, correctly oriented, not self-intersecting), but it uses a different reference normal and different arithmetic (see CH4). The census measures whether they agree on the sphere. TB-REV-215 itself already stated the limit correctly ("not production local-normal criteria").

## Realigned successor

`M6-CP3-DEFN-P13-SPHERE-CHAIN-PRODUCTION-GATE-CENSUS` is kept as the successor, but its specification is replaced by the CH1–CH3 requirements above.

## Carried

- BG1 scaling; slice 2 / slice 3 pairs (A8 owns cross-region); R5d lineage (the chain failure has no quad index); the conservative zero-normal refusal.
- Owner items: Certified-vs-D1, AF4 confirmation, ORIENTATION move, REVIEW_TURN_POLICY §3.1 wording.
- AC2/SA3/UU1/HH2, YY4/YY5.
- Stable 67/17/50, debt1/deferred81, CP2 491/491. No promotion.

## Turn sequence

1. `M6-CP3-DEFN-P13-SPHERE-CHAIN-PRODUCTION-GATE-CENSUS` — **NEXT**. Definition only, per CH1–CH3.
2. `M6-CP3-CB-257` (test-only exact diff), then `M6-CP3-TB-EXEC-216` (1119 rows), then `M6-CP3-TB-REV-216`.
3. Route per CH3: (C) producer-defect DEFN before any pair slice; (B) owner escalation, validity slices continue, 65D blocked; (A) `DEFN-P13-REGION-PAIR-INTERSECTION`.
4. `M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION` → CB-258 → TB-EXEC-217 → TB-REV-217.
5. `M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-259 → TB-EXEC-218 → TB-REV-218.
6. `M6-CP3-DEFN-P13-QUAD-LINEAGE` (R5d).
7. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; reuse census constraint choices or re-run the census).
8. Hard-feature scope DEFN.
9. Isolation-seam sheet authority.
10. `M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER` slices (hard pre-flip gate).
11. Owner Certified-vs-D1, then the 65D flip DEFN.
12. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-SPHERE-CHAIN-PRODUCTION-GATE-CENSUS
Owner: Review/DEFN; runtime-free; freezes exact test-only diff, TSV and manifest only.
Authority: Architecture_M6_CP3_TB_REV_215_Region_Lift_Certificate_Independent_Review_20261203.md; Architecture_M6_CP3_TB_REV_215_Adversarial_Review_20261203.md (CH1-CH5).
Do: define one receipt-only census row on the exact row-1110 chain sphere mesh calling validate_source_authoritative_final_surface_mesh with the RemeshPipeline.cpp:14998-15001 arguments; pin every constraint field to its production product per CH1 (snapshot crossField axes/singularities, sourceTopologyRegions, rails, targetSize via baseline :13074, assembled_mesh_source_provenance, fill_required_singularity_valence_targets) and declare caller-choice fields with reasons; assert only CH2 non-vacuity premises; receipt every report field and strict issue face; pre-register CH3 routing A/B/C; freeze CB-257 exact diff (test only), TB-EXEC-216 TSV (1119 rows) and manifest.
Then: CB-257 -> TB-EXEC-216 -> TB-REV-216 -> route per CH3 [(C) producer-defect DEFN before any pair slice; (B) owner escalation on chain pre-gate/Certified-vs-D1, validity slices continue, 65D blocked] -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-258 -> TB-EXEC-217 -> TB-REV-217 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-259 -> TB-EXEC-218 -> TB-REV-218 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; reuse census constraint choices or re-run census) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: build or run anything; reimplement thresholds/metrics in test code; assert accepted or threshold outcomes; change validator/optimizer/pipeline/thresholds/DESIGN; add optimizer-before-gate or a counterfactual optimizer run; add product code (STOP and route to caller DEFN if an input needs it); decide the tier; promote CP3/497/D0/H4/V5.
```
