# M6-CP3-DEFN-P13-REGION-SUPPORT-BOX-STORAGE — definition, slice 2a (2026-12-05 UTC)

## Situation

TB-REV-225 SL1 found an undercount introduced by CB-266.
- **Defect.** CB-266 stores four exact box bounds per triangle in `MappedTriangle` (`RegionQuadSupport.cpp`). `region_quad_support_resources` (`QuadAssemblyResourceAdmission.cpp:121–127`) still counts 3Q + 10T exact numbers, so it undercounts by 4T (776 on region 0).
- **Reach.** The helper serves local support admission (`RegionQuadSupport.cpp:170`) and aggregate admission (`QuadAssemblyResourceAdmission.cpp:186`).
- **Ordering.** Per AU-1/AU-3, this slice fixes SL1 alone, before the size-aware charges.

**Base.** `65199ab6c`, which differs from `c446df633` only in STATUS.

**Runtime-free.** No build or run took place. `-fsyntax-only` was used only as a sanity check.

**Comparator.** TB225 result `15903679124`, ZIP `c211a47984f0210bf37cc2a2eac19a6bd2abf017ae7c205118e1a3f212a02a25`. It was verified against the TB225 execution report and read with `python3 -I`.

## Assessment

### D1 Choice: (ii), the box holds vertex indices

| | (i) Count the copies, 10T → 14T | (ii) Box as vertex indices, 10T stays true |
|---|---|---|
| Correctness | Correct, but the helper then counts copies the box does not need | Correct: the box holds no exact number, so 3Q + 10T is again exactly what the support holds |
| Product change | Helper value and comment | `MappedTriangle` and two comparison sites; the helper is untouched |
| Callers | Local and aggregate demand both rise by 4T | None change |
| Tests | Every budget derived from the helper shifts. That includes the storage test's support one-short, the staged/aggregate admission tests (`StagedResourceAdmission`, around test lines 5920–6070) and chain budgets, and each would need a declared re-pin and review | No re-pin: no demand value moves |
| Admission | Refuses earlier by 4T | Unchanged |

**Chosen: (ii).** It removes the cause instead of paying for it, changes no admission, moves no budget-derived test, and keeps the helper's comment true ("an area and three corners' three weights").

### D2 The change and why behaviour is identical

`minX, maxX, minY, maxY` become `std::size_t` vertex ids into `map.positions`:
- Each starts at v[0].
- For corners 1 and 2, the same four strict comparisons run in the same order, against `map.positions[entry.minX].x` and the like, and replace the id instead of the value.
- The location test reads the same bounds through the ids.

The bound values, the comparisons and the visiting order are identical, so supports, work spends (one per triangle and one per pair, unchanged) and refusal reasons are identical. The positions vector is immutable and outlives the call. The ids are already checked (`vertex < triangulation.vertices.size() == map.positions.size()`) before use.

The diff adds no size-aware charge, and does not touch the certificate, RegionSquareMap, limits or callers.

### D3 Witnesses

| Requirement | Witness |
|---|---|
| Independent exact-number count | New `QuadAssemblyResourceAdmission.SupportDemandIsTheExactNumbersTheSupportHolds` computes what the producer holds from its members: 3 per source point, plus (1 area + 3×3 corner weights) per image. This is written out, not taken from the helper. It pins 5096 for region 0 and requires the helper to equal it. |
| Count matches the producer under (ii) | Same test, with D2: the box members are now integer ids, so `mapped` holds exactly area + 9 weights per triangle, and the support holds 3 per point. If a future change added exact members, a review would have to update the written-out count. A test cannot see the anonymous struct; this is stated as a review-checked residual. |
| Exact budget passes, one short refuses at support | Same test: exactNumbers = held locates and equals the default-budget support. held − 1 (only exactNumbers lowered) is refused with `ResourceBudgetExceeded`. The existing storage test's `one_short` lowers vertices first, so this is the first exact-number one-short. |
| Aggregate uses the corrected demand | Under (ii) the corrected demand is the unchanged helper value, which `admit_region_quad_assembly` sums (`:186`). The existing staged/aggregate tests stay valid unchanged. |

**Re-pins:** none. I grepped tests for `region_quad_support_resources`, `one_short`, `StagedResourceAdmission` and support `ResourceBudgetExceeded`. None of their demand values changes under (ii).

### D4 Slice, predicted logs, cost

The slice TSV keeps the 25 TB225 rows byte-equal and adds row 26. The normalizer is TB225's.
- **Rows 1–25:** normalized-equal to TB225. Supports and receipts are identical.
- **Row 26:** TB225 row 15's log with suite and test names substituted (346 lines); it prints nothing itself.

Pessimistic times:
- **Row 26:** fixture ≤ 11.76 s (TB225 row 15) plus two region-0 locations, ≤ 12 s each: 36 s, a 16.7× margin.
- **Rows 1–25:** measured in TB225, at most 19.2 s: ≥ 31×.

## Recommendation

Freeze CB-267. TB-EXEC-226 runs 26 rows; TB-REV-226 judges them against D2–D4.

**STOP conditions:**
- any row RED, ABNORMAL or timed out;
- rows 1–25 not normalized-equal to TB225;
- row 26 not equal to its template.

**Carried.**
- AT-4.
- The replay-omission risk; its backstop is slice 2b's limit/8 pin.
- D5b and the D2 inequality correction.
- HH2.
- Membership 1215 → 1234 at the next full gate.

### NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-267-P13-REGION-SUPPORT-BOX-STORAGE
Owner: implementation; compile only; exact product+test diff.
Authority: DEFN_P13_Region_Support_Box_Storage_20261205; gates CB267_TB226 exact manifest.
Do: verify Architecture_M6_CP3_CB267_P13_Region_Support_Box_Storage_Exact.diff sha256 99f7ffbddb4eb2539ae42af0f33892d7587f54f627b95d2c06df717527a28746, pre-blobs RegionQuadSupport.cpp 6a4fee34, tests 2a1f424c; git apply; post-blobs a5d2db90, ec62411a (+14/-12, +40/-0); compile the CB-258 set under CI flags; commit exactly the diff.
STOP: any hash, blob, apply or compile mismatch; any change beyond the diff.
Do not: run tests; edit diff/TSV/manifest; touch certificate, RegionSquareMap, limits, callers.
Then: TB-EXEC-226 slice -> TB-REV-226 -> DEFN slice 2b (support charge, limit/8 pin, replay decision) -> CB/TB/REV -> DEFN slice 2c (certificate charge) -> CB/TB/REV -> TODO.md Turn sequence (QUAD-LINEAGE ... O41/switch).
```

## Frozen identities

| Item | SHA-256 | Pre → post blob |
|---|---|---|
| `.agents/Directional/Architecture_M6_CP3_CB267_P13_Region_Support_Box_Storage_Exact.diff` | `99f7ffbddb4eb2539ae42af0f33892d7587f54f627b95d2c06df717527a28746` (5,975 B) | — |
| `src/geometry/RegionQuadSupport.cpp` | `d9c193a5…` → `9b3d0ec7…` | `6a4fee34…` → `a5d2db90…` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `ef3c162f…` → `8797213e…` | `2a1f424c…` → `ec62411a…` |
| `.agents/Directional/gates/Architecture_M6_CP3_CB267_TB226_Region_Support_Box_Storage_Slice_Case_Manifest.tsv` | `3b9218543523e02d65b0af3f68ba6d80a3fac075fa1f6360199721730f9afea6` (5,116 B, 26 rows) | — |
| Exact manifest (gates/, CB267_TB226) | full values there | — |
