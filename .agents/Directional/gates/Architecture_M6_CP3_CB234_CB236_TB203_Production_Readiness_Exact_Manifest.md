# CB-234, CB-235, CB-236 exact manifest and TB-EXEC-203 contract (2026-11-29 UTC)

Authority:
- [DEFN A4 production readiness hardening](../Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md) (HR1–HR4, primary);
- [TB-REV-202 independent review](../Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md) (1072/1072 accepted);
- [TB-REV-202 adversarial review](../Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md) RR1–RR4;
- [DEFN A4 sphere assembly](../Architecture_M6_CP3_DEFN_P13_A4_Sphere_Assembly_20261129.md) SA1–SA4;
- TB-REV-201 PP1; DESIGN §2.1 items 5, 8, 9; §5.1.

Each CB is Code + Build only, applied in order:
- apply exactly one diff each, in the order CB-234, CB-235, CB-236;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-234-P13-EXACTLY-ONCE-CONSUMPTION` — exactly-once consumption, compile only, not wired

Diff [`Architecture_M6_CP3_CB234_P13_Exactly_Once_Consumption_Exact.diff`](../Architecture_M6_CP3_CB234_P13_Exactly_Once_Consumption_Exact.diff): SHA-256 `2bba6da2076973053a1704da36a95eadd1d9ea8b81790895f39d2b7bd74d7106`, 23,861 B, +342/−6. It applies on the CB-233R postimage (HEAD `91098bf8e`).

| Path | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|
| `include/directional/geometry/CertifiedQuadComplexAssembly.h` | `a54036e4d4e01c76d3d1c0d1e44d970af753b78c6d2b32fcd8c7c28fd4fcebda` (CB-232 postimage) | `0e192a1640c8a8955d567780e1dbe2aff705ae86eeece98fb35e6f0f6a1e21a9` |
| `include/directional/geometry/SeamReciprocityCertificate.h` | `ab04f9eed281b491115afc42d376588b6aaf4d54e4b8a37b261518e7dade07b4` (CB-230 postimage) | `79f5a9f8ab1a8a04e9870971496fd7fe5932b17ed471ed3c1e8b6ace56a0d48b` |
| `src/geometry/CertifiedQuadComplexAssembly.cpp` | `3aa17964e540cfadac8c340253e3ad62d90d568fc369ccd23f875db66906873f` (CB-232 postimage) | `c39f47ed1c7865a1d144d912c9144ee1ae1e0a79f913da18e6d79792b7770681` |
| `src/geometry/SeamReciprocityCertificate.cpp` | `f354d3696053a81f0baac634827327716cb1f613367601440813ad710bac8b82` (CB-230 postimage) | `30f064cbd9bf14b121a20bc9788f9b3ae9c3386b8d2631d3c6ba0b1d77c383fa` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `4272b292aff622c26459c11784631363a6403078d0bdb2d255603624e1b37d2f` (CB-233 postimage) | `b3d12116266e433dd8c1e45a31b65a6641b77f5cefa8023a8d834adb44198e20` |

Content: the seam inventory is derived from the A2b plan walks, not from the schedules given. Witnesses cover a missing expected seam, a wrong owner and an under-consumed side (§2.1 item 5, PP1). The exact-once origin audit refuses a duplicate that cancels an omission. The `InconsistentOrientation` refusal is witnessed. A chained span would be refused by the new under-consumption check. That is latent: no chain occurs on the sphere, and it is carried to GG3. No production caller.

## `M6-CP3-CB-235-P13-SOURCE-ROW-PERMUTATION-DETERMINISM` — determinism witness, test only, not wired

Diff [`Architecture_M6_CP3_CB235_P13_Source_Row_Permutation_Determinism_Exact.diff`](../Architecture_M6_CP3_CB235_P13_Source_Row_Permutation_Determinism_Exact.diff): SHA-256 `bd69f70aa8d8548e0105e161b4c4804f23981cf2b2c63ef90bd51d0fef4656c5`, 9,235 B, +173/−0. Tests only. It applies on the CB-234 postimage.

| Path | Preimage SHA-256 (CB-234 postimage) | Postimage SHA-256 |
|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `b3d12116266e433dd8c1e45a31b65a6641b77f5cefa8023a8d834adb44198e20` | `dfb4a692009933fc0d33e735c1482b750434310b372aaace89736b5c323bb2b8` |

Content: the sphere path is re-run on a permuted source-face row order. The assembled complex must be identical up to canonical identity: exact vertex points, quad set and seam classes (§2.1 item 8, RR1). A failure is a product defect. It is recorded, not adapted to. No production caller.

## `M6-CP3-CB-236-P13-AGGREGATE-RESOURCE-ADMISSION` — aggregate admission before allocation, compile only, not wired

Diff [`Architecture_M6_CP3_CB236_P13_Aggregate_Resource_Admission_Exact.diff`](../Architecture_M6_CP3_CB236_P13_Aggregate_Resource_Admission_Exact.diff): SHA-256 `7aef2a9e945dbf5966f0a1ff1cc8ecb6fbd211b8046c644c054620ed4d753934`, 47,416 B, +652/−24. It applies on the CB-235 postimage.

| Path | Preimage SHA-256 (CB-235 or earlier postimage) | Postimage SHA-256 |
|---|---|---|
| `CMakeLists.txt` | `2c7fa4d636cc1b077cd07aac6dfe186cae0817349f105aa5d0fffd14f34a8028` (CB-233 postimage) | `381320f7baf0a7554a45aef7bfa038f2151c50ad3585731dc7353da5d7efb1e5` |
| `include/directional/geometry/CertifiedQuadComplexAssembly.h` | `0e192a1640c8a8955d567780e1dbe2aff705ae86eeece98fb35e6f0f6a1e21a9` (CB-234 postimage) | `97b4e593fd50d0307c58bbb92ddf8f0f48c9f03bf7718028ea09510ddbf4ebf0` |
| `include/directional/geometry/FourSidedDiscQuadrangulation.h` | `8de5e547f2cf6a63f139cb698559f6b7d017a0828fd52d792f6e85331433eedc` | `25909397e05d74600614d4970723ae03c8cbaccaf41d1d48557f562a6108a3aa` |
| `include/directional/geometry/QuadAssemblyResourceAdmission.h` (new) | — | `4af76fbdabbf02d7e615cd573f6e1d6620d788c30c95e955a89330f7196286de` |
| `include/directional/geometry/RegionQuadSupport.h` | `61de783e267f4e8551010ce5f8b67a78474f20b68e61de15e264aacaa4d2ece2` | `5132c73a7285a2eba0f0919383f27974f0dec0c3bb894f0097276bb3ae68a129` |
| `include/directional/geometry/RegionSquareMap.h` | `d2a96076d845e8da6c3020840424fcbb90cf330eb7e1d6425fcb3d89523ee101` | `1804166d7642b1215e5f850b67d79dc8a231d4279df2a56f296f07422c49ddaf` |
| `src/geometry/CertifiedQuadComplexAssembly.cpp` | `c39f47ed1c7865a1d144d912c9144ee1ae1e0a79f913da18e6d79792b7770681` (CB-234 postimage) | `518259576ebb032eea1ff0985ba4559c895e814c84397bdd2d223e4f4c7a1f74` |
| `src/geometry/FourSidedDiscQuadrangulation.cpp` | `24c02265235cbc3c981fc2023f500235571ecf7aaec97c6b8ba1c9f4a504c560` | `c6397554c70c63c88a2939420ba57069b86a0474b102d08fe5b7b931ae2b66a3` |
| `src/geometry/QuadAssemblyResourceAdmission.cpp` (new) | — | `bbaa8d1ac91a7aae5d448ce723cec8cdcff85a0735fb610b976e4eebce708c55` |
| `src/geometry/RegionQuadSupport.cpp` | `8e1ff660c488537234a1b0ed05087af598ccf6a146a863959c351c0038711ecf` | `fc633f98d0a2f986400e3f4e7d4489010244529b493192d4769c5dbfba30b3bf` |
| `src/geometry/RegionSquareMap.cpp` | `e1b23938df08edeb0d9c032df6446755441f1059df2f91f5077fda40fdc70031` | `d4dfa1d90b497c263a3442781620e99e1460b9dc61e1ea712c0df6fdf30dfa68` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `dfb4a692009933fc0d33e735c1482b750434310b372aaace89736b5c323bb2b8` (CB-235 postimage) | `0039db92a4d5c3c035337b73f9ce5e8f1aedf30eda991b8de9f1f40e929fbfc9` |

Content: one checked aggregate admission runs before any allocation across the five stages: quadrangulation, embedding, square map, quad support and assembly (§2.1 item 9, HH2). The budgets are 2^24 records and 2^26 exact numbers. Refusals are typed. `WorkLimitExceeded` is witnessed mid-assembly. No production caller.

Pre- and postimage hashes were computed by applying the three diffs in order in a temporary detached worktree at HEAD `91098bf8e`, which was then removed. Each diff passed `git apply --check` before it was applied.

## Gate identity and pair uniqueness (RR4)

- The 1082-row TSV has 1082 unique identities, 1082 unique `(binary, test)` pairs, and 1082 unique row ids. This was asserted by script before the manifest was written.
- Identity convention: prefix `defn-a4-production-readiness:` followed by the lowercase full test name, as in the corrected TB202R rows.

## `M6-CP3-TB-EXEC-203` — full gate on the CB-236 package

**Inputs:**
- the CB-236 package (CB-234 and CB-235 applied beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the **1082-row manifest** `Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Full_Gate_Case_Manifest.tsv`, full SHA-256 `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`. Its header plus rows 1–1072 are byte-identical to the corrected TB202R manifest `gates/Architecture_M6_CP3_CB233R_TB202R_Sphere_Assembly_Full_Gate_Case_Manifest.tsv` (SHA-256 `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7`). It appends ten GUARD rows (1073–1082) on binary `directional_compiled_api_tests`, identity prefix `defn-a4-production-readiness:`;
- deferred `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81), so membership is 1163;
- TB-EXEC-202R comparator: result artifact `15325175434` (ZIP sha256 `ff86176432a180e6661c615e0cca7ad5b68a3ce238a51605fa0ba1f8a3784699`), from the [TB202R execution report](../Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md).

**Comparisons:**
- All 1082 rows must PASS.
- Rows 1–1072 must be N1–N3-equal to TB202R result `15325175434`.
- Rows 1016–1019 and rows 1042–1072 must be unchanged under N1–N3. The hardening must not change valid outputs.
- Receipts at rows 1045, 1050, 1056, 1067 and 1072 must be byte-identical apart from timing.
- Rows 1073–1082 must PASS.

**Falsifiers.**
- A failure at row 1078 is a determinism product defect (§2.1 item 8). Record it. Do not adapt.
- Any change in rows 1042–1072 means the hardening changed valid output. STOP.
- A failure in rows 1073–1077 or 1080–1082 means a witness is vacuous.
- Any change in rows 1016–1019 means disc admission, which now precedes the rotation dispatch, altered valid output. STOP.

**Not allowed.** Production wiring; any change to A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; validator weakening; dispatch or veto change; CP3/497/D0/H4 promotion; gate credit before TB-REV-203.

**Verification** (independent Haiku pass, syntax only; this is not compile evidence; HR4 of the DEFN):
- All three diffs apply in order on `91098bf8e` and reverse-apply exactly. Hashes, sizes and line counts match this manifest.
- The test-file chain is `4272b292…` → `b3d12116…` → `dfb4a692…` → `0039db92…`. CB-235 only appends. No test-file line is deleted.
- The new files hash to `4af76fbd…` (header) and `bbaa8d1a…` (implementation).
- CB-234's 6 deletions are one doc-comment line and the seam certificate's walk-use count and counted-side set, which the new owner-keyed walk and schedule inventories replace. CB-236's 24 deletions are the `workLimit` signatures, the quadrangulate and embed bodies, and the assembly's `find_if` occurrence match.
- `-fsyntax-only` gives 0 errors at every step. Warning lists of existing files are unchanged.
- The expected inventory is independent: `walkOwners` comes from the plan's `regions[r].boundary`. The origin audit refuses a duplicate at the mark check and a missing origin at the final scan, and the test asserts `OriginNotExactlyOnce`.
- CB-235 compares point multisets, quad point cycles and seam point runs after permuting F and the per-face raw data, not indices.
- Admission uses checked add and multiply. It is called only at the four stage entries. Nothing else in the pipeline calls it.
- Budgets are 2^24 records and 2^26 rationals; the sphere's sizes are far below them.
- Latent GG3 conflict: a chained span would be refused by the under-consumption check. No chain occurs on the sphere.
- Not compile or runtime evidence. The CB and TB runs are pending.

**Added falsifier (HR4):** rows 1016–1019 must stay unchanged, because disc admission now precedes the rotation dispatch. Any change there falsifies the CB.
