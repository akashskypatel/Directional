# M6-CP3 DEFN-P13-REGION-CERTIFICATE-BIT-COST-ADMISSION, slice 2c: region certificate charge (2026-12-05 UTC)

Runtime-free definition. Base `887f63d91`. Authority: the TB-REV-227 record (adversarial AW-1..AW-3); the support charge DEFN `Architecture_M6_CP3_DEFN_P13_Region_Support_Charge_20261205.md`, whose structure this mirrors; TB227 result `15946492790` (ZIP `322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf`, checked); and the TB226 replay certificate receipts in rows 16–23. Freezes CB-269 (one exact diff) and TB-EXEC-228 (a 35-row slice). `certify_region_quad_lift` keeps its own budget and limit. This revision replaces an earlier draft, which evaluated corners through a copy of `evaluate_exact_source_point`. That copy is withdrawn.

## D1 The charge

`certify_region_quad_lift` charges exactly the operations and reductions that the replay's `certificate` counter charges. It does so through the support's existing `ArithmeticWork` unit, which is reused, not duplicated. The charges, per quad and in disc order:

| Step | Charged |
|---|---|
| Each corner's evaluation, done by the canonical `evaluate_exact_source_point` through its charged form (D2) | For an edge point: difference(1, t) and lowest_terms. For each axis and weight: lowest_terms(weight), product(weight, coordinate) and sum(running, term). When the sum is not a double, rounding adds two differences and up to two comparisons. |
| Each face-point corner | Its face normal: 2 × 3 differences, then a cross product (6 products, 3 differences). Then 3 sums into n_q. |
| Each of the 4 corners | 2 × 3 differences, a cross product, and a dot product (3 products, 2 sums). |

The one unit step per quad is **replaced**. Every quad already pays for its four evaluations, and the unit step would move the total off the receipt. The product total is therefore exactly the replay receipt C_r.

## D2 The seam: one evaluator

- **Hook.** `AssembledQuadMeshGeometry.h` declares a minimal hook, `ExactArithmeticCharge`, with two virtual functions, `operation(u, v)` and `lowest_terms(w)`. It also declares a charged overload, `evaluate_exact_source_point(V, point, charge)`. The overload returns `variant<Vector3d, ChargedEvaluationFailure{InputMismatch, ChargeRefused}>`.
- **One implementation.** The arithmetic lives once, in the charged form. The existing uncharged entry point now delegates to it with a file-local `NoCharge` that never refuses.
- **Rounding.** The rounding helper takes the hook too. Its other caller, the provenance barycentric at AssembledQuadMeshGeometry.cpp ~510, uses an uncharged overload that delegates the same way.
- **Placement.** The hook lives with the evaluator because the evaluator owns its arithmetic. `ArithmeticWork` lives in an anonymous namespace in `RegionQuadSupport.cpp`, which already includes this header, and implements the hook (`final`, `override`). So the evaluator needs no geometry-support dependency.
- **What NoCharge preserves.** It returns true without side effects, so the uncharged form performs the same exact operations on the same values as before, in the same order, and returns the same doubles. The added ENumber temporaries (`towardPoint`, `awayPoint`, `exactWeight`, `exactCoordinate`, `term`) hold the values the old expressions computed inline.

## D3 Equality by construction

The certificate evaluates through the authoritative function. The replay copy (`charged_source_position` in the test) charges the same sequence on equal canonical values: each weight's lowest terms come from the canonical ENumber of the weight, which is the replay's mpq. The face normals, n_q sums and turns follow the replay order, cross-product components included. The replay rows 16–23 stay unchanged as the oracle. Row 33 checks the product against their receipts: for every region, the certificate passes at C_r and is refused at C_r − 1 at the last quad.

C_r for regions 0–7: 37,624,063; 16,762,437; 179,941; 30,002,631; 180,980; 41,990,703; 37,348,699; 16,684,950.

## D4 Checked arithmetic

These are `ArithmeticWork`'s checks: the limb sum, (1 + a)(1 + b), and `spend` refusing amount > limit − used. `ChargeRefused` maps to `WorkLimitExceeded` at the quad, and `InputMismatch` maps to `InputMismatch`, as before. The overflow path still has no runtime witness; that gap is carried.

## D5 Witnesses and re-pins

| Row | Test | Status | What it checks |
|---|---|---|---|
| 33 | `RegionQuadSupport.EverySphereLiftIsCertifiedAtExactlyItsReplayedCharge` | new | Per region, the exact budget passes and one short is refused. |
| 34 | `RegionQuadSupport.EverySphereLiftIsCertifiedWithinAnEighthOfTheWorkLimit` | new | All 8 regions at 2^30/8. The maximum, 41,990,703, is 3.2× under that; it is 25.6× under 2^30. |
| 35 | `AssembledQuadMeshGeometry.ChargedSourcePointEvaluationMatchesTheUnchargedBitwise` | new | At every sphere support source point, the charged form with a never-refusing counting charge gives the same double bits as the uncharged form. One call short, it is refused with `ChargeRefused`. |

Because the uncharged form delegates to the charged one, row 35 cannot separate two implementations. What it guards is that the hook changes nothing.

There are no re-pins. A grep of `certify_region_quad_lift`, `sphere_lift_certificate` and `kRegionQuadSupportWorkLimit` finds no certificate work-count pin.

## D6 Caller audit and unchanged behaviour

- **Callers of the uncharged evaluator:** `RegionSquareMap.cpp:345` (map contract, RegionSquareMap.h:102), `assembled_quad_mesh` (AssembledQuadMeshGeometry.cpp:78), the provenance path (~414), and the rounding helper (~510). All are unchanged in result and charge-free.
- **Linkage.** `AssembledQuadMeshGeometry.cpp` is in `directional_core` (CMakeLists.txt:196). Every test binary links it, and all 35 slice rows run `directional_compiled_api_tests`.
- **Predicted logs.** Rows 1–32 are predicted to equal TB227. In particular, the map rows 8–15, chain rows 6–7, replay rows 16–23 and uniform rows 29–30 all evaluate through the delegating form, and the replay asserts bitwise equality with it.
- **Sphere certificates** are unchanged under 2^30, at most 42.0M. The uniform-weight certificate refusal prefixes are predicted under the limit (support DEFN D6 bound). A changed refusal is a STOP.
- **Full gate.** Every binary links the changed file, so any full-gate log change is a STOP.

## D7 Slice and predictions

- **Rows 1–32:** normalized-equal to TB227.
- **Rows 33–35:** template logs, recomputed from the actual TB227 `raw/15.log` (normalized `0d2a2c00…`). The script replaces the full identity, then the suite name on the `1 test from` lines.
  - Command: `python3 -I CLAUDE_cert_author/template.py <TB227>/raw/15.log RegionSquareMap.EverySphereRegionMapsWithinAnEighthOfTheWorkLimit <five names>`.
  - Script sha `552c313e…`; output sha `dfe6c104…`.
  - Control: the same derivation reproduces TB227's observed rows 31/32 (`745f34a4…`, `a38b89c1…`).
  - New pins: row 33 `b8ecebef…`, row 34 `a7f6e075…`, row 35 `d977683d…`, each 346 lines.
- **Time:** TB227 measured at most 23.95 s. Pessimistically 2× that, ≤ 48 s per row, which is 12.5× under the 600 s cap.
- **Membership:** 1236 + 3 = 1239.

## D8 Untouched

Support location, `RegionSquareMap`, limits, callers, budgets (still separate) and the replay tests are unchanged.

## STOP

- Any of rows 33–35 is red.
- Any of rows 1–32 changes verdict or log.
- Any full-gate log changes.
- A refusal other than `WorkLimitExceeded` appears at the declared budgets.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-269-P13-REGION-CERTIFICATE-BIT-COST-ADMISSION
Owner: implementation; compile only.
Authority: DEFN Architecture_M6_CP3_DEFN_P13_Region_Certificate_Charge_20261205.md; gates/..._CB269_TB228_..._Exact_Manifest.md.
Do: verify Architecture_M6_CP3_CB269_P13_Region_Certificate_Charge_Exact.diff sha 5f432098; pre-blobs AssembledQuadMeshGeometry.h 7fd8eaed, .cpp aa519263, RegionQuadSupport.h 419f0a22, .cpp dc8fbd6e, SurfaceCellTracingDisplayTests.cpp 605b6dd5; git apply; post-blobs 81ab06b7, 9c28425a, ea69614b, 7a552afe, c2b79d3b (+319/-46); compile the CB-258 target set under CI flags (GMP/GMPXX, runtimeExecution=false); commit exactly the diff.
STOP: sha/blob mismatch; compile error; edit beyond the diff.
Then: TB-EXEC-228 slice -> TB-REV-228 -> DEFN-P13-QUAD-LINEAGE (R5d) -> TODO.md Turn sequence (... O41/switch).
```
