# M6-CP3-TB-EXEC-218 — four-sided disc embedding shape census execution record

## Situation

The frozen 1125-case gate passes. All 1123 inherited logs match under N1/N2 only. Both new receipts are complete. The two aggregate lines and 20 worst-quad derivations match. No STOP. Independent review is pending; this is not production acceptance.

## Background

Authority: [CB-259 build](Architecture_M6_CP3_CB259_P13_Four_Sided_Disc_Embedding_Shape_Census_Code_Build_Record_20261203.md), [exact manifest](gates/Architecture_M6_CP3_CB259_TB218_Four_Sided_Disc_Embedding_Shape_Census_Exact_Manifest.md), [definition](Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md), [TB-REV-217 adversarial](Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md). PR #8 remains draft/open on `agent/surface_cell_quad/p5-recover-bridge-healing`.

| Evidence | Exact authority |
|---|---|
| Entry | Commit `3ab692984d1a3691444f30f2a9c61010e4175a37` |
| Initial snapshot | Source/event `450b07bc59593b823e449a8c83f8e9eaba003172`; run 47203623996, job 144601867690, artifact 15773003445; ZIP SHA-256 `20cfa4ab8f3069c3a66a35a310bc0b96c3b7ddf38af0a32cad98c06efbb68b1c`; archive `1f10822cfe419d73d92b5cfe9d2f17dd0a50608d0f35ea12504186c4f289b060`; 6149/6149 checks |
| Initial cleanup | Run 47204170354, job 144603775429, event `11d20fc46848220640f530681acbf66f29a1a8e3`, result 15773253860, ZIP `7cfb3d0531e3baaed6fbc980242559a31487b699ea19f18ccd41e085c788abfd`, cleanup commit `d90418411f1192a2855f54ff504bd279812c4993`. Result confirms snapshot marker removed; no PR comments deleted. |
| Candidate | `15771907236`, executor and semantic source `b10fe88c57e2150891de76095f28ecdcd85bb759`; ZIP `ac88cba58bf08bbaff2788c5fd1b8a81af3f7b02f8b0f8192eece12f191b576c`, root manifest `657591be8822f512b7caf2a4ea493cdc0557aa3375d43a7941ff4ac2343afc62`, source archive `9435074c6b912b640f6b17f17934753f9fa6be85894c86d47343b7ec377f0813`. 28/28 checks, exact inventory, 1466 archived regular files, six executable modes, eight build targets, five clean status files, GNU Multiple Precision (GMP/GMPXX) linkage and `runtimeExecution=false` verified. |
| Frozen inputs | Exact manifest `bd7ef41ac96f8a0a445015878603a004bdcf2da3245755a92ad5b7e95bf8dc58`, case TSV `cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3`, harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`. Packaged source matches the frozen inputs and test postimage SHA-256 `12c8a8fdd274ff971d8efddd7cc437e32bbf1bdf5f045a9a68b72464cbd46b6d`. First 1123 rows and header equal TB217. |
| Comparator | TB217 result `15758614626`; ZIP `bf23bffb942c122b1a6c1583abbdf6d903ed37dedd8f4bdebdd5942f462385b0`, root manifest `7cf9152a62ee7c5e65263ca8d9b28ce4ffd8037c88a8c7d1e96bcfab9f126ce6`; 2254/2254 checks, all 1123 raw logs verified. |
| Execution | [Run 47204085898](https://github.com/akashskypatel/Directional/actions/runs/47204085898), attempt 1, job `144603636695`, event `dcf8999156dc2344a6470c07f2c6028e4087bfe0`; request/mailbox `m6-cp3-tb218-four-sided-disc-embedding-shape-census`, request blob `5930802352a952b3b6ff7a7f58c41155ac1a3ccf`; request SHA-256 `6e3f89f6d540b28f63ec0e87d0c456f9a7d52436a3d7e827010adc131e636be1`. Mailbox job `144660463008` succeeded, publication 22:43:40 UTC. |
| Result | `15780961441`, ZIP `54681eb8e7d77eeb898b4e60e4646f01cfde366b0ea061c3c9e1d30c6dc4d5ab`; root manifest `6277f54660b60628b78e736334add65b0c7121e07eec8d75de164003b4962014`; exact inventory, 2258/2258 checks. |
| Harness log | `15781605941`, ZIP `8cf64f5cc181d61e5fc792e52fd9cfc1b22c141249fff89adcff3a62d42c78aa`. |
| Wrapper log | `15781775769`, ZIP `65cd267239a36576e5bea11a1fa2ee30b3c9ca13531c8febc1da7d1b1304daa1`. |
| Closeout snapshot | Run `47217255152`, job `144650020767`, artifact `15777884674`, source/event `862a92d8c203e0676cc02f29f284ee7977cb99d2`; ZIP `310b985dde64eca8056d4f9cdefb2e0023e27586a159ff1e44429f15b49fcda9`; source archive `2a866f72a43f23e87a624d32ad4d774cf93dff61657ffd560c1c3aaa7687ea7f`; 6150/6150 checks. |
| Snapshot cleanup | Run `47217768126`, event `b6404efd26c0751cdb7aafc617bec3df35a1a684`, result `15780545148`, ZIP `46ac3a8f97a9c5fbe187c611ba0341398899203d32afa6af1ca8252cc08b721b`, cleanup commit `256b066fc8bcec7b5f0724707258ed284143cae7`. Only snapshot marker removed. |

## Assessment

All three execution ZIP digests match the mailbox. The wrapper records the exact event, source, executor, harness and turn, exit 0, and finish 22:43:04 UTC. Both schema validations and request parsing passed; compile, drive-apply and noop jobs skipped. The result records 1125 planned/executed/passed (1115 GUARD and 10 POSITIVE), no RED, abnormal exit, missing, skipped, duplicate, bad control, unexpected pass, later positive RED or bad RED site; postflight true. Membership: 1125 gated + 81 deferred = 1206 unique binary/test pairs. Every case matches the frozen registration, one RUN and one OK, exit 0, ledger raw-log digest, resource command and ordered harness CASE line. No rebuild, configure, relink, fixture repair, test or product change, benchmark or optimizer run. No duplicate dispatch.

### Inherited equality and receipt derivations

All 1123 inherited non-log-hash ledger fields match TB217. Raw logs: 790 exact, 333 match with N1 (GoogleTest timing fields only) and N2 (CRLF to LF), zero unequal. Rows 1119–1123 match. No other normalization or tolerance.

| Row | Receipt lines | Wall seconds | Maximum resident memory KiB |
|---|---:|---:|---:|
| 1124 | 258 | 53.69 | 37076 |
| 1125 | 86 | 99.78 | 51216 |

All disc premises pass: six pentagon-triangle discs of 1201 quads and two grid discs of 32 quads. The complete block partition, dimensions, counts, rank groups and 84 unique region/local-quad joins match the frozen contract. All new rank groups report `nan=0`. The two all-region lifted rank lines equal row 1121 value for value, and the 20 worst-quad identity/value comparisons match; inherited row 1121 also equals TB217 under N1/N2. Complete receipts are `raw/1124.log` and `raw/1125.log` in result `15780961441`.

Selected recorded rank lines (no hypothesis or quality judgment):

```text
SphereDiscSquare region=all blocks=all minimumAngleDegrees count=7270 nan=0 min=5.6598423316652884 p5=23.50225149157048 p50=54.304582977240166 p95=81.817661854374833 p99=88.416420718428327 max=90
SphereDiscSquare region=all blocks=bulk minimumAngleDegrees count=6480 nan=0 min=5.6598423316652884 p5=21.985622089065856 p50=53.356993751541538 p95=81.052398068515146 p99=87.092554865651678 max=89.061869498082956
SphereChainWorstQuadLift minimumAngleDegrees region=all place=all count=7270 nan=0 min=4.1990790903752577 p5=18.803152863640424 p50=49.812040281266427 p95=74.484180919262997 p99=84.953766894933736 max=89.063815686394264
SphereChainWorstQuadLift aspect region=all place=all count=7270 nan=0 min=1.0012255832678643 p5=1.0143343570361769 p50=1.1494925353178045 p95=8.0270024939134395 p99=12.464171930890595 max=16.810994667942655
```

No premise, derivation, inherited-equality or cost STOP. No row exceeds 450 s or 600 s. Longest row 1119: 329.54 s. Total case wall time 5398.83 s; new rows 153.47 s, inherited rows 5245.36 s vs TB217 5232.74 s (+0.24%, uncontrolled runners). No new demonstrated cost regression. Carry prior BG1/TR5 cost obligations.

No new stable regression event: no accepted-green loss or new failure. Production quality remains `accepted=false` (unchanged row 1119). The previously registered pentagon-triangle spoke/centroid hypothesis, lift-attribution alternative and bulk-shape hypothesis remain for Review to evaluate under D6. CP2 491/491, stable 67/17/50, debt1/deferred81. TB-REV-217 remains the accepted 1123-row authority pending Review. Historical TB213 RED, TB209 STOP, CE4 RED retained. OO4/RR3 general obligations, O53/HH1, R5d, owner route-B and tier decision, 65D hold remain. No CP3/497/D0/H4/V5 or production promotion.

Procedural limits: earlier attempts read source documents before snapshot acquisition and registered the snapshot cleanup marker after creation. The snapshot and cleanup passed. The first candidate inventory check needed normalization of the `./` path prefix; corrected exact inventory passed. Full prior-attempt start-checklist and tool ledger coverage are not established. The current continuation reused verified inputs rather than rebuilding or repeating execution. The first documentation apply (run `47222483903`, result `15781877294`, log `15782646853`) failed without a repository change because the local baseline omitted the existing in-progress report and the patch declared that report new. Corrected baseline uses all seven original document preimages from the same verified snapshot; earlier report evidence is retained. This is a documentation transport error, not a runtime failure.

## Recommendation

The sole successor is `M6-CP3-TB-REV-218`. Independently verify the result, logs, registered comparisons, and both receipts; evaluate P1/P2/P3 exactly as narrowed in definition D6. Route to the authorized balanced-embedding or lift-attribution definition, or preserve unattributed families as specified there. No implementation, rerun, threshold/tier change, owner decision, 65D or quality-stage definition in this execution turn.
