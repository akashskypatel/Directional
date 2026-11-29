# TB-EXEC-200 — region composition (execution pending)

## Situation

2026-11-29 UTC. The full 1051-row artifact-only gate is active. This is the current canonical turn, not a completed execution or an acceptance record. Do not dispatch a second run. Do not start TB-REV-200 until the execution turn closes.

## Background

Authority: [CB-229 record](Architecture_M6_CP3_CB229_P13_Quad_Vertex_Support_Code_Build_Record_20261129.md), [exact manifest](gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md), [composition DEFN](Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md), NN1-NN5. Sphere only. No production wiring.

| Authority | Exact identity |
|---|---|
| Candidate artifact | 15299291615 |
| Source and executor | `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d` |
| Candidate ZIP | `a956dd43149559677fb6bbb93a3cdbad6345ce8ece9bc1680fcdfe78058c9d2e` |
| Root checksum manifest | `a38d27dbec8f5fbd8b7d7e0f6c2771e51047af8f9090191722aae0a9f3d62642` |
| Source archive | `98aa99fd9154df26de90fcef98a033709b2e7e31b8f022d8a91dc21303194d5c` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| 1051-row manifest | `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39` |
| 81-row deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` |
| Comparator TB199R | 15295435625, ZIP `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba` |
| Dispatch request | `871422b103cf9608502795c9389140c328a014d551f3eaa0138d57079ad269ea` |
| Dispatch event commit | `828d0a3ffb27e07b2e29b9ab8f3be23efca1e10d` |
| Mailbox | `m6-cp3-tb200-exec` on ref `workflow-mailbox` |
| Execution | [Run 46235398631](https://github.com/akashskypatel/Directional/actions/runs/46235398631), runtime job [141260292840](https://github.com/akashskypatel/Directional/actions/runs/46235398631/job/141260292840) |

The dispatch request is the durable request slot at event commit `828d0a3ffb27e07b2e29b9ab8f3be23efca1e10d`. The exact commit check-run record shows that both validators and the parser passed. Compile, drive_apply and noop were skipped. Runtime was in progress when observed. The dispatcher event is not the tested source.

## Assessment

Verified candidate ZIP and all 28 internal checksum entries. Verified empty source-status files, compile-only boundary, eight targets and GMP/GMPXX linkage. Verified comparator ZIP and all 2090 internal checksum entries. The comparator execution boundary records 1041/1041 PASS and membership 1122.

Verified the exact harness, manifest and deferred-ledger hashes from the candidate source archive. The first 1041 manifest rows plus header reproduce the TB199R manifest SHA-256 `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`. The unchanged harness static self-check returned `SELF_CHECK_PASS cases=1051 deferred=81`. No compiled binaries ran locally. No implementation, test, fixture, selector, harness, build or workflow change.

TB200 runtime results are not yet available. No semantic regression or gate credit is claimed. The accepted TB199R baseline and stable 67/17/50, debt1/deferred81, CP2 491/491 remain unchanged. CP3/497/D0/H4/V5 and production remain unpromoted.

## Recommendation

Resume **M6-CP3-TB-EXEC-200**. Read `.workflow-mailbox/m6-cp3-tb200-exec/latest.json` on the dedicated mailbox ref, or check run 46235398631 directly if still active. Verify source/event identity, terminal jobs, result/log artifact digests, and internal checksums. Check all 1051 rows, membership 1132, no missing/duplicate/skipped/abnormal rows and postflight. Compare rows 1-1041 against TB199R under N1-N3. Record rows 1045 and 1050 verbatim. Record all falsifiers and regression candidates before closeout. Replace this pending report with the terminal report and update the handoff and task index before publishing COMPLETE. Do not re-run a valid red gate or rebuild. Do not start the independent review in the execution turn.

The prior 1041-row execution took 1157.25 seconds of summed per-row wall time. This is not a prediction of TB200 duration. The remaining work is bounded by the actual terminal evidence.
