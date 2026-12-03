# M6-CP3-TB-REV-213 — adversarial review (2026-12-03 UTC)

## Verdict

I accept the TB-EXEC-213 evidence and the TB-REV-213 evidence checks: row 1110 RED, row 1111 PASS, the 1111-row gate not accepted, and the TB212 1109-row selector remaining authoritative. I reject TB-REV-213's classification of the RED and its successor. Its NEXT_TURN, M6-CP3-DEFN-P13-QUAD-LINEAGE, is superseded by M6-CP3-DEFN-P13-REGION-LIFT-VALIDITY.

## Findings

**AF1 — The RED is the open product defect OO4, not only a falsified hypothesis.** The four issues (SelfIntersectingFace 2367, 6338, 2397; FlippedFace 6338) are all in the QD1 implicated set {2337, 2338, 2367, 2397, 6154, 6264, 6266, 6269, 6270, 6271, 6338}. That set comes from the accepted rows 1083/1085 on the same pinned sphere (2 quad hits, 6 pair hits, 1 opposed normal; TB-REV-204/205). The production pipeline runs the strict validator on the completed component mesh before the optimizer (src/pipeline/RemeshPipeline.cpp:14996–15001) and fails the component NotProductionReady at stage "completion" (:15046–15053). The optimizer is never reached. TB-REV-213's statements "no product defect" and "falsifies the hypothesis, not the product" are corrected: this chain mesh would be rejected by production.

**AF1-own — Review derivation error (mine).** The sphere final-validation DEFN froze row 1110's acceptance hypothesis without checking the accepted rows 1083/1085 for the same witness, which already falsified it. The RED was predictable, so CB-254/TB-EXEC-213 re-measured a known defect. The NEXT_TURN wording "row 1110 RED past premises falsifies the hypothesis, not the product" was mine and is wrong. Row 1110's pre-optimizer scope was correct: it matches the production strict gate at :14996. Row 1111's F1–F4 results stand.

**AF2 — The trajectory is mis-ordered.** Wiring a caller, or deciding quad lineage, for a producer whose only witness production rejects before the optimizer yields no admissible output. The "post-optimizer outcome" is moot. The optimizer has no untangling: SurfaceMeshOptimizer.cpp:2454–2458 and :1815–1843 only reject trial steps that invert, and require complete authority (:2524–2537). The production strict path requires zero inverted and zero self-intersecting faces (:2947–2948). OO4 is now on the critical path ahead of R5(a)–(e).

**AF3 — Contract gap in A4: the chain certifies only the parameter domain.** The square map builds a uniform Laplacian (src/geometry/RegionSquareMap.cpp:193–222: diagonal = degree, off-diagonal = −1), solved exactly onto the unit square. Its only orientation certificate is the triangle image in the parameter domain (:271–281, ImageNotStrictlyPositive). The lift from the parameter domain to the source surface (each quad vertex located in the square-map triangle image and composed into a canonical exact source-face point, RegionQuadSupport.cpp:176–205; 3D position evaluated from that point in AssembledQuadMeshGeometry.cpp:50–80) has no orientation, self-intersection or Jacobian certificate. The search was grep-based over RegionQuadMeshChain.cpp, CertifiedQuadComplexAssembly.cpp and AssembledQuadMeshGeometry.cpp, and that negative is recorded as UNVERIFIED beyond the grep. So the chain returns Produced for regions whose lifted quads production rejects. Under DESIGN §6.5 a producer commits only what it establishes, and §4.9 keeps injectivity and quality as separate mechanisms with no optimizer rescue. QD2 evidence: positive source-metric (mean-value) weights on regions 1 and 7 removed the measured hits (2/6/1 → 0/0/0) with V/E/F unchanged. That evidence is only for the pinned sphere and is not a general proof.

**AF4 — OO4 elimination is not owner-tier-gated (routing correction to TB-REV-205).** The production strict gate hard-rejects inversion and self-intersection before the optimizer. D1 machinery does not exist, and the validator may not be weakened. Removing inverted or self-intersecting output is therefore required under both D0 and D1. Only the calibrated item-10 thresholds (angle, aspect, alignment) remain owner-gated. This does not decide the tier. The owner is asked to confirm that self-intersection and inversion are not D1-eligible quality misses. Not blocking.

**AF5 — Carried.** Aggregate remap of outputQuadSourceFaces UNVERIFIED. No existing test runs a pure-quad completion mesh through optimizer then final validator (only SurfaceMeshOptimizerPhase22Tests.cpp:760–790, a one-quad fixture). R5(a)–(e), DR3, Certified-vs-D1, ORIENTATION move and REVIEW_TURN_POLICY §3.1 wording remain pending.

## Realigned sequence

1. DEFN-P13-REGION-LIFT-VALIDITY (freezes slice 1 only).
2. CB-255 (positive-weight square map, exact diff), then TB-EXEC-214, then TB-REV-214.
3. DEFN-P13-REGION-LIFT-CERTIFICATE (fail-closed lifted-quad certificate, typed Rejected), then CB-256, TB-EXEC-215, TB-REV-215.
4. DEFN-P13-QUAD-LINEAGE (R5d).
5. DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a–e).
6. Hard-feature scope DEFN.
7. Isolation-seam sheet authority.
8. DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate).
9. Owner Certified-vs-D1.
10. 65D flip DEFN.
11. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

Weights come first because a fail-closed certificate added before the fix would turn every inherited row that asserts the sphere chain is Produced RED.
