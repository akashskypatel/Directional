# M6-CP3-TB-EXEC-215 — region lift certificate

## Situation

The exact immutable gate is running. No terminal verdict is available. Continue this same canonical turn. Do not dispatch a second execution, rebuild, relink, change the gate or start TB-REV-215.

## Background

Authority: [CB-256 build](Architecture_M6_CP3_CB256_P13_Region_Lift_Certificate_Code_Build_Record_20261203.md), [definition](Architecture_M6_CP3_DEFN_P13_Region_Lift_Certificate_20261203.md), [frozen manifest](gates/Architecture_M6_CP3_CB256_TB215_Region_Lift_Certificate_Exact_Manifest.md), [TB214 review](Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md).

The entry beacon commit is `7bdf484e88826290bd9cfe78e9f51fa6764b3b92`. The initial repository beacon recorded CB-256 COMPLETE with TB-EXEC-215 as its successor. First recorded TB215 entry: 2026-12-03T07:35:52Z.

## Assessment

| Item | Exact authority / check |
|---|---|
| Snapshot | Source/event `b7f4164c0b6da29562c199e4efa54756817e8f4d`; run `47059446935`, job `144091051591`, artifact `15697085916`; ZIP `3ae44c9abbadd6dba9ea9fec9fafa712213ae059820344626f215f4dbb2cf934`; archive `3ae5764b895bc6e1c88d5a57ca97452225c40189fb71844a48163e6f3a9b6cbb`; 6128/6128 checks pass. |
| Candidate | `15695477419`, ZIP `460d9fc84b9fb46cee6983b1180ceb90cbd3ad60d5ddb4ea98eef654ddfaec8b`; root manifest `1c38a21808ccf013b501511351963a3011e97c1e9192d06ae265da0fc4752155`; source archive `5110c98ece80589bcc7e152380188c0ae9ed57360453a900268b74f0615f3e85`. 28/28 checks, exact ZIP inventory, six executable modes, archive PAX commit, five empty source-status records, preflight/build exit 0, GMP/GMPXX, PRE_TEST and compile-only boundary verified. |
| Source / executor | `4992a71ecd33fef9366286c4b4f8c35d55cd8fec`; candidate source and current snapshot match for five CB-256 files, gate manifest, case manifest, deferred ledger, harness and both dispatcher/runtime workflows. |
| Gate | 1118 cases; 81 deferred; membership 1199. TSV `af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6`; exact manifest `811587c137f2e71cbcfc4eb02718db32df3b6012bbaf89e5121cdb29844c0c7e`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`. Harness self-test 30/30 and self-check pass. First 1115 TSV lines match TB214 SHA `606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22`. |
| Comparator | TB214 `15686780617`, ZIP `3552dd2984ef8abfe66644a6d54876c6f6dd0b835801d08bc068f23dbb977acd`, manifest `9762c29fcf60c35104360183e890036149908669d1f4f4d0f01c2d2ef17a5880`, 2236/2236 checks. All 1114 ledger identities align with TB215; PASS/exit0/one RUN/one PASS/no skip and raw-log hashes match the comparator records. |
| Dispatch | Event `4fba757f62ef816ff9efbae517432e22b0eba3c2`; request SHA-256 `55499f87da0d784dfed7d2bc4e05cc708d0aca3b80e6dc46dd9522c896e5aefb`; request/mailbox key `m6-cp3-tb215-region-lift-certificate`; run [47059889907](https://github.com/akashskypatel/Directional/actions/runs/47059889907); runtime job `144092705189`. Both workflow schema validations and request parse PASS. Executor checkout and artifact-only harness contract PASS. Execute immutable artifact-only gate in progress; final evidence pending. |

No local product execution, compilation, rebuild, relink, source, test, fixture, harness, gate or workflow change. No observed runtime regression or new stable event at this point. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. No production or CP3/497/D0/H4/V5 promotion.

### Resume checks

- Read `.workflow-mailbox/m6-cp3-tb215-region-lift-certificate/latest.json` on `workflow-mailbox` when terminal; use the exact run/job above if the mailbox is not yet published. Do not overwrite the durable dispatcher request while this execution is active. Do not rerun on a cost STOP.
- Verify the result archive and every verdict, membership entry and raw/resource record against frozen authority. All 1114 inherited logs must match under N1 (GoogleTest timing fields) and N2 (CRLF) only. New rows 1115/1117/1118 compare against TB214 row 1051 with the test name replaced. Its raw SHA-256 is `ee5323c7a6be7c4c592847d7d75f81b99a32e65de62fc0bbce7c28d92e948345`. The expected pre-normalization replacement hashes are 1115 `2a16d77903e5a0e832312325ce9286c8c3d1a7a64bc1e5f81b6c5e9d3d3b063d`, 1117 `fc33535516f737877d12308cc84eef495b7f966793e694c229555d744e5bfd97`, 1118 `55bf66e85aa53f346db17d81538b9a2d3796461e318fb0620dba181e740eb3ee`. For 1116 use the same template with the frozen receipt lines, region and quad checks. Template before those receipt insertions: `4738f38f15b35fbc5c34346a42ffb5a34fa34de6c1158d8fb7ca41b2ec0cf67c`.
- Apply the exact premise, hypothesis-falsification, derivation-error and cost STOP criteria from the manifest. Do not weaken the certificate or the tests. Record every regression candidate in the tracker before advancing the handoff. The independent review remains the successor, not part of this turn.

## Recommendation

Resume only TB-EXEC-215 with the existing dispatcher run. Replace this partial report with terminal evidence after the run concludes. Update the handoff, TODO and tracker as applicable, clean temporary state, and publish the final beacon. No new execution request is necessary. The current handoff retains the correct canonical turn and frozen authority until formal closeout; this partial report and the retained dispatcher request provide the exact resume identity.
