# CB-227 exact manifest and TB-EXEC-199R contract (2026-11-29 UTC)

Authority:
- [TB-REV-199 independent review](../Architecture_M6_CP3_TB_REV_199_Region_Fill_Triangulation_Independent_Review_20261129.md) and its [adversarial continuation](../Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md) (row-1033 premise, MM1–MM4);
- [TB-EXEC-199 report](Architecture_M6_CP3_TB199_Region_Fill_Triangulation_Execution_Report_20261129.md) (row 1033 falsifier fires);
- [CB-225/CB-226/TB-EXEC-199 manifest](Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Exact_Manifest.md).

CB-227 is Code + Build only, test-only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-227-P13-BREAKPOINT-FRACTION-WITNESS` — row 1033 made fixture-aware, test only

Diff [`Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Exact.diff`](../Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Exact.diff): SHA-256 `1dd7af1a2d55305775982e8a46c7b008dcd81bd0355e46e3755697bc1a10a71c`, 6,058 B, +58/−19. It applies on the CB-226 source state (HEAD).

| Path | Preimage SHA-256 (CB-226 postimage) | Postimage SHA-256 |
|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `50388b549f2df3139f16dd87bf22efa05d47968178ba81e6be8afcb11c90b2ec` | `383f2e3d21ddf8b3bfb96e550462be281c4236045e81d9da8450943a156162df` |

Content: row 1033 (`BreakpointSourcePoint.EveryFacePieceBreakpointIsItsScheduledFraction`) becomes fixture-aware.
- Exact face-fraction equality is kept for every face-supported ordinal.
- A new exact edge-parameter equality applies to every edge-supported ordinal.
- Sphere: face reach > 0 and interior non-midpoint > 0.
- genus_two: face reach == 0 (pinned by evidence rows 1029, 1031 and 1035) and edge reach > 0.
- Every ordinal must resolve. Failure messages name the fixture, span, ordinal and carrier.

No other test, product, fixture, CMake or selector change.

Pre- and postimage hashes were computed by applying the diff in a temporary detached worktree at HEAD, which was then removed.

## `M6-CP3-TB-EXEC-199R` — artifact-only full gate on the CB-227 package

**Inputs:**
- the CB-227 package (CB-226 state beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the **UNCHANGED 1041-row manifest** `Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Full_Gate_Case_Manifest.tsv`, SHA-256 `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`;
- deferred `fd433f54…64ce` (81), so membership is 1122;
- TB-EXEC-199 comparator: result artifact `15290977872` (ZIP `a496b4c3db0b6980ac8a11c398ed535ccbc1a2af453d15337808eb4fd663095d`), from the [TB-EXEC-199 report](Architecture_M6_CP3_TB199_Region_Fill_Triangulation_Execution_Report_20261129.md).

**Comparisons:**
- All 1041 rows must PASS.
- Rows 1–1030 must be N1–N3-equal to TB198 result `15281799637` (ZIP `a497c365…1620`).
- Rows 1031–1041, except 1033, must be N1–N3-equal to TB199 result `15290977872`.
- Row 1033 must PASS. It is the only expected log change.
- Row 1040 receipt must be identical to TB199.

**Falsifiers.**
- A row-1033 sphere witness failure, or an edge-fraction mismatch, falsifies the evaluator or the test premise. Record the fixture, span and ordinal.
- A genus face-support assertion firing is a premise change. STOP for review.
- Any other row change is STOP.

**Not allowed.** Product change; composition; production wiring; any change to A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; dispatch or veto change; CP3/497/D0/H4 promotion; gate credit before TB-REV-199R.

**Verification** (independent Haiku pass on the frozen diff; syntax only, not compile evidence):
- The diff applies on `fd12b6ac3` and reverse-applies exactly; hash, size and line counts match.
- The base test file equals the CB-226 postimage.
- One hunk, confined to row 1033's comment and body; no other test or helper changes.
- `-fsyntax-only` gives 0 errors. The 24 warnings are identical before and after.
- Existing helpers used: `carrier_coordinates`, `fraction_along_piece`, `face_piece_point_follows_schedule` (test file `:901`, `:945`, `:1649`).
- The edge check compares `front()` only. This is correct: `carrier_coordinates` returns the single edge parameter on an edge piece (comment `:896–898`).
- The only gate reference in code is a string in the genus assertion's message.
- Authority: [TB-REV-199 adversarial review](../Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md) (MM1–MM4).
