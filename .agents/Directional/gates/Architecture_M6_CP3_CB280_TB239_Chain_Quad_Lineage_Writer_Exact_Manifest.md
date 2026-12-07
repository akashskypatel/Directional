# M6-CP3-CB-280 / TB-EXEC-239: chain quad lineage writer, exact manifest (2026-12-07 UTC)

Base `9c1dc858a`. The chain Mesh stage gains a quad lineage writer, `assembled_mesh_quad_lineage(mesh, complex, supports)`, in `AssembledQuadMeshGeometry`. It runs after `certify_region_quad_separation` and before `assembled_mesh_source_provenance`. It writes 5974 `CertifiedRegionAssembly` records on the pinned sphere and sets the mesh's `sourcePatch` to 0 and `backend` to `CertifiedRegionAssembly`. The writer binds every record through the complex's vertex origins, and its refusal is typed and transactional. The int ↔ `NetworkRegionId` mapping is the pair `face_lineage_region` / `face_lineage_network_region`.

Unchanged: the gates, `PureQuadFaceLineage`, the enum, both digests, every other writer and `RemeshPipeline.cpp`. Contract and decisions: [DEFN](../Architecture_M6_CP3_DEFN_P13_Chain_Quad_Lineage_Writer_20261207.md).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB280_P13_Chain_Quad_Lineage_Writer_Exact.diff` | `f779dc40558967a159e1095e40973e450d86bf13b8b1ad0a626899fa5610052b` | 29248 |
| Slice TSV `gates/Architecture_M6_CP3_CB280_TB239_Chain_Quad_Lineage_Writer_Slice_Case_Manifest.tsv` | `03286eebe1822d8accf5b8e9c2f2b56280754b7767e45ea1bbf94fdafad235bf` | 9107 |

The TSV header and rows 1–28 are byte-equal to the TB238 TSV (`8b5b8907…291b`); this was checked with `cmp`. Rows 13 and 14 are retargeted in code only, so their TSV lines are unchanged. Rows 29–40 are appended.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | Lines | +/− |
|---|---|---|---|---|---|---|---|
| `include/directional/geometry/AssembledQuadMeshGeometry.h` | `81ab06b7cf151332ec1caf846564cafa2fcc5036` | `29f4672afe3e8ffb0854f8fe51714a22cf7e2def` | `57a5479d…6041` | `649c8821…178b` | 9197 → 12550 | 193 → 262 | +70/−1 |
| `include/directional/geometry/RegionQuadMeshChain.h` | `7d73a98ba2c427f1253776b1cc56b461e2997395` | `7817eb7b85b02768bbf8638143b2fa432c2852d7` | `448a6dc5…8b19` | `c2acb177…cabb` | 6177 → 6297 | 144 → 145 | +3/−2 |
| `src/geometry/AssembledQuadMeshGeometry.cpp` | `9c28425a2880290e5ea0b3b5b911dc8fd47e4fca` | `3fb5d1ff0a0aa17da90add3bdd2521df94cb6f02` | `c8a9443e…6885` | `deecf26e…0e0b` | 23698 → 27567 | 533 → 625 | +92/−0 |
| `src/geometry/RegionQuadMeshChain.cpp` | `5ad8edfeb69fa681d7d989b603698ee9590e760b` | `c1fa5834869a3efd6c788074253dc9168656d379` | `669ffa67…bde5` | `0d06c4cb…94fc` | 11185 → 11547 | 250 → 256 | +8/−2 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `dead214bcfcad2bf994852c950efaf34b553622b` | `0818db58c5ed237eb09688cc6686976796e4d700` | `366ad910…9d34` | `8786a353…b18b` | 577712 → 590160 | 11560 → 11792 | +246/−14 |

- The test pre blob is the CB-279 post blob.
- On the base, `git apply --check` and `git diff --check` pass. Applying the diff in a scratch worktree reproduced all five post blobs.
- No other path changes.
- Added lines are at most 100 columns. There are no plan IDs in the code.

**Syntax check.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -include iterator`, `/opt/homebrew/include`) on the three patched translation units: 0 errors. The only warnings come from existing headers (GMP literal operators, `PCFaceTangentBundle.h` override). This is a sanity check only.

**Targets.** `directional_compiled_api_tests` (rows 1–17, 19–23, 29–40), `directional_surface_cell_producer_tests` (18, 27–28) and `directional_surface_cell_completion_tests` (24–26). All three are compile-only in CB-280. The new code is in existing translation units, so no build file changes.

## Predictions

Normalization uses script SHA-256 `dac283ac…b819`, the same script as CB-275 to CB-279.

- **Rows 1–28** keep their TB238 observed normalized hashes (result `16101434598`, ZIP `bc0f96b6…52cd`, downloaded fresh). The chain Mesh stage has no print site, and the writer prints nothing.
- **Row 13 (retargeted)** now reads `assembled_quad_mesh(chain->complex, V)`. That mesh is the same as the pre-writer chain mesh TB238 read (vertices, quads and positions as `assembled_quad_mesh` emits them, `sourcePatch` -1, no lineage). Its gate outcomes and log are therefore unchanged. Predicted `76ac26e1cfee6042e5acf1f430c75470a37a0d89ebb7772b307b9332e0e44905`, the TB238 `raw/13.log`.
- **Row 14 (retargeted)** has new assertions but passes with the same output lines. Predicted `845ce34d4ba2845f6ee01d7c663e3470ce7ee8e3410ef2c616d497687edaa4d6`, the TB238 `raw/14.log`.
- **Rows 29–35** use the silent template TB238 `raw/19.log`. Renamed to row 20, that template reproduces row 20's observed hash `53e2f043…90fb`.
- **Rows 36–40** are accepted TB221 full-gate rows 1097, 1102, 1106, 1108 and 1134, predicted from their own logs (result `15834833236`, ZIP `3e8a91b3…dfca`). The raw log hashes equal the TB221 ledger. Fixture prints are stable from TB221 to TB238: TB221 `raw/1097.log`, `1106.log` and `1108.log`, renamed to TB238 rows 1, 14 and 13, reproduce those rows' observed hashes exactly.

| Row | Test | Predicted normalized SHA-256 |
|---|---|---|
| 13 | `AssembledQuadMeshProvenance.SphereChainLineageGateReadsVertexThenQuadLineage` | `76ac26e1cfee6042e5acf1f430c75470a37a0d89ebb7772b307b9332e0e44905` |
| 14 | `AssembledQuadMeshProvenance.SphereChainProductMeshCarriesReferenceVertexLineage` | `845ce34d4ba2845f6ee01d7c663e3470ce7ee8e3410ef2c616d497687edaa4d6` |
| 29 | `AssembledMeshQuadLineage.WritesEachRowItsRegionLocalQuad` | `9144767f552868749cf16e5561ba73dc54463454838901f6a61d54666538ff1d` |
| 30 | `AssembledMeshQuadLineage.RefusesSupportsInAnotherRegionOrder` | `0027ebd54a45f28ebf712cd776a5275d5348599692186bf9ba9bd801f1958818` |
| 31 | `AssembledMeshQuadLineage.RefusesARotatedQuadWithoutPartialRecords` | `6953b08799fc69c5dcdb48528ab797b16148eff4955e850f07c95e9d3172d504` |
| 32 | `AssembledMeshQuadLineage.RefusesARegionNamedByTwoSupports` | `bff2b4315d26e33ae35724ccd9a56b2b419e1011fd1edb15ffd57f5dc0c971bf` |
| 33 | `AssembledMeshQuadLineage.RefusesARegionTheComplexDoesNotName` | `693c8687d7d923efc836789d64e850546c234ff3827e091bb053c13b56ebae1b` |
| 34 | `AssembledMeshQuadLineage.RefusesSupportsThatDoNotHoldEveryMeshQuad` | `14221813ccdc186d316d3fb2263c96b12065701526e58e49fc6300ac2bbc3654` |
| 35 | `AssembledMeshQuadLineage.FaceLineageRegionIsThePlanIndexBothWays` | `ec6e8dd2d212121b5f61924f5c131d4b0f7221b6eee266dec69ae87aed25aa60` |
| 36 | `RegionQuadMeshChain.SphereChainEqualsTheStageByStageComposition` | `2bd9490a280c8be8fd7360bca7b12f6b261ed33e4ec7ae50e2dff0d511d9fa6d` |
| 37 | `RegionQuadMeshChain.SphereChainCompletesAtTheExactFourStageBudget` | `3d05f53f3d680f9cb54432f8257ada9bfe9445ac69a7b8c79d33807d1937d232` |
| 38 | `AssembledQuadMeshProvenance.SphereChainVerticesCarryTheirExactSourcePoints` | `01a4823ff59626078f7352c7038aefcf08c1eceddd57da6520415e13cec71262` |
| 39 | `AssembledQuadMeshProvenance.SphereChainLineagePassesTheOwnershipValidator` | `014c71c2b0e2f8f22c057a888e7a72dce2e384bef6e9c228f83dfbdc24159f8e` |
| 40 | `RegionQuadMeshChain.SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort` | `3f22dfb95810fe0009dc68f021197908fec8a6883d2d2dc7e41a23c127971e53` |

**Risks.**
- Rows 13–14 and 36–40 are sphere-fixture logs of 346 lines. If one passes with a different hash, the print-stability premise has failed; that is not product evidence, and the raw log must be reported.
- Rows 29–35 rest on the silence premise: `AssembledQuadMeshGeometry.cpp` and `RegionQuadMeshChain.cpp` have no `cout`, `clog`, `cerr` or `printf`.
- Any FAIL is a STOP.

**Time.** No wall-clock prediction is made. TB238 sphere rows took 12.5–47 s. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** `directional_compiled_api_tests` is projected to go from 1261 to 1268. Nothing is registered in this turn.
