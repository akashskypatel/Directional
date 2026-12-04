# M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION — definition (2026-12-04 UTC)

## Situation

DESIGN §10.2 requires every stage to consume a finite budget that bounds its total work. `locate_region_quad_vertices` and `certify_region_quad_lift` do not meet this (TB-REV-222 AR-C, TB-REV-223 AS-1/AS-2):
- each has its own `WorkBudget` (`RegionQuadSupport.cpp:19–31`) against `kRegionQuadSupportWorkLimit = 2^30`;
- each charges one unit per item (schedule side, triangle, (quad vertex, triangle) pair, breakpoint, search step, quad), whatever the size of the exact numbers it works on.

This DEFN was asked to:
1. census every exact operation on map- or disc-derived operands;
2. derive each sphere region's charge under the map's size-aware unit;
3. then freeze either the charge (≥ 8× margin) or a location-work reduction first.

**Outcome: STOP (operand sizes absent from executed logs).** A census slice is frozen in place of a charge.
- The executed logs give the disc positions exactly (by mirror) and the map positions only as a per-region maximum.
- Under those facts, every large sphere region's location charge lies somewhere between 60× below and 5× above 2^30. The 8× line (2^27) falls inside that range (D3).
- So neither branch (a) nor branch (b) can be derived.
- What this DEFN freezes instead is the pre-registered fallback: one test-only receipt census slice, CB-265, that measures the missing sizes and the exact charges (D5–D7).

**Base.** `8398f2156`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`; it differs from `01f9dbcba` only in STATUS.

**Runtime-free.** No build, link or run took place.
- The disc sizes come from an exact Python mirror of `embed_four_sided_disc_in_unit_square`, checked against executed receipts.
- The bounds come from a Python size model.
- `-fsyntax-only` was used only as a patch sanity check; it is not compile evidence.

## Background

| Source | What it gives this DEFN |
|---|---|
| TB-REV-223 AS-1 | Location runs three exact orientations per (vertex, triangle) pair on map positions. A direct size-aware charge may refuse the sphere. Disc sizes are unmeasured. |
| TB-REV-223 AS-2 | Growth continues into the lift and `certify_region_quad_lift`. |
| TB-REV-223 AS-3 | `operation_charge` cannot overflow under the default limit. Its intermediate inequality is corrected in D2. |
| Map bit-cost DEFN D1–D6, D5b; `RegionSquareMap.cpp` (CB-264) | The unit: (1 + \|u\|)(1 + \|v\|), where \|w\| = numerator limbs + denominator limbs. |
| TB221 result `15834833236` (ZIP `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`) | Rows 858 and 1124 (side counts, disc layouts), 1040 (triangles), 1045 (map `maxDenominatorBits`), 1050 (support receipt), and the support row times. |
| TB220 result `15811638805` (ZIP `daedccc79c5312c9160c27aa57a194382dd870edfc7b5a61d5988427237cb5e1`) | The same support receipts, from the last strict gate. |
| TB223 result `15872548102` (ZIP `28a1f3358317c7faa35e9c178c52c706b8846c6ef18ed050a56a0ef6992ff488`) | The slice comparators for rows 1–15 and the fixture template. |

All three ZIPs were downloaded read-only into isolated directories, matched the SHA-256 recorded in the repo's execution reports, and were read only with `python3 -I`.

## Assessment

### D1 Census of exact operations

"Charged" below means: under the map's unit, if it were applied. Today each phase is charged one unit per item.

| Phase | Code | Exact operations per item | Operands |
|---|---|---|---|
| Area | `RegionQuadSupport.cpp:207–229`, `orientation` :38 | 7 per triangle (4 differences, 2 products, 1 difference), plus `1 − t` and a reduction per edge-point corner (`face_barycentric` :44) | map positions; triangulation edge parameters |
| Location | :232–247 | 21 per pair: three orientations of the disc point against the image corners; sign tests | map and disc positions |
| Lift | :248–262 | Per pair whose weights are all ≥ 0: 3 quotients `weight / area`, each put in lowest terms twice (`exact_rational` :74 builds an `ENumber` from num/den, then `FieldExactRational`'s constructor reduces again, `FieldTransportAtlas.h:619`); 9 products and 9 sums, each reduced again as a `FieldExactRational`; 3 reduced sums in `canonical_exact_source_face_point` | weights and areas (map- and disc-derived); triangulation corner barycentrics |
| Location agreement | :261 | `ExactSourcePoint` equality; linear | lifted points |
| Boundary conformity | :271–318 | Equality of support points with corner and breakpoint points, on small integer counters; no arithmetic on map- or disc-derived operands | lifted points; baseline breakpoints |
| Certificate | :321–372 | Per quad, per corner, `evaluate_exact_source_point` (`AssembledQuadMeshGeometry.cpp:38–67`): per axis and weight, a reduction (`exact_number` :18), a product and a sum; for an edge point, one reduced `1 − t`. Then `round_to_nearest` (:23): 2 differences and 1–2 comparisons when inexact. Per face-point corner, a 15-operation source normal (:101) and 3 sums. Per corner, 20 operations of cross and dot (:88–96) on doubles | lifted barycentrics (map-derived) × source doubles |

**Finding: hidden reductions.** `FieldExactRational` puts every arithmetic result in lowest terms again (a gcd of already coprime numbers). So does `ENumber(num, den)`. These reductions are real work on map-derived operands, but neither today's count nor the map's unit sees them. The census charges each one (1 + n)(1 + d), for numerator and denominator limb counts n and d. This bounds a gcd up to a constant: one division of the larger operand by the smaller, then Euclid on the smaller.

Uncharged in the census: sign tests, equality tests and comparisons with 1. These are constant or linear in operand size.

### D2 Operand sizes from executed receipts

**Disc positions: measured, exactly.** `disc.py` mirrors `embed_four_sided_disc_in_unit_square` exactly, positions included, from the executed side counts (row 858) and layouts (row 1124). It reproduces every executed vertex count (1052/66), quad count (985/32), rotation and spoke set.

| Region | Counts | Layout | Max coordinate limbs | Max denominator bits |
|---|---|---|---|---|
| 0, 3, 5, 6 | (30,35,35,32), (30,32,35,35), (32,30,35,35), (32,35,35,30) | pentagon-triangle | 2 | 18 |
| 1, 7 | (31,35,35,31), (35,31,31,35) | pentagon-triangle | 2 | 16 |
| 2, 4 | (1,32,1,32) | grid | 2 | 6 |

**Map positions: bounded only.**
- Boundary vertices sit at j/n_k or (j + i/(m + 1))/n_k (the `RegionSquareMap.h` contract), so each coordinate has at most 2 limbs.
- Free-vertex coordinates have at most 2⌈b/64⌉ limbs, where b is row 1045's `maxDenominatorBits`; positions lie in [0, 1].
- Absent from every executed log:
  - each free vertex's actual size;
  - which triangles have free corners;
  - the sizes of weights, quotients and lifted barycentrics;
  - the sizes of the triangulation corner barycentrics, which come from source breakpoints.

**Correction to the map DEFN D5b storage sentence and TB-REV-223 AS-3.** "A result of u and v has at most |u| + |v| + 1 limbs" is false for sums and differences.
- Counterexample: for k-limb b and d, 1/b + 1/d = (b + d)/(bd) has 3k + 1 limbs, more than 2k + 3 once k ≥ 3.
- The correct bound for a sum or difference is a numerator of at most max(|a| + |d|, |c| + |b|) + 1 limbs over a denominator of at most |b| + |d|. In total that is ≤ 2(|u| + |v|) + 1, which is ≤ (1 + |u|)(1 + |v|) whenever |u|, |v| ≥ 2. When an operand is 0 (|0| = 1), the result is the other operand.
- So both conclusions still hold: storage is bounded by the charge, and there is no reachable overflow. Only the stated inequality was wrong (my error in the map DEFN). Products and quotients satisfy ≤ |u| + |v|.

### D3 The sphere charge cannot be derived: bounds straddle 2^27

Location only, with pairs = quad vertices × triangles (`bounds.py`):
- **Upper bound:** every image corner has free-vertex size 2⌈b/64⌉, the disc point has 1 + 1 limbs, and results grow by the D2 bounds.
- **Lower bound:** every operand has |w| ≥ 1, so 4 units per operation, 84 per pair.

| Region | Pairs | Lower | Upper | Margin to 2^30 (upper … lower) |
|---|---|---|---|---|
| 0 | 204,088 | 17,143,392 | 5,133,017,288 | 0.21× … 62.6× |
| 1 | 210,400 | 17,673,600 | 2,043,194,400 | 0.53× … 60.8× |
| 2 | 5,544 | 465,696 | 14,098,392 | 76.2× … 2,306× |
| 3 | 197,776 | 16,613,184 | 3,581,921,136 | 0.30× … 64.6× |
| 4 | 5,544 | 465,696 | 3,808,728 | 282× … 2,306× |
| 5 | 204,088 | 17,143,392 | 5,939,573,064 | 0.18× … 62.6× |
| 6 | 204,088 | 17,143,392 | 5,133,017,288 | 0.21× … 62.6× |
| 7 | 208,296 | 17,496,864 | 2,022,762,456 | 0.53× … 61.4× |

What this shows:
- For regions 0, 1, 3, 5, 6 and 7, the 8× line, 2^27 = 134,217,728 (about 658 units per pair), lies strictly between the bounds. The charge could equally be 60× under the limit or 5× over it.
- Regions 2 and 4 fit for location, but the lift and certificate have no upper bound without the corner-barycentric sizes.
- AS-1's estimate (1.3×10^4 per pair) is inside this range. It used the maximum size for every corner, which the logs do not support.
- The bounds do not narrow without per-triangle data. Most image corners are boundary vertices (160 of 178 in region 0) with 2-limb coordinates, but no log says which triangles touch the 18 free vertices.

### D4 Branch: STOP, census slice frozen

- **Branch (a) needs** every region ≥ 8×. That is not derivable: the upper bounds refuse at 2^30 for six regions.
- **Branch (b) needs** slice 1 plus slice 2 to be shown ≥ 8×. That is also not derivable: any reduced location still runs exact orientations on the same undetermined operands.
- **Assuming sizes** would mean choosing a branch on a guess. The coordinator's rule forbids that ("a needed operand size is absent from executed logs → freeze only a test-only receipt census slice").
- No product change, limit change, DESIGN edit or policy edit is made or needed.

### D5 The census slice (CB-265, test-only)

Eight tests, `RegionQuadSupportCharge.SphereRegion{0..7}IsPublished`, are inserted after `RegionQuadSupport.EverySphereSupportPassesTheLiftedQuadCertificate` (+350/−0). There is one region per test, so each row stays inside the cost cap (D7).

Each test:
1. locates region r with the product (`locate_region_quad_vertices`, default limit);
2. replays its area, location and lift arithmetic, and its certificate arithmetic, on the same values with the map's unit applied to every operation of D1 (`ChargedArithmetic`);
3. prints one receipt line:

```text
SphereRegionSupportCharge region=<r> quadVertices=<Q> triangles=<T> pairs=<Q·T> boxedPairs=<B> liftPairs=<L> mapLimbs=<M> discLimbs=<D> sourceLimbs=<S> area=<units> location=<units> lift=<units> certificate=<units> total=<area+location+lift+certificate> boxTests=<units> boxedLocation=<units>
```

**Box fields.** `boxedPairs`, `boxTests` and `boxedLocation` measure a candidate slice-1 reduction: skip a triangle whose image's closed axis-aligned box excludes the point.
- This is semantics-preserving. A point in a strictly positive closed triangle lies in its closed box, so the skipped pairs are exactly pairs that `continue` today.
- `boxTests` charges, in a fixed order:
  - each triangle's box (8 comparisons);
  - each pair's tests: x < minX, maxX < x, y < minY, maxY < y, stopping at the first that excludes.
- `boxedLocation` is the location charge of the boxed pairs only.

**Assertions (non-vacuous; they fail if the replay is not the product's arithmetic on the product's values):**
- the support is built;
- every replayed point equals the product's `sourcePoints[q]`;
- the replayed points agree across triangles;
- every lift pair is boxed;
- every replayed corner double is bit-equal to `evaluate_exact_source_point`;
- every replayed certificate sign is > 0;
- the product certificate passes.

The charges themselves are printed, not asserted.

**Known gap.** An operation the replay omits without changing any value would undercount silently. The D1 list is checked by review against the code, not by the test.

### D6 Decision rule for the re-entry DEFN (pre-registered)

The re-entry DEFN uses the receipts as executed facts. Let U_r be region r's remaining unit steps: schedule sides, triangles, breakpoints and search steps, plus one per pair if the per-pair step is kept. U_r ≤ 6,000 + T + pairs ≤ 216,600 on the sphere, which is 0.16% of 2^27.

1. **Branch (a)** if every region has area + location + lift + U_r ≤ 2^27 and certificate ≤ 2^27. The two functions have separate budgets.
2. **Otherwise, branch (b)** if every region has area + boxTests + boxedLocation + lift + U_r ≤ 2^27, with the certificate as in (a). Slice 1 is then the box filter, in the census's comparison order, so its slice-2 charge equals the receipt figures.
3. **Otherwise STOP:** the box filter does not reach 8×. The re-entry DEFN presents the owner with three options: a further semantics-preserving location reduction with its own census, the limit value, or bounded-precision positions.

### D7 Slice, predicted logs and cost cap

The slice TSV keeps the 15 CB-264 rows byte for byte and adds rows 16–23.

**Comparison rule.** The normalizer is the one TB-EXEC-223 used:
- N1 rewrites only the GoogleTest elapsed fields, `(N ms)` and `(N ms total)`;
- N2 maps CRLF to LF;
- no other normalization.

**Predicted log relations:**

| Rows | Prediction |
|---|---|
| 1–15 | N1/N2-equal to TB223 rows 1–15. The diff is test-only and additive, so no product path changes. |
| 16–23 | TB223 row 15's log with suite and test names substituted, plus exactly one receipt line at line index 340, after the 334 fixture lines. With that line removed, the log equals the manifest's template hash. |

**Fixture trace (AR1).**
- `sphere_region_inputs`, `sphere_square_maps` and `prescribed_sphere_run` print the same 334 lines as row 15.
- `region_embedding`, `locate_region_quad_vertices`, `evaluate_exact_source_point` and `certify_region_quad_lift` print nothing.

**Receipt relations (all rows):**
- Q, T, pairs and discLimbs exactly as in the table below;
- liftPairs ≥ Q + row 1050's `onSharedImageEdgeOrVertex`;
- liftPairs ≤ boxedPairs ≤ pairs;
- boxedLocation ≤ location;
- total = area + location + lift + certificate;
- every range below holds.

| Region | Q | T | Pairs | liftPairs ≥ | mapLimbs | discLimbs | area ≥ | location | boxTests | lift ≥ | certificate ≥ |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 | 1052 | 194 | 204,088 | 1,183 | 13–24 | 2 | 5,432 | 17,143,392–5,133,017,288 | 822,560–62,196,400 | 177,450 | 315,200 |
| 1 | 1052 | 200 | 210,400 | 1,183 | 8–14 | 2 | 5,600 | 17,673,600–2,043,194,400 | 848,000–38,232,000 | 177,450 | 315,200 |
| 2 | 66 | 84 | 5,544 | 130 | 4–6 | 2 | 2,352 | 465,696–14,098,392 | 24,864–498,624 | 19,500 | 10,240 |
| 3 | 1052 | 188 | 197,776 | 1,182 | 11–20 | 2 | 5,264 | 16,613,184–3,581,921,136 | 797,120–50,502,816 | 177,300 | 315,200 |
| 4 | 66 | 84 | 5,544 | 130 | 2 | 2 | 2,352 | 465,696–3,808,728 | 24,864–205,632 | 19,500 | 10,240 |
| 5 | 1052 | 194 | 204,088 | 1,183 | 14–26 | 2 | 5,432 | 17,143,392–5,939,573,064 | 822,560–67,255,920 | 177,450 | 315,200 |
| 6 | 1052 | 194 | 204,088 | 1,182 | 13–24 | 2 | 5,432 | 17,143,392–5,133,017,288 | 822,560–62,196,400 | 177,300 | 315,200 |
| 7 | 1052 | 198 | 208,296 | 1,183 | 8–14 | 2 | 5,544 | 17,496,864–2,022,762,456 | 839,520–37,849,680 | 177,450 | 315,200 |

How the bounds are set:
- **mapLimbs:** ⌈b/64⌉ + 1 up to 2⌈b/64⌉, because the widest denominator's coordinate is non-zero.
- **lift ≥ 150 per lift pair:** the 51 charged items each cost ≥ 4, or ≥ 2 for a reduction.
- **certificate ≥ 320 per quad:** the 80 corner operations.
- **area:** a lower bound only (7 operations ≥ 4 each per triangle). The edge-point `1 − t` reductions read triangulation parameters whose sizes are not logged.

**Cost cap.** Each row stays ≥ 10× below 600 s on pessimistic inputs:
- **fixture:** ≤ 9.14 s (TB221 rows 1042–1046);
- **product location of one large region:** ≤ 12 s. Region 0 was measured at about 7.5 s (TB221 row 1051: 16.63 − 9.0; row 1060: (20.24 − 9.0)/1.5). Region 5's operands are ≤ 13/12 of region 0's, so 12 s allows 1.6× region 0;
- **replay:** ≤ 2× the product. A test-side location ran at 1.49× the product with 4/3 as many orientations (row 1061: 98.73 − 45.01 = 53.7 s, against 36.0 s for all supports in row 1047);
- **certificates:** ≤ 3 × 0.85 s (row 1115 − row 1047).

| Rows | Pessimistic time | Margin to 600 s |
|---|---|---|
| 16, 17, 19, 21, 22, 23 | 9.14 + 12 + 24 + 2.6 = 47.7 s | 12.6× |
| 18, 20 | ≤ 12 s (5,544 pairs) | ≥ 50× |
| 1–5, 8–15 | measured in TB223, ≤ 9.07 s | ≥ 66× |
| 6–7 | inherited, unchanged; measured 46.19 s and 83.12 s | 13.0× and 7.2× on measured time |

**Open risk.** The 12 s per region is an apportionment of row 1047's 36.0 s, not a measurement. If one large region took all of it, a row would take 119.7 s, a 5.0× margin. Rows 6–7 are below 10× because of the sphere-chain fixture; they have been in the slice since CB-263.

### D8 Untouched

The following are not changed:
- all product code: RegionQuadSupport, RegionSquareMap, the map and support limits, separation, assembly, the optimizer, validators, thresholds, A8, TR5 and callers;
- existing tests.

No DESIGN or policy edit is made.

## Recommendation

Freeze the CB-265 census diff and the slice as given here. Run them in TB-EXEC-224 and judge the result in TB-REV-224. Then re-enter this DEFN with the receipts and apply D6.

**DEFN-time STOP fired:** operand sizes are absent from executed logs (D2, D3). No support, position, certificate or refusal reason changes. No DESIGN edit is needed.

**TB-EXEC-224 STOP conditions (pre-registered):**
- any row RED, ABNORMAL or timed out;
- rows 1–15 not N1/N2-equal to TB223;
- rows 16–23 differing from their template anywhere but the one receipt line;
- any receipt relation in D7 violated.

Elapsed times are information, not a criterion, but any census row over 60 s is reported as a cost-model miss.

**Carried.**
- The D5b obligation is unchanged.
- The D2 correction to the D5b storage sentence and AS-3 is carried; their conclusions stand.
- **Replay census tests.** The eight census tests duplicate product arithmetic in test code. The re-entry DEFN must decide whether to retire them once the product publishes its own size-aware charge, or keep them as an independent cross-check.
- **Accepted risk.** An operation the replay omits undercounts silently (D5). The backstop is the sphere pin at limit/8 that the charge CB must carry.
- The next full gate registers the 6 census tests, the 2 CB-264 tests and the 8 tests here: membership 1215 → 1231.
- TB220 1127/1127 remains the last strict gate.
- Owner items: route B; bounded-precision map positions; Certified-vs-D1/AF4.

### NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-265-P13-REGION-SUPPORT-CHARGE-CENSUS
Owner: implementation; compile only; exact test-only diff.
Authority: Architecture_M6_CP3_DEFN_P13_Region_Support_Bit_Cost_Admission_20261204.md; gates/Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Exact_Manifest.md.
Do: verify Architecture_M6_CP3_CB265_P13_Region_Support_Charge_Census_Exact.diff sha256 19a536de244cbd20f2dcf7b106994dcfde7685c33ada589bb483917b038874dc and pre-blob tests/SurfaceCellTracingDisplayTests.cpp 2f2c46f5ba54acf072b63ce8b85bd7b353ebca4a; git apply; confirm post-blob a021aed5fe5ae087515cbd857c5063c87e4609d5 (+350/-0); compile the CB-258 target set under CI flags (GMP/GMPXX, runtimeExecution=false); commit exactly the diff.
STOP: any hash, blob, apply or compile mismatch; any change beyond the diff.
Do not: run tests or gates; edit the diff, TSV or manifest; touch product code or limits.
Then: M6-CP3-TB-EXEC-224-SUPPORT-CHARGE-CENSUS-SLICE -> M6-CP3-TB-REV-224 -> DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION re-entry on the receipts -> its CB/TB/REV (-> slice 2 CB/TB/REV if split) -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner, in parallel: route B; bounded-precision map positions.
```

## Frozen identities

| Item | Repo path | SHA-256 | Pre → post blob |
|---|---|---|---|
| CB-265 diff | `.agents/Directional/Architecture_M6_CP3_CB265_P13_Region_Support_Charge_Census_Exact.diff` | `19a536de244cbd20f2dcf7b106994dcfde7685c33ada589bb483917b038874dc` (18,296 B) | — |
| Tests | `tests/SurfaceCellTracingDisplayTests.cpp` | `a9ea0f0a…` → `dda21bc1…` | `2f2c46f5…` → `a021aed5…` |
| Slice TSV | `.agents/Directional/gates/Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Slice_Case_Manifest.tsv` | `115f0b8d9a5e94342955447b30aa032ceaf0643ff9fc63e18975a5036f1166c7` (4,483 B, 23 rows) | — |
| Full hashes, templates, mirror | `.agents/Directional/gates/Architecture_M6_CP3_CB265_TB224_Region_Support_Charge_Census_Exact_Manifest.md` | listed in that manifest | — |
