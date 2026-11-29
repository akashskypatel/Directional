# CB-232, CB-233 exact manifest and TB-EXEC-202 contract (2026-11-29 UTC)

Authority:
- [A4 sphere assembly DEFN](../Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md) (SA1–SA2, OO3 falsifiers);
- [TB-REV-201 adv.](../Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md) QQ2–QQ3;
- [TB-REV-201](../Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md) (PP1, accepted 1061/1061);
- [TB-REV-200 adv.](../Architecture_M6_CP3_TB_REV_200_Adversarial_Review_20261129.md) OO3–OO4; DESIGN §2.1, §3 (A5–A8), §8.

Both CBs are Code + Build only, applied in order:
- apply exactly one diff each;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-232-P13-EXACT-SPHERE-ASSEMBLY` — exact sphere assembly, compile only, not wired

Diff [`Architecture_M6_CP3_CB232_P13_Exact_Sphere_Assembly_Exact.diff`](../Architecture_M6_CP3_CB232_P13_Exact_Sphere_Assembly_Exact.diff): SHA-256 `84f84819c806ad466a8f009d451d7bb5f7aeba72b51328d6b56d94b4dfac606d`, 32,556 B, +719/−0. It applies on the CB-231 postimage (HEAD `850ec6885`).

| Path | Preimage SHA-256 (CB-231/230 postimage) | Postimage SHA-256 |
|---|---|---|
| `CMakeLists.txt` | `6c95366fe2e2b41c688c5e83c14e517d620575dc0c3f435b8a344d9278fe4209` | `da2424a3363ba41a6d3a9fa9525926e69a7f8f8dcd799d4ba9963be3c41f0ad7` |
| `include/directional/geometry/CertifiedQuadComplexAssembly.h` (new) | — | `a54036e4d4e01c76d3d1c0d1e44d970af753b78c6d2b32fcd8c7c28fd4fcebda` |
| `src/geometry/CertifiedQuadComplexAssembly.cpp` (new) | — | `3aa17964e540cfadac8c340253e3ad62d90d568fc369ccd23f875db66906873f` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `f78177581dbf3007bf8bf481c2c38e3f4e272faf0b0b1a5847929aafbe9ec6d1` (CB-231 postimage) | `f902b484590127ebb61b70f98ac3c783fa96ddaaf667541089cafb5171ae5fc0` |

Content: `assemble_certified_quad_complex` takes the eight `RegionQuadSupport`s, the CB-230 `CertifiedSeam`s and the plan's walk nodes. It merges only by schedule-side span-end walk nodes and certified seam pairs, never by point equality. Typed refusals: `InputMismatch`, `IdentifiedPointsDiffer`, `OpenOrNonManifoldEdge`, `InconsistentOrientation`, `Disconnected`, `WorkLimitExceeded`. No production caller.

## `M6-CP3-CB-233-P13-SPHERE-GEOMETRY-AND-VALIDATION` — A7 and A8 on the assembled sphere, compile only, not wired

Diff [`Architecture_M6_CP3_CB233_P13_Sphere_Geometry_And_Validation_Exact.diff`](../Architecture_M6_CP3_CB233_P13_Sphere_Geometry_And_Validation_Exact.diff): SHA-256 `8c4555740a34dfde43beb7eb0152622319ffd7e3f67e47b7423a731d7cfe7df1`, 17,559 B, +339/−0. It applies on the CB-232 postimage.

| Path | Preimage SHA-256 (CB-232 postimage) | Postimage SHA-256 |
|---|---|---|
| `CMakeLists.txt` | `da2424a3363ba41a6d3a9fa9525926e69a7f8f8dcd799d4ba9963be3c41f0ad7` | `2c7fa4d636cc1b077cd07aac6dfe186cae0817349f105aa5d0fffd14f34a8028` |
| `include/directional/geometry/AssembledQuadMeshGeometry.h` (new) | — | `d2ef858cad463a09cda121d53e3a6d473e25ff6591672f2d86ac878bced134d4` |
| `src/geometry/AssembledQuadMeshGeometry.cpp` (new) | — | `b688092401134ee3f8b76bb83855bd6c836d7c91a519ed1d1e81c89ccc8b40c0` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `f902b484590127ebb61b70f98ac3c783fa96ddaaf667541089cafb5171ae5fc0` (CB-232 postimage) | `4272b292aff622c26459c11784631363a6403078d0bdb2d255603624e1b37d2f` |

Content: `evaluate_exact_source_point` takes the exact dyadic sum and rounds once. `assembled_quad_mesh` builds a `PureQuadMesh` with vertices, positions and quads. It runs the existing `validate_pure_quad_completion` and asserts pure quads, manifold and χ = 2. Inverted elements are a receipt only, not an assertion (QQ3; classified by the OO4 census). No production caller.

Pre- and postimage hashes were computed by applying both diffs in order in a temporary detached worktree at HEAD `850ec6885`, which was then removed. Both diffs passed `git apply --check` before applying.

## `M6-CP3-TB-EXEC-202` — full gate on the CB-233 package

**Inputs:**
- the CB-233 package (CB-232 applied beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the **1072-row manifest** `Architecture_M6_CP3_CB232_CB233_TB202_Sphere_Assembly_Full_Gate_Case_Manifest.tsv`, full SHA-256 `22e4078aa5f2b11007c5daaa982ca556493c53270201a639f79af869e3d785c4`. Its header plus rows 1–1061 are byte-identical to the TB-EXEC-201 manifest (prefix SHA-256 `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`). It appends eleven GUARD rows (1062–1072) on binary `directional_compiled_api_tests`, identity prefix `defn-a4-sphere-assembly:`;
- deferred `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81), so membership is 1153;
- TB-EXEC-201 comparator: result artifact `15309579314` (ZIP sha256 `69f603c5a82aeafebfbf7731f9ea1de4aa0483a2380babc630f3a14bc9bf560e`), from the [TB201 execution report](../Architecture_M6_CP3_TB201_Seam_Reciprocity_Execution_Report_20261129.md).

**Comparisons:**
- All 1072 rows must PASS.
- Rows 1–1061 must be N1–N3-equal to TB-EXEC-201 result `15309579314`.
- Rows 1062–1072 must PASS.
- Receipts at rows 1067 and 1072 are recorded verbatim in the report.

**Falsifiers.**
- A failure at row 1063 falsifies OO3, the whole A2a→A4 chain's global prediction. Record the exact V, E, F and valence census measured, and do not adapt.
- A failure at row 1062 or 1071 names a typed refusal or validator finding. Record it.
- A failure at row 1068 means a witness is vacuous.
- A non-zero inverted-element count in row 1072 is a measurement for the OO4 quality census, not a failure.

**Performance note.** The validator does linear lookups, about 2e8 steps, so rows 1071 and 1072 may run slower. Record wall time for every row.

**Not allowed.** Production wiring; any change to A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; dispatch or veto change; CP3/497/D0/H4/V5 promotion; gate credit before TB-REV-202.

**Verification** (independent Haiku pass, syntax only; this is not compile evidence; SA4 of the DEFN):
- Both diffs apply in order on `850ec6885` and reverse-apply exactly. Hashes, sizes and line counts match this manifest.
- The CB-233 test-file postimage is `4272b292aff622c26459c11784631363a6403078d0bdb2d255603624e1b37d2f`. The author's reported `5097905a…` was a reporting slip; the diff bytes are authoritative.
- The test hunks only append. `-fsyntax-only` gives 0 errors at every step. The test file's 24 warnings are unchanged; the warnings in the new `.cpp` files all come from existing headers.
- Merges come only through the node-key map and certified seam pairs (union-find). Points are compared only to refuse `IdentifiedPointsDiffer`.
- The OO3 counters live in test code and assert every figure. The validator reads only `quads`, `vertexPositions` and `vertices`.
- The exact dyadic read of input coordinates into `mpq` is the specified read, not a double-precision defect. Rounding happens once.
- Gate TSV `22e4078a…85c4`; header plus rows 1–1061 equal `b86a8347…08ea`; membership 1153.
- Not compile or runtime evidence. The CB and TB runs are pending.
