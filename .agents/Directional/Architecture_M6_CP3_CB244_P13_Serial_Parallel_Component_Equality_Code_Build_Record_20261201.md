# CB-244 — serial and parallel component equality (2026-12-01 UTC)

## Situation

`M6-CP3-CB-244-P13-SERIAL-PARALLEL-COMPONENT-EQUALITY` passes the frozen compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Admission_Capacity_Component_Order_20261130.md) AC3 and [exact manifest](gates/Architecture_M6_CP3_CB243_CB244_TB207_Fill_Capacity_Component_Order_Exact_Manifest.md). Frozen diff `Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Exact.diff`: SHA-256 `9b99a900c1d153400c7c370080427d9bd3a35162e78db4e270378f96aa87368a`, 9752 bytes, +178/−0, `tests/SurfaceCellsPhase10Tests.cpp` only. Exact preimage `9523d172bb4794d7285d115e7159b245875dcc1c`, postimage `3511a7a6660c12cf231e917568ccf0710d953bcc`; SHA-256 `0adc2d24ce87a0dd96e58381360ed662e6d28a791bb90c0f5a2e280a1b4789ef` → `28cd2ef315987ec52f894d59b3afaf0367e39b63e97f75d14303c0c53dfdac1a`. Exact forward and reverse application and whitespace checks passed. Transport uses full blob indexes only.

The new row 1091 compares serial and parallel component results in index order on the pinned disconnected feature pair. It checks outcomes, region IDs, canonical boundaries, arc and rail counts, completed patches, product fields, cross-field matrices, and provenance and lineage scalars. It permits equal rejection and compares four failure fields; lineage stitch-identity structs and other stage products are outside its scope. No runtime result or general determinism claim.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46547937262`, job `142303605606`, artifact `15439565914`, source `2e216c8ee13db44a44b3a0c739262da0abb69111`, ZIP `c17e21bd38bba451fdb9da45a47aa935f6c80d64e825db5527d643086c2e6e80`, 6050/6050 checks. |
| Apply | Run `46548400000`, job `142305323982`, event `59a56518a77d63208ee7c8dc6e265b2ea4d45e11`, receipt `15438919159` ZIP `ff3c0374455f8b08a150cc3c3618899eb84ac3be1a28be57640ccd7ffe4b9a09`, log `15439348556` ZIP `a8ae9941c86a34691707d9574c69211451cbc9377bc9599eb426c5cc1430fcb8`. Transport `e9d02682e598d64bb3ad694c332df8e1797bde9b5400025eeaa84592fd4c4377`, body `504c1654cfb6b302267f6d16ae421bbde4c3c3008b2fc5cb0b40e927dbaaee32`. Apply/push passed; owner-authorized Drive trash succeeded. |
| Source | `9883777f6a61e6457c7aa5cb0777442207d3f269`; exact remote test blob matches; comparison to snapshot shows only the test and dispatcher request. |
| Compile request | Commit `d6488bd003ad33152154a01fde0db5d2e2d7782e`, mailbox `m6-cp3-cb244-compile`, request SHA-256 `1f403d60b8815e7954c300b6e8ecf5fd497b2396881fa2403ff84a3d6890f8d9`. |
| Compile | Run `46548811737`, job `142306727648`, mailbox success; log `15441140170` ZIP `9ec419feffda577386dd07dbbdc893894be2e432379cddf0897d46e61829e55d`. |
| Candidate | Artifact `15439687740`, ZIP `7ca8ca4ff2025490dd132d7b397b6fb8f77c35e4599ede293794bdb6808295d8`, 48694217 bytes; 28/28 checks. Manifest SHA-256 `5996c6033ed9f98972a5a7b4b82f947ae9e3133bc6a0476eb920508ead1d2bbc`; source archive `c238eeeb1a95e6a2d999bb9817fe8d59b2f49bd1636c561ddd23ae300db86bb8`. Of 1368 archived regular files, 1366 match the snapshot; only the exact test postimage and dispatcher request differ. |
| Cleanup | Run `46549290912`, event `04bbb7509bdf69feeb8ef9554f67c0bffc1b5f9e`, receipt `15441015317` ZIP `f21c7ae7b039bd11a7afc47512265915e0fb8f749bf33ca2b6530da202bd520c`, log `15439354457` ZIP `bf617686f453325820ee9bb36b6342c3d397225f30e4d32815f13d7aec7d8908`, commit `34f0a1e5ed7c7b9cb5277db39cc1ce0f8b0878fd`. Snapshot trigger and cleanup manifest removed; runtimeExecution=false. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight and build exit 0. All five source status checks are empty. CMake GMP ON, link evidence includes GMPXX and GMP, `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran.

TB207 TSV SHA-256 `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`; harness SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Both match frozen authority. Last accepted gate TB-REV-206 1089/1089; CP2 491/491; stable 67/17/50, debt1/deferred81. Planned TB207 membership 1172 (1091 gated + 81 deferred). UU3 remains open until runtime evidence and review. SA3/UU1/HH2, OO4/RR3 and owner tier decision remain open. No production or V5/CP3/497/D0/H4 promotion.

Procedure: initial document reads preceded snapshot materialization. Timer began after library retrieval. Full start-checklist and cumulative tool-call ledger are not independently attested. No policy, design, fixture, selector, harness or workflow change. Documentation audit: no errors; existing ORIENTATION size warning is outside scope.

## Recommendation

Next `M6-CP3-TB-EXEC-207` only after formal closeout. Execute the frozen 1091-row gate on candidate `15439687740` without rebuilding; compare inherited rows and nine receipt groups to TB206 result `15409955915` as defined in the exact manifest. Record rows 1087–1091 verbatim. N3 is permitted only in `M3_CP4AB_FRAGMENT_DIAG` stderr. If row 1091 is RED, route UU3 to a fix definition before 65D. Do not adapt or promote before independent review. Owner Certified-vs-D1 decision pending. No successor work started.
