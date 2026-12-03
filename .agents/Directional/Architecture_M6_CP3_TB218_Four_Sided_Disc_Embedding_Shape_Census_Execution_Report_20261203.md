# M6-CP3-TB-EXEC-218 — four-sided disc embedding shape census execution

## Situation

IN_PROGRESS, not a runtime verdict. One immutable gate request is running. Do not dispatch it again or start TB-REV-218 before formal TB-EXEC-218 closeout.

## Background

Authority: [CB-259 build record](Architecture_M6_CP3_CB259_P13_Four_Sided_Disc_Embedding_Shape_Census_Code_Build_Record_20261203.md) and [frozen manifest](gates/Architecture_M6_CP3_CB259_TB218_Four_Sided_Disc_Embedding_Shape_Census_Exact_Manifest.md). Branch `agent/surface_cell_quad/p5-recover-bridge-healing`. Original start 2026-12-03T21:08:40Z; previous beacon was CB-259 COMPLETE, so this is the first recorded entry into TB-EXEC-218.

| Evidence | Exact authority |
|---|---|
| Entry | Commit `3ab692984d1a3691444f30f2a9c61010e4175a37` |
| Snapshot | Source/event `450b07bc59593b823e449a8c83f8e9eaba003172`; run 47203623996, job 144601867690, artifact 15773003445; ZIP SHA-256 `20cfa4ab8f3069c3a66a35a310bc0b96c3b7ddf38af0a32cad98c06efbb68b1c`; archive `1f10822cfe419d73d92b5cfe9d2f17dd0a50608d0f35ea12504186c4f289b060`; 6149/6149 checks |
| Candidate | 15771907236, source/executor `b10fe88c57e2150891de76095f28ecdcd85bb759`; ZIP `ac88cba58bf08bbaff2788c5fd1b8a81af3f7b02f8b0f8192eece12f191b576c`; root manifest `657591be8822f512b7caf2a4ea493cdc0557aa3375d43a7941ff4ac2343afc62`; source archive `9435074c6b912b640f6b17f17934753f9fa6be85894c86d47343b7ec377f0813`; 28/28 checks, exact inventory, GMP/GMPXX linkage, six executable modes, build/preflight exit 0, runtimeExecution=false |
| Comparator | TB217 result 15758614626; ZIP `bf23bffb942c122b1a6c1583abbdf6d903ed37dedd8f4bdebdd5942f462385b0`; root manifest `7cf9152a62ee7c5e65263ca8d9b28ce4ffd8037c88a8c7d1e96bcfab9f126ce6`; 2254/2254 checks and exact inventory; execution boundary 1123/1123 PASS |
| Gate | Manifest `bd7ef41ac96f8a0a445015878603a004bdcf2da3245755a92ad5b7e95bf8dc58`; TSV `cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; 1125 unique gate rows and 81 disjoint deferred cases, 1206 total. Header and 1123 inherited rows match TB217 byte for byte. Test postimage SHA-256 `12c8a8fdd274ff971d8efddd7cc437e32bbf1bdf5f045a9a68b72464cbd46b6d` matches. |
| Request | Key `m6-cp3-tb218-four-sided-disc-embedding-shape-census`; event `dcf8999156dc2344a6470c07f2c6028e4087bfe0`, request blob `5930802352a952b3b6ff7a7f58c41155ac1a3ccf`; SHA-256 `6e3f89f6d540b28f63ec0e87d0c456f9a7d52436a3d7e827010adc131e636be1`. |
| Execution | [Run 47204085898](https://github.com/akashskypatel/Directional/actions/runs/47204085898); runtime job 144603636695. Both schema validations, parse, executor checkout and harness contract validation passed; immutable gate step in progress. Compile, drive apply and noop skipped. |
| Cleanup | Run 47204170354, job 144603775429, event `11d20fc46848220640f530681acbf66f29a1a8e3`, result 15773253860, ZIP `7cfb3d0531e3baaed6fbc980242559a31487b699ea19f18ccd41e085c788abfd`, cleanup commit `d90418411f1192a2855f54ff504bd279812c4993`. Result confirms snapshot marker removed; no PR comments deleted. |

## Assessment

No runtime verdict or new regression evidence yet. No source, test, gate, fixture, workflow or product change. No rebuild, relink, optimizer execution or successor work. Stable 67/17/50, debt1/deferred81, CP2 491/491; no promotion. Handoff and TODO continue to authorize this same execution turn. No need to edit those large documents until terminal evidence exists. The current report plus the durable request slot are the resume record. No work-preservation patch is necessary: no uncommitted semantic changes.

Procedural limitations: the initial handoff and policy reads preceded snapshot materialization; the snapshot marker was inventoried after creation; full mandatory start-checklist reading coverage is not established. Verified snapshot, frozen package and manifests were used for the execution request. Baseline document audit: zero errors and one existing ROADMAP size warning.

## Recommendation

Continue TB-EXEC-218. Do not re-dispatch. Read the matching final mailbox record on ref `workflow-mailbox`, path `.workflow-mailbox/m6-cp3-tb218-four-sided-disc-embedding-shape-census/latest.json`, and verify the exact event/source above. Recover the result and diagnostic artifacts once. Verify all 1125 case receipts and membership, compare all 1123 inherited logs against TB217 under N1/N2 only, verify rows 1124/1125 have 258/86 measurement lines and all premises, row 1125 aggregate lines against same-run row 1121 and worst quad IDs/values against TB217. Check every resource receipt against 450 s planned ceiling and 600 s STOP limit. Exit 124 or job ending without verdict is cost STOP; no rerun. Record results without judging P1/P2/P3 or changing thresholds. Update report, tracker, TODO, changelog and handoff before final beacon. TB-REV-218 alone owns review and routing. Do not start it in this turn.
