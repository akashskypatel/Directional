# M6-CP3-TB-REV-214 — adversarial review (2026-12-03 UTC)

## Verdict

I accept the TB-EXEC-214 evidence and the TB-REV-214 acceptance of the frozen 1114/1114 gate. Row 1110 PASS and row 1083 at 0/0/0, with the 1085 uniform-map counterfactual, discharge AF1/AF2 for the pinned sphere. I reject two parts of TB-REV-214: its cost classification, and the scope of its successor. The successor keeps its name, M6-CP3-DEFN-P13-REGION-LIFT-CERTIFICATE, but is narrowed to slice 1.

## Findings

**BG1 — The cost increase is attributable to CB-255, and it exposes a scalability risk.**

- TB-REV-214 calls TB214-COST "non-stable, cause unknown". Its own split contradicts that. The CP2 control rows rose +26.41% and the pre-map prefix +26.95%, which gives the runner-speed baseline. The rows from the map onward rose +251.25%, and CPU time (+134%) tracks wall time. The excess is concentrated where CB-255 acts. It matches the pre-registered denominator growth (75/46/11/67/10/71/73/45 → 761/413/136/636/49/790/747/391 bits).
- The deeper issue is in the solve itself. RegionSquareMap solves a dense n×n exact system (RegionSquareMap.cpp:264–267, :330, :342). Its WorkBudget charges one unit per rational operation whatever the operand size (:16–27; limit 2^30, RegionSquareMap.h:76). The work ledger therefore does not bound the bit-size cost.
- The sphere's regions have at most 21 free vertices. Production regions (Vase, Bunny) will have orders of magnitude more, and dense exact elimination on numbers of several hundred to thousands of bits may be infeasible there.
- This is not a DESIGN §10.2 violation, since operation counts stay finite. It is a feasibility risk that must be measured before the caller DEFN. It pre-existed CB-255 under uniform weights, and CB-255 worsened it by about 10× in bits.

**BG2 — The certificate NEXT_TURN is monolithic.** It bundled three obligations with different owners:

- (1) per-quad lifted predicates owned by one region;
- (2) non-adjacent pair intersection within one region;
- (3) intersections across regions.

Cross-region pairs have no single-region writer. Their owner is A8 (the independent final validator, which already exists); the region producer issues no certificate for them, and the caller DEFN handles their disposition. Slices 1 and 2 matter because DR4 region-granular dispatch needs the region producer to detect its own failures; otherwise A8 rejects the whole mesh. Split into slice 1 → slice 2. Slice 3 gets an ownership definition only.

**BG3 — The certificate must certify the emitted representation.** Row 1072 reports doubleArithmeticDiffers 11541, meaning exact and double evaluations of the emitted geometry diverge widely. A certificate computed on exact source points could pass while the emitted double mesh fails A8. The certificate must evaluate the same double positions that are emitted (AssembledQuadMeshGeometry.cpp:50–80), or prove that rounding preserves each predicate.

**BG4 — Independence (DESIGN §9).** The producer certificate must not reuse the final validator's decision procedures (MeshValidator.h quad_self_intersects / orientation; SourceAuthoritativeMeshValidator.cpp:1336–1400), and the validator must not call the certificate. Only shared primitive types are allowed. Otherwise A8 acceptance stops being independent evidence.

**BG5 — A non-vacuous negative witness already exists.** The test-side uniform map (the row 1085 helper) gives positive parameter-domain maps through public stages, and its lifted output is known to be invalid. Row 1085 binds face 2367 to region 1 local quad 1166 and face 6338 to region 7 local quad 269, which is the opposed normal plus a quad self-intersection. The 6 pair hits fall within regions 1 and 7. Slices 1 and 2 therefore have frozen witnesses. Slice 3 has no witness on the sphere, so nothing can be frozen for it.

**BG6 — Correction to my DEFN wording.** The REGION-LIFT-VALIDITY DEFN L1 says the weights come from "exact source positions". They actually come from double evaluations of the exact source points, converted exactly to GMP rationals (TB-REV-214 is correct). This is still deterministic on the measured platform. Cross-platform determinism is not measured, because CI is Linux only; carried.

**Carried:** the TB-REV-214 carried list (AF3–AF5, R5 a–e, DR3, AC2/SA3/UU1/HH2, YY4/YY5, O53/HH1, GG3, O50, O41), and the owner items (Certified-vs-D1, the AF4 confirmation, the ORIENTATION move, REVIEW_TURN_POLICY §3.1).

## Realigned sequence

1. DEFN-P13-REGION-LIFT-CERTIFICATE (slice 1: per-quad) → CB-256 → TB-EXEC-215 → TB-REV-215.
2. DEFN-P13-REGION-PAIR-INTERSECTION (slice 2) → CB-257 → TB-EXEC-216 → TB-REV-216.
3. DEFN-P13-REGION-MAP-SCALING-CENSUS (BG1, test-only receipts) → CB-258 → TB-EXEC-217 → TB-REV-217; then a solve/precision DEFN only if the census requires it.
4. DEFN-P13-QUAD-LINEAGE (R5d).
5. DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a–e, slice 3 disposition).
6. Hard-feature scope DEFN.
7. Isolation-seam sheet authority.
8. DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate).
9. Owner Certified-vs-D1.
10. 65D flip DEFN.
11. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-REGION-LIFT-CERTIFICATE
Owner: definition only, runtime-free; slice 1 only (per-quad lifted predicates owned by one region).
Authority: Architecture_M6_CP3_TB_REV_214_Adversarial_Review_20261203.md (BG1-BG6); Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md; Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md (AF3); DESIGN §4.9, §6.5, §9.
Do: define the per-quad lifted certificate: (a) quad orientation against its source support normal (opposed-normal/flip family), (b) per-quad self-intersection; evaluated on the emitted double positions (BG3) or with a proof that rounding preserves each predicate; implemented independently of the A8 validator decision procedures (BG4). Choose the single-writer stage that owns lifted geometry; define a typed Rejected reason naming region and local quad, its classifier mapping (Rejected), and O(quads) work charged within existing admission (no budget constant change). Freeze one exact diff (CB-256), compile-only gate and immutable TSV/manifest. Positive controls: sphere chain Produced; 1110/1112 PASS unchanged. Negative controls: the test-side uniform maps (row 1085 helper) through public stages reject with the new reason at region 1 local quad 1166 (face 2367) and/or region 7 local quad 269 (face 6338), with exact first-failure pre-registered from frozen data; plus a synthetic flipped quad. Pre-register every inherited log change. Define, but do not freeze: slice 2 (intra-region non-adjacent pairs; witness = uniform-map pair hits in regions 1/7) and slice 3 ownership (cross-region pairs owned by A8; disposition in the caller DEFN).
STOP if the negative witness cannot reach the guard, the certificate would be inferred from parameter positivity, emitted-representation validity cannot be established, it would reuse validator decision procedures, an inherited change cannot be pre-registered, or it needs a validator/optimizer/DESIGN/tier/wiring change.
Do not: add the pair-intersection check, change map weights/precision, wire a caller, decide the tier, promote CP3/497/D0/H4/V5.
```
