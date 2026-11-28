# CB-223, CB-224 exact manifest and TB-EXEC-198 contract (2026-11-28 UTC)

Authority:
- [fill-domain DEFN](../Architecture_M6_CP3_DEFN_P13_A4_Disc_Fill_Domain_20261128.md) (JJ2–JJ5);
- [TB-REV-197 adv.](../Architecture_M6_CP3_TB_REV_197_Adversarial_Review_20261128.md) JJ1–JJ5;
- DEFN-65C A4D2 part 3 and A4D3; DESIGN §3, §4.8, §4.9, §5.1, §6.3, §7.4 (D7b).

Both CBs are Code + Build only, applied in order:
- apply exactly one diff each;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-223-P13-BREAKPOINT-SOURCE-POINT` — A3-module breakpoint evaluator, compile only, not wired

Diff [`Architecture_M6_CP3_CB223_P13_Breakpoint_Source_Point_Exact.diff`](../Architecture_M6_CP3_CB223_P13_Breakpoint_Source_Point_Exact.diff): SHA-256 `9ab98904f22c13729e851f8aa4c3aaf40e756e5728a248194418ed22742c2269`, 20,627 B, +375/−0. It applies on the CB-222 source state (HEAD).

| Path | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|
| `include/directional/geometry/GlobalConformityBaseline.h` | `4d9d8edababa0dc5a4a042bbf7dfd10e8d7b98c30f60df353459df533d116627` | `ef3f00c8fbb781727e6af0148d67ef02859409c75c76ee193e211bb10041e09c` |
| `src/geometry/GlobalConformityBaseline.cpp` | `b618379d7650bc7e328c8132a54bc1c972e940b8cdd7f476c835c7600249b63e` | `3adad48302e7f9bdba0c0e2c28cea7ac4158f969f5bf011d8280a82be4c07b42` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `f6265aac642e0cd2a69fa33a8e039e256f56935cecc91ff8acd7242a88f6ee19` | `d6e3bead9b9e7a7723d891b4fc4d14b715937c808b3497ba03412780c4d7b5b2` |

Content: `breakpoint_source_point` in the A3 module. Face piece: exact barycentric interpolation between the piece's ends. Edge piece: the edge parameter. Typed failures `SpanNotScheduled`, `OrdinalOutOfRange`, `SupportPieceUnreadable`. `edge_arc_schedule` is untouched (O50 later). No production caller.

## `M6-CP3-CB-224-P13-REGION-FILL-FRAGMENTS` — exact region fragment rings and coverage oracle, compile only, not wired

Diff [`Architecture_M6_CP3_CB224_P13_Region_Fill_Fragments_Exact.diff`](../Architecture_M6_CP3_CB224_P13_Region_Fill_Fragments_Exact.diff): SHA-256 `f2fd0b31e69ea5c6d27423d7f79e57e4360720c6a0e655470ce960fe50843aa2`, 41,891 B, +899/−0. It applies on the CB-223 postimage.

| Path | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|
| `CMakeLists.txt` | `3808906189f32167f7c70c2c965e9b6aeb3a34fc39cfd61cf41435d452ea1cd4` | `cf669717032ac6fab8e6d4b12920a741a22b0ba3312a479d579cf8f9472532de` |
| `include/directional/geometry/RegionFillFragments.h` (new) | — | `c6597b1a1621f3876fe4c66ef841cf9991137415f0a67bdbd262983c3136b556` |
| `src/geometry/RegionFillFragments.cpp` (new) | — | `965396fc67b40c4d53a6e62e4b06abe39e47fdc45fa71ab74d651bbab921b994` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `d6e3bead9b9e7a7723d891b4fc4d14b715937c808b3497ba03412780c4d7b5b2` (CB-223 postimage) | `82708ddacd6be37903343eb09711a6580111ba2d95d4a83233dad2ad4b87dd85` |

Content: `build_region_fill_fragments` gives exact CCW face-barycentric rings per (face, region), with eight typed refusals. The test side carries the exact coverage oracle. No production caller.

Pre- and postimage hashes were computed by applying the two diffs in order in a temporary detached worktree at HEAD, which was then removed.

## `M6-CP3-TB-EXEC-198` — full gate on the CB-224 package

**Inputs:**
- the CB-224 package (CB-223 applied beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the **1030-row manifest** `Architecture_M6_CP3_CB223_CB224_TB198_Region_Fill_Domain_Full_Gate_Case_Manifest.tsv`, full SHA-256 `af860db7ef04a17ce93a3d523f2b1488c104a2f698bcf3ca04d0d0317852d4f2`. Its header plus rows 1–1023 are byte-identical to the TB-EXEC-197 manifest (`775b7662…a433`). It appends seven GUARD rows (1024–1030) on binary `directional_compiled_api_tests`, identity prefix `defn-a4-fill-domain:`;
- deferred `fd433f54…64ce` (81), so membership is 1111.

**Comparisons:**
- All 1030 rows must PASS.
- Rows 1–1023 (row 858 included) must be N1–N3-equal to TB197 result `15273792349` (ZIP `ec69e6fc…8ee0`).
- Rows 1024–1030 must PASS.
- Row 1029 is a receipt. Its output for both fixtures (sphere and genus_two) must be recorded verbatim in the report.

**Falsifiers.**
- A row-1024 failure falsifies the evaluator (ends, D7b reversal, on-piece, order, or edge agreement). Record which.
- Row 1026 failing to build names its typed refusal, and that refusal is the finding.
- A row-1027 failure falsifies the exact partition. Record the face.
- A row-1028 failure falsifies the region/walk binding.
- Non-zero `zeroArea` or collinear counts in row 1029 are measurements for the triangulation DEFN, not failures.

**Not allowed.** Production wiring; any change to A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; dispatch or veto change; CP3/497/D0/H4 promotion; gate credit before TB-REV-198.

**Verification** (independent Haiku pass, syntax only; not compile evidence):
- Both diffs apply in order on `89066d390` and reverse-apply exactly. Hashes, sizes and line counts match, and every pre- and postimage hash matches this manifest.
- `-fsyntax-only` gives 0 errors at every step.
- Location-stripped warning lists for existing files are unchanged (20 and 24). `RegionFillFragments.cpp` has 19 warnings, all from existing headers.
- No plan identifier appears in code. The one "A3" in a comment is the DESIGN stage name.
- The CMake change only adds `RegionFillFragments.cpp`. The test file is in `directional_compiled_api_tests`, the binary of row 858.
- No existing test body changes. Four function-local fixture caches are added; the existing cache and `run_fixture` signature are unchanged.
- No production caller.
