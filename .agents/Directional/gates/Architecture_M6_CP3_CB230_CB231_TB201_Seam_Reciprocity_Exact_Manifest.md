# CB-230, CB-231 exact manifest and TB-EXEC-201 contract (2026-11-29 UTC)

Authority:
- [A2b reciprocal trace intervals DEFN](../Architecture_M6_CP3_DEFN_P13_A2b_Reciprocal_Trace_Intervals_20261129.md) (OO1–OO2);
- [TB-REV-200 adv.](../Architecture_M6_CP3_TB_REV_200_Adversarial_Review_20261129.md) OO1–OO4 and [TB-REV-200](../Architecture_M6_CP3_TB_REV_200_Region_Composition_Independent_Review_20261129.md) NN3a/NN4a;
- region composition DEFN RC1–RC4; DESIGN §3, §7.4 (D7b), §8 reciprocal relations.

Both CBs are Code + Build only, applied in order:
- apply exactly one diff each;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-230-P13-SEAM-RECIPROCITY-CERTIFICATE` — seam reciprocity certificate, compile only, not wired

Diff [`Architecture_M6_CP3_CB230_P13_Seam_Reciprocity_Certificate_Exact.diff`](../Architecture_M6_CP3_CB230_P13_Seam_Reciprocity_Certificate_Exact.diff): SHA-256 `9f4439a78ce3adb2be7481e4352e78bbaf040f57105c4ffef264a14dcee8e412`, 25,271 B, +516/−0. It applies on the CB-229 source state (HEAD).

| Path | Preimage SHA-256 (CB-229 postimage) | Postimage SHA-256 |
|---|---|---|
| `CMakeLists.txt` | `a5e769901c6a17e4cae79657e7f274fcda81e4f1c07eb0766117e35052f52af8` | `6c95366fe2e2b41c688c5e83c14e517d620575dc0c3f435b8a344d9278fe4209` |
| `include/directional/geometry/SeamReciprocityCertificate.h` (new) | — | `ab04f9eed281b491115afc42d376588b6aaf4d54e4b8a37b261518e7dade07b4` |
| `src/geometry/SeamReciprocityCertificate.cpp` (new) | — | `f354d3696053a81f0baac634827327716cb1f613367601440813ad710bac8b82` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `456ba6e680dbff65f17888d383875876d8681def286d9ba399e584f828248f38` (CB-229 postimage) | `4655389c8056371a0afdefcc995e726f2ef681a8ee79fc751309f512dec839db` |

Content: a pure certificate over the A2b plan, the A3 schedule and the CB-229 supports, with no A2b write. For every span shared by two regions it checks exactly two occurrences, opposite orientation, equal counts, and identical boundary source points in reversed order. Typed refusals: `MissingReciprocalOccurrence`, `DuplicateOccurrence`, `OrientationNotOpposite`, `CountMismatch`, `SeamPointMismatch`, `InputMismatch`. A chained span that does not fit one logical side is refused `InputMismatch`; no chain reaches it on the sphere. No production caller.

## `M6-CP3-CB-231-P13-QUAD-SUPPORT-HARDENING` — NN3a and NN4a, compile only, not wired

Diff [`Architecture_M6_CP3_CB231_P13_Quad_Support_Hardening_Exact.diff`](../Architecture_M6_CP3_CB231_P13_Quad_Support_Hardening_Exact.diff): SHA-256 `eb2507364cb2d7b8372d9607635d22b96309c6698203926b7a768cb4be5c0f83`, 15,358 B, +208/−3. It applies on the CB-230 postimage.

| Path | Preimage SHA-256 (CB-230 postimage) | Postimage SHA-256 |
|---|---|---|
| `include/directional/geometry/RegionQuadSupport.h` | `9a30a7f617c08d750d57fae6f59da15010f8230a1ca917a703d4a632a71ca7df` (CB-229 postimage) | `61de783e267f4e8551010ce5f8b67a78474f20b68e61de15e264aacaa4d2ece2` |
| `src/geometry/RegionQuadSupport.cpp` | `6cff2b392bd5888d27eca84399dbe62fc7d74c925a92ff9b9236fa55989028b2` (CB-229 postimage) | `8e1ff660c488537234a1b0ed05087af598ccf6a146a863959c351c0038711ecf` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `4655389c8056371a0afdefcc995e726f2ef681a8ee79fc751309f512dec839db` (CB-230 postimage) | `f78177581dbf3007bf8bf481c2c38e3f4e272faf0b0b1a5847929aafbe9ec6d1` |

Content: NN3a adds a typed refusal when a quad vertex lies strictly inside two or more image triangles, even with identical points. A shared edge or vertex stays valid. NN4a validates `spanCount` and the ordinal range before enumeration, and charges every enumeration and search step to the budget. No production caller.

Pre- and postimage hashes were computed by applying both diffs in order in a temporary detached worktree at HEAD, which was then removed.

## `M6-CP3-TB-EXEC-201` — full gate on the CB-231 package

**Inputs:**
- the CB-231 package (CB-230 applied beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the **1061-row manifest** `Architecture_M6_CP3_CB230_CB231_TB201_Seam_Reciprocity_Full_Gate_Case_Manifest.tsv`, full SHA-256 `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`. Its header plus rows 1–1051 are byte-identical to the TB-EXEC-200 manifest (`3e9630c9…0c39`). It appends ten GUARD rows (1052–1061) on binary `directional_compiled_api_tests`, identity prefix `defn-a2b-reciprocal-trace:`;
- deferred `fd433f54…64ce` (81), so membership is 1142;
- TB-EXEC-200 comparator: result artifact `15300512488` (sha256 `4482cd5a254c804128d5cd4de591fc11569e4570027344dd732bccecc2ae481b`), from the [TB200 execution report](../Architecture_M6_CP3_TB200_Region_Composition_Execution_Report_20261129.md).

**Comparisons:**
- All 1061 rows must PASS.
- Rows 1–1051 must be N1–N3-equal to TB200 result `15300512488`.
- Rows 1052–1061 must PASS.
- Rows 1047–1051 must stay N1–N3-equal. The hardening must not change valid supports.
- Row 1056's receipt must be recorded verbatim in the report.

**Falsifiers.**
- A failure at row 1052, 1053 or 1054 breaks seam reciprocity. Record the span.
- A failure at row 1057, 1058, 1059 or 1060 means a witness is vacuous.
- A failure at row 1061, or any change in rows 1047–1051, means the hardening changed valid outputs.

**Not allowed.** Production wiring; any change to A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; dispatch or veto change; CP3/497/D0/H4 promotion; gate credit before TB-REV-201.

**Verification** (independent Haiku pass on the frozen diffs; syntax only, not compile evidence):
- Both diffs apply in order on `7e25c8ae8` and reverse-apply exactly. Hashes, sizes and line counts match; every pre- and postimage hash matches this manifest.
- The test hunks only append. CB-231 has three deleted lines: one header comment, expanded into the charging-order and strict-interior rule, and a `find_if`, replaced by an explicit loop that charges every comparison. Both sit at the NN3a site or the NN4a site.
- `-fsyntax-only` gives 0 errors at every step; the warning lists of existing files are unchanged. `SeamReciprocityCertificate.cpp` has 19 warnings, all from existing headers.
- CMake adds one file. No plan identifiers, no production caller, no double or float.
- The seam tests compute the expected seam count in test code from the A2b `globalTopologyPlan`, call `breakpoint_source_point` directly, and assert each tamper's specific reason.
- Authority: [reciprocal trace intervals DEFN](../Architecture_M6_CP3_DEFN_P13_A2b_Reciprocal_Trace_Intervals_20261129.md) (RT1–RT3).
