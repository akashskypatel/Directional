# M6-CP3-TB-REV-212 — adversarial review (2026-12-02 UTC)

Reviews the [TB-REV-212 independent review](Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md). Runtime-free. No product, test, selector or TSV bytes change.

## AE1 — Gate acceptance: concur
- CB-253 is commit `ad0f7518a`. It has exactly the frozen blobs (`6b7c5ae7`, `9f406eaf`, `0ba690c8`), and all eight targets compiled (run `46841848318`). It is the only commit since `27c5f0bc4` that touches `src/`, `include/` or `tests/`.
- TB212 (`15588641665`): all 1109 rows PASS. Rows 1–1105 are 591 exact and 514 N1-only against TB211. Rows 1106–1109 match their derived expectations, and the 334-line block appears exactly where predicted. Membership is 1190.
- **Both open premises held on the pinned sphere.** Every chain vertex has one region and one sheet (row 1106), and the ownership validator accepts the converted mesh, with the tolerance-based support agreeing with the exact support (row 1108). This holds for the sphere only.

## AE2 — Realignment: the frozen successor is an unfrozen, monolithic CB
TB-REV-212 named `M6-CP3-CB-254-P13-SPHERE-CHAIN-FINAL-VALIDATION` as a "test-only Code + Build" turn and told it to "freeze and append a discriminating test … freeze exact new test/gate manifest and compile". That turn would design the test, freeze the manifest and compile, all in one. This is wrong on four counts:
1. **No frozen diff.** The implementation agent receives exact diffs only. Writing a test that defines acceptance is definition work, and it belongs in a DEFN.
2. **Inputs are unresolved, and the order may be backwards.** `validate_source_authoritative_surface_mesh` (`SourceAuthoritativeMeshValidator.h:555`) takes these options (`:69–87`):
   - `vertexChartAuthority`;
   - `outputQuadSourceFaces`;
   - `authoritativeBoundaryEdges`, `authoritativeBoundaryLoops` and `authoritativeFeatureRails`;
   - `requireBoundaryAuthority`, `requireFeatureRailAuthority` and `requireLocalSheetCompatibility`, all set to true by the pipeline (`RemeshPipeline.cpp:19289–19291`).

   `outputQuadSourceFaces` is per-quad source authority. The chain has no quad lineage, which is R5(d), and the quad-lineage DEFN is sequenced *after* this test. If the validator needs that input, the re-validation test either invents it, which is forbidden, or fails for a reason already known. In either case, quad lineage must come first.
3. **"Report the exact first refusal" in a compile-only turn** is not evidence. A test must state its expected outcome. Here the expectation is acceptance, as a hypothesis. A RED falsifies the hypothesis that the chain mesh passes final validation. It is not a product defect, and the test is not weakened to make it pass. This follows the CB-241 precedent.
4. **Chart authority.** Per-face `resolve_compatible_chart` (`SourceAuthoritativeMeshValidator.cpp:1279–1302`) needs `vertexChartAuthority`. The DEFN must show that the ownership closure's `sourceCharts` supply it exactly through the pipeline's own projection (`RemeshPipeline.cpp:17598–17602`). It must not build a test-only substitute.

**Ruling:** insert `M6-CP3-DEFN-P13-SPHERE-CHAIN-FINAL-VALIDATION` before CB-254.
- First, inventory every validator option. For each, give the pipeline source (`:19271–19291`) and how the chain-converted sphere mesh supplies it, classified as one of:
  - EXACT;
  - supplied by an existing closure or projection;
  - NOT-NEEDED for a closed mesh with no hard features, which must be justified by the validator code paths;
  - NEW-AUTHORITY.
- If `outputQuadSourceFaces` or chart authority is NEW-AUTHORITY, STOP and reorder: the quad-lineage DEFN goes before the re-validation test.
- Otherwise, freeze the CB-254 test-only exact diff, which asserts acceptance and names its falsifiers, and the TB-EXEC-213 manifest. Rows 1–1109 must be raw-equal to TB212 `15588641665` under N1/N2 only, and the new rows' exact output must be derived.
- The successor CB-254 keeps its name.

## AE3 — Carried
- R5 (a)–(e) remain open for the caller DEFN.
- Certified closure and the absence of hard features are caller premises.
- DR3, the degraded-producer DEFN, remains a hard gate before the flip.
- The witnesses cover the sphere only. YY4 and YY5 remain open, as do WW2, OO4/RR3, O50, O53/HH1, GG3, Vase and O41/switch.
- The owner's Certified-vs-D1 decision is needed before the flip. Still awaiting the owner: confirmation of the ORIENTATION move and the REVIEW_TURN_POLICY §3.1 wording.
- No tier decision; no CP3/497/D0/H4/V5 promotion.

## Turn sequence
1. `M6-CP3-DEFN-P13-SPHERE-CHAIN-FINAL-VALIDATION` — **NEXT**. Runtime-free. Inventories the validator inputs, then freezes CB-254 and the TB-EXEC-213 manifest, or STOPs and reorders.
2. `M6-CP3-CB-254-P13-SPHERE-CHAIN-FINAL-VALIDATION` (compile-only), then `M6-CP3-TB-EXEC-213`, then `M6-CP3-TB-REV-213`.
3. The quad-lineage DEFN, plus CB, TB and REV. If step 1 STOPs, this moves ahead of step 2.
4. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER`, carrying R5 (a)–(e), plus CB, TB and REV.
5. The hard-feature scope DEFN: rail-identity authority, or a chain NotApplicable decline.
6. Isolation-seam sheet authority.
7. `M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER` slices, a hard gate before the flip.
8. The owner's Certified-vs-D1 decision, then the 65D flip DEFN.
9. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
