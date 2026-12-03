# M6-CP3-TB-REV-215 — independent review (2026-12-03 UTC)

## Situation

Accept the frozen 1118-row test gate and the specified per-quad certificate (slice 1) only. This is not acceptance of the general lift, region-pair validity, quality, production path or a checkpoint. Formal turn completion requires remote publication and the STATUS beacon. Review was runtime-free: no build, link, test or benchmark invocation.

## Background — exact authorities

| Item | Verified identity |
|---|---|
| Candidate | 15695477419; source `4992a71ecd33fef9366286c4b4f8c35d55cd8fec`; run 47056856292; event `5cf61e6abc22aa217c7e27327c86ea9cf6abbba8`; ZIP SHA-256 `460d9fc84b9fb46cee6983b1180ceb90cbd3ad60d5ddb4ea98eef654ddfaec8b`; 28/28 checks, exact archive inventory, manifest `1c38a21808ccf013b501511351963a3011e97c1e9192d06ae265da0fc4752155`. Source tar `5110c98ece80589bcc7e152380188c0ae9ed57360453a900268b74f0615f3e85`; PAX commit matches, 1445 regular files, five clean status records, preflight/build exit 0, executable modes retained. |
| Result | 15700898951; run 47059889907, job 144092705189, event `4fba757f62ef816ff9efbae517432e22b0eba3c2`; ZIP `65f5a9508a6498b64da893db67b087ad1948f23a9f8355380ff01bf88f52a295`; 2244/2244 checks, exact inventory, manifest `67ed2f1583330006bc4299a1587b97d2ca7ef8067a9957127098ddd985efefab`. Harness 15700764065 ZIP `1eeb92b8a7dbd3a3e9e47db30c1456ad5fbca80f3939a02aebcd5fa4c90d989d`; wrapper 15700844023 ZIP `3e82aee987d3f2a81ba9c6bb1888b152fa7df008140798310819a3e6a3b6299a`; exact executor, harness, event and exit 0. |
| Accepted comparator | TB214 15686780617; run 47028457496; candidate 15682165220; source `31e71fdd6c23a3e7eda99b4821fdc83b18ab3101`; ZIP `3552dd2984ef8abfe66644a6d54876c6f6dd0b835801d08bc068f23dbb977acd`; 2236/2236 checks, manifest `9762c29fcf60c35104360183e890036149908669d1f4f4d0f01c2d2ef17a5880`. |
| Review source | Snapshot `21a0dbe63d3bb0333a8909294b18d75957cf5434`, run 47078354454, artifact 15704936775, ZIP `4c22e98f7a69892953789ca4ac2def8a5f8a44f7e697c6881b61eda058f43b94`, archive `ea541484d07bbdc8cb4730b160b8b9d53e04d2952f9a9a43f9ace5bb8916e6d7`, 6129/6129 hashes. Remote compare from CB-256: 27 ahead, 0 behind; only documentation and control paths changed. All 442 regular product/test/fixture/build files of the candidate archive equal the snapshot. |
| Frozen input | Manifest `811587c137f2e71cbcfc4eb02718db32df3b6012bbaf89e5121cdb29844c0c7e`; TSV `af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6`; accepted 1114-row prefix `606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; frozen diff `fe4ba56f0221c17f1ef94f91481c069437baef0013f9c763d5ed782714adb9bc`; five Git postimage blob hashes and SHA-256 values equal manifest. Dispatcher and TB reusable hashes equal candidate source. |

Authority: [execution](Architecture_M6_CP3_TB215_Region_Lift_Certificate_Execution_Report_20261203.md), [build](Architecture_M6_CP3_CB256_P13_Region_Lift_Certificate_Code_Build_Record_20261203.md), [definition](Architecture_M6_CP3_DEFN_P13_Region_Lift_Certificate_20261203.md), [exact manifest](gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Exact_Manifest.md), [BG1–BG6](Architecture_M6_CP3_TB_REV_214_Adversarial_Review_20261203.md).

## Assessment

Independent byte analysis checks every ledger row, exact binary/filter, case identity, row order, raw log hash, single RUN/OK/PASS, no skips or failures, exit code, resource record, unique gated membership and disjoint deferred membership. 1118 PASS; 1199 members = 1118 gated + 81 deferred. The prior accepted TSV prefix is byte-identical. All 1114 inherited raw logs: 783 exact, 331 equal under the frozen N1/N2 rules (recognized GoogleTest elapsed-time suffix and CRLF conversion only); zero mismatches. No N3 or receipt stripping. Four new comparisons match the renamed TB214 row 1051 template under the frozen normalizations, plus the three new observed receipts for 1116. Harness log contains all 1118 case records; no unexpected exit or postflight failure.

| New row | Independent adjudication |
|---|---|
| 1115 | PASS: all eight product sphere supports certify. No evidence of a general region proof. H0 passes on this fixture. |
| 1116 | PASS: uniform-map positive-parameter controls proceed through public support stages. Region 1 local quad 1166 and region 7 local quad 269, each checked alone, refuse `lifted-quad-self-intersecting`, quad=0 in the isolated support. Region-order first refusal is region 0 quad 931, `lifted-quad-not-positive`. First refusal identity is observed, not asserted (R1). |
| 1117 | PASS: positive original premise; reversed second quad gives exact `LiftedQuadNotPositive`, index 1. |
| 1118 | PASS: positive original premise; last two corners exchanged on second quad gives exact `LiftedQuadSelfIntersecting`, index 1. |

Non-vacuity: 1116 preserves the known invalid uniform-map control rather than deriving lift validity from a positive parameter map. It checks both targeted invalid quads individually, so an earlier refusal cannot hide either. 1117/1118 require a successful positive premise, and exact reason and offending index, not merely failure. Removing the guard or returning a generic reason fails these witnesses. Inherited 1103 checks both new QuadSupports reason classifications as Rejected. Inherited 1097, 1110 and 1112 pass with equal logs. Negative tests call the certificate directly; they are not independent negative end-to-end production injections.

### Certificate review

`RegionQuadSupport.cpp` uses `evaluate_exact_source_point` for the emitted double positions, then converts those doubles exactly to GMP rationals; the source-face normal sum uses the actual ordered source face and validates its sorted key. Finite inputs are checked. The four cross-dot signs are exact for this representation. `CertifiedQuadComplexAssembly.cpp:273–310` copies the same evaluated points and refuses unequal identified points, retaining ordered local quads. Thus BG3 is met without assuming that unrounded source rationals equal emitted positions. The certificate does not call the final validator or optimizer decision procedures; the shared evaluator is the representation primitive (BG4). Chain placement is after location and before seams/assembly, with typed QuadSupports stage, reason and region, one work step per quad. Row 1103 confirms the Rejected mapping. Local index is in the direct failure receipt, not the chain result; carry its lineage/remap to R5d/caller rather than asserting complete production attribution.

The four positive turns imply strict convexity in the projection orthogonal to the chosen nonzero support normal. Two adjacent positive and two adjacent negative turns give the projected crossing family under the frozen criterion; other patterns fail positivity. This is not a general proof about arbitrary 3D quad surfaces or production local-normal criteria. With only edge/vertex-point corners the face-point normal sum can be zero; this conservatively refuses, not a false acceptance. No prevalence measurement or general admissibility claim is made. Preserve this limit for the general producer/caller. No tolerance, validator weakening or optimizer rescue is authorized. Intra-region non-adjacent pairs remain slice 2; A8 owns cross-region pairs (slice 3). The general OO4/RR3 quality question and independent post-optimizer validation remain open.

### Cost and obligations

All resource records: maximum 156.25 s (1111), total wall 4476.00 s, total CPU 4504.24 s; no row above 600 s, exit 124 or missing verdict. Common 1114 rows wall 4294.29→4302.38 s (+0.1884%), CPU 4322.76→4330.67 s (+0.1830%); largest positive elapsed delta row 1052 +3.92 s. New rows 53.35/15.66/52.22/52.39 s. This is not a controlled cost experiment. No new demonstrated stable cost event; retain BG1's CB-255 bit-size attribution and dense solve feasibility risk. The rational operation count does not bound operand bits. Scaling census remains before caller.

- AF1/AF2: discharged for pinned sphere measured strict defects only; QD1/QD2 and historical TB213 RED remain. The production threshold correction in the definition stands: row 1110 is not the full production pre-optimizer gate.
- AF3/BG2–BG5: discharge slice 1 on the frozen scope; retain slice 2 (non-adjacent pairs within region, independently on emitted geometry), slice 3 (A8-owned cross-region and caller disposition), independent negative pair witness and general OO4/RR3. BG6 retains exact rounded-double wording; cross-platform determinism unmeasured.
- AF4: owner Certified-vs-D1 decision and confirmation of non-D1-eligible inversion/intersection pending before 65D; no optimizer rescue. AF5/R5 a–e, R5d lineage/remap, hard-feature and isolation-seam authority, degraded-region producer, DR3 and post-optimizer reach carried. No caller or switch.
- AC2/SA3/UU1/HH2 production-wide summed resource/preflight obligations and 27-row timing carried. UU3 discharged only on frozen replay; CE4 RED historical. YY4 per-stream capture at first authorized harness change, YY5 after 65D. O53/HH1 domain, GG3, Vase, O50, O41/switch carried. TB209 STOP historical. B1 held, B2 unmeasured, J6 not exercised. Stable 67 events / 17 categories / 50 recurrences, debt 1, deferred 81, CP2 491/491 unchanged. No stable event and no CP3/497/D0/H4/V5 promotion.

## Recommendation

Only authorized successor: `M6-CP3-DEFN-P13-SPHERE-CHAIN-PRODUCTION-GATE-CENSUS` (not started). Definition, runtime-free. Define a measurement-only census of the exact chain sphere before optimization against every production threshold in DESIGN §2.1 item 10 and RemeshPipeline.cpp:14998–15053: quad-to-source and source-to-output P95 ≤0.15/max ≤0.50; normal P95 ≤15°; field median ≤7.5°/P95 ≤15°; size P5 ≥0.5/P95 ≤2.0; angle P5 ≥35°/P95 ≤145°; warpage and aspect; scaled Jacobian P5 ≥0.20; nonConvex=0. Preserve the strict validity premises. Report actual values, do not predict green threshold outcomes. Falsifiers: wrong mesh or stage, missing metric/comparator, changed thresholds, inference of production PASS from row 1110, or a measurement that changes the mesh. STOP on missing authority, unmeasurable metric, inherited gate drift or required product/optimizer/validator change. Freeze CB-257 and TB-EXEC-216 only in the next DEFN if justified. Do not choose tier or promote. Later sequence remains in handoff.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 1114-row prefix `606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22`; full TSV `af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6`. |
| Decisive claims independently re-derived | 28/2244/2236 archive checks, frozen inputs, exact row/verdict/log membership and all comparisons, three uniform receipts, cost, five code postimages and candidate/product equality. |
| Non-vacuity checked | Positive premise, both independent uniform refusals, two synthetic exact reason/index controls; inherited chain and classifier. Negative integrated chain not claimed. |
| Prior obligations discharged/carried | AF1–AF5, BG1–BG6 and remaining owners in assessment. |
| Stable accounting | 67/17/50, debt1, deferred81; CP2 491/491; 1118 frozen test gate only. |
| New candidates/obligations recorded | No stable event; conservative normal and local lineage scope limitations carried in tracker, no new invented acceptance criterion. |
| ORIENTATION currency line | TB-REV-215, 2026-12-03 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 updated; superseded priority replaced; §4 reference updated; §8 n/a, no new recurring defect pattern established. |
| CHANGELOG | Entry added. |
| ROADMAP | Current pinned acceptance and priority updated, no milestone move. |
| Selector manifest | 1118-row index appended; no selector/TSV byte edit. |
| LESSONS | n/a; established non-vacuity and scope rules apply. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB-255 compile record copied in full to M6 D3 consolidated record, exact filename indexed and live links repaired; current CB-256, frozen data and historical reviews retained. |
| Successor frozen | Only the measurement-only DEFN above; falsifiers and STOP in Recommendation. |
| Turn boundary held | Runtime-free, documentation only; no product/test/fixture/selector/build/harness/workflow mutation. |
| review_check.py boundary | Product and selector paths/hashes PASS. Four baseline-source checks fail on history-free snapshot; remote compare proves rewrite `8b7299b43764a6ba3444e5bc774a2f1b65e99731` ancestor (9791 ahead, 0 behind); retrieved exact baseline headings 4/1/0, all retained. Local PASS not claimed. |
| STATUS lifecycle maintained | Entry `M6-CP3-TB-REV-215` at 2026-12-03T09:39:00Z; final beacon follows verified remote publication/cleanup. |
| Pushed to origin, branch in sync | Verify exact remote patch application and cleanup before COMPLETE; local scratch Git has no origin history. |

Procedural disclosure: initial direct handoff/policy read preceded the entry beacon and snapshot materialization; no other repository mutation preceded the entry beacon. All substantive byte checks and edits used the verified snapshot. Full tool-call ledger is not recoverable after context compaction. No successor implementation/definition work performed.
