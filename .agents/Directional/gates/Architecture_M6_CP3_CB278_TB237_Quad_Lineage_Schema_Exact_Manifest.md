# M6-CP3-CB-278 / TB-EXEC-237: quad lineage schema, exact manifest (2026-12-07 UTC)

Base `8af2f8df1` (content equal to `72c61cc6c` plus STATUS). This is the schema slice (S1 of AM-3). It appends the backend value `CertifiedRegionAssembly = 6` and its name case, and appends `int region = -1` as the last `PureQuadFaceLineage` member. `hash_completion` and the benchmark semantic face record include region only when `region >= 0`. It also adds four witnesses. There is no chain writer and no `sourcePatch` change.

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB278_P13_Quad_Lineage_Schema_Exact.diff` | `2e2a465a63e0941e695d547abe42a2cce76c91233058b787419cadcf43af546f` | 10330 |
| Slice TSV `gates/Architecture_M6_CP3_CB278_TB237_Quad_Lineage_Schema_Slice_Case_Manifest.tsv` | `ecab2f826be131687c969d680c8092f9efc84a9656cc33ea8f3d9760aec339ef` | 4192 |

The TSV's header and rows 1–14 are byte-equal to the CB-277 TSV (`9ddbf81f…182a`). Rows 15–18 are appended.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | +/− |
|---|---|---|---|---|---|---|
| `include/directional/geometry/PureQuadCompletion.h` | `8c90ed887ec4aa4b9771f45c15642a1f4962cfc8` | `f8280ad51fc68bc6e44355ffa2bc7fb0d34718eb` | `30ee196d64d1f0c19e1778d365f93eebd7834dd956d3badc5f0dc6348db68c62` | `f89caec41e3131219c392acf6cf6ab7ed72621138346b782f5b9c638352ddcce` | 33560 → 34058 | +9/−0 |
| `src/bench/BenchmarkQuality.cpp` | `ebb0ebf7dc4d7aa7fecdc937e232273266f12e32` | `5b034caf547b8a0d03ed2476b5affe09deffd5d4` | `eb690c4777948c17b23a54aec2b526a7db21c43b594630cc4ce850da19738a1a` | `d4fe258cf22f9135d2f22b80a571ecefd26b426687c2c9adf243f3159865a066` | 64821 → 65023 | +3/−0 |
| `src/geometry/PatchDescriptor.cpp` | `ab48961408e91c8f5e5597db61cb59c80802e15a` | `0d579f2f8495cf3e9db5f348e9b2a2233679958d` | `30cd7da3b47bed7f163103206800730d1e45c6e68e8b1495742f16df0631ce2a` | `80d385069c2b920a63d47bd3e511e96fa97c1d36abe89d2a7351d267009f1f68` | 183070 → 183129 | +1/−0 |
| `src/pipeline/RemeshPipeline.cpp` | `0da27831f9c84f4ff63d4a35d3f6ba51d3293389` | `bf9d6d1a9e1db551cdac79dbc4c8ec1447a5706b` | `e78a2269136a191280dd89558b453a5b1e3ffc56ea498f77b62223f4da43e183` | `e6cabf2abd520fa00dcf5adfa14283538fee1fc917c9d7f7e587ff97235da033` | 935161 → 935698 | +10/−0 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `041d18e689f314ddf8821b1e8fb453d882b6e952` | `ef5559e4387542456ea8a8c1720005070c934e61` | `96d10e98a342927f049afc50dc72c2ed820e8a7be7dd2f59f8ef4f0fb1bdba48` | `b70367106a109334fa6d92a0995664e5f5a20f51dcc4930de587655ca74c02f0` | 569923 → 574111 | +88/−0 |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `d6518abea5de54d81886c34b908f987ed15abe67` | `2c82ecb93b5020952713f1cb5900b12004f699d7` | `358dabaddacf61798c6f6e5cf5d723c2367bca56d9e1e192f2165b61abe4b191` | `57ed1fd4bd7e06e28299f79d208d522296b72f01ce9c7c00667bf42ba5039565` | 596645 → 597343 | +17/−0 |

- The diff is additions only (128 lines). No other path changes.
- `git apply --check` passes on the base. Applying the diff in a scratch worktree reproduced all six post blobs.
- Pre blobs:
  - The test pre blob equals the CB-277 post blob.
  - The header pre blob equals the CB-276 post blob.
- Added lines are at most 100 columns. There are no plan IDs in the code.

**Syntax check.** clang `-fsyntax-only` (GMP, `-include iterator`, `-I src/bench`) was run on all five patched translation units after applying the diff. It reported 0 errors and no `-Wswitch` warning. This is a sanity check only.

**Targets.**
- `directional_compiled_api_tests`: rows 1–17.
- `directional_surface_cell_producer_tests`: row 18, the only target that links `BenchmarkQuality.cpp` and owns the `SurfaceCellTransitionQuotient` semantic-digest tests.

The CB compiles both.

## Template derivation

- **Sources.** Both results were downloaded fresh and their ZIP SHA-256 values match their execution reports.
  - TB-EXEC-236 result `16017406458`, ZIP `c305e122610de0223a9b00007a336cf72b9b1c2244dbf6983cea8e7273f745d9`.
  - TB-EXEC-227 result `15946492790`, ZIP `322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf`.
- **Script.** SHA-256 `dac283ac5e782387b83552f8ddeffc70526007857589be8d1c3608fd56d8b819`, the same one used for CB-275, CB-276 and CB-277.
- **Controls.** From TB236 `raw/14.log`, the script reproduces TB236's observed rows:
  - row 14 (`845ce34d…a4d6`);
  - row 13 (`76ac26e1…4905`);
  - row 4 (`f48ea13f…323e`).
- **Silent template.** The new tests do not touch the sphere fixture, so their logs carry gtest framing only.
  - The template is TB227 `raw/1.log` (`RegionQuadSeparation.RefusesTheOverlapOfAnImmersedStripThatPassesTheLift`), an observed fixture-free row of the same binary.
  - Cross-check: TB236 `raw/14.log` with the lines between `[ RUN ]` and `[ OK ]` removed gives the same four hashes.
- **Silence premise.**
  - `BenchmarkQuality.cpp` has no `std::cout`, `std::cerr` or `printf`.
  - `RemeshPipeline.cpp` has one `std::cout` (`:15248`). `hash_completion` does not reach it.
  - The test helpers only build data.

## Slice rows

Rows 1–14 are unchanged and keep TB236's observed normalized hashes: they do not read `PureQuadFaceLineage::region` or the new value, and no chain writer lands.

| Row | Test | Relation | Predicted normalized SHA-256 |
|---|---|---|---|
| 15 | `AssembledQuadMeshProvenance.CompletionDigestOfFaceLineageWithoutRegionIsUnchanged` | new; silent template | `a898c690b035b884c9da7b3f1b153c3341491127f33c70781c886fcf78bdd9ca` |
| 16 | `AssembledQuadMeshProvenance.CompletionDigestSeparatesFaceLineageRegions` | new; silent template | `07271d06b24d09062ab9471e8482173f82e3400b0811de64e6d34cacd3bd9213` |
| 17 | `AssembledQuadMeshProvenance.CertifiedRegionAssemblyBackendIsAppendedWithItsName` | new; silent template | `9ac97f1db143bfa0d5be8b648c5d303ed3ba2865c31d73d493ce3370df193def` |
| 18 | `SurfaceCellTransitionQuotient.SemanticDigestDetectsFaceLineageRegion` | new; silent template | `12b109ab377fb4915edd2393b6cb5bc19b8bad09adb2f3142629ab92e9966722` |

- **Row 18 premise.** The prediction assumes the producer binary has the same gtest framing as the compiled API binary. Both link `GTest::gtest_main` through `directional_configure_test_target`. No producer-binary slice log has been observed. A PASS with a different hash on row 18 alone is reported as a framing-premise miss; it is not evidence about the product.
- **Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.
- **Membership.**
  - `directional_compiled_api_tests` is projected to go from 1253 to 1256.
  - The producer binary gains one test.
  - Nothing is registered in this turn.
