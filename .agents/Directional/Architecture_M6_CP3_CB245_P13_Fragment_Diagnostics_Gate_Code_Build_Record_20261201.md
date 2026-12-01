# CB-245 — fragment diagnostics gate (2026-12-01 UTC)

## Situation

`M6-CP3-CB-245-P13-FRAGMENT-DIAGNOSTICS-GATE` passes the frozen compile-only gate. The resumed documentation audit passes after the authorized correction. Root STATUS governs the turn. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md) CE1 and [exact manifest](gates/Architecture_M6_CP3_CB245_CB246_CB247_TB208_Component_Output_Equality_Exact_Manifest.md). The frozen diff SHA-256 is `d7d6e7ffe1e3b4f71036d3c63c90b87998589247a6025d87c6f99cedcda7aa97`, 4831 bytes, two files, +87/−1. It changes the argument that enables `region_support_projection` emission from `true` to `diagnostics != nullptr`. The support values are unchanged. The new test `SurfaceCellAuthorityContractCutover.ComponentPlanBuildWritesNoFragmentDiagnosticsByDefault` (row 1092) captures stderr, checks that the marker and both component plans are present, and requires absence of fragment diagnostics. It was compiled, not executed.

| Path | Exact preimage SHA-256 | Exact postimage SHA-256 |
|---|---|---|
| `src/geometry/GlobalTopologyPlan.cpp` | `37b7cd52d1a22b602aff856716f25e8185732ac0cc3d37268dba8ca58564446c` | `43514d3ad72a982b4be15a7a54265778485c1b7091ca34ce525bb17494780f13` |
| `tests/SurfaceCellsPhase10Tests.cpp` | `28cd2ef315987ec52f894d59b3afaf0367e39b63e97f75d14303c0c53dfdac1a` | `8f04fb5f115847e41bd57f2b6f30a2ec45e8a8bdf59bbe27e3e5b7141290a155` |

Exact forward/reverse application, whitespace checks and remote blob matches passed (`65cc7c2517513da45556c255ffd726302d0e7d2d`, `4c872ad197a28db601ed842758a65bc9dff35a1a`). The transport uses full blob indexes only.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46569478962`, job `142376834004`, artifact `15450110351`, source `b67551f98f658f480b4a8ec31a5a87ab72a751b3`, ZIP `c0ec899fc44f72c3e6713259f93e8f5b5a61c9e7eacbc8d757053b3158e4be7c`, 6059/6059 checks. |
| Apply | Run `46569894805`, job `142378368714`, event `d53928c9e94b9b4b5951e24f0f1711ece7e18ced`, receipt `15450575425` ZIP `b35b4d80fdf96eeb308666ecc918b8855edbd4e2e6c49749ebce5062962b1de8`, log `15449921268` ZIP `2bca1db0e2cd0631dcb85769b57a41810cf7c0cb06f8518c7fc303b1904431f3` (mailbox digest). Transport `28cb6211ea3ccd352e49b015f51bfdb01a938662566694970bf8f4feb74a355e`, body `ed44b639cc73fdcf135e487302cb361dad8b79b906e4b47e8d24442ce50a62c4`. Apply/push and owner-side Drive retirement passed. |
| Source | `eed5f559947bc631a89c36b5c8b336c7ba546770`; compare with snapshot shows only the two authorized source/test paths and the dispatcher request. |
| Compile request | Event `8c216ad3c48f7682e77542bd1758aae8d6adbac2`, mailbox `m6-cp3-cb245-compile`, request SHA-256 `352ad8be072f5cbbdbe28292370093520d1c818ae2b003fd0bd8f8e81415d33d`. |
| Compile | Run `46570227271`, job `142379435135`, mailbox success; log `15450580759` ZIP `f0b7c77b17f6f63126b61fdeb3ea8da81b739d6a726cccf5349243010ed9a9dc` (mailbox digest). |
| Candidate | Artifact `15449199463`, ZIP `f9c0eb158949bd0108f0c277dbd6588db94d4d2f8a1195a31bf5501e0453adef`, 48775265 bytes, 28/28 checks. Manifest SHA-256 `0eba79effd04ec7ce9ee40fdb25ba1effba989182df00e7446a69ee938f27db8`; source archive `3e3aa6f3b9dda63515685b6008d91685d8117d0cfd7ff0a267fb60b9d2369fab`. Of 1377 archived regular files, 1374 match the snapshot; only the exact two postimages and dispatcher request differ. |
| Cleanup | Run `46570335152`, event `b8f5ea0f34e6669b5bd5ddd64ea8e8eec89230b0`, receipt `15450146384` ZIP `6793061dc3a112320873df0ad295285ec9db5f20f4ffe30e211b084322bf68a4`, log `15450151418` ZIP `20a0d1afed502773e017ba31857bcb3cace86cccc16b758556259c4bcfb3d4a8` (mailbox digest), commit `e0ce3a52166a1459ba141d1ac339010368e17a3b`. Snapshot trigger and cleanup manifest removed; runtimeExecution=false. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight and build exit 0. All five source status records are empty. CMake GMP ON and link evidence includes GMPXX and GMP. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran.

TB208 TSV SHA-256 `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`, 1093 rows, membership 1174 (81 deferred). Last accepted gate TB-REV-207 1091/1091; CP2 491/491; stable 67/17/50, debt1/deferred81. UU3 remains open until TB208 and independent review. No production or V5/CP3/497/D0/H4 promotion. No other code, tests, fixtures, selectors, harnesses or workflows changed.

Procedure: initial document reads preceded snapshot materialization; timer began after Library retrieval. Full start-checklist and cumulative tool-call ledger are not independently attested. Snapshot scratch initialization initially failed on ownership; a separate exact-preimage scratch tree passed the checks. The initial documentation audit reported `ERROR DOCUMENT_BLOAT .agents/Directional/ORIENTATION.md: 48955 bytes exceeds 24000-byte orientation budget`. This is an inherited navigation-budget error, not a source or compile mismatch. No authorization to destructively refactor ORIENTATION was given for this CB. That initial audit was not clean. All durable sections remained. The following resumed audit resolves that hold.

## Resumed documentation audit (2026-12-01 UTC)

The user authorized CB-245 resumption after the Review correction. Commit `eac3607db` resolves the navigation budget error by moving the complete ORIENTATION sections 4 and 8 into [the fixture and defect reference](Orientation_Reference_Fixtures_And_Defect_Patterns.md). The correction retains their contents and provenance. The resumed agent did not modify either document.

- Snapshot source `fdf82beee55861b13227688bddd92c302814bb95`. Run `46582985214`, snapshot job `142422010985`, artifact `15455393775`. ZIP SHA-256 `b70ab9868f5589288efd27fbe4fbe8f0da544efbbf969610fb811e3d9af4abdd`. Source archive SHA-256 `858db545508b8b1113d9ce7862cdaa1db8a1fc3a80e52e58e9e8d234e260e9f7`. All 6061 file checks passed.
- Comparison with resume commit `0141224f857eedab5f4d56ce021a2f0167df8c14` shows only STATUS changed. Both compiled source/test postimage SHA-256 values above match the snapshot.
- `ORIENTATION.md` is 18,233 bytes, below the 24,000-byte budget. `python3 .agents/Directional/tools/document_drift_audit.py --root .` reports 0 errors and 0 warnings on the snapshot and the prepared documentation changes. No audit tool or policy changes.
- No product or test changes, rebuild, test execution, benchmark or acceptance promotion in the resumed closeout. The prior compile evidence stands. The documentation hold is resolved.

## Recommendation

Close CB-245 as complete after durable publication and cleanup. The next authorized turn is `M6-CP3-CB-246-P13-COMPLETE-COMPONENT-OUTPUT-EQUALITY`, tests-only compile under CE2. The owner Certified-vs-D1 decision remains pending. No successor work started.
