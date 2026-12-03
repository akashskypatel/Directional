# M6-CP3-DEFN-P13-REGION-LIFT-CERTIFICATE — definition (2026-12-03 UTC)

## Situation

Slice 1 is defined and CB-256 is frozen. The turn was runtime-free: nothing was built or run, and `-fsyntax-only` is not compile evidence. The diff is stored, never applied. Authority: [TB-REV-214 adversarial review](Architecture_M6_CP3_TB_REV_214_Adversarial_Review_20261203.md) BG1–BG6.

## Design

### C1 Owner and predicates

- The QuadSupports stage (`locate_region_quad_vertices`) is the single writer of the lift. The new public `certify_region_quad_lift(support, V, F, sourceAuthority, workLimit)` runs per region after location and before seams and assembly.
- **Emitted representation (BG3), by identity.** The certificate evaluates `support.sourcePoints` with `evaluate_exact_source_point`, the same evaluator the mesh uses. Assembly copies those points into the emitted vertices and refuses `IdentifiedPointsDiffer` (CertifiedQuadComplexAssembly.cpp:273–310).
- **Predicates.**
  - `n_q` is the sum of the source-face normals of face-point corners.
  - `s_c = sign(((p_c − p_{c−1}) × (p_{c+1} − p_c)) · n_q)`, computed in exact GMP on double inputs with no tolerance.
  - All four positive certifies the quad.
  - The adjacent `(+,+,−,−)` pattern gives `LiftedQuadSelfIntersecting`, from the identity N0+N2 = N1+N3 = (p2−p0)×(p3−p1).
  - Anything else, including `n_q = 0`, gives `LiftedQuadNotPositive`.
- **Independence (BG4).** No code is shared with MeshValidator, SourceAuthoritativeMeshValidator or SurfaceMeshOptimizer.
- **Strict convexity is the production validity criterion, not a calibrated threshold.** The production pre-optimizer gate `validate_source_authoritative_final_surface_mesh` (RemeshPipeline.cpp:14998–15053) requires `nonConvex == 0`, `scaledJacobianMin > 0`, `inverted == 0` and `selfIntersecting == 0` (SurfaceMeshOptimizer.cpp:2933–2950). A8 alone has no convexity check.

### C2 Outcome

- New reasons: `LiftedQuadNotPositive = 8` and `LiftedQuadSelfIntersecting = 9`.
- `QuadVertexSupportFailure` gains a quad field.
- The classifier maps both new reasons to Rejected, and row 1103's QuadSupports list is updated.
- One work step per quad against `kRegionQuadSupportWorkLimit`. No budget constant change, no option field, no dead code.

### C3 Inherited rows

- All 1114 inherited rows are pre-registered byte-equal under N1/N2.
- H0 (every product quad has all four signs positive) is the runtime premise. If H0 fails, rows 1115 and 1097–1112 go RED with a lift reason. That falsifies the certificate hypothesis (STOP), not a derivation error.

### C4 Tests

- **1115:** all 8 product supports pass.
- **1116:** (i) region 1 quad 1166 and (ii) region 7 quad 269, each checked alone, are refused with a lift reason. (iii) The region-ordered uniform-map run is refused with a lift reason. The first refusal and the per-quad reasons are run-only receipts and are not asserted; they are printed before the assertions.
- **1117:** reversed corners give exactly `LiftedQuadNotPositive`.
- **1118:** swapping the last two corners gives exactly `LiftedQuadSelfIntersecting`. Each has a premise that the original quad passes.
- **Ruling R1:** first-refusal membership is not asserted, because it is not derivable from frozen data. A correct earlier refusal would turn it RED for the wrong reason.

### C5 Gate

- **TSV:** 1118 rows. The first 1115 lines are byte-equal to TB214 `606d8c9b…`; new rows are 1115–1118; membership is 1118 + 81 = 1199. The comparator is TB214 result `15686780617` under N1/N2.
- **Reading rules:**
  - A premise failure is STOP.
  - A RED on 1116 (i)/(ii) or on H0 falsifies the certificate hypothesis (STOP; no tolerance, no weakening).
  - A non-lift reason, a RED on 1103/1117/1118 past the premise, or any inherited byte difference is a derivation error.
  - A cost STOP is elapsed time over 600 s, exit 124, or the job ending before a verdict, with no rerun.

### C6 Later slices (defined, not frozen)

- **Slice 2:** non-adjacent pairs within one region, owned by QuadSupports after slice 1. It uses exact triangle-triangle tests on the same doubles, exact bounding-box pruning with one axis sorted, and each tested pair charged to the existing work limit. Its only new admission is O(quads) sort storage. Its witness is the uniform-map pairs 2337/2397, 2338/2397, 6154/6269, 6264/6269, 6266/6271 and 6270/6271.
- **Slice 3:** cross-region pairs are owned by A8, and their disposition belongs to the caller DEFN. There is no sphere witness, and nothing is frozen.

## Frozen identities

- **Diff:** `Architecture_M6_CP3_CB256_P13_Region_Lift_Certificate_Exact.diff`, sha256 `fe4ba56f0221c17f1ef94f91481c069437baef0013f9c763d5ed782714adb9bc`, 23,074 B, +314/−9. Blobs:
  - `RegionQuadMeshChain.h` `ffb43a65` → `852f8974`;
  - `RegionQuadSupport.h` `9fc79112` → `175c5420`;
  - `RegionQuadMeshChain.cpp` `8ee69460` → `0c738709`;
  - `RegionQuadSupport.cpp` `ac0b482f` → `611edf3b`;
  - `tests/SurfaceCellTracingDisplayTests.cpp` `fc7b7b22` → `5a952a10`.
- **TSV:** `gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Full_Gate_Case_Manifest.tsv`, sha256 `af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6`.
- **Manifest:** `gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Exact_Manifest.md`, sha256 `811587c137f2e71cbcfc4eb02718db32df3b6012bbaf89e5121cdb29844c0c7e`.

## Review verification

- The independent Haiku check passed on hashes; apply, reverse and blobs; TSV prefix, uniqueness and membership; certificate inputs and arithmetic; chain placement and classifier; tests; no plan IDs; the convexity citations; and the production gate.
- It found a new `-Wmissing-field-initializers` warning (RegionQuadSupport.cpp:35, new quad field). The author fixed it with `std::nullopt` and refroze. The re-check found 0 errors and identical warning sets (22/22/27) under `-std=c++20 -Wall -Wextra`. The project and CI set no `-Werror`.
- Certificate code and tests were re-verified on the final blobs. The author's earlier "3→3" warning claim used weaker flags; that correction is recorded.
- `-fsyntax-only` is not compile evidence.

## Review correction

TB-REV-213 AF1 equated row 1110's validator with the production pre-optimizer gate. That was only partly right. Row 1110 calls `validate_source_authoritative_surface_mesh`, the strict authority/geometry part. Production's gate `validate_source_authoritative_final_surface_mesh` additionally requires calibrated thresholds (SurfaceMeshOptimizer.cpp:2933–2950):

- approximation: quadToSource and sourceToOutput P95 ≤ 0.15, max ≤ 0.50;
- normal P95 ≤ 15°;
- field median ≤ 7.5° and P95 ≤ 15°;
- size P5 ≥ 0.5 and P95 ≤ 2.0;
- angle P5 ≥ 35° and P95 ≤ 145°;
- warpage and aspect;
- scaledJacobian P5 ≥ 0.20;
- nonConvex == 0.

The sphere chain mesh has never been measured against these. They are DESIGN §2.1 item-10 criteria, which the owner's Certified-vs-D1 decision governs. A measurement-only DEFN (receipts, no acceptance assertion) is inserted after TB-REV-215, to give the owner measured values.

## Turn sequence

1. CB-256 NEXT (compile-only, exact diff only), then TB-EXEC-215, then TB-REV-215.
2. DEFN-P13-SPHERE-CHAIN-PRODUCTION-GATE-CENSUS (measurement only).
3. CB-257 → TB-EXEC-216 → TB-REV-216, then DEFN-P13-REGION-PAIR-INTERSECTION (slice 2).
4. CB-258 → TB-EXEC-217 → TB-REV-217, then DEFN-P13-REGION-MAP-SCALING-CENSUS (BG1).
5. CB-259 → TB-EXEC-218 → TB-REV-218; a solve/precision DEFN only if needed.
6. DEFN-P13-QUAD-LINEAGE (R5d).
7. DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a–e, slice 3 disposition).
8. Hard-feature scope DEFN.
9. Isolation-seam sheet authority.
10. DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate).
11. Owner Certified-vs-D1, then the 65D flip DEFN.
12. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## Carried

- R5(a)–(e), DR3, BG1 scaling census, owner Certified-vs-D1 plus the AF4 confirmation, the ORIENTATION move, and REVIEW_TURN_POLICY §3.1 wording.
- `RegionQuadSupport.h:123` says "positions the mesh emits". This is true by identity and was left as is.
