# CB-246 — complete component output equality (2026-12-01 UTC)

## Situation

`M6-CP3-CB-246-P13-COMPLETE-COMPONENT-OUTPUT-EQUALITY` passes the frozen compile-only gate. The source change is tests-only. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md) CE2 and [exact manifest](gates/Architecture_M6_CP3_CB245_CB246_CB247_TB208_Component_Output_Equality_Exact_Manifest.md). The exact frozen diff is `e40a2a279e064020f9f6dcc0a21b5c910b4df5ab10262c929637e8f7ce041b0c`, 20,083 bytes, +364/−0 in `tests/SurfaceCellsPhase10Tests.cpp`. Preimage blob `4c872ad197a28db601ed842758a65bc9dff35a1a`, SHA-256 `8f04fb5f115847e41bd57f2b6f30a2ec45e8a8bdf59bbe27e3e5b7141290a155`; postimage blob `f0daa98646dca0d08cc922d43d0d380815a6c1c3`, SHA-256 `a33d8881685dcf246bb24bd6cbeae349ef668891ba129ea655b576ffe1ba171f`. Local forward/reverse application, whitespace checks and remote blob identity passed. The transport uses full blob indexes only.

Row 1093, `SurfaceCellAuthorityContractCutover.ProducedFeaturePairIsIdenticalUnderSerialAndParallelComponentExecution`, uses row 172's final-validation counterfactual. Both one-worker and two-worker runs must produce. The comparator covers the defined produced-output fields, uses bitwise double checks where implemented, and includes signed-zero and lineage mutation controls. Per-component stage products are not exposed, `SourceTopologyRegions` has no equality operator, and nested defaulted operators may compare doubles numerically. Serial production is a prediction, not an observed result. Row 1091 remains unchanged.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46588818685`, job `142441336287`, artifact `15458236940`, source `0d1a5470ee00212d7131af684cd406fd3b88a956`, ZIP `4af969f7414d9b49f3e74f5b5e3c6954ab3e89f0c4c71a9c75a6adc8357c92bb`, 6061/6061 checks. |
| Apply | Run `46589273103`, job `142442899914`, event `04cdeaa4e2e9cbeaa810f27cf4171727ab8d9da8`, receipt `15458154024` ZIP `9307556fe355cccf80bf2f87073bce42a93c51abe1be714df83019eb4eb061e8`, log `15459120768` ZIP `02eb992bf4cab7301a9d13bace30b274f55de898dd3f00ac76bee19d654c6185`. Transport `5544fcd3728a4fe0ff85a47b3a681e5f75f2b33c96992c7b1a4a30a3f2432b70`, body `4fcd1a6352a2f14c8880e41b625c07e4395dbf0f0d0a6b585f547e33f04bb7d7`. Apply/push and owner-side Drive retirement passed. |
| Source | `46765753d6d60564474dd596b8bb35a8f4936d2d`; compare with snapshot shows only the authorized test and dispatcher request. |
| Compile request | Event `54aab875346fed61c75b19e2a6a3cd3b8699101e`, mailbox `m6-cp3-cb246-compile`, request SHA-256 `fa926e1ea1f07a2635c36e26da7acb15078d571c795e84d8e2ecf026fd26dd2b`. |
| Compile | Run `46589719304`, job `142444491199`, mailbox success; log `15459420229` ZIP `32c20cfbe7020c1c3db2393c7e1c153921fbc01657cf7d29e9e06387b72f1b96`. |
| Candidate | Artifact `15458663073`, ZIP `d58e329c17a1120616f80f8df200d2ae72b4bdade185d75ca6f71ab4e235c11f`, 48791789 bytes, 28/28 checks. Manifest SHA-256 `52e287f435aa2d1ff2e16e142fc676b4424a40c2f4e59d421ada376c0fb2eb82`; source archive `639e437407741e4fb2b7de3dcb8af1737976701d769ef517b0bf52b1595d4c1e`. Of 1379 archived regular files, 1377 match the snapshot; only the authorized test postimage and dispatcher request differ. |
| Cleanup | Run `46589795664`, job `142444645269`, event `fdf8daa74e04b7c250e2a8b6d927e2a6fc36de18`, receipt `15458408928` ZIP `eaa58324f64aac408d13876c47ad0dcc86018ed1a9a43bd03adaf78898901b54`, log `15458329296` ZIP `af01aaf154216c9671b77b1268a97bfac5fc099b52bc8d0f2a55b97235e0933c`, commit `4de6d0de07128759522384bd4a07cb552137a991`. Snapshot trigger and cleanup manifest removed; runtimeExecution=false. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight and build exit 0. All five source status records are empty. CMake GMP ON and link evidence includes GMPXX and GMP. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran.

TB208 TSV SHA-256 `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`, 1093 rows, membership 1174 (81 deferred). Last accepted gate TB-REV-207 1091/1091; CP2 491/491; stable 67/17/50, debt1/deferred81. UU3 remains open until TB208 and independent review. No production or V5/CP3/497/D0/H4 promotion. No other code, tests, fixtures, selectors, harnesses or workflows changed.

Procedure: initial handoff and policy reads preceded the entry beacon and snapshot materialization; the entry beacon was the first repository mutation. The complete start-checklist and cumulative tool-call ledger are not independently attested. The documentation drift audit passed with 0 errors and 0 warnings on the snapshot and prepared closeout changes.

## Recommendation

Close CB-246 after durable publication. The next authorized turn is `M6-CP3-CB-247-P13-FILL-SLACK-ASSERTIONS`, compile-only under CE3. The owner Certified-vs-D1 decision remains pending. Do not adapt a future RED row 1093; route it to TB-REV-208. No successor work started.
