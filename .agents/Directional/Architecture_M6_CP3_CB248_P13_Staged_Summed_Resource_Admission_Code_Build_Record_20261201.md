# CB-248 — staged summed resource admission (2026-12-01 UTC)

## Situation

`M6-CP3-CB-248-P13-STAGED-SUMMED-RESOURCE-ADMISSION` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_20261201.md) SR1 and [exact manifest](gates/Architecture_M6_CP3_CB248_CB249_TB209_Summed_Resource_Admission_Exact_Manifest.md). Frozen diff SHA-256 `1163346927bb5c1af28bed7a64c096d9c8655a2820bd9f0858badca417616717`, 19,778 B, +317/−7. All three manifest preimages match the later source snapshot; all three postimages match locally, remotely and in the package. Forward and reverse apply checks and whitespace checks passed.

`StagedResourceAdmission` admits fragments, triangulation and aggregate in order against one unchanged budget. It includes the admission scratch in the checked sum. A typed refusal names its stage and reason, and does not change the admitted total. The aggregate uses the actual embedding flag. Three frozen witnesses (rows 1094–1096) compiled but did not run. No pipeline caller, budget increase, tier decision or production claim.

## Assessment

| Path | Full Git postimage | SHA-256 |
|---|---|---|
| `include/directional/geometry/QuadAssemblyResourceAdmission.h` | `ee28c101ed8435ad380c3129a54695e114c65155` | `dd70a75aad86e9c1b8af731fa2bafdb64a0e63f02da2cf52dbaa7dd55ec20524` |
| `src/geometry/QuadAssemblyResourceAdmission.cpp` | `eaf6a215a8e01bf8d463a6bb4f3acf59ff4c9692` | `7cc567065df85869cb14dcee3bd6b18fadba5b0d554321f0398de7bc998f0189` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `0fd1ce4eb0553856cb2b3d84640bafa19fe5ddc0` | `0f9e84d8982cde9e348fa17eef8b706d42e7a86b5cda8123946b2c4aed722a45` |

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46652841026`, job `142661428606`, artifact `15492230260`, source `4dd2cd58531bdd05eab042d342643934f6e0c0f9`, ZIP `664a7c52c566c534843a97905dcc3691ddcd0fab0741b20b27bb2a950608bfd4`, 6073/6073 checks. |
| Apply | Run `46653585172`, job `142664226485`, event `391de390cd67f4a5545ed1a1e1d49a9a5a9eeed7`, receipt `15491711365` ZIP `a9ab450990e81dcadc6ce9a9b450086d23ca87a18bec6a20886f73882b65ff77`, log `15491696533` ZIP `74d1907cfcdb2e74df0ebd18aadf999a31043c608a794e037357d8dea8446913`. Transport `d365ce5030500bf8a88254e1c99f8f64b908abd23d06130c27fdfeae4e83370a`, body `84f463b369209daef0e1b95e0cedc3eab68a7cb7d300967afc899e4c56d9a0ac`. Apply/push and owner-side Drive retirement passed. |
| Source | `45c2b77d1a11a916c6b29f6d8729efd5154ff329`; exact commit API confirms only three authorized source/test paths. |
| Compile | Event `7861fc646b67f601537bc5828796e95435e80afa`, mailbox `m6-cp3-cb248-compile`, run `46654192165`, job `142666449059`, job success; log `15490538510` ZIP `22f6b0e4c9920942b1b3bb98f85eefa1556360f391a32e8cdd80533a59ac97d2`. |
| Candidate | Artifact `15490553524`, ZIP `325b30c72c496434768a76c556b3f62c112c95348748db6f91045e2ec1eb0e94`, 48896325 bytes, 28/28 checks. Manifest SHA-256 `46ec306dea95ee4706ced7eb24c01f13b2dbb3350966027ca65e6d2caa5d7739`; source archive `80f3270b9c3813765c70e364497aa14518cce027805fe99fa78152e694075cd4`. Archive PAX commit matches. All 1391 archived regular files match the locally patched snapshot except the dispatcher request; all three source SHA-256 postimages match. |
| Cleanup | Run `46654220261`, job `142666303441`, event `3341827ac162bc6f6e382ec03f9f2d1efff1b63f`, receipt `15491356730` ZIP `fa0644d4af694f2bbb9fb319592ad5d99399da371518c00cad5c52e33c34e659`, commit `79148326a8489dd45d91cdbe95bf6cd29356eb5f`. Snapshot trigger and cleanup manifest removed. Zero PR comments deleted. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0. All five source-status records empty. GMP ON with GMPXX and GMP link evidence, discovery PRE_TEST, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran.

TB209 frozen TSV SHA-256 `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`, 1098 rows, membership 1179 (81 deferred), pending after CB-249. CP2 491/491; last strict predecessor TB-REV-207 1091/1091; TB208R replay 1093/1093 only; historical CE4 RED. Scoped UU3 closure unchanged. Stable 67/17/50, debt1/deferred81 unchanged. No production or V5/CP3/497/D0/H4 promotion.

Procedure: initial handoff and policy reads preceded snapshot materialization; the entry beacon was the first repository mutation. The complete start-checklist and cumulative tool-call ledger are not independently attested. Transport header path separators corrected before dispatch; frozen diff hunks unchanged. Eight targets used per exact manifest. No other code, tests, fixtures, selectors, harnesses or workflows changed.

## Recommendation

Close CB-248 after durable publication. Next `M6-CP3-CB-249-P13-REGION-QUAD-MESH-CHAIN` compile-only under SR2. Do not start it in this turn. TB-EXEC-209 follows only after CB-249 closeout. Owner Certified-vs-D1 decision stays pending.
