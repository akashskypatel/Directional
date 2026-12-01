# CB-250 — summed admission witness correction (2026-12-01 UTC)

## Situation

`M6-CP3-CB-250-P13-SUMMED-ADMISSION-WITNESS-CORRECTION` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Summed_Admission_Witness_Correction_20261201.md) WC1 and [exact manifest](gates/Architecture_M6_CP3_CB250_TB209R_Summed_Admission_Witness_Correction_Exact_Manifest.md). Frozen diff SHA-256 `ee11f95e3af5c94d95b32ae40661c9ca67f2cac46435cd7e9f66ca66f77ff750`, 5,950 B, +30/−9. Only `tests/SurfaceCellTracingDisplayTests.cpp` changed. The original Git blob `0516e2acb1481ebda5e42c74e3a46707670a8836` (SHA-256 `ef6cb59d413dac6ed930235bbfd259e2fca96819a4b4e4c706c0bb7dd596da9b`) and the resulting blob `bcbf4c323613ed9236277aaa9631dd4746c5b4b5` (SHA-256 `ac8242558a09e85315d95919794f0c63c22d7360986e986f3593d4202741ff88`) match the frozen authority. Local forward/reverse apply and whitespace checks passed. Remote postimage and archive match.

Row 1095 checks the full admitted total and stage count before and after refusals, with independent expected values. Row 1098 changes comments only; ordering before allocation is a static-review property, not a tested property. Row 1097 is unchanged, composition equality only. No product, harness, selector, budget, validator or fixture change; no test or benchmark execution.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46684062722`, artifact `15506852258`, source `5c5727d41adfa9591655d8b6fb77a19355fd4ec0`, ZIP `625b78b80349aaa1219abb8de6b5fc6d1cc75e4f1323dd7fcaf9e831826c639c`, archive `89d12e35badf0c8f73757894ff2ce8dd6b13663f6c4647e194fe3a2a4e5a7fa1`, 6083/6083 checks. |
| Apply | Run `46685073768`, job `142776981375`, event `00887ffd7419b83ecaa1d1f8783da8117ace81fd`, receipt `15509070571` ZIP `c3ca23164b2f1ad0202b3cb650bc631f1914378c33e034a21fbec436c637a9f8`, log `15508411302` ZIP `8263274abb2c8b1b12ae00ec7d662e1f9b6fbd2fa6507532a34a7fd4b3725223`; full transport `ac542636fa53d1bb2de22d75f6f7633bf2c1f27eda81be15ed335033e99d17e3`, body `e4a84a5ef78e3e0c81704298414e28092bf78fa5864227992791f27a9954a1fc`. Apply/push PASS; owner-side Drive trash PASS. |
| Source | `881336779d93912cf021201ecdec2913dcc5f2ce`; commit API confirms one authorized test path, postimage verified. |
| Compile | Event `211a6aa137c697878c9b9ba6e0ad0f49dc1e4bb2`, mailbox `m6-cp3-cb250-compile`, run `46685345748`, job `142778013623`, job success; log `15507868372` ZIP `cea3993df36b6cb0d4cc1c4cb0916f6009ceaaf779c7941d7a994f62688b92f7`. |
| Candidate | Artifact `15507548501`, ZIP `08f3d941779cc7f10548e191df0b54ac72593f3773099edba9dae72f1115e00a`, 48972047 bytes, 28/28 checks. Manifest SHA-256 `5ae45f5acba108a77b5f833be2b12dafa43559e0feff3e6be6d25aafa281b4db`; source archive `f4015011cdcc81a9eaa625f7672d0e62a52dcdaf61b199042b2ad99b3a933ec5`. Archive PAX commit matches. All 1401 archived regular files match the locally patched snapshot (dispatcher request checked against the exact apply event request). |
| Cleanup | Run `46685452682`, job `142778190643`, event `8d1d1e8cb6a966c7109124d3eecf3e6644f85d7b`, receipt `15507118408` ZIP `485a7760c59bfecbe27dc5995667fbd5979de7864539f6249a771bb48669b791`, commit `d1c3f71241dd543e886f4dafc9d750621fdfc64e`; snapshot trigger and cleanup manifest removed. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0; 5 clean source-status records; GMP ON, GMPXX and GMP link evidence, PRE_TEST discovery, `runtimeExecution=false`, `turnBoundary=Code+Build-only`.

TB209 STOP remains. Unchanged TSV SHA-256 `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`, 1098 rows, membership 1179 (81 deferred); reference result `15501335286`. CP2 491/491; last strict predecessor TB-REV-207 1091/1091; historical CE4 RED. Stable 67/17/50, debt1/deferred81 unchanged. No production or V5/CP3/497/D0/H4 promotion.

## Recommendation

Close CB-250 after durable publication. Next `M6-CP3-TB-EXEC-209R`: immutable candidate only, under WC2 and the exact manifest; 1098/1098 PASS and every row's raw log equals TB209 under N1/N2 only. Zero tolerance; no N3, stripping, reordering or count contract. Do not start the successor in this turn. Owner Certified-vs-D1 decision stays pending.
