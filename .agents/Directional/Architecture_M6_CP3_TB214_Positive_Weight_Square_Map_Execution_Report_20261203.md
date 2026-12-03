# M6-CP3-TB-EXEC-214 — positive-weight square map

## Situation

Terminal runtime evidence satisfies the frozen TB214 execution contract. Run [47028457496](https://github.com/akashskypatel/Directional/actions/runs/47028457496), runtime job 143987362277, finished at 2026-12-03 04:45:06 UTC. The mailbox published success at 04:45:27 UTC. All 1114 tests PASS; no cost STOP or unregistered log difference. Independent review and formal gate acceptance remain pending. Do not rerun.

## Background

Initial authority 9996cf0e9f52543e3b90ac8f8697f7f98972859c recorded CB-255 COMPLETE and TB-EXEC-214 next. Entry STATUS commit a675e567b6bd7b85297dd94540698bff9ab94e20; turn start 2026-12-03T03:29:28Z. Exact dispatch event 0d413f13e90569c502a31e143d7b17e50c34dd5e; request and mailbox key `m6-cp3-tb214-positive-weight-square-map`; request SHA-256 8583d73bb61bf227a29ca8f99a3addfac9d7a3ed9382a814d3fdb4c72d3469c1. Retain the durable dispatcher slot. No product, test, fixture, harness or workflow change. No local build or product execution.

## Assessment

- Candidate 15682165220; source and executor 31e71fdd6c23a3e7eda99b4821fdc83b18ab3101; ZIP SHA-256 3e876aa3a306ab4d271ec0b4540b2334109df2acdb81105f9c702b074c1695a7. Verified 28/28 checksum entries, exact inventory, six executable modes, source archive, five clean source-status records, compile exits, GMP/GMPXX, PRE_TEST discovery, compile-only boundary. Seven pinned source archive paths equal the verified snapshot.
- Snapshot run 47028123572, job 143986119960, artifact 15682181752; exact event/source c005ca862ac9fdd7fb01ae7f290b8f0f23009b0c; ZIP SHA-256 fbba312d130fcc1ccb9fe053cc57e081a246e3b43a5b2fd85b385d97f6bfc8d0; 6121 checksum entries verified. Initial mailbox stale; exact push-run lookup identified the correct snapshot.
- Frozen manifest, TSV, harness and deferred-ledger hashes match. Harness-only self-test 30/30 and self-check passed, not runtime evidence. Gate 1114, deferred 81, membership 1195. First 1111 rows exactly match TB213.
- TB213 comparator result 15653730204: 2230/2230 checksum entries, 1111 verdict/log/resource records verified. Historical 1110 PASS, one RED (row 1110). TB212 expected-PASS reference 15588641665: 2226/2226 checksum entries verified.
- Derived expected raw log SHA-256 (before allowed normalization): row 1110 from TB212 row 1108: 606af4b4bdeabd384fe8863b32a3a8231230c7c2fe1f45b2b70a77efc2da33d0; row 1112 from TB213 row 1097: cf38aff1744d1f4b324211a268a47354f23e57d157d125898487f606b0007cef; row 1113 from TB213 row 1046: 6a24404f52b4c0cf9317b2af51e1f01b6fbb66c0dacaa3d3f21d3c87c3481681; row 1114 from TB213 row 1078: 8f0405296f6132d89824012466fc886c004d8e9da7a9f5ece638096a12c1d21c.
- Cleanup run 47029207868, event 5d479980e0a8ce8df6d2c5ad70595e270da7e121, succeeded; mailbox source 8c21f82fac3fb1b80b3b31c0b82e2b9d41c4e652. Exact commit diff removes only the snapshot trigger and cleanup manifest. Configured PR-comment cleanup steps passed. No PR metadata change requested.
- No acceptance or promotion. OO4/RR3 remain open. Accepted scope, debt, deferred count and owner Certified-vs-D1 decision unchanged.
- Procedure deviations: initial direct document reads preceded exact snapshot verification. Full start checklist completion is not certified. Turn-based-coding-agent skill root SKILL.md lookup returned 404. An initial local metadata check used the wrong CMake cache key, corrected to DIRECTIONAL_ENABLE_GMP and reverified. Tool-call ledger incomplete after context compaction.

### Terminal evidence (2026-12-03 UTC)

- Result artifact `15686780617`; ZIP SHA-256 `3552dd2984ef8abfe66644a6d54876c6f6dd0b835801d08bc068f23dbb977acd`; root checksum manifest `9762c29fcf60c35104360183e890036149908669d1f4f4d0f01c2d2ef17a5880`. All 2236 checksum entries, exact inventory, and ZIP entry uniqueness verified. Harness log artifact 15685034608, ZIP SHA-256 `4dfd2655fbf28342c944ce5193279cc22b7d9537d51eeeeebde4122f311aeaae`; wrapper log artifact 15686505992, ZIP SHA-256 `0cbf50be45512fff7806baf7934fd29bd65081171bf98e4a0b641617188b77c9`. Both match the terminal mailbox. Wrapper exit 0, source/executor and harness hash match. Boundary: compile/relink/configure/benchmark false; postflight true; no abnormal/missing/skipped/duplicate/control-bad/unexpected-pass/later-positive-red/red-site-bad rows.
- Verified every row against the exact TSV, in order: kind, identity, selector, binary, PASS/exit 0, one RUN, one OK, one PASS, no skip, raw log hash, recorded command and exit. Exact membership sets: 1114 gated + 81 deferred = 1195 unique binary/test pairs. No timeout markers. All 1114 resource records read.
- Comparison: 1105 unchanged inherited rows (644 raw exact, 461 N1-only; no N2-only or unequal). The five named-field rows satisfy their frozen allowances and every other byte matches under N1. Four expected logs (1110, 1112–1114) match under N1. N1 removes only GoogleTest timing fields on status/summary lines; N2 permits CRLF→LF only. Row 1085 uses N1 only. No new normalization. 1051 PASS and equal log; 1103 PASS and equal log. 1042 PASS. No premise refusal.

| Row | Measured evidence |
|---|---|
| 1045 | All eight maps built; free counts 18/21/3/15/3/18/18/20 unchanged. Max denominator bits 75/46/11/67/10/71/73/45 → 761/413/136/636/49/790/747/391. Only minTwiceArea and maxDenominatorBits changed. |
| 1050 | All eight support receipts equal under N1; even the permitted coincidence counts are unchanged. |
| 1072 | pureQuads=1, nonManifold=0, chi=2; inverted/degenerate/tJunctions=0; selfIntersecting 3→0, opposing normal 1→0; doubleArithmeticDiffers 11575→11541. Edge length [0.0107282,0.520456], quad area [9.31839e-05,0.0184012]. |
| 1083 | No SphereQualityHit lines. faces=7270, pairsSharingVertex=29074, pairsPrunedDisjoint=26385787, pairsTested=7954; sum 26393741. quadSelfIntersecting=0, pairIntersecting=0, opposedSourceNormal=0, validatorSelfIntersecting=0, unprunableFaces=0. |
| 1085 | Uniform-map counterfactual PASS; all bytes equal under N1 only. All 11 implicated faces reproduced: 2337, 2338, 2367, 2397, 6154, 6264, 6266, 6269, 6270, 6271, 6338. |
| 1086 | Region 1 moved 21/21, region 7 moved 20/20; V7272/E14540/F7270 unchanged; pairsTested=7954, no quad/pair/opposed-normal hits. |
| 1110 | Previously RED on 2367, 6338, 2397 and flipped 6338; now PASS, equal to frozen expected PASS log under N1. |
| 1112–1114 | Positive-weight geometry, typed degenerate-neighbourhood refusal, source-face row permutation all PASS and expected logs match under N1. |

The two weight conditions (1085 uniform vs 1112 product) support attribution to the weight change on the pinned sphere and frozen downstream path. This is not a proof of general lifted-quad validity or independent production acceptance. The previous TB213 RED is preserved as historical evidence. OO4/RR3 remain open until review; the lifted-quad certificate, caller, owner Certified-vs-D1 decision and production admission remain future obligations.

**Cost:** 1111 common-row elapsed wall sum 1785.94→4214.66 s (+135.99%); all 1114 sum 4294.29 s. Slowest row 1111: 155.75 s (previous 96.98); 1061 117.28 s; 1048 and 1050 117.22 s; 1078 104.69 s; 1110 102.76 s. No row exceeded 600 s or exited 124; no missing verdict. Candidate cost increase is non-stable, not a causal performance conclusion: hosted runs uncontrolled, denominator sizes and changed workload are plausible contributors, not established exclusive causes. Independent review owns classification; a controlled paired comparison would require separate authority. No rerun in this turn.

**Accounting:** CP2 491/491; last independent acceptance TB-REV-212 1109/1109; stable 67/17/50, debt1/deferred81 unchanged. No new stable event or accepted-green loss observed; no CP3/497/D0/H4/V5, tier, or production promotion. No source/test/fixture/manifest/harness/workflow changes. Previous temporary trigger cleanup succeeded; retain durable request slot and mailbox.

## Recommendation

Next `M6-CP3-TB-REV-214`, independent review only. Reverify terminal archive provenance, all 1114 comparisons and cost criteria, witness discrimination and static authority; adjudicate pinned OO4/RR3 and the non-stable cost observation. Retain prior acceptance and stable totals until adjudicated. Proceed to region-lift-certificate definition only after the authorized review disposition. No rebuild, rerun, weakened tests, caller, tier or production decision.

Authority: [frozen manifest](gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md), [build record](Architecture_M6_CP3_CB255_P13_Positive_Weight_Square_Map_Code_Build_Record_20261203.md), Future_Chat_Session_Handoff.md.
