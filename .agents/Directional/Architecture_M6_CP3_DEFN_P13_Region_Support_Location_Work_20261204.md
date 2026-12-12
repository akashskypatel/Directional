# M6-CP3-DEFN-P13-REGION-SUPPORT-LOCATION-WORK — definition (2026-12-04 UTC)

## Situation

TB-REV-224 AT-1 selected D6 branch (b), and AT-2 split the work into two slices. This DEFN freezes slice 1 only: the closed-box location filter in `locate_region_quad_vertices`, under today's unit-count charge.

There are no size-aware charges here; they are slice 2. `certify_region_quad_lift`, `RegionSquareMap`, the limits, callers, A8 and TR5 are untouched, and the replay tests stay.

**Base.** `9fef0b8ba`, which differs from `1337d5a6c` only in STATUS.

**Runtime-free.** No build or run took place. `-fsyntax-only` was used only as a sanity check.

**Comparator.** TB224 result `15892879673`, ZIP `ff90057317ced3e8e89aa9bc3852e7ce614f0567907fc12b14d1bff4a2d77aab`. It was verified against the TB224 execution report and read with `python3 -I`.

## Assessment

### D1 The filter

`MappedTriangle` gains the image's closed box: minX, maxX, minY, maxY.
- It is built in the triangle loop after the area check, in the census order: start from corner 0; then for corners 1 and 2, test x < minX, maxX < x, y < minY, maxY < y.
- In the location loop, after the pair's existing `work.spend()`, the pair is skipped (`continue`) if p.x < minX ∨ maxX < p.x ∨ p.y < minY ∨ maxY < p.y.
- The header comment states the skip. Nothing else changes.

### D2 Proof that supports, certificates and refusal reasons are identical

**Weights and area.** Let w0 = orient(p,b,c), w1 = orient(a,p,c), w2 = orient(a,b,p) and A = orient(a,b,c), each exact. Then w0 + w1 + w2 = A, and w0·a + w1·b + w2·c = A·p (the barycentric identity, coordinate-wise).

**Every image reaching location is strictly positive.** Each triangle with A ≤ 0 is refused as InputMismatch in the triangle loop before location. So A > 0 for every image location visits.

**Kept pairs lie in the box.** If w0, w1, w2 ≥ 0, then p = (w0·a + w1·b + w2·c)/A is a convex combination of the corners. Each coordinate of p therefore lies between the least and the greatest corner coordinate, so p is in the closed box.

**Skipped pairs were already discarded.** By the contrapositive, p outside the closed box means some weight < 0. Today's code `continue`s on exactly that test, and that pair contributes nothing:
- not to `located` or `strictlyInside`;
- not to the lambda/canonical InputMismatch;
- not to AmbiguousLocation.

The filter skips only such pairs.

**Shared edges and vertices.** A point on an image edge or vertex has a zero weight and the others ≥ 0, so it lies in the closed box: the comparisons are strict, so the box includes its boundary. It is visited as today.

**Degenerate images.** They never reach location (the A ≤ 0 refusal above).

**Visiting order and work.** Pairs that are still visited keep their order t = 0..T−1, so `located`, the first AmbiguousLocation and InsideSeveralImages occur at the same (q, t). The spend runs before the skip, so every work count and every WorkLimitExceeded point (reason and quadVertex) is unchanged.

**Downstream.** The boundary check and the certificate read only the identical `sourcePoints`.

None of the STOP conditions fires.

### D3 Re-pins

None are needed: each charge is still one unit per pair, spent before the box test.
- I grepped `tests/` for `WorkLimitExceeded`, `kRegionQuadSupportWorkLimit` and explicit support budgets.
- The only exact support count is `ABudgetSpentPartwayThroughLocationIsRefused` (scheduleSteps + T + ⌊Q/2⌋·T → refused at quad vertex ⌊Q/2⌋). It is unchanged. So are `RefusesEachTamperForItsOwnReason` (limit 1), the chain budget tests and the separation charges.
- No mirror prediction is needed because no count moves.

### D4 Witnesses

| Claim | Witness |
|---|---|
| Sphere supports equal the pre-filter location | Existing: `HardenedSphereSupportsEqualAnIndependentLocation` (unfiltered test-side location), `RegionQuadSupportCharge.SphereRegion{0..7}IsPublished` (the unfiltered replay must equal the product's points; rows 16–23), `RepeatedSupportsAreEqual`, `EverySphereQuadVertexHasAnExactConformingSourcePoint`. |
| Shared edge or vertex still located | Existing: `QuadVerticesOnSharedImageEdgesReadTheSamePointThroughEveryTriangle`, `AQuadVertexStrictlyInsideTwoImagesIsRefusedButASharedEdgeIsNot`. |
| A box-excluded pair is also discarded today | New: `RegionQuadSupport.APairOutsideItsImageBoxHasANegativeWeight`. In region 0, every pair outside its image's closed box has a negative weight, and there is at least one such pair. |
| Non-vacuous negative (box too tight) | New: `RegionQuadSupport.AQuadVertexOnItsImageBoxBoundaryIsLocated`. In region 0, some held quad vertex lies on its holding image's box boundary; for example, the square corner (0,0) sits at minX = minY = 0 of every image holding it. The test requires the product support to be built and to read that vertex's point through every holding image. A box that excludes its boundary (open box), or any box tighter than the corners, drops those images. The product then refuses MissingLocation, or reads a different point, and this test fails, along with the sphere support tests. |

### D5 Slice, predicted logs, cost cap

The slice TSV keeps the 23 CB-265/TB224 rows byte-equal and adds rows 24 and 25. The normalizer is TB224's: N1 rewrites only the GoogleTest elapsed fields, and N2 maps CRLF to LF.

| Rows | Prediction |
|---|---|
| 1–23 | Normalized-equal to TB224. Supports are identical (D2), so the chain rows 6–7 and the census rows 16–23 print the same lines. Rows 16–23 stay exact: the replay is unfiltered and unchanged, the receipt figures depend only on map/disc/support values, and their fidelity assertions compare against identical product points. |
| 24, 25 | New: TB224 row 15's log with suite and test names substituted (346 lines). The tests print nothing, and their accessors (`first_region_location`, `locate_first_region`, `source_points_at`) reach only the sphere fixture's 334 lines. |

Pessimistic times, using TB224's measurements (fixture ≤ 9.14 s; region 0's census row took 18.19 s in total):

| Rows | Pessimistic | Margin to 600 s |
|---|---|---|
| 24 | 9.14 + region-0 pair loop ≤ 12 s = 21 s | 28× |
| 25 | 9.14 + support ≤ 12 + pair loop ≤ 12 + source reads ≤ 12 = 45 s | 13× |
| 1–23 | measured in TB224, max 61.98 s (row 7); the filter only removes work | 9.7× for row 7 (inherited sphere chain), ≥ 17× for the rest |

## Recommendation

Freeze CB-266 as given. TB-EXEC-225 runs the 25 rows; TB-REV-225 judges them against D2–D5.

**TB-EXEC-225 STOP conditions:**
- any row RED, ABNORMAL or timed out;
- rows 1–23 not normalized-equal to TB224;
- rows 24–25 not equal to their templates.

Elapsed times are information only.

**Carried.**
- AT-4 scale risk: location still runs O(Q·T) box tests.
- The replay-omission risk; its backstop is slice 2's limit/8 sphere pin.
- D5b and the D2 inequality correction.
- The next full gate registers 6 + 2 + 8 + 2 tests: membership 1215 → 1233.

### NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-266-P13-REGION-SUPPORT-LOCATION-WORK
Owner: implementation; compile only; exact product+test diff.
Authority: Architecture_M6_CP3_DEFN_P13_Region_Support_Location_Work_20261204.md; gates/Architecture_M6_CP3_CB266_TB225_Region_Support_Location_Work_Exact_Manifest.md.
Do: verify Architecture_M6_CP3_CB266_P13_Region_Support_Location_Work_Exact.diff sha256 89a9a48ffcd1553585a0c7e53a66face455d268f8a59263dd26fa7a606eab0b5 and pre-blobs RegionQuadSupport.h 175c5420, RegionQuadSupport.cpp 611edf3b, SurfaceCellTracingDisplayTests.cpp a021aed5; git apply; confirm post-blobs 5e2e4a22, 6a4fee34, 2a1f424c (+3/-1, +21/-2, +84/-0); compile the CB-258 target set under CI flags (GMP/GMPXX, runtimeExecution=false); commit exactly the diff.
STOP: any hash, blob, apply or compile mismatch; any change beyond the diff.
Do not: run tests or gates; edit the diff, TSV or manifest; touch certify_region_quad_lift, RegionSquareMap, limits or callers.
Then: TB-EXEC-225-SUPPORT-LOCATION-SLICE -> TB-REV-225 -> DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION slice 2 (size-aware support+certificate charge, limit/8 sphere pin, replay-test decision) -> remaining chain: TODO.md Turn sequence (QUAD-LINEAGE ... O41/switch).
```

## Frozen identities

| Item | Path | SHA-256 | Pre → post blob |
|---|---|---|---|
| CB-266 diff | `.agents/Directional/Architecture_M6_CP3_CB266_P13_Region_Support_Location_Work_Exact.diff` | `89a9a48ffcd1553585a0c7e53a66face455d268f8a59263dd26fa7a606eab0b5` (8,557 B) | — |
| Header | `include/directional/geometry/RegionQuadSupport.h` | `ad3d6030…` → `70b6c526…` | `175c5420…` → `5e2e4a22…` |
| Source | `src/geometry/RegionQuadSupport.cpp` | `ecb4c42a…` → `d9c193a5…` | `611edf3b…` → `6a4fee34…` |
| Tests | `tests/SurfaceCellTracingDisplayTests.cpp` | `dda21bc1…` → `ef3c162f…` | `a021aed5…` → `2a1f424c…` |
| Slice TSV | `.agents/Directional/gates/Architecture_M6_CP3_CB266_TB225_Region_Support_Location_Work_Slice_Case_Manifest.tsv` | `214863dc09c57b8d3f3cdfb90de212ea7b5ae99501fe9b737580b05078950e5e` (4,885 B, 25 rows) | — |
| Manifest | `.agents/Directional/gates/Architecture_M6_CP3_CB266_TB225_Region_Support_Location_Work_Exact_Manifest.md` | full hashes and predicted logs | — |
