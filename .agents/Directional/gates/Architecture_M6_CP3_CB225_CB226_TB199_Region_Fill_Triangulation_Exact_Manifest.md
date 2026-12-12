# CB-225, CB-226 exact manifest and TB-EXEC-199 contract (2026-11-28 UTC)

Authority:
- [fill-triangulation DEFN](../Architecture_M6_CP3_DEFN_P13_A4_Disc_Fill_Triangulation_20261128.md) (TR1–TR3);
- [TB-REV-198 adv.](../Architecture_M6_CP3_TB_REV_198_Adversarial_Review_20261128.md) LL1–LL5 and [TB-REV-198](../Architecture_M6_CP3_TB_REV_198_Region_Fill_Domain_Independent_Review_20261128.md) KK1–KK3;
- fill-domain DEFN FD1–FD4; DEFN-65C A4D2/A4D3; DESIGN §3, §4.9, §5.1, §7.4.

Both CBs are Code + Build only, applied in order:
- apply exactly one diff each;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-225-P13-FILL-DOMAIN-PARTITION-ORACLES` — test-only oracles, compile only

Diff [`Architecture_M6_CP3_CB225_P13_Fill_Domain_Partition_Oracles_Exact.diff`](../Architecture_M6_CP3_CB225_P13_Fill_Domain_Partition_Oracles_Exact.diff): SHA-256 `27f6f04c8fa2a84b8b06447d8067b4d7068d547bf1f7a0ade36c7f8582dc4d02`, 32,883 B, +669/−0. It applies on the CB-224 source state (HEAD). It appends only; no existing test is changed.

| Path | Preimage SHA-256 (CB-224 postimage) | Postimage SHA-256 |
|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `82708ddacd6be37903343eb09711a6580111ba2d95d4a83233dad2ad4b87dd85` | `e9fa063d1b1b11d09a18e6c51906835fb99abcffa633d9df821024aaed2b6409` |

Content: KK1 exact oriented segment incidence partition; KK2 face-piece fraction equals scheduled numerator/denominator, including a non-midpoint interior ordinal; KK3 counted directed occurrences including edge pieces; negative witnesses (two half-face copies, a symmetric warp, a duplicated occurrence), each asserting its intended reason. Existing rows are kept.

## `M6-CP3-CB-226-P13-REGION-FILL-TRIANGULATION` — exact triangulation and side binding, compile only, not wired

Diff [`Architecture_M6_CP3_CB226_P13_Region_Fill_Triangulation_Exact.diff`](../Architecture_M6_CP3_CB226_P13_Region_Fill_Triangulation_Exact.diff): SHA-256 `bf1647c2682e1cc7cb0c1a62828b8b0614ab56bdf97cd493ddae08ca29bc01d2`, 45,871 B, +960/−0. It applies on the CB-225 postimage.

| Path | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|
| `CMakeLists.txt` | `cf669717032ac6fab8e6d4b12920a741a22b0ba3312a479d579cf8f9472532de` (CB-224 postimage) | `1a37e132db0a2beccafeef31682748304237df7c80aa7ac9e0caa93b96dd48cd` |
| `include/directional/geometry/RegionFillTriangulation.h` (new) | — | `b5daa439d64afcbf8aa445e5d4e1e5d36e8b26dfa2a395a93a9d8e2ec6751de6` |
| `src/geometry/RegionFillTriangulation.cpp` (new) | — | `463e2f8a733d895d1fca99e260974f7ccf36945a421d911e6d9c80ca243f7ae6` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `e9fa063d1b1b11d09a18e6c51906835fb99abcffa633d9df821024aaed2b6409` (CB-225 postimage) | `50388b549f2df3139f16dd87bf22efa05d47968178ba81e6be8afcb11c90b2ec` |

Content: `triangulate_region_fill_domains(plan, baseline, schedules, cornerSides, domains, workLimit)`, default work limit 2^28 exact predicate evaluations per region. Typed refusals: `NoCornerSides`, `InputMismatch`, `BreakpointNotOnRegionBoundary`, `FragmentNotTriangulable`, `BoundaryNotOneCycle`, `DividingEdgeOnOneSide`, `WorkLimitExceeded`. Breakpoint insertion is identified with existing ring vertices. Exact strictly-positive ear clipping. Same-side interior edges are split at the exact midpoint. No square positions, no map, no production caller.

Breakpoint convention: a corner belongs to the side it starts, so side k holds count_k breakpoint vertices.

Pre- and postimage hashes were computed by applying both diffs in order in a temporary detached worktree at HEAD, which was then removed. The CB-226 product files are unchanged from the first draft; only the test-file preimage changed with the revised CB-225.

## `M6-CP3-TB-EXEC-199` — full gate on the CB-226 package

**Inputs:**
- the CB-226 package (CB-225 applied beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the **1041-row manifest** `Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Full_Gate_Case_Manifest.tsv`, full SHA-256 `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`. Its header plus rows 1–1030 are byte-identical to the TB-EXEC-198 manifest (`af860db7…d4f2`). It appends eleven GUARD rows (1031–1041) on binary `directional_compiled_api_tests`, identity prefix `defn-a4-fill-triangulation:`;
- deferred `fd433f54…64ce` (81), so membership is 1122.

**Comparisons:**
- All 1041 rows must PASS.
- Rows 1–1030 (row 858 included) must be N1–N3-equal to TB198 result `15281799637` (ZIP `a497c365…1620`).
- Rows 1031–1041 must PASS.
- Row 1040 is a receipt. Its output must be recorded verbatim in the report.

**Falsifiers.**
- A failure at 1031, 1033 or 1035 falsifies the CB-223/CB-224 product (partition, fraction, occurrence). Record the face, span or arc.
- A failure at 1032, 1034 or 1036 means the oracle is vacuous.
- A failure at 1037 names its typed refusal or invariant.
- At 1038, any genus region that triangulates falsifies the GG3 premise.
- Non-zero split counts in 1040 are measurements, not failures.

**Not allowed.** Production wiring; any change to A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; dispatch or veto change; CP3/497/D0/H4 promotion; gate credit before TB-REV-199.

**Verification** (independent Haiku pass on the final diffs; syntax only, not compile evidence):
- Both diffs apply in order on `1d5616b81` and reverse-apply exactly. Hashes, sizes and line counts match, and every pre- and postimage hash matches this manifest.
- The CB-226 product files are identical to the first draft.
- CB-225 has 0 deletions and appends only.
- `-fsyntax-only` gives 0 errors at every step. The test file's warning list is unchanged (24). `RegionFillTriangulation.cpp` has 19 warnings, all from existing headers.
- The CMake change only adds `RegionFillTriangulation.cpp`. All 11 test names match the TSV, and there is no production caller.
- All three negative witnesses assert their intended reason (test file `:1929–1957`, `:2007–2107`, `:2126–2152`).
