# CB-262 / CB-262B exact manifest and TB-EXEC-221 contracts (2026-12-04 UTC)

**Authority.**
- The region pair-intersection definition, `Architecture_M6_CP3_DEFN_P13_Region_Pair_Intersection_20261204.md` (D1–D12). It includes the D7 addendum: Review accepted row 1128 as the predicate-level reaching negative, subject to C1, and C1 is met by row 1134.
- TB-REV-220, the independent review, including its continuation section on sequencing.
- TB-EXEC-220 result `15811638805` (ZIP SHA-256 `daedccc79c5312c9160c27aa57a194382dd870edfc7b5a61d5988427237cb5e1`). It is the comparator for every inherited row.

**What the CB turns may do.**
- CB-262 and CB-262B are Code + Build only.
- Each turn applies exactly one diff and compiles the CB-258 target set: `directional_core`, `directional_pipeline`, the four surface-cell test binaries, `directional_compiled_api_tests` and `directional_benchmarks`, with GMP/GMPXX and `runtimeExecution=false`.
- Each turn then commits exactly its diff.
- Any hash, path, patch, blob, compile or link mismatch is a STOP. Do not adapt and never edit a diff.
- A CB turn runs no test or gate.
- CB-262 must not apply the CB-262B diff.

**Base.**
- HEAD at definition time is `4a3dbab3f`. It differs from `77f66fc72` only in `STATUS`.
- The base blobs below are what matter. Later docs-only commits do not change them.
- Slice B's base is slice A's postimage. On the two chain files, that postimage equals the HEAD blob.

## `M6-CP3-CB-262-P13-REGION-PAIR-INTERSECTION` (slice A: the certificate)

Diff `Architecture_M6_CP3_CB262_P13_Region_Quad_Separation_Certificate_Exact.diff`:
- SHA-256 `9350fbe954ec36e8f89efb97ecd1869c8a0ed82a3a5d96480144c4e94aa2c9c1`;
- 34,376 B, +655/−0, 3 paths.

| Path | Pre blob | Post blob | Post SHA-256 | +/− |
|---|---|---|---|---|
| `include/directional/geometry/AssembledQuadMeshGeometry.h` | `6b7c5ae777478ae3caee30b9926e0ffe4f7074ec` | `7fd8eaed542f0c05aa913ba9107f90149a8f51ab` | `808fc2b9e112b4af497847202935160d1218201437f42eb8b751b4af2961174e` | 58/0 |
| `src/geometry/AssembledQuadMeshGeometry.cpp` | `9f406eaf168b86a718c96eeeaae0756ec9a99e36` | `aa5192630b1e57cde8130c52ec7d45a011452590` | `54741205e2a6299d95094028a75dc0c9c95359fecfde22de521e18623f02fa09` | 271/0 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `a0e9fae27359b38f3134b0c42224fe6fdf636cce` | `aa5c760ec078a5e79d36fadf427a285904f2aa6a` | `fb4dcaf8a7f0ee32af8530fdf2292fac37a023bdaafbb75aa0d86b0143b75e0a` | 326/0 |

Pre SHA-256:
- header `79f9afaa7bbd7a212c434b97e1aab56965eee7591b7b53aac7f7c15a3c90aa86`;
- source `709d588f9818bf403446e469f93955fd1cef8fffbd9844d3b803736590f19ea7`;
- tests `68a186d855bd5e8f39ba319915b596d22898b05153d44a33d0afc4efc1473f45`.

**What the diff changes.**
- **Header.** Adds:
  - `RegionQuadSeparationFailureReason`, with `input-mismatch` = 0, `work-limit-exceeded` = 1 and `quads-intersect` = 2;
  - its name function;
  - `RegionQuadSeparationFailure{reason, region, quad, otherQuad}`;
  - `certify_region_quad_separation(mesh, complex, supports, workLimit = kRegionQuadSupportWorkLimit)`, with its public contract doc;
  - `#include <vector>`.
- **Source.** Adds:
  - an anonymous namespace of exact GMP predicates: 3D and 2D orientation, closed segment and triangle incidence, the two-split triangles of a quad, and the shared-id and exact double-box tests;
  - the name function and the certificate;
  - `#include <array>`.

  Nothing existing changes.
- **Tests.** Helpers and five tests are appended after the last line; no existing line changes. Line numbers below are post-slice-B; slice A alone places them 5 lines earlier.
  - `RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift` (T:9290)
  - `RegionQuadSeparation.RefusesClosedContactUnderEitherSplitAndNotAGap` (T:9345)
  - `RegionQuadSeparation.TestsOnlyQuadsOfOneRegionThatShareNoVertex` (T:9391)
  - `RegionQuadSeparation.ChargesEachRegionOneStepPerQuadAndPerPair` (T:9426)
  - `RegionQuadSeparation.RefusesAMeshThatDoesNotHoldTheSupportsQuads` (T:9460)

## `M6-CP3-CB-262B-P13-REGION-PAIR-INTERSECTION-CHAIN` (slice B: wiring and registration)

Diff `Architecture_M6_CP3_CB262B_P13_Region_Quad_Separation_Chain_Exact.diff`:
- SHA-256 `c0b325d28647500d234cebd159dd419925226cf5623bea7b828ec252e18c7585`;
- 10,951 B, +138/−3, 3 paths.

| Path | Pre blob (slice-A post) | Post blob | Post SHA-256 | +/− |
|---|---|---|---|---|
| `include/directional/geometry/RegionQuadMeshChain.h` | `852f8974384f89bc5d4db0876f6fc75bf5151957` (= HEAD) | `f67684898740baa9383b61f25abd69d14facffac` | `228268e6ea9a876b6974dbb4a40e0736531805e0dbad76a788f94fbaaeacbdc6` | 6/2 |
| `src/geometry/RegionQuadMeshChain.cpp` | `0c738709959ec290313e2e4f0d4a6a8f7c68f1fe` (= HEAD) | `3afc6b30133d6ad660174af6240e5e2e3d44cc66` | `305e5641a1c2a071a1e2904b44fdcf6d298d91364408fc997d54518443fdf01d` | 7/1 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `aa5c760ec078a5e79d36fadf427a285904f2aa6a` | `8f91ad712ec9dbba3206037b7a84e7c23c0eb677` | `9967f3df9571fd111c7c3bc7019886fee30ae127b497c1b6fdc939c2bfd9fa0f` | 125/0 |

Pre SHA-256 values: the chain header is `45f01bb745cec06d035e37155c7d8b20016f8ef28c1dfda6f7abfd1539d404f1`, the chain source is `b45161bad127748f6e7a25add13868e8d640ad6195e01c81de07185f6157cd53`, and the tests file is `fb4dcaf8a7f0ee32af8530fdf2292fac37a023bdaafbb75aa0d86b0143b75e0a` (the slice-A post).

**What the diff changes.**
- **Chain signature.** `build_region_quad_mesh` gains a last parameter `std::size_t separationWorkLimit = kRegionQuadSupportWorkLimit`.
  - The default equals the certificate's own default, so every existing call keeps its behaviour.
  - The certificate is the only reader of the parameter.
- **Chain body.** Once `assembled_quad_mesh` succeeds (`RegionQuadMeshChain.cpp:234`), the chain calls `certify_region_quad_separation(*mesh, products.complex, products.supports, separationWorkLimit)`.
  - On refusal it returns `run.failed(Stage::Mesh, <reason name>, <region>)`.
  - The doc comment names the certificate, the limit and the failure mapping.
- **Row 1103** gains a `Stage::Mesh` table entry (T:6375) listing the three reason names. The classifier is unchanged: Mesh is Rejected for every reason.
- **New tests:**
  - `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge` (T:9506);
  - `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` (T:9581). This is the wiring row (DEFN D7 addendum).

## Verification (definition turn; no build, link or run)

**Applying the diffs.** In worktree `CLAUDE_pair_verify`, created from `4a3dbab3f` with a clean tree:
- Slice A passes `git apply --check` and applies, at 58/0, 271/0 and 326/0.
- Slice B then passes `--check` and applies, at 6/2, 7/1 and 125/0. It also reverses cleanly.
- All five post blobs equal the tables, and equal the authoring worktree's files.

**Hygiene.**
- `git diff --check` is clean, and no added line exceeds 100 columns.
- No added line holds a plan, turn or gate-row ID. The pattern checked was `M6|CP3|CB-?NN|TB-?N|DEFN|RA-N|ARN|QR5|P13|row 1NNN`.

**Model check.**
- A Python exact-rational model of the triangle predicate agrees with an independent separating-axis oracle on 180,000 random closed-triangle pairs, with 0 mismatches.
- The same model derives the geometric outcomes and work stops asserted in the five slice-A tests.
- The binding refusals and the two-region budget follow from the code, not from the model.
- The model is not evidence about the C++.

**`-fsyntax-only`, base vs post** (not compile evidence). Flags: `-std=c++20 -O3 -DNDEBUG -Wall -Wextra -DUSE_GMP_ENABLED`, with includes from the main checkout's `external/`.
- After both slices, `AssembledQuadMeshGeometry.cpp`, `RegionQuadMeshChain.cpp` and the tests file give 0 errors.
- Warning counts (clang / GCC 16) are 23/15, 23/15 and 28/23. The warning multisets, with line numbers stripped, are identical to the base.
- Slice A alone was checked the same way in the first freeze, with the same result.
- Negative control: the post tests file compiled against the base chain header gives exactly one error on each compiler: "too many arguments … expected at most 7, have 8" at the wiring row's chain call. So the wiring row needs the new parameter and the check detects errors.

## Gate TSVs (column format as TB220: `row kind identity test binary expect asserted_site`)

**Slice TSV** `gates/Architecture_M6_CP3_CB262_TB221_Region_Quad_Separation_Certificate_Slice_Case_Manifest.tsv`:
- SHA-256 `d638f0637aa612789511caa6107ac401ad5840c1ad4a0c28370926cf2159fde9`.
- 2,162 B, 10 rows, 11 lines.
- Membership is **10**; the deferred ledger is not part of the slice.
- Each line is the full-gate line with only `row` renumbered:

| Slice rows | Full-gate rows |
|---|---|
| 1–5 | 1069, 1070, 1103, 1107, 1109 (inherited; row 1103 still has its pre-slice-B body) |
| 6–10 | 1128–1132 (new) |

**Full-gate TSV** `gates/Architecture_M6_CP3_CB262B_TB221_Region_Pair_Intersection_Full_Gate_Case_Manifest.tsv`:
- SHA-256 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`.
- 176,498 B, 1134 rows, 1135 lines.
- The first 1128 lines (174,977 B: the header and rows 1–1127) are byte-identical to the TB220 TSV `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`.
- **New rows 1128–1134.** Each is GUARD, PASS, `-`, binary `directional_compiled_api_tests`, with identity `defn-region-pair-intersection:<lowercase suite.test>`:
  - rows 1128–1132: the five slice-A tests, in the order above;
  - row 1133: `RegionQuadMeshChain.SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge`;
  - row 1134: `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort`.
- **Checks:**
  - row ids equal line positions;
  - identities and (binary, test) pairs are unique;
  - no filter holds a wildcard;
  - every new or slice filter names exactly one `TEST` in the post file;
  - no new name is in the TB220 TSV or in the deferred ledger v5 (`Architecture_M6_CP3_RP01_Off_Gate_Deferred_Ledger_v5.tsv`, 81 rows).
- **Membership:** 1134 + 81 = **1215** (TB220: 1208).

## `M6-CP3-TB-EXEC-221-SEPARATION-SLICE` (slice TSV, after CB-262)

**Pass rule.**
- All 10 rows PASS.
- Slice rows 1–5 are byte-equal to TB220 result `15811638805` under N1 (GoogleTest timing fields) and N2 (CRLF) only.
- No Review turn follows a PASS.

**STOP on any of these:**
1. a red slice row 6–10, which assert exact derived values (no test is edited to green);
2. an inherited row that is red or not byte-equal;
3. a cost STOP;
4. a missing or mismatched CB-262 post blob in the executed source.

**Cost STOPs.**
- Row 1069 above 89.48 s, or row 1070 above 91.04 s (2 × TB220).
- Rows 1103, 1107 and 1109 above 30 s.
- Any new row above 600 s, exit 124, or the job ending before a verdict.
- There is no rerun.

## `M6-CP3-TB-EXEC-221` (full TSV, after CB-262B)

**Pass rule.** All 1134 rows PASS, with membership 1215. The row classes are in DEFN D8.
- **(a) Asserted exact rows 1128–1134.** A red row is a STOP.
  - In row 1133, a red on the vertex-sharing counts (3,745 per disc, 31 per grid), on the region sizes, or on the work-charge refusal is a derivation error: STOP to Review.
  - A red row 1133 whose message shows a separation refusal at the full charge falsifies H0: STOP to Review.
  - A red row 1134 means the chain does not run the certificate, does not pass it the limit, or maps its refusal wrongly: STOP to Review.
- **(b) Row 1103.** It is edited, must PASS, and must be byte-equal under N1/N2; its passing log prints only the GoogleTest lines.
- **(c) Behaviour-risk rows.** These build the sphere chain at the default limit, which now runs the certificate: 1096, 1097, 1098, 1101, 1102, 1105, 1106, 1108, 1110, 1111, 1112 and 1119–1125.
  - Under H0 (DEFN D8) each is byte-equal to TB220 under N1/N2.
  - A red row or any byte difference means H0 is false: STOP to Review. No test is edited to green.
- **(d) All other rows** are byte-equal to TB220 under N1/N2.
- **Row 1133 receipts.** Exactly 8 lines of the form `SeparationCandidates region=<r> quads=<n> vertexSharingPairs=<s> boxOverlapPairs=<b>`, for r = 0…7:
  - n = 32 and s = 31 for r = 2 and r = 4;
  - n = 985 and s = 3745 otherwise;
  - b is receipt-only.
  - Σb above 194 is a derivation error routed to Review, not a product STOP. (194 is row 1083's widened-box `pairsTested`, a superset of the exact-box intra-region candidates.)
- **Row 1134** prints nothing beyond the GoogleTest lines.

**Cost STOPs.**
- The total gate time above 1.10 × 4692.81 s = 5162.09 s (the TB220 total, summed from its 1127 time files).
- Any row above 600 s, exit 124, or the job ending before a verdict.
- Any inherited row above 2 × its TB220 time, with a 30 s floor. Class (c) rows carry at most 2,914,686 added certificate steps and fall under this rule.
- New rows 1128–1134 use the 600 s cap only.
- There is no rerun, and no expected wall times are claimed.

**Not a STOP, but recorded:** the Σb value, and `accepted=false` in rows 1119 and 1120.
