# M6-CP3-DEFN-P13-REGION-LIFT-VALIDITY — definition (2026-12-03 UTC)

## Situation

The definition is complete and CB-255 is frozen. It is runtime-free: nothing was built or run, and `-fsyntax-only` is not compile evidence. The diff is stored, never applied. Authority: TB-REV-213 adversarial AF1–AF5 ([review](Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md)).

## Design

### L1 Weight design

- Floater mean-value weights are computed from exact source positions (`evaluate_exact_source_point`).
- All arithmetic is GMP integer/rational. Square roots are rounded down to 2^-32 relative, and rounding is explicit. There is no libm, float or FMA in exact identity.
- The half-angle tangent uses a cancellation-free branch.
- Weights are strictly positive once the triangle is non-degenerate.
- A new typed refusal, `DegenerateSourceNeighbourhood = 6`, is emitted at the triangle. There is no uniform fallback.
- The CB-252 classifier maps it to Rejected (SquareMaps has no declines), and row 1103's pinned reason list is updated.
- Positive weights plus the convex square boundary keep the `ImageNotStrictlyPositive` certificate valid (Floater).
- Boundary, breakpoint and resource accounting are unchanged. No option field and no dead code.
- QD2 evidence covered only regions 1 and 7 and floating-point weights, so it does not transfer to regions 0 and 2–6. Rows 1112, 1083 and 1110 are the falsifiers.

### L2 Inherited impact census

- Byte-equal under N1/N2: 1040–1044, 1046–1049, 1052–1071, 1073–1082, 1084, 1087–1109, 1111.
- Log fields may differ, but PASS is required:
  - 1045: `minTwiceArea` and `maxDenominatorBits`.
  - 1050: `onSharedImageEdgeOrVertex` and `faceInterior`.
  - 1072: geometry fields.
  - 1083: expected 0/0/0. `faces=7270` and `pairsSharingVertex=29074` are exact, and `pruned+tested=26393741`.
  - 1086: `freeVertices` 21/20 and V/E/F 7272/14540/7270 are exact.
- Row 1110 is expected to change from RED to PASS, with a log equal to the derived PASS log `606af4b4…`.

### L3 Review rulings

- **R1, row 1051** is an authorized contract update, not weakening. The map now reads source points by design.
  - (i) Boundary positions are unchanged under the tamper.
  - (ii) Moving a chosen source corner adjacent to a free vertex changes at least one free position, or the map refuses with exactly `DegenerateSourceNeighbourhood`.
  - This is pre-registered. A RED is a derivation error.
- **R2, row 1085** is rebound to a test-side uniform-weight map for all 8 regions, built through the shared exact-solve helper. It is independently checked by `degree·p_v = Σ p_u`. All assertions from the complex onward, including `ASSERT_FALSE(implicated.empty())`, are unchanged. Its log is pre-registered byte-equal to TB213 under N1. Together with 1112 PASS, it forms the causal counterfactual.
- Stale "product's uniform weights" comments were corrected.

## Frozen identities

- **Diff:** `Architecture_M6_CP3_CB255_P13_Positive_Weight_Square_Map_Exact.diff`, sha256 `d74a9b0f836f896b66e66a760f74187fa5e4e3b7bb84f2bc45083cd790f07420`, 49,896 B, +570/−158, 4 paths. Blobs:
  - `RegionSquareMap.h` `a01b9097` → `286b718d`;
  - `RegionSquareMap.cpp` `f44c76bc` → `2e1ccb74`;
  - `RegionQuadMeshChain.cpp` `d88fd151` → `8ee69460`;
  - `tests/SurfaceCellTracingDisplayTests.cpp` `d5b97288` → `fc7b7b22`.
- **TSV:** `gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Full_Gate_Case_Manifest.tsv`, sha256 `606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22`, 1114 rows. The first 1112 lines are byte-equal to TB213 `7c0c94b7…`; new rows are 1112–1114. Membership is 1114 + 81 = 1195.
- **Manifest:** `gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md`, sha256 `605525381a45a5c2e42babe5b2d6c56b538d2521383bdd5f7b4e82e825259f23`.
- **New tests:**
  - `RegionQuadMeshChain.SphereChainMeshHasNoSelfIntersectingOrOpposedQuad`;
  - `RegionSquareMap.RefusesADegenerateSourceNeighbourhood`;
  - `RegionSquareMap.SourceFaceRowPermutationLeavesTheMapPositionsUnchanged`.

## Witnesses and falsifiers

How to read the results:

- **STOP on premise failure** or a square-map refusal on the sphere.
- **Weight hypothesis falsified (not the product):** row 1112 RED, row 1083 printing hits, or row 1110 RED with only geometry codes.
- **Derivation error (STOP):** row 1042, 1051, 1085, 1113 or 1114 RED; row 1110 RED with any authority code; any difference outside the pre-registered fields.
- **Cost STOP:** elapsed time over 600 s in `resources/<row>.time.txt`, exit 124, or the job ending before a verdict. The gate harness has no per-row timeout, so this is read from the time records. There is no rerun.
- **Unmeasured:** denominator growth (45–75 bits up to several hundred).

## Turn sequence

1. DEFN-P13-REGION-LIFT-VALIDITY COMPLETE.
2. CB-255 NEXT (compile-only, exact diff only), then TB-EXEC-214, then TB-REV-214.
3. DEFN-P13-REGION-LIFT-CERTIFICATE (fail-closed lifted-quad certificate, typed Rejected), then CB-256, TB-EXEC-215, TB-REV-215.
4. DEFN-P13-QUAD-LINEAGE (R5d).
5. DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a–e).
6. Hard-feature scope DEFN.
7. Isolation-seam sheet authority.
8. DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate).
9. Owner Certified-vs-D1.
10. 65D flip DEFN.
11. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## Carried

- The lifted-quad certificate goes to the next DEFN.
- R5(a)–(e), DR3, owner Certified-vs-D1, AF4 owner confirmation, the ORIENTATION move and REVIEW_TURN_POLICY §3.1 wording remain pending.

## Review verification

- The independent Haiku check passed 10/10. It covered:
  - hashes;
  - apply, reverse and post blobs;
  - TSV prefix, uniqueness and membership;
  - no libm or float in the weights, and strict positivity;
  - rows 1083, 1086 and 1110 bodies identical, and the 1085 tail identical;
  - row 1051 (i)/(ii);
  - classifier Rejected;
  - no plan IDs;
  - `-fsyntax-only` with 0 errors and identical warnings. This needs `-include iterator` for a pre-existing missing `<iterator>` include in `SourceChartTransitions.h:529`, which is not in the diff.
- `-fsyntax-only` is not compile evidence.
