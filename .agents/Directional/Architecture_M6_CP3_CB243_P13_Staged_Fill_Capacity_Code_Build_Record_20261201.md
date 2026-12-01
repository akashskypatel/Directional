# CB-243 — staged fill capacity (2026-12-01 UTC)

## Situation

`M6-CP3-CB-243-P13-STAGED-FILL-CAPACITY` passes the frozen compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Admission_Capacity_Component_Order_20261130.md) AC1–AC3 and [exact manifest](gates/Architecture_M6_CP3_CB243_CB244_TB207_Fill_Capacity_Component_Order_Exact_Manifest.md). Frozen diff `Architecture_M6_CP3_CB243_P13_Staged_Fill_Capacity_Exact.diff`: SHA-256 `1b94a4e50252f5d2c5e99576e15671349c60d950c0e38de0fbe781275050df61`, 43700 bytes, +438/−180, three paths. Exact preimages and postimages match. The patch splits fill resource admission into fragment and triangulation stages, corrects the frozen coefficients, updates tests 1087–1089, and adds row 1090. No production wiring or budget change. Exact application, reverse check, and whitespace check passed; full-index transport expands only blob index abbreviations.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46545024800`, job `142293464999`, artifact `15438502242`, source `f75bc1d4a94ede3060bc9b709597b4036a3bd2c2`, ZIP `ac7547e6a02385d06d1f67e707330f54f993d161293887321ae3b2a388ebdf3f`, 6049/6049 checks. |
| Apply | Run `46545426511`, job `142295048885`, event `5926cf7f4c72ecafe27f1f9f880f6323c58c3f93`, receipt `15437708028` ZIP `3b65f3a8d1eda7bda99c4f9e513e9dfc1551d76c3ce4397d1514c435ecc3422d`, log `15437747817` ZIP `4122561bf1b6305afb0e363b7e625f1a0c3f7fd7fef7fe279cc00c09f5919f0d`. Transport `42d16cea7918b8cad5ae71e35b759f9599097dc3e8acc68fb281fb19073e27d6`, body `1ffa9f878f1403cc4d98b046f82136fdea69cb07a41c071f0091db21670fe890`. Apply/push passed; owner-authorized Drive trash succeeded. |
| Source | `8ebddc6cf822ff61cb0100e118a7cab7c85283c8`; postimage blobs `9e1d12bef134a299a6dba3966cc2fd384fd71e28`, `1ee69df4439b09ff6026cf853d33aa32c92ca70c`, `f8319cbd0c853b30930902eaf7ed330c9789d80e` match the manifest in path order. |
| Compile request | Commit `3da9944f1c5fddbb99d58f2eda0c8f645428fd8e`, mailbox `m6-cp3-cb243-compile`, request SHA-256 `46cb87e8a2d8a64d8684a794af091380274c7895e4fc2ab946b721b4ea8b4ace`. |
| Compile | Run `46545744191`, job `142296054266`, mailbox success; log `15438911471` ZIP `84d931f159bcfec36fc6d72f8c68f9d29e932ca66e1e909833e527b75fbe61d2`. |
| Candidate | Artifact `15437743457`, ZIP `a87b0aab276d8dba1214e63d11216c9c81f104d3f916f41949264f9aeb0d5a97`, 48665184 bytes; 28/28 checks. Manifest SHA-256 `4d8ad7a259bcb07085552a3222e572757357016a716c7f7b442bf6dd2909ed48`; source archive `8c4607d3dac27a1a00b654e0070b9fb592096a3168be332d15b1c7b2fb55d618`. Of 1367 archived regular files, 1363 match the snapshot; the three exact postimages and dispatcher request account for all differences. |
| Cleanup | Run `46545832916`, event `e53525186ca87e95b0978103e92fcc86d04f1c1b`, receipt `15438233660` ZIP `fe7ce8b920daaba9af8c44b9eab7850c25f5dc3a1d3f3ea2707cd2e5974d90b9`, log `15438548133` ZIP `3a1e9006de53be268440f67f7dcc23a84a2db19b50dbcd7fe562dfb3d2500122`, commit `77d1cf65e90457c307e33013d20e6d9f42b8f15d`. Snapshot trigger and cleanup manifest removed; no PR comments deleted; runtimeExecution=false. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight and build exit 0. All five source status checks are empty. CMake GMP ON, link evidence includes GMPXX and GMP, `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran.

TB207 TSV SHA-256 `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`; harness SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Both match the frozen authority. No runtime gate credit. Last accepted gate TB-REV-206 1089/1089; CP2 491/491; stable 67/17/50, debt1/deferred81. Planned TB207 membership 1172 (1091 gated + 81 deferred). SA3/UU1/HH2, UU3, OO4/RR3 and owner tier decision remain open; no production or V5/CP3/497/D0/H4 promotion.

Procedure: initial document reads preceded snapshot materialization. Initial per-file checksum check ran before archive extraction; after extraction all 6049 checks passed. Full start-checklist and cumulative tool-call ledger are not independently attested. No policy, design, fixture, selector, harness or workflow change.

## Recommendation

Next `M6-CP3-CB-244-P13-SERIAL-PARALLEL-COMPONENT-EQUALITY` only after formal closeout. Apply its one frozen test-only diff and compile eight targets without runtime. TB207 execution and independent review follow. Owner Certified-vs-D1 decision remains pending. No successor work started.
