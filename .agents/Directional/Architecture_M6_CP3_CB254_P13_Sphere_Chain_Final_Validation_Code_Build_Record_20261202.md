# CB-254 — sphere chain final validation (2026-12-02 UTC)

## Situation

`M6-CP3-CB-254-P13-SPHERE-CHAIN-FINAL-VALIDATION` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Final_Validation_20261202.md), [AE2 review](Architecture_M6_CP3_TB_REV_212_Adversarial_Review_20261202.md), [exact manifest](gates/Architecture_M6_CP3_CB254_TB213_Sphere_Chain_Final_Validation_Exact_Manifest.md). The frozen diff SHA-256 is `031bba30dde957dc0122b31a77fd434771c22289906dfd2aefb7ee5ff20e3eee` (15,188 bytes; +281/−0). Only `tests/SurfaceCellTracingDisplayTests.cpp` changes. Its Git blob changes from `0ba690c886c426da419b381ce3c8ed29ae065fb6` to `d5b97288256841cd9fc25498e6a2bf669e1e9c23`; the postimage SHA-256 is `ea48b0ab82eb74ee4e98f39b8da82daa4f014c559c9adc77ef6920763abbb5c9`. Forward and reverse application and whitespace checks pass. Full-index transport changes only blob-index metadata and adds the required preservation header. Remote blob and apply receipt agree.

The two appended tests build the materialized sphere chain mesh inputs from existing authority before optimization. They assert the pipeline premises and retain all `require*` flags. Row 1110 tests the final validator acceptance hypothesis; row 1111 contains four frozen refusal witnesses. No existing test, product, pipeline, validator, caller, option, gate, fixture, arithmetic, budget, dispatch, veto or admission change. The sphere premises and validator outcomes are not measured in this turn.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46955228637`, job `143727812042`, artifact `15643829230`, source `72ea4e5d06933141148e462b941711f744d2d2c2`, ZIP `ee46c9688591e0302e5bca20e4ad2b3ec36121807d73a8a9dc8fd94fbafd95cc`, archive `d2d2621f2941feacfc8ac610e8c7a02934a1e2620cc3fbc417b7720582e4c3f9`, 6113/6113 checks. |
| Apply | Run `46955954221`, job `143730693687`, event `e84fd954f6e6e8197b5648ec76c8035f30787fce`, receipt `15645113109` ZIP `3b2274f3887a33fba3ffee9ad152a354868e6c8d7e58ff77dece2a5b2c333373`, log `15646202048` ZIP `4a59e46e089dbf12a132bd6c1bb86c282293be77378204f58717dd1ccb4e6611`; transport `2a49cff11b912cff1e9c611ca292079ffc72a6dc4d9666c2086730433bade631`, body `04c0a5a3122d78e73ed80bf82422a122a10182c67141db9a6dc16998e072b6d4`. Apply/push PASS; owner-side Drive Trash PASS. |
| Source | `633beb8078729bb04913b86a9c4c01f08e6d77c5`; one authorized path, 281 additions, no deletions; remote postimage blob matches. |
| Compile | Event `9ed1ac09a831a4334c11fcc69aeca160ae710e5a`, mailbox `m6-cp3-cb254-compile`, run `46956437314`, job `143732224463`, job success; log `15645932913` ZIP `4b481a0de0d0eb6b88a58c87171a1aa33e41493a788fa93f7dab1afa568a15b9`. |
| Candidate | Artifact `15646342211`, ZIP `48c34312a21dc996ea6c73ee82b6fc93a1952fadca94c25524375b3464f7dbf5`, 49368854 bytes, 28/28 checks and exact inventory. Manifest SHA-256 `e60183fe787cbe233644589eaef347fca8a3ec290a86d073608313bcc8c94297`; source archive `1193d8e7348ddaccbb9c4f4ceb2990b30355494ae6da694229c474ae8f17bc44`. Archive PAX commit matches. All 1431 archived regular files match the patched snapshot (dispatcher request checked against exact apply request). |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0; five clean source-status records; GNU Multiple Precision (GMP) ON, GMPXX and GMP link evidence, PRE_TEST discovery, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. All six executable modes verified. No runtime credit.

TB212 independently accepted 1109/1109 on the frozen gate only. TB209 STOP and historical CE4 RED retained. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. No production or CP3/497/D0/H4/V5 promotion. Owner Certified-vs-D1 pending.

Procedural miss: initial direct document inspection preceded snapshot materialization. Frozen source checks and editing used the verified snapshot. Full tool-call ledger is unavailable after context compaction. No protected policy or durable section changed.

## Recommendation

After formal closeout, next `M6-CP3-TB-EXEC-213`: immutable candidate `15646342211` only; exact manifest SHA-256 `bdd2c337eb9ec988e6991db819ad196081f4cdd4036faa5bdd6d5a2c549a05d2`; TSV SHA-256 `7c0c94b7c5bf594a9ede99c9be783470db2eb3201cda2fc4ce7e4a9fe7b1f96b`, 1111 rows, membership 1192 (81 deferred). All rows PASS; rows 1–1109 raw-equal to TB212 result `15588641665` under N1/N2 only; rows 1110–1111 each equal row 1108 after the exact test-name replacement and same 334-line block per manifest. STOP on any mismatch or failed premise/build step. Row 1110 RED past premises falsifies the hypothesis, not the product; row 1111 RED is a derivation error. No N3, strip, reorder or count contract. Preserve executable modes; no rebuild, relink, test, fixture, product, validator or gate edit. No successor work started.
