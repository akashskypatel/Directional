# M6-CP3-DEFN-P13-REGION-MAP-BIT-COST-ADMISSION — definition (2026-12-04 UTC)

## Situation

DESIGN §10.2 requires every stage to consume a finite budget that bounds its total work. `map_region_to_unit_square` does not meet this (TB-REV-222 AR-B):
- its `WorkBudget` (`RegionSquareMap.cpp:17–29`) charges one unit per rational operation slot, whatever the size of the operands;
- the elimination charges at :329 and the back substitution at :342.

The solution's numbers grow by about 38 bits per free vertex, so that growth is forced (AR-A). As a result, `kRegionSquareMapWorkLimit = 2^30` admits solves whose cost has no bound.

This DEFN defines one size-aware charge, within the current DESIGN:
- the exact mean-value solve is unchanged;
- the positions are unchanged;
- the limit value is unchanged.

Only charges and refusals change.

**Base.** `78b0db5a1`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`; its parent is `3bda209d7`, and the commits differ only in STATUS.

**Runtime-free.** No build, link or run took place.
- The predictions come from an exact Python mirror of the map. Before predicting anything new, the mirror was calibrated against the six TB222 measured receipts.
- `-fsyntax-only` was used only as a patch sanity check; it is not compile evidence.

## Background

| Source | What it gives this DEFN |
|---|---|
| TB-REV-222 AR-A | Bits grow linearly for any exact solver. Ordering changes fill, not final size. |
| TB-REV-222 AR-B | The limit does not bound real cost (DESIGN §10.2). |
| TB-REV-222 AR-C | RegionQuadSupport has the same defect. It is a separate slice and is not touched here. |
| TB-REV-222 AR-D | Bounded-precision positions are an owner decision, not part of this DEFN. |
| TB-REV-222 AR-E | Dependence on vertex numbering is permitted by DESIGN §10.1. |
| TB-REV-222 AR-F | The positions do not depend on elimination order. |
| TB222 result `15855043626` (ZIP `0874e979…`) | 13/13 PASS. |

TB222's six census receipts and wall times:

| Order | Side | `work=` | Wall time |
|---|---|---|---|
| row | 4 | 398 | 0.00 s |
| row | 6 | 2,883 | 0.02 s |
| row | 9 | 23,112 | 0.24 s |
| hash | 4 | 434 | 0.00 s |
| hash | 6 | 3,416 | 0.02 s |
| hash | 9 | 27,429 | 0.46 s |

Rows 6 and 7 (the sphere chain) took 46.23 s and 83.29 s. Earlier inputs still in use:
- TB221 result `15834833236`, including row 1042 at 9.02 s;
- the sphere receipts of row 1045 and `SphereRegionFillTriangulation`.

## Assessment

### D1 The charge

**Size measure.** |w| is the limb count of w's numerator plus the limb count of its denominator (`mpz_size`; 64-bit limbs). The code reads it in O(1) before each operation. The zero rational has |0| = 1.

**Charge per operation.** Each exact sum, difference, product or quotient of u and v costs

  `operation_charge(u, v) = (1 + |u|)(1 + |v|)`.

This charge is spent **before** the operation runs.

**Where it applies.** Every rational operation of the three size-growing phases is charged, in program order:

| Phase | Operations charged |
|---|---|
| Elimination | the factor a/p; for every k ≥ column, the product f·p_k and then the difference a_k − (f·p_k); the same pair for each right-hand side. The `a − f·p` expression is split into a charged product and a charged difference, with the same exact value. |
| Back substitution | for every k > r, the product m_rk·x_k, then the running difference, for x and then for y; then the two quotients. |
| Certificate | per triangle, the seven operations of the orientation, in its own evaluation order: (b.x − a.x), (c.y − a.y), (b.y − a.y), (c.x − a.x), the two products, and their difference. |

**What stays at one unit per item, as at HEAD:**
- the breakpoint index;
- the boundary walk;
- the system's n² zeros;
- the weights, per triangle.

Their numbers come from the inputs, are not solve-grown, and are bounded by the double range. This limitation is named in D3.

**Removed charges.** The size-blind spends `n − column + 2` (:329), `n − r + 1` (:342) and 1 per certificate triangle (:361) are removed. The new charges replace them.

### D2 Why the charge bounds GMP's cost

GMP canonicalizes every rational result through a fixed sequence of integer operations, depending on the operation:

| Operation on u = a/b, v = c/d | Integer work GMP does |
|---|---|
| `mpq_mul` | gcd(a, d), gcd(c, b), four exact divisions, two products |
| `mpq_div` | the same, with c and d swapped |
| `mpq_add` / `mpq_sub` | gcd(b, d). If it is not 1, also: exact divisions, t = a·(d/g) ± c·(b/g), gcd(t, g), and a final division and product. |

Every operand of these integer steps is a numerator or denominator of u or v, or a quotient of them. The only exception is t, which satisfies |t| ≤ |u| + |v| + 1 and is paired only with g, where |g| ≤ min(|u|, |v|).

Each integer step costs at most a constant times the product of its operands' limb counts:
- a schoolbook product is |x|·|y|;
- an exact division is at most |x|·|y|;
- a Lehmer gcd costs one division, |x|·|y|, then hgcd2 steps of about 4|y| limb products per limb removed;
- GMP's Karatsuba, Toom and subquadratic gcd algorithms are cheaper still.

Summing the steps, an operation costs at most κ·(1 + |u|)(1 + |v|). The "1 +" terms cover the fixed overhead and the linear copies, including those for zero operands. So the total work charged bounds the total cost of these three phases, up to the constant κ.

**Measured scale (TB222, not a projection).** The two side-9 rows ran two solves each:
- row order: 0.24 s for 2 × 46,418,764 units = 2.59 ns per unit;
- hash order: 0.46 s for 2 × 90,948,797 units = 2.53 ns per unit.

At that rate, 2^30 units is about 2.8 s of this arithmetic. Every operation is charged at least 4 units, so its fixed overhead is covered too. The side-6 rows, whose operands are smaller, took at most 0.02 s for 2 × 1.67–2.07 M units: at most about 6 ns per unit, within the 10 ms timer resolution. So the unchanged limit now bounds these phases to seconds, where before it bounded nothing. The value 2^30 needs no change (the STOP on a different limit value does not fire).

### D3 Limits of the cost model

- **κ is not measured per operation.** The bound is up to a constant. The scale is the measured per-unit time above.
- **The unchanged one-unit charges stay size-blind**: breakpoints, boundary walk, n², weights, and the weight loop's right-hand-side sums. Their operands come from source doubles and boundary parameters, not from the solve. The cost per triangle is bounded by the double exponent range, a large constant, not by the solve.
- **The boundary half of the certificate stays uncharged**, as at HEAD: the side-parameter comparisons on boundary positions. Those positions are input rationals j/n_k.
- **Large operands are overcharged.** The charge is quadratic and GMP is subquadratic there. This errs in the safe direction: it refuses earlier, and never admits more work than charged.
- **Known nit, recorded only (the diff is unchanged).** `subtract_charged_product` copies the difference into `target` (`target = *difference;`) instead of moving it. That is an O(limbs) copy beside an O(limbs²) operation, so it does not affect the bound.
- **The bound covers this function only.** RegionQuadSupport reads the same positions with a size-blind charge (AR-C). It is the next slice and is not touched here.

### D4 Positions and outputs unchanged

The only arithmetic change is splitting `a - f*b` into `t = f*b` followed by `a - t`. In exact rational arithmetic this gives the same value. The orientation is evaluated in the same expression order.

**Nothing else changes:**
- the pivot search and `SingularSystem`;
- every result position and `freeVertices`;
- every failure reason except where `WorkLimitExceeded` occurs, including the triangle index of `ImageNotStrictlyPositive`.

`RegionQuadMeshChain` calls the map at the default limit (`RegionQuadMeshChain.cpp:164`). So while every sphere region stays admitted (D6), every downstream product and digest is byte-identical.

**Other tests.** Every other test that pins map work keeps its outcome:
- `RefusesEachTamperForItsOwnReason` (limit 1): the first breakpoint unit passes and the second is refused, as before.
- The resource-budget refusals (tests :4736–4746) are untouched.

### D5 Numbering dependence (AR-E)

The map assigns elimination rows in input vertex order (`RegionSquareMap.cpp:256–262`). The product numbers vertices by first appearance over fragments in `SourceFaceTopologyKey` order, which is canonical, so it depends on source-vertex numbering. The new charge inherits this dependence through fill and through operand sizes.

| Order | First refused census side | Charge there | Previous side's charge |
|---|---|---|---|
| Row | m = 14 (n = 169) | 1,782,037,562 | m = 13: 956,518,079 |
| Hash | m = 12 (n = 121) | 1,533,013,560 | m = 11: 783,730,269 |

At side 9 the hash charge is 1.96 times the row charge. The refusal boundary is deterministic and is a function of typed source identities, which §10.1 permits. It is stated here, not removed.

### D5b Admission consequence and carried obligation

**The limit value is unchanged, but what it admits changes.**

| | Old count | New charge |
|---|---|---|
| First refused census size, row order | n = 5,476 | n = 169 (m = 14) |
| First refused census size, hash order | n = 3,025 | n = 121 (m = 12) |

The old figures come from the census DEFN D2. At those sizes the solve could not finish in any practical time. The new boundary is about 2.8 s of arithmetic at the measured scale (D2).

**Consequence.** On this synthetic family, regions above roughly 100–170 free source vertices now refuse with `WorkLimitExceeded`. DESIGN §10.2 makes that refusal a disposition input. The admitted set only shrinks: the new charge is stricter, never weaker.

**Not observable on current fixtures.** This is a policy-relevant tightening. The sphere has at most 21 free vertices per region, and no other fixture reaches the map, so no current fixture can observe it.

**Storage.** Every limb the elimination and back substitution store is the result of a charged operation. A result of u and v has at most |u| + |v| + 1 ≤ (1 + |u|)(1 + |v|) limbs. The charge therefore also bounds the solve's arithmetic storage growth beyond the admitted n² system entries, up to a constant.

**Carried obligation, to DEFN-P13-DISPATCH-COMPONENT-CALLER.** Compare production region free-vertex counts against this boundary. If production regions exceed it, the owner must choose before 65D between:
- bounded-precision positions, which is a DESIGN Amendment 18 change;
- a different limit value.

Neither is decided here.

### D6 The sphere stays admitted: derived margin and pin

**Measured inputs.** These come from TB221 receipts:

| Region | n | Triangles | Vertices | Solution denominator bits |
|---|---|---|---|---|
| 0 | 18 | 194 | 178 | 761 |
| 1 | 21 | 200 | 181 | 413 |
| 2 | 3 | 84 | 83 | 136 |
| 3 | 15 | 188 | 175 | 636 |
| 4 | 3 | 84 | 83 | 49 |
| 5 | 18 | 194 | 178 | 790 |
| 6 | 18 | 194 | 178 | 747 |
| 7 | 20 | 198 | 180 | 391 |

**Bound.** Positions lie in [0, 1], so numerator limbs ≤ denominator limbs, and a solution coordinate has |x| ≤ 2⌈bits/64⌉ ≤ 26 limbs (region 5).

Let L bound every stored number. The bound then assumes the worst case at each step:
- dense elimination fill, every row below every pivot non-zero;
- the factor ≤ 2L and each product ≤ 3L;
- the certificate's differences ≤ 4L + 1;
- breakpoints at most 2B.

These give a charge bound per region (`sphere_bound.py`).

**One empirical input.** In the census mirror, the largest stored number is at most 1.97 times the largest solution coordinate, in all six rows and both orders. With L = 2 × solution limbs, the dense bound per region is:

| Region | Bound | Margin to 2^30 |
|---|---|---|
| 5 | 87,703,165 | 12.2× |
| 0, 6 | 74,859,069 | 14.3× |
| 3 | 43,088,220 | 24.9× |
| 1 | 31,884,641 | 33.7× |
| 7 | 29,708,662 | 36.1× |
| 2 | 1,317,110 | 815× |
| 4 | 168,374 | 6,377× |

**Tolerance.** Region 5, the tightest, is refused at 2^30 only if some stored number exceeds 183 limbs, 7.0× its solution size. It fits within 2^27 while every stored number is ≤ 64 limbs (2.5×).

**Pin.** The new test `RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit` maps all eight regions at 2^30/8. It asserts that each one is built and that the maps equal the default-limit maps. It turns the derived ≥ 8× margin into a runtime fact, and it fails if the charge ever drives a sphere region near the limit. The prediction is PASS.

**Open risk.** The only empirical input is the stored/solution ratio, measured on the census. If sphere intermediates exceed 2.5× the solution size, the pin fails first: a STOP, while the default limit still holds up to 7×.

### D7 Exact charges and mirror calibration

The mirror is an exact gmpy2 replay of the map on `grid_disc_inputs`: weights, rounding, elimination, back substitution and certificate. gmpy2 uses GMP's canonical mpq, so its limb counts are GMP's.

**Calibration.** The mirror's unit-per-operation counts and its receipts reproduce all six TB222 receipts byte for byte.

The new exact charges:

| Order | Side | HEAD count | New charge |
|---|---|---|---|
| row | 4 | 398 | 59,690 |
| row | 6 | 2,883 | 1,674,978 |
| row | 9 | 23,112 | 46,418,764 |
| hash | 4 | 434 | 64,031 |
| hash | 6 | 3,416 | 2,073,330 |
| hash | 9 | 27,429 | 90,948,797 |

**Declared charge redefinition, not a weakening.** Each census row still:
- maps at exactly its charge W;
- certifies;
- is refused for `WorkLimitExceeded` at W − 1.

Only the pinned W changes, to the size-aware value. Its receipt changes only in `work=`; every bit field is unchanged.

**Refusal witness.** `RegionSquareMapScaling.RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit`:
- Today's count is 226,563 units (the census closed form), so HEAD builds it and this test is RED at HEAD.
- The new charge is 1,782,037,562 units. The mirror refuses it during elimination after 1,073,716,311 units, on a 34,969-unit request with 25,513 units left.

### D8 Slice, predicted logs and cost cap

The slice TSV keeps the 13 CB-263 rows byte for byte and adds rows 14 (witness) and 15 (sphere pin).

**Comparison rule.** N1 removes only GoogleTest elapsed fields; N2 maps CRLF to LF. No other normalization is allowed.

**Predicted log relations:**

| Rows | Prediction |
|---|---|
| 1–5 | Byte-exact to TB222 rows 1–5 (they do not reach the map). |
| 6–7 | Equal to TB222 under N1/N2. Positions unchanged, sphere admitted. |
| 8–13 | Declared receipt change: TB222's log with `work=<HEAD count>` replaced by `work=<new charge>`, otherwise equal under N1/N2. |
| 14 | TB222 row 8's log, with its receipt line removed and the test name substituted (12 lines). |
| 15 | TB221 row 1042's log, with the test name substituted (346 lines). Same fixture accessors: `sphere_region_inputs`, `sphere_square_maps`, `map_sphere_regions`. |

All normalized hashes are in the manifest.

**Fixture trace (AR1).**
- Rows 14 and 15 print nothing themselves.
- Row 14 reaches no fixture.
- Row 15 reaches the sphere fixture and its 334 existing lines, as row 1042 does.

**Cost cap.** Each row must stay ≥ 10× below 600 s under a pessimistic rate of 26 ns per unit, ten times the slowest measured large-operand rate:

| Rows | Pessimistic time | Margin to 600 s |
|---|---|---|
| 8–13 | at most 2 × charge × 26 ns: 4.7 s for hash side 9 | 127× |
| 14 | fewer than 2^30 units before refusal: 27.9 s | 21.5× |
| 15 | fixture 9.14 s (TB221's slowest, rows 1042–1046) + at most 8 × 2^27 × 26 ns = 27.9 s; total 37.0 s | 16.2× |
| 6–7 | not modelled: inherited and unchanged, measured 46.23 s and 83.29 s | 13.0× and 7.2× on measured time |

Rows 6–7 are below 10× only because of the sphere-chain fixture, which this turn does not change. They have been in the slice since CB-263.

### D9 Untouched

The following are not changed:
- RegionQuadSupport;
- storage admission (`region_square_map_resources`, `QuadAssemblyResourceAdmission`);
- separation, the optimizer, validators, thresholds, A8 and TR5;
- the value of `kRegionSquareMapWorkLimit`;
- the weights and their 32-bit rounding;
- the map's construction and its certificate predicate.

No bounded-precision decision is made; that stays with the owner. No DESIGN or policy edit is needed: the change implements §10.2 as written.

## Recommendation

Freeze the CB-264 diff and the slice as given here. Run them in TB-EXEC-223 and judge the result in TB-REV-223. DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION should apply the same operation charge to RegionQuadSupport.

**DEFN-time STOPs.** None fired:
- no position or output changes;
- no sphere region is refused (derived ≥ 12× margin, pinned at 8×);
- no DESIGN edit is needed;
- the mirror is verified against all six receipts;
- the limit value is unchanged.

**TB-EXEC-223 STOP conditions (pre-registered):**
- any row RED, ABNORMAL or timed out;
- rows 1–5 not byte-exact;
- rows 6–7 or 15 not N1/N2-equal to their comparator;
- rows 8–13 differing anywhere but the declared `work=` value, or that value differing from D7;
- row 14 not refused, or its log differing from the prediction.

Elapsed times are information, never a criterion.

**Carried.**
- **D5b obligation:** DEFN-P13-DISPATCH-COMPONENT-CALLER compares production region free-vertex counts with the new refusal boundary (about 121–169 free vertices on the census family). If production regions exceed it, the owner chooses before 65D between bounded-precision positions (DESIGN Amendment 18) and a different limit value.
- The next full gate registers the 6 census tests and the 2 new tests (membership 1215 → 1223).
- The product change reaches every sphere map and chain row of the full gate. Their byte-identity is argued in D4, and only rows 6–7 and 15 measure it in this slice.

### NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-264-P13-REGION-MAP-BIT-COST-ADMISSION
Owner: implementation; compile only; exact product+test diff.
Authority: Architecture_M6_CP3_DEFN_P13_Region_Map_Bit_Cost_Admission_20261204.md; gates/Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Exact_Manifest.md (later-turn hashes).
Do: verify Architecture_M6_CP3_CB264_P13_Region_Map_Bit_Cost_Admission_Exact.diff sha256 3372016327993e5fce8e06bb0258009a01f7befed3086d9c7deb56136f61f221 and pre-blobs include/directional/geometry/RegionSquareMap.h 286b718ddce3d3cc86ba83fdd1f4296cbb79d274, src/geometry/RegionSquareMap.cpp 2e1ccb7493d27cd24818f62a301a881cec48c352, tests/SurfaceCellTracingDisplayTests.cpp 953cfcdfcd8e9c1aa3300aab008197d582465998; git apply; confirm post-blobs fd5cc90f5a6212a432cf5088a1d5e5959c948a04, 63a40ff1b208187630ed821db93eee90f38c7aba, 2f2c46f5ba54acf072b63ce8b85bd7b353ebca4a (+12/-2, +90/-19, +52/-13); compile the CB-258 target set under CI flags (GMP/GMPXX, runtimeExecution=false); commit exactly the diff.
STOP: any hash, blob, apply or compile mismatch; any change beyond the diff.
Do not: run tests or gates; edit the diff, tests, TSV or manifest; touch RegionQuadSupport, storage admission, separation, optimizer, validators, thresholds, A8, TR5 or the limit value.
Then: M6-CP3-TB-EXEC-223-MAP-BIT-COST-SLICE -> M6-CP3-TB-REV-223 -> DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION (same model, RegionQuadSupport) -> its CB/TB/REV -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner, in parallel: route B; bounded-precision map positions.
```

## Frozen identities

| Item | Repo path | SHA-256 | Pre → post blob |
|---|---|---|---|
| CB-264 diff | `.agents/Directional/Architecture_M6_CP3_CB264_P13_Region_Map_Bit_Cost_Admission_Exact.diff` | `3372016327993e5fce8e06bb0258009a01f7befed3086d9c7deb56136f61f221` (14,189 B) | — |
| Header | `include/directional/geometry/RegionSquareMap.h` | `ee132e40…` → `312fc814…` | `286b718d…` → `fd5cc90f…` |
| Map source | `src/geometry/RegionSquareMap.cpp` | `c24c0fce…` → `cf880193…` | `2e1ccb74…` → `63a40ff1…` |
| Tests | `tests/SurfaceCellTracingDisplayTests.cpp` | `334f373d…` → `a9ea0f0a…` | `953cfcdf…` → `2f2c46f5…` |
| Slice TSV | `.agents/Directional/gates/Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Slice_Case_Manifest.tsv` | `9463082e7bd0563e9b69d9ea1342221d0b1446e0d6fbf5d27539658bba2b1b87` (3,011 B, 15 rows) | — |
| Full hashes, receipts, predicted logs, mirror | `.agents/Directional/gates/Architecture_M6_CP3_CB264_TB223_Region_Map_Bit_Cost_Admission_Exact_Manifest.md` | listed in that manifest | — |
