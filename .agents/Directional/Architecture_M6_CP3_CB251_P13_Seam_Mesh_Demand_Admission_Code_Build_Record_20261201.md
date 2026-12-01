# CB-251 — seam and mesh demand admission (2026-12-01 UTC)

## Situation

`M6-CP3-CB-251-P13-SEAM-MESH-DEMAND-ADMISSION` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Seam_Mesh_Demand_Admission_20261201.md) AB2–AB3 and [exact manifest](gates/Architecture_M6_CP3_CB251_TB210_Seam_Mesh_Demand_Admission_Exact_Manifest.md). Frozen diff SHA-256 `de777b846efcc668c401a7a55186bdf722cf1d8c10bbd76d650f38283183b62f`, 23,114 B, +316/−5, five paths. All five preimage and postimage Git blobs and postimage SHA-256 values match the manifest; local forward/reverse apply and whitespace checks pass; remote postimages and compiled archive match. No change outside the frozen diff in the source commit.

The chain admits seam and mesh demand once, after aggregate admission and before `certify_seam_reciprocity`. A refusal reports chain stage `Seams`; the typed admission stage is `SeamsAndMesh`. The earlier three demand functions are unchanged. Row 1097's expected admitted total changes to the four-stage sum. Rows 1099–1102 are compiled, not executed. The bound in row 1099 is a lower-bound witness for the pinned sphere only; static derivation establishes the proposed term-by-term bound. No caller, option, budget constant, dispatch, veto, phi, validator, selector, harness or fixture change.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46737450010`, job `142965199063`, artifact `15536710993`, source `f7a57f7537017074fbfdf0c023e5bedbf544e92d`, ZIP `789339b92eb2eec3930fc85fc08d3bc8048df44bcf1166ca988caa66da17f16e`, archive `64be1b12d393be87ea9da392667386a431c65f00ace8c38ce0bf503e6fc0c109`, 6089/6089 checks. |
| Apply | Run `46738227913`, job `142968251887`, event `7f678c3e630d3a0ed0f1dfa6604acb840a589189`, receipt `15534944203` ZIP `315accc7aaccb6e9e6edb6e6f7b788aeb8eaa4a6f1dedbbc71de5383da62a3ad`, log `15536636726` ZIP `614f32eb8529b65a9a3d6f5d6c2ebcd666ecb65af2be2290e19c62720e91453b`; full transport `1e54f7097738d2108087bf1d264a42e91e7533b247bfc5325757ed0dd19a8066`, body `822993343ec289b092b8746062217e55a2bfc011a39a05e79260d3e0ecc9fd7b`. Apply/push PASS; owner-side Drive deletion PASS. |
| Source | `2bf74c9139ccca589064e4a23d0cab408d951800`; commit API confirms exactly five authorized paths, remote postimages verified. |
| Compile | Event `f7781ff5e58ae6a7ed0074bf491787f4830be823`, mailbox `m6-cp3-cb251-compile-r1`, run `46739656991`, job `142973349691`, job success; log `15538280370` ZIP `aa3b05e412273cfcb569cd20db9271c2f340bd768194d0ecda44c2ad8b99bc32`. |
| Candidate | Artifact `15537711600`, ZIP `1678d91725263f34499d45fc5765b694df45bfb27c05f512f5fe0297be14f963`, 49068455 bytes, 28/28 checks. Manifest SHA-256 `2b3bfa74590dc14594f486535d64139fda42a04f2a84cd7c9db6dad7a320aa50`; source archive `8acba897d6abbbcbfcf40d994f4a95fca93660f1a3ce7936f21989480fd4e1e5`. Archive PAX commit matches. All 1407 archived regular files match the locally patched snapshot (dispatcher request checked against the exact apply event request). |
| Cleanup | Run `46738828375`, job `142970245634`, event `183dc918c342cf50c85614bd226497dc8fb046e0`, receipt `15535979288` ZIP `7fb97455740867ac2844b29d0feeaae5c5f0a593a7793a9ba683070ba67790ab`, commit `b4712c9017192895285195f7648786e983530d59`; snapshot trigger and cleanup manifest removed. Zero PR comments deleted. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0; 5 clean source-status records; GMP ON, GMPXX and GMP link evidence, PRE_TEST discovery, `runtimeExecution=false`, `turnBoundary=Code+Build-only`.

Initial compile dispatch bf0bd3ef717662b24dea399641be7627c282870c contained a disallowed retention_days field; corrected control request used the same semantic source and targets. The earlier continuation record is superseded by this verified compile evidence. No runtime gate credit. TB209 STOP and historical CE4 RED retained. TB-REV-209R independently accepts 1098/1098 for WC2 only; CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. No production or CP3/497/D0/H4/V5 promotion. Owner Certified-vs-D1 pending.

## Recommendation

Close CB-251 after durable publication. Next `M6-CP3-TB-EXEC-210`: immutable candidate `15537711600` only; exact TSV SHA-256 `09a116ae7701d84432c7a120380eb50adf8087b01851a841659b47b1d956ff76`, 1102 rows, membership 1183 (81 deferred). All PASS; rows 1–1098 raw-equal to TB209R result `15512851985` under N1/N2 only, four new rows follow exact manifest. STOP on any mismatch; no N3, stripping, reordering or count contract. Do not start successor in this turn.
