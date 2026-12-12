# M6-CP3-TB-REV-211 — adversarial review (2026-12-02 UTC)

Reviews the [TB-REV-211 independent review](Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md). Runtime-free. No product, test, selector or TSV bytes change.

## AD1 — Gate acceptance: concur, with one record correction
- CB-252 is commit `ef6031724`. It has exactly the frozen blobs: `ffb43a65`, `d88fd151`, `37fd2d12` and `77b34fe5`. All eight targets compiled (run `46801179319`). It is the only commit since `842fc4f16` that touches `src/`, `include/` or `tests/`.
- TB211 (`15570169891`): all 1105 rows PASS and membership is 1186. Rows 1103–1104 match row 1101 with the name changed and the 334-line block absent. Row 1105 keeps the block once. Both match the DEFN's prediction.
- **Correction:** the [TB211 execution report](Architecture_M6_CP3_TB211_Dispatch_Outcome_Classifier_Execution_Report_20261202.md) line 34 labels "593 exact, 512 N1-only" as rows 1–1102. Those are totals over all 1105 rows. The correct split, as TB-REV-211 states, is 593 exact and 509 N1-only inherited, plus 3 new N1-only. The verdict is unaffected.
- The classifier is accepted as isolated code. Until a caller exists, it has no product effect.

## AD2 — Realignment: DR6 presumes the wrong insertion level
- DR6 frames the next slice as mapping the chain mesh to the *final* component product's `outputVertexProvenance` (`std::vector<SurfacePoint>`, `RemeshPipeline.h:598`) and `outputVertexLineage` (`PureQuadVertexLineage`, `:599`).
- Those are produced downstream of the producer:
  - `result.outputVertexProvenance = optimization.vertexProvenance` (`RemeshPipeline.cpp:15154`) and the lineage (`:15155`, `:14443`) are set only after completion, optimization and `validation.accepted`.
  - Lineage then drives vertex chart authority (`project_surface_cell_vertex_chart_authority`, `:17598–17602`) and hard-feature rail constraints (`has_materialized_phase_front_lineage` / `project_materialized_hard_feature_rails_from_lineage`, `:17606–17611`).
- **Replacing the final mesh** would require three things, none of which exists:
  - a new `ExactSourcePoint` → `SurfacePoint` conversion;
  - a new lineage kind;
  - re-running every validator.

  And a chain mesh without phase-front lineage would skip hard-feature rail projection *silently*. That is a silent loss of feature constraints, which DESIGN forbids.
- The DR1 call point lies between the baseline (`:13087–13089`) and `build_surface_cell_network` (`:13114`). It replaces the **producer** product: `traceNetwork.phaseFront`, a `ProducerOutcome<SurfacePhaseFrontProduct>` (`:13113–13121`). At that level, completion, lineage, provenance, validation and optimization all run unchanged downstream. There is one verifier, no bypass, and no new provenance authority.
- **Ruling:** `M6-CP3-DEFN-P13-CHAIN-MESH-PROVENANCE` first decides the insertion level, with citations:
  - **(i) Producer level (preferred).** Define the exact mapping from `RegionQuadChainProducts` (the assembled complex, supports and seams) to the producer product the downstream consumes. Name every field that downstream reads from `SurfacePhaseFrontProduct` and how the chain supplies it, including hard-feature and chart authority. Any field the chain cannot supply exactly is a STOP item.
  - **(ii) Final-mesh level (only if (i) is impossible).** Define the provenance conversion, a lineage kind that preserves hard-feature rails and chart authority, and the re-validation path.
  - **STOP** if neither is possible without bypassing validation or dropping hard-feature or chart constraints.
- The DEFN freezes only the **first** CB: a pure conversion function with no caller, plus witnesses on the sphere chain. It lists any further CBs as numbered successors, and does not freeze them.
- DR6 is amended by this ruling. DR1–DR5 stand.

## AD3 — Carried
- DR3, the degraded-producer DEFN, remains a hard gate before the flip.
- Admission ordering is established by static review, and the witnesses cover the sphere only.
- YY4 and YY5 remain open, as do WW2, OO4/RR3, O50, O53/HH1, GG3, Vase and O41/switch.
- The owner's Certified-vs-D1 decision is needed before the flip. Still awaiting the owner: confirmation of the ORIENTATION move and the REVIEW_TURN_POLICY §3.1 wording.
- No tier decision; no CP3/497/D0/H4/V5 promotion.

## Turn sequence
1. `M6-CP3-DEFN-P13-CHAIN-MESH-PROVENANCE` — **NEXT**. Decides the AD2 insertion level and freezes only the first conversion CB and its TB manifest.
2. The CB-253 conversion (compile-only), then `M6-CP3-TB-EXEC-212`, then `M6-CP3-TB-REV-212`. Any further conversion CBs listed by the DEFN each get their own CB, TB and REV.
3. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER`: the default-off option and the caller at the producer level. Produced replaces `traceNetwork.phaseFront`, NotApplicable falls through, and Rejected is a typed failure. Then CB, TB and REV.
4. `M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER` slices, a hard gate before the flip.
5. The owner's Certified-vs-D1 decision, then the 65D flip DEFN.
6. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
