# M6-CP3 DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION, slice 2b: region support charge (2026-12-05 UTC)

Runtime-free definition. Base `85d02f1d9`. Authority: the TB-REV-226 record (adversarial AV-1..AV-3), the support DEFN `Architecture_M6_CP3_DEFN_P13_Region_Support_Bit_Cost_Admission_20261204.md` (D1–D8, D6 branch (b)), TB224 census receipts, and TB226 result `15911850124` (ZIP `144fab045885426d5a81e7eb0c6c67b11423c76cbe1d05bbed76073ba54decc6`, checked). Freezes CB-268 (one exact diff) and TB-EXEC-227 (32-row slice). This slice does not charge the certificate. That is slice 2c.

## D1 The charge

`locate_region_quad_vertices` charges every exact operation that the census replay (`publish_sphere_support_charge`) charges, on the same values and with the same unit:

- An operation (sum, difference, product, quotient or ordering comparison) of u and v costs (1 + |u|)(1 + |v|), where |w| is the limbs of w's numerator plus those of its denominator.
- A lowest-terms reduction of w costs (1 + n)(1 + d).

The phases and their charges are:

| Phase | Charged in the product |
|---|---|
| area | Per triangle: 7 orientation operations, then for each edge-point corner, difference(1, t) and lowest_terms(1 − t). |
| boxTests | Per triangle: 8 box comparisons, in the census order. Per pair: the box comparisons p.x<minX, maxX<p.x, p.y<minY, maxY<p.y, charged in that order until one excludes p. |
| boxedLocation | Per boxed pair: 3 orientations of 7 operations each. |
| lift | Per pair with every weight ≥ 0, for each k: quotient(w_k, area) plus lowest_terms twice (once for the ENumber, once for the FieldExactRational). Then, for each coordinate: product plus lowest_terms, sum plus lowest_terms. Finally, canonical_exact_source_face_point's 3 sums, each plus lowest_terms. |

An operation is charged before it runs. A reduction is charged from the size of its result, before that result is used. Sign tests, comparisons with zero and equality tests are not charged.

## D2 Unit charges (justification)

- The per-triangle and per-pair unit steps are **replaced**. Every pair now pays at least one box comparison, so it pays at least 4, and every triangle pays its orientation. A unit step on top of that would only shift the total away from the replay sum.
- The schedule steps and the boundary steps (breakpoint, index and search) are **kept as units**. They do no arithmetic that the census replays, and removing them would drop existing work guards.
- So the product total is S_r + Σ_r + B_r. Here Σ_r = area + boxTests + boxedLocation + lift (the replay defines no U_r), and U_r = S_r + B_r.

## D3 AV-1 equality by construction

The product runs the replay's operation sequence on equal values, with the same formula:

- Map positions and disc positions are the same ENumbers. ENumber and FieldExactRational values are canonical, so they equal the replay's mpq values limb for limb.
- Edge corners 1 − t, lambda, terms and sums take the same values: the replay asserts that its source points equal the product's.
- The box order and its short-circuit are identical, and boxedLocation covers exactly the pairs that are not skipped.

The replay rows (16–23) stay unchanged as the independent oracle. Row 31 checks the product against their TB226 receipts on all 8 regions: at S+Σ−1 the support is refused at the last quad vertex, and at S+Σ it is refused in the boundary check. This bounds the location charge from both sides, so it equals Σ exactly.

The receipt sums Σ_r, regions 0–7: 63,184,834; 25,305,771; 452,667; 48,616,964; 229,910; 73,881,845; 60,582,467; 26,246,813.

## D4 Checked arithmetic

- `WorkBudget::spend(amount)` refuses when amount > limit − used. Since used ≤ limit always holds, this never wraps.
- `ArithmeticWork` checks the limb sum n + d and the product (1 + a)(1 + b) against `SIZE_MAX`, and refuses with nothing spent when either does not fit.
- Every refusal is `WorkLimitExceeded`. It carries the quad vertex inside location, and no quad vertex in the triangle, schedule and boundary phases.
- The overflow path cannot be reached on any fixture: it needs about 2^32 limbs. It has no runtime witness, and this is a declared gap.

## D5 Witnesses and re-pins

| Row | Test | Status | What it checks |
|---|---|---|---|
| 31 | `RegionQuadSupport.EverySphereRegionIsChargedItsReplayedArithmetic` | new | For each r, with W = Σ_r + S_r + B_r: built at W and equal to the default support; at W−1, `WorkLimitExceeded` with no vertex; the two location bounds from D3. B_r comes from a mirror of the boundary steps (`support_unit_steps`). |
| 32 | `RegionQuadSupport.EverySphereRegionIsSupportedWithinAnEighthOfTheWorkLimit` | new | All 8 supports at 2^30/8 are equal to the defaults. This is independent of the receipts. The largest region charge is 73.9M + U_r, under 2^27 = 134.2M, which is the 8× margin. |
| 27 | `RegionQuadSupport.ABudgetSpentPartwayThroughLocationIsRefused` | declared re-pin | The old budget (S + T + ⌊Q/2⌋·T) no longer has a meaning. The test now uses region 0 at W = S + 63,184,834: at W−1 it is refused at quad vertex Q−1, and at W it is refused in the boundary check. |

The grep for `WorkLimitExceeded`, `kRegionQuadSupportWorkLimit` and `locate_region_quad_vertices` found no other support unit-count pin:

- `RefusesEachTamperForItsOwnReason` (limit 1, schedule unit) is unchanged and carried as row 28.
- The chain budgets are for separation and resources, not support work.

## D6 Supports unchanged

- On the sphere, under 2^30, the largest charge is about 73.9M, a 14.5× margin.
- The uniform-weight maps (rows 29–30) are also located under the default limit. Their entries are Cramer quotients of an integer Laplacian of at most about 100 free vertices. By the Hadamard bound they have about 4–8 limbs, against 26 for the product maps, so their charges are predicted to be no larger. This is a prediction, not a proof. A red result there is a STOP.

## D7 Slice and predictions (normalizer: TB226's)

- **Rows 1–26:** normalized-equal to TB226.
- **Rows 27–30:** normalized-equal to TB221 rows 1060, 1051, 1116 and 1085 (`d13e0bbe…`, `4ec4a21c…`, `2353b315…`, `569e89e7…`). Their fixture lines are byte-equal to TB226 row 15.
- **Rows 31–32:** the TB226 row-15 template with names substituted (346 lines): `745f34a4…` and `a38b89c1…`.
- **Pessimistic time:** at most 2× the measured comparator, or fixture + 5 eight-region supports at 4 s for row 31. That gives at most 40 s per row, a 15× margin to the 600 s cap.

## D8 Untouched

The following are untouched: `RegionSquareMap`, the limits (the `kRegionQuadSupportWorkLimit` value), the callers, `certify_region_quad_lift`, `QuadAssemblyResourceAdmission`, and the replay tests.

## STOP

Stop if any of these happens:

- row 31 or 32 is red, which would be a product/replay mismatch;
- any of rows 1–30 changes its verdict or log;
- a refusal reason other than `WorkLimitExceeded` appears at the declared budgets.

## Template pin reconciliation (2026-12-05 UTC)

- **Old pins (frozen 2026-12-05; not reproducible):** row 31 `5c6f13129a73a8da51759949b309c5fbe14b60ed23e88fc55599c923aea538e2`; row 32 `e215ee7591cac22a782145b0d5ae5b1e9e3d689157af88f8d2199cac92c371db`.
- **New pins:** row 31 `745f34a4abcce00ba9362d094ce53a71698c0f11f6f6b11abe9b2ad5fda93324`; row 32 `a38b89c1b3c448c9e5e98683f81b4fed8acd4ed4034ec5ac386a1b58319baa18`.
- **Derivation:** the normalized TB226 row 15 log (346 lines), with the full test identity replaced first, then the suite name.
- **Independent check:** an independent re-derivation reproduced both new pins under substitution orders (a), (c) and (d). The old pins matched none of six derivations; they were an authoring error and were not recomputed at review.
- **Unchanged:** the product, diff, TSV, rows 1–30 and the CB-268 build. Only manifest rows 31–32 and the manifest's DEFN row change.
- **Residual risk:** the template assumes rows 31 and 32 emit the same product output as row 15 (the same sphere fixture lines). A mismatch at execution is RED for Review and is not to be re-derived from the runtime.
