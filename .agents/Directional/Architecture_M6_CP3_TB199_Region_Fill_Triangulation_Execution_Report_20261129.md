# TB-EXEC-199 — region fill triangulation execution (2026-11-29 UTC)

**Execution verdict: valid RED, 1040/1041 PASS.** Independent review is pending. No acceptance of the expanded gate, production wiring or promotion.

## Authority and immutable execution

- [Exact manifest](gates/Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Exact_Manifest.md), [TR1–TR3](Architecture_M6_CP3_DEFN_P13_A4_Disc_Fill_Triangulation_20261128.md), [CB-226 compile record](Architecture_M6_CP3_CB226_P13_Region_Fill_Triangulation_Code_Build_Record_20261129.md).
- Candidate `15288028887`, source and executor `2e84ecedd6e23612be1da9af726fbae459522881`, compile run `46208547955`; ZIP SHA-256 `cf4b9362240460dd46b66c427ba6f384a0ecabe6f04bc2efa439c4b33e97cfb9`; 28/28 package checks. Package root manifest SHA-256 `7e1701b498d513729f00185cdf349cef357170b1eeea47fb1d3e89290c2ebe50`; source archive `b6adff8b9e52c6d5cf2c6f0f52897ba7d872c68445192190ad031c3be764f2c9`.
- Dispatch commit `37e99315f25ed4bd8fbdf9e7bb0d248cac3b1130`, request SHA-256 `2e4059d40a9bc39056e0b31aebf79084c0b36dc0e51d279b9206e9ca0c7db248`; mailbox `m6-cp3-tb199-exec` on `workflow-mailbox` matches event and source. [Run 46211813133](https://github.com/akashskypatel/Directional/actions/runs/46211813133), attempt 1, runtime job `141187089550` completed failure; both workflow schema checks, parser and mailbox PASS. Harness exit 90: `ValueError: required controls failed`. No compile, drive apply or noop job ran in this execution.
- Harness SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; case manifest `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`; inherited prefix `af860db7ef04a17ce93a3d523f2b1488c104a2f698bcf3ca04d0d0317852d4f2`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`.
- Result `15290977872`, ZIP SHA-256 `a496b4c3db0b6980ac8a11c398ed535ccbc1a2af453d15337808eb4fd663095d`; harness log `15291222017`, ZIP `36567d21230a3949f831fa5751479ec78898a1b4d9afb5a4e62915b488c0913f`; wrapper log `15291296831`, ZIP `382dc831fb788163602676a240e361105403be65c2e07d1dee45009cd7da3dd9`. All three outer hashes verified. Result manifest 2090/2090 checks, exact coverage excluding itself; root manifest `295b62f5e5b2ff27ed427ec4831689cda1ede1280e6a3dd7dfe6e13395190e17`, ledger `f450c63b182be2eaa17ca15581ad90ac0f5e3b96da925438a0c2549b41f0f1ff`, membership `a9f519ba5aa09d6d161f88fbad63254ed6a921093c65f9c313763c45dd503d95`, execution-boundary `620a2a6e0622e49847cdcd70248d6d496f2c01436c1d1b749d81e6b27e92c389` (all SHA-256).
- Exact identity, raw log hash, selected test and resource command/exit join checked for 1041 rows; 1122 unique members (1041 gated + 81 deferred), five binaries. 1031 guards and 10 positives. Immutable postflight true; no configuration, compile, relink, benchmark, package repair, source/test/fixture/gate/harness/workflow change or extra Directional execution.

## Results and inherited evidence

- 1041 planned/executed, 1040 PASS, 1 RED, 1 required control failure; 0 abnormal, missing, skipped, duplicate, unexpected pass, later-positive red or red-site mismatch.
- TB198 comparator `15281799637`, ZIP SHA-256 `a497c365b5226193430667935389897a957a29234fdeda1d0f26871921061620`, 2068/2068 checks. All rows 1–1030 (including row 858) PASS; every non-log-hash ledger field equal. 584 exact raw logs, 442 N1, 4 N3 (164, 172, 174, 176); no material differences. N3 uses whole diagnostic records with multiplicity and ordered non-record remainder preserved. No accepted-green loss.

| Row | Test | Verdict | Wall seconds | Peak RSS KiB |
|---:|---|---|---:|---:|
| 1031 | `RegionFillFragments.FragmentsPartitionEverySourceFaceByExactSegmentIncidence` | PASS | 14.03 | 75596 |
| 1032 | `RegionFillFragments.FacePartitionOracleRejectsTwoCopiesOfAHalfFace` | PASS | 0.00 | 6140 |
| 1033 | `BreakpointSourcePoint.EveryFacePieceBreakpointIsItsScheduledFraction` | RED | 14.16 | 74120 |
| 1034 | `BreakpointSourcePoint.ScheduledFractionOracleRejectsASymmetricWarp` | PASS | 13.53 | 31380 |
| 1035 | `RegionFillFragments.RingOccurrencesMatchTheWalkWithMultiplicityIncludingEdgePieces` | PASS | 14.08 | 74268 |
| 1036 | `RegionFillFragments.OccurrenceOracleRejectsADuplicatedOccurrence` | PASS | 13.53 | 31284 |
| 1037 | `RegionFillTriangulation.EverySphereRegionIsABoundExactTriangulatedDisc` | PASS | 14.10 | 31744 |
| 1038 | `RegionFillTriangulation.GenusRegionsWithoutCornerSidesAreRefused` | PASS | 0.48 | 66948 |
| 1039 | `RegionFillTriangulation.RepeatedTriangulationsAreEqual` | PASS | 14.18 | 31480 |
| 1040 | `RegionFillTriangulation.TriangulationReceiptIsPublished` | PASS | 13.92 | 31412 |
| 1041 | `RegionFillTriangulation.RefusesPastTheWorkLimit` | PASS | 13.62 | 31636 |

## Falsifier and classification

Row 1033, `BreakpointSourcePoint.EveryFacePieceBreakpointIsItsScheduledFraction`, exit 1, raw SHA-256 `bd868ccf4da13108c4e6fa6cb89eb1dcfab45d83c25684a8a6db6ad8dde63431`:

```text
../../Directional/Directional/tests/SurfaceCellTracingDisplayTests.cpp:1996: Failure
Expected: (checked) > (0U), actual: 0 vs 0

../../Directional/Directional/tests/SurfaceCellTracingDisplayTests.cpp:1997: Failure
Expected: (interiorNotMidpoint) > (0U), actual: 0 vs 0
```

The frozen row-1033 falsifier fires. The test resets both counters for each fixture (`tests/SurfaceCellTracingDisplayTests.cpp:1961–1998`); it skips every piece without `SourceFaceInteriorSupport`. At least one fixture has no checked face-piece breakpoint, hence no interior non-midpoint. Neither assertion identifies a face, span, ordinal or fixture. No coordinate inequality or `breakpoint_source_point` typed refusal is reported. **KK2 remains unproved**; the result rejects the frozen gate, not necessarily the interpolation product. Candidate `TB199-KK2` is non-stable, unadjudicated witness reach versus product admission; immediate failure is the required non-vacuity count. Review must independently identify the failing fixture and actual schedule/carrier inventory and determine whether the fixture premise is wrong or the producer has missing support. Do not change the gate, fixture, A3 counts, breakpoints or product to make this row green. No new stable event: it is an added guard, and all inherited rows pass. Row 1034 negative warp guard passes, but cannot discharge the missing positive witness. Rows 1031/1032 and 1035/1036 pass their partition and occurrence controls; rows 1037–1041 PASS on this immutable input, including the genus refusal and work limit. No new falsifier at those rows; no general theorem or production acceptance.

## Row 1040 receipt (verbatim)

```text
SphereRegionFillTriangulation region=0 built=1 triangles=194 vertices=178 interiorVertices=18 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:12
SphereRegionFillTriangulation region=1 built=1 triangles=200 vertices=181 interiorVertices=21 midpointSplits=12 boundaryEndedInteriorEdges=sameSide:0,differentSides:25
SphereRegionFillTriangulation region=2 built=1 triangles=84 vertices=83 interiorVertices=3 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:18
SphereRegionFillTriangulation region=3 built=1 triangles=188 vertices=175 interiorVertices=15 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:9
SphereRegionFillTriangulation region=4 built=1 triangles=84 vertices=83 interiorVertices=3 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:4
SphereRegionFillTriangulation region=5 built=1 triangles=194 vertices=178 interiorVertices=18 midpointSplits=3 boundaryEndedInteriorEdges=sameSide:0,differentSides:12
SphereRegionFillTriangulation region=6 built=1 triangles=194 vertices=178 interiorVertices=18 midpointSplits=0 boundaryEndedInteriorEdges=sameSide:0,differentSides:9
SphereRegionFillTriangulation region=7 built=1 triangles=198 vertices=180 interiorVertices=20 midpointSplits=11 boundaryEndedInteriorEdges=sameSide:0,differentSides:27
```

Eight sphere regions report built=1 and zero same-side boundary-ended interior edges; splits are measurements, not failures. The genus guard passed with the prescribed refusal. No square positions or region composition are credited.

## Resources and disposition

Cumulative per-process wall time 1779.67 s (TB198 1077.14 s); max RSS 91200 KiB, row 899 (TB198 91172 KiB, same row). These are resource receipts, not a controlled performance comparison or a proved runtime regression. Do not infer causation from different runner timing. CP2 491/491; last accepted pinned gate TB-REV-198 1030/1030; stable 67/17/50, debt1/deferred81 unchanged. O51 pinned, D7 carried, O52 quality, O50 open, DD5/ED4, O53/HH1/HH2, B1 held/B2 unmeasured, LL4/JJ4 remain open. No V5 or CP3/497/D0/H4 promotion.

Next: `M6-CP3-TB-REV-199`, independent review only. Re-open the primary archives and apply TR1–TR3; identify the failing KK2 fixture and adjudicate test reach versus product failure before authorizing correction. No repeat TB, rebuild, adaptation or region composition until review disposition.
