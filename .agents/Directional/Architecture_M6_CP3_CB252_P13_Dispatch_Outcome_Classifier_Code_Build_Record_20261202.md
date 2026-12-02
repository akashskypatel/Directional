# CB-252 — dispatch outcome classifier (2026-12-02 UTC)

## Situation

`M6-CP3-CB-252-P13-DISPATCH-OPTION-OUTCOME-TYPE` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Dispatch_Option_Off_Caller_20261201.md), DR1–DR6 [blocker resolution](Architecture_M6_CP3_DEFN_P13_Dispatch_Option_Off_Caller_Blocker_Resolution_20261201.md) and [exact manifest](gates/Architecture_M6_CP3_CB252_TB211_Dispatch_Outcome_Classifier_Exact_Manifest.md). Frozen diff SHA-256 `3a82dedd972e197680ef00a9e0998a81bbe67258e24dada0c11a13f67cff5c0a`, 17,971 B, +308/−2, four paths. All four preimage and postimage Git blobs and postimage SHA-256 values match the manifest. Forward/reverse application and whitespace checks pass. Remote postimages and compiled archive match. No change outside the frozen diff in the source commit.

The pure classifier maps domain declines to `NotApplicable`; all other failures, including typed admission refusals, missing and unlisted reasons, map to `Rejected`. It preserves stage, reason, region and admission. The seam/mesh resource-accounting hunk changes only a comment. Rows 1103–1105 compile, not execute. No caller, option field, arithmetic, pipeline, budget, dispatch, veto, phi, validator, selector, harness or fixture change.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46800383910`, job `143185118665`, artifact `15565747709`, source `8e2971d1b0219d34c90a3433209013c9a8350a60`, ZIP `3a44b311c5105f5fba953c39a520755823b76aef08a44da0ef6ba726c4e8128f`, archive `3f12c06ff843894a5c8385e66b12270a5412d8693fef51d37d3ef94f2a60d2f3`, 6099/6099 checks. |
| Apply | Run `46800812388`, job `143186675322`, event `1993b96f938d2ed8257cbd0269f89f74748a0f16`, receipt `15566433008` ZIP `1c16344710dda5a4282bd51c1ab664a1d0b057993367cf1c348c533b6f1f92f0`, log `15566527439` ZIP `bb53599fb7c9537759871a2de505b5a37991029b7b04bbd1951c717adc18ed8b`; full transport `ab459acf17ace531f7e6afe125d1e331caf89426551f49252f851ec9bbae8a38`, body `1e32574d024b23fa1933d4b4df10c250b960bc6b8c1facae6be78e16fd3af365`. Apply/push PASS; owner-side Drive trash PASS. |
| Source | `ef60317247e41edc5a3fe682f5cdfb7571ef2b0f`; commit API confirms exactly four authorized paths; remote postimage blobs match. |
| Compile | Event `413d0f7277e848a4d28aeaededccbe63f48346e6`, mailbox `m6-cp3-cb252-compile`, run `46801179319`, job `143187921872`, job success; log `15566463842` ZIP `cb1f627f051b299ab270b37e1eb43ec08981a2e2ca6fda237dfd8d3238d2f656`. |
| Candidate | Artifact `15567105363`, ZIP `abc5302ae68f6beb303c4725f1b9974f84a036dd011d20e6ff07d4164edc0b05`, 49127989 bytes, 28/28 checks. Manifest SHA-256 `9562d800f4760e3bfd31f6da111d5a3f7a7d2e768d1ceadc314d2f08f595bc12`; source archive `64d91765d3fa1dcdc196a00e6f9c5fee1a38079b9c80fe158a4a0dd424a1433e`. Archive PAX commit matches. All 1417 archived regular files match the locally patched snapshot (dispatcher request checked against exact apply request). |
| Cleanup | Run `46801236292`, job `143187959855`, event `c3b96065d00e0a2a5c9f3d02bb1958d2ec13e7e3`, receipt `15565284699` ZIP `3a27596729bf956ca7effd3450a11c6c9d9825d82787e615a645a15e957573d6`, commit `b2ad703713509790a769a726cdb8c67a305e2377`; snapshot trigger and cleanup manifest removed. Zero PR comments deleted. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0; five clean source-status records; GMP ON, GMPXX and GMP link evidence, PRE_TEST discovery, `runtimeExecution=false`, `turnBoundary=Code+Build-only`.

No runtime gate credit. TB210 independently accepted 1102/1102 on the frozen gate only. TB209 STOP and historical CE4 RED retained. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. No production or CP3/497/D0/H4/V5 promotion. Owner Certified-vs-D1 pending.

## Recommendation

Close CB-252 after durable publication. Next `M6-CP3-TB-EXEC-211`: immutable candidate `15567105363` only; exact TSV SHA-256 `3a823d6e3369dbe900ac6996f91848788eca27a9610d5be020fd1ba70e8b0344`, 1105 rows, membership 1186 (81 deferred). Require all PASS; rows 1–1102 raw-equal to TB210 result `15541791880` under N1/N2 only; rows 1103–1105 follow exact manifest. STOP on any mismatch; no N3, stripping, reordering or count contract. Do not start successor in this turn.
