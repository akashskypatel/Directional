# CB-256 exact manifest and TB-EXEC-215 contract (2026-12-03 UTC)

Authority:
- the region lift certificate definition (this turn, slice 1 only);
- TB-REV-214 adversarial review BG1–BG6;
- TB-REV-214 independent review;
- TB-REV-213 adversarial review AF3;
- DESIGN §4.9, §6.5, §9.

CB-256 is Code + Build only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch. Do not adapt.

Base: HEAD `fefbe64ac`. Its code is identical to `9903f3199`; only STATUS differs between them. CB-255 is applied.

## `M6-CP3-CB-256-P13-REGION-LIFT-CERTIFICATE`

Diff `Architecture_M6_CP3_CB256_P13_Region_Lift_Certificate_Exact.diff`: SHA-256 `fe4ba56f0221c17f1ef94f91481c069437baef0013f9c763d5ed782714adb9bc`, 23,074 B, +314/−9, five paths.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `include/directional/geometry/RegionQuadMeshChain.h` | `ffb43a65` | `852f8974` | `45f01bb745cec06d035e37155c7d8b20016f8ef28c1dfda6f7abfd1539d404f1` |
| `include/directional/geometry/RegionQuadSupport.h` | `9fc79112` | `175c5420` | `ad3d6030dee86e9b8a28a04dc703e8946ac329d138e49e909bb909b47c6ada55` |
| `src/geometry/RegionQuadMeshChain.cpp` | `8ee69460` | `0c738709` | `b45161bad127748f6e7a25add13868e8d640ad6195e01c81de07185f6157cd53` |
| `src/geometry/RegionQuadSupport.cpp` | `ac0b482f` | `611edf3b` | `ecb4c42a4845279a3d9973ff5f0eed8179e3811427409b7c2b9cebc1844defb5` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `fc7b7b22` | `5a952a10` | `57ddc217680b6197b1f499ac562ed8501938ac2aa667236c19081277d03ec9e1` |

**Product.**

New public function `certify_region_quad_lift(support, sourceVertices, sourceFaces, sourceAuthority, workLimit = kRegionQuadSupportWorkLimit)` in `RegionQuadSupport`. For local quad q, with corners c = 0..3 in disc order (indices mod 4):
- **Corner positions.** `p_c = evaluate_exact_source_point(V, sourcePoints[corner c])`, read as exact rationals.
  - These are bit-identical to the positions `assembled_quad_mesh` emits. Assembly copies each support point into its global vertex (`IdentifiedPointsDiffer` otherwise), keeps each disc quad's corner order, and the evaluator is a pure function of (V, point).
- **Source support normal.** `n_q` = Σ, over the corners whose point is a face point, of that face's normal `(b−a)×(c−a)`, with a, b, c taken in the face's source row order (`row_for_topology`). The row's vertices must equal the face key.
  - An edge point or a vertex point adds nothing.
- **Corner signs.** `s_c = sign(((p_c − p_{c−1}) × (p_{c+1} − p_c)) · n_q)`.
- **Arithmetic.** Exact GMP throughout: no tolerance, no libm, no floating-point operation in a sign.

Verdict for each quad:
- **Certified** when every `s_c > 0`.
- **`LiftedQuadSelfIntersecting` (9, "lifted-quad-self-intersecting")** when all `s_c ≠ 0` and the signs are two cyclically adjacent positives and two adjacent negatives. This holds exactly when two opposite edges of the projection along `n_q` cross properly.
- **`LiftedQuadNotPositive` (8, "lifted-quad-not-positive")** in every other failing case: a flipped, reflex or degenerate corner, including `n_q = 0`.

Other behaviour:
- Quads are checked in disc order, charging one work step each. The first refusal is returned with `region` and the new field `QuadVertexSupportFailure::quad`.
- Allocation is O(1); there is no admission or budget change.
- `InputMismatch` is returned for a malformed support, an unevaluable point, or a face with no matching row. `WorkLimitExceeded` is reused.

**Why strict convexity.** Requiring all four corner signs to be positive is the production validity criterion, not a quality threshold:
- **The production gate requires it.** The pre-optimizer gate is `validate_source_authoritative_final_surface_mesh` (`RemeshPipeline.cpp:14998–15053`). Its acceptance (`SurfaceMeshOptimizer.cpp:2933–2950`) requires `nonConvex == 0`, `scaledJacobianMin > 0`, `inverted == 0` and `selfIntersecting == 0`. `nonConvex` counts quads that are not convex against a local source normal (`:2721–2734`).
- **A8 alone does not check it.** The A8 strict validator (`SourceAuthoritativeMeshValidator`) checks no convexity, so A8 acceptance (row 1110) does not by itself imply this criterion.
- **No calibrated threshold is encoded.** The certificate encodes none of the angle, aspect, warpage, Jacobian P5, size, field or approximation thresholds; those remain owner-gated.
- **Independent of the gate's code.** The certificate does not call or copy `evaluate_surface_quad_quality` or any optimizer or validator code; only the criterion is shared.

The chain runs the certificate inside the QuadSupports stage, right after each region's `locate_region_quad_vertices`:
- A refusal fails the chain at `QuadSupports`, carrying the reason name and the region.
- The classifier maps it to Rejected, because QuadSupports has no declines.
- Neither parameter-domain positions nor any validator code is read.

**Tests.**
- **Row 1103:** the QuadSupports reason list gains `lifted-quad-not-positive` and `lifted-quad-self-intersecting`. This is the only pinned enumeration of these reasons, built by `emitted_reason_names` over 0–255.
- **Four tests appended:**
  - `EverySphereSupportPassesTheLiftedQuadCertificate` (positive);
  - `UniformWeightLiftIsRefusedAtACensusQuadHit` (negative witness; it asserts that each census quad, checked alone, is refused with a lift reason, and that the region-ordered run is refused with a lift reason somewhere);
  - `RefusesAReversedLiftedQuadAsNotPositive` and `RefusesABowTieLiftedQuadAsSelfIntersecting` (synthetic).

**Check.** The diff passes `git apply --check`, applies to the five post blobs, and reverse-applies to a clean tree. `git diff --check` is clean and there are no plan IDs in the code.

**Warning flags.** The project sets no warning flags. `CMakeLists.txt`, `cmake/*.cmake` and `tests/CMakeLists.txt` add only `/bigobj` (MSVC) and `cxx_std_20`, and there is no `CMakePresets.json`. CI (`agent-compile-reusable.yml`, ubuntu-24.04 default compiler) configures `-DCMAKE_BUILD_TYPE=Release` with no `CMAKE_CXX_FLAGS`, no `-Werror` and no `COMPILE_WARNING_AS_ERROR`.

**Aggregate initialization.** `QuadVertexSupportFailure` is brace-initialized in one place only, the `refused` helper in `RegionQuadSupport.cpp`. It sets `quad` explicitly to `std::nullopt`. No test brace-initializes the struct.

`-fsyntax-only` reports 0 errors with identical warning multisets, line numbers stripped:
- Setup: Homebrew clang, `-std=c++20 -O3 -DNDEBUG -Wall -Wextra` (the Release defines plus `-Wall -Wextra`), `-include iterator`, on both sides.
- Warning counts (base→post):
  - RegionQuadSupport 23→23;
  - RegionQuadMeshChain 23→23;
  - CertifiedQuadComplexAssembly 23→23;
  - AssembledQuadMeshGeometry 23→23;
  - SeamReciprocityCertificate 23→23;
  - QuadAssemblyResourceAdmission 23→23;
  - RegionSquareMap 23→23;
  - test TU 28→28.
- All of these warnings come from existing headers (DCEL.h, TriMesh.h, ENumberGMP.h, gmpxx.h, SurfacePoint.h, TriangularReachSolver.h, and PCFaceTangentBundle.h in the test TU). The extra base warning against the independent count of 22 is `-Wunused-but-set-variable` on `hasDiag`, which appears under `-DNDEBUG`.
- Negative control: reverting the `quad` initializer reproduces `RegionQuadSupport.cpp:35: missing field 'quad' initializer [-Wmissing-field-initializers]`.
- Correction: an earlier revision reported 3→3 and 8→8. Those counts used flags without `-Wall -Wextra` and missed this warning.

This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Full_Gate_Case_Manifest.tsv`

- 1118 rows, 1119 lines, 172,925 B. SHA-256 `af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6`.
- The first 1115 lines are byte-identical to TB214 `606d8c9b…4f22`.
- New rows: binary `directional_compiled_api_tests`, identity prefix `defn-region-lift-certificate:`, GUARD, PASS:
  - 1115 `RegionQuadSupport.EverySphereSupportPassesTheLiftedQuadCertificate`
  - 1116 `RegionQuadSupport.UniformWeightLiftIsRefusedAtACensusQuadHit`
  - 1117 `RegionQuadSupport.RefusesAReversedLiftedQuadAsNotPositive`
  - 1118 `RegionQuadSupport.RefusesABowTieLiftedQuadAsSelfIntersecting`
- RR4 holds: ids equal line positions, and identities and (binary, filter) pairs are unique. There is no overlap with the deferred ledger v5 `fd433f54…` (81).
- Membership: 1118 + 81 = **1199**.

## `M6-CP3-TB-EXEC-215`

The comparator is TB214 result `15686780617`, under N1 (GoogleTest timing fields) and N2 (CRLF) only.

**Byte-equal rows (N1/N2), PASS: all 1114 inherited rows.** This includes:
- 1103, whose list edit prints nothing;
- the chain rows 1097, 1098, 1101, 1102, 1105–1112, which run the certificate inside the chain;
- the receipts 1045, 1050, 1072, 1083, 1085 and 1086, which do not call the certificate.

No inherited log field may change. The chain's products are unchanged whenever the certificate passes, and no inherited row prints a support failure field.

**New rows:**
- **1115, 1117, 1118 print nothing.** Each expected log is TB214 row 1051's raw log (same suite, prints nothing) with the test name replaced, equal under N1/N2.
- **1116: PASS.** Its log is row 1051's template plus three receipt lines, printed before any assertion and inserted before the OK line:
  - `UniformLiftFirstRefusal region=<r> <reason> quad=<q>`
  - `UniformLiftCensusQuad region=1 localQuad=1166 <reason> quad=0`
  - `UniformLiftCensusQuad region=7 localQuad=269 <reason> quad=0`
- **1116 asserts:**
  - (i) (region 1, quad 1166) checked alone is refused with a lift reason (`lifted-quad-not-positive` or `lifted-quad-self-intersecting`), at quad 0 of the one-quad support;
  - (ii) the same for (region 7, quad 269);
  - (iii) the region-ordered run over the uniform maps (each region located, then certified in plan order 0..7, quads in disc order, as the chain does) is refused with a lift reason, naming some region and quad.
- **Receipt fields only a run can give** (pre-registered, not asserted):
  - `<r>` and `<q>` of the first refusal, and its `<reason>`. The first refusal is not derivable: a correct refusal may come earlier, for example a reflex uniform-map quad in region 0 or a region 1 quad before 1166 (and within region 7, quad 202, face 6271, precedes 269). Frozen data hold no coordinates for the certificate's predicate. If (i) holds, the first refusal is in region 0 or region 1.
  - The two per-quad `<reason>` values. Each is one of the two lift reasons, by (i) and (ii).
- **Why the per-quad expectation is a hypothesis, not a derivation.** The validator (Newell-plane bow-tie, tolerance 1e-9) and the census (vector area against interpolated normals) flagged both quads, but they use different predicates from the certificate's. A Newell-plane bow-tie does not imply refusal along `n_q`. Supporting evidence, not proof: both quads have a vector area far below their corner scale, and since `N0 + N2 = N1 + N3 = D`, they could pass only if every corner normal were nearly perpendicular to `n_q`.

**Pass rule.** All 1118 rows PASS. Byte-equal rows have zero tolerance.

**Reading results:**
- **Premise or fixture failure:** STOP, route to Review, not hypothesis evidence. This covers:
  - an input or chain ASSERT;
  - a uniform map or uniform location failing in 1116 (1085 PASS established that both reach the certificate);
  - no all-face-point quad in region 0 for 1117/1118.
- **Certificate hypothesis falsified, not the product.** Route to Review and the certificate DEFN. No tolerance, no weakening.
  - On the **product (H0):** 1115 RED, or any chain row RED with a QuadSupports lift reason. The certificate refuses a lift that A8, the census and 1072 accept: a reflex corner, the face-only `n_q`, or `n_q = 0`. The 1115 message names the region and quad.
  - On the **uniform lift:** 1116 RED on (i) or (ii), meaning 1166 or 269 is certified. The certificate then fails to catch a defect the validator and census already flagged. This is a STOP, with no tolerance and no weakening. (iii) follows from (i): each quad's verdict depends only on that quad, so if 1166 is refused alone, the region-ordered run is refused in region 1 or an earlier region. The only way (iii) can fail while (i) holds is an earlier refusal with a non-lift reason, which is a derivation error.
- **Derivation error (STOP, correct the derivation, never weaken the test):**
  - 1103 RED;
  - 1117 or 1118 RED after their premise ASSERT passes;
  - a non-lift reason anywhere in 1116 (per-quad or region-ordered), for example `InputMismatch`;
  - any inherited byte-equal row differing.
- **Cost STOP:**
  - The harness has no per-row kill in gate mode, so elapsed time over 600 s in `resources/<row>.time.txt` (`/usr/bin/time -v`), `HARNESS_TIMEOUT 600s` or exit 124, or the job ending before a verdict is STOP, not evidence. There is no retry or rerun.
  - **New work:** four exact evaluations, up to four row lookups and about 70 exact operations per quad, on double inputs. Bit sizes are bounded apart from the point evaluation, which the mesh already performs once per vertex.
  - **Where the cost lands:** rows 1097–1112 and 1115–1118. The new rows reuse the support composition of rows 1050 and 1085, which are below 600 s in TB214.

**Not frozen (defined only):**
- slice 2, intra-region non-adjacent pairs;
- slice 3, cross-region pairs owned by A8.

**Not allowed:** validator, optimizer, pipeline, dispatch or admission changes; pair checks; changes to map weights or precision; a caller or option field; a tier decision; promotion.
