# M6-CP3-TB-EXEC-215 — region lift certificate

## Situation

Terminal runtime evidence satisfies the frozen TB215 execution criteria. All 1118 tests PASS. The mailbox published success at 08:56:43 UTC on 2026-12-03. Independent review remains pending; do not rerun.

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
| Dispatch | Event `4fba757f62ef816ff9efbae517432e22b0eba3c2`; request SHA-256 `55499f87da0d784dfed7d2bc4e05cc708d0aca3b80e6dc46dd9522c896e5aefb`; request/mailbox key `m6-cp3-tb215-region-lift-certificate`; run [47059889907](https://github.com/akashskypatel/Directional/actions/runs/47059889907); runtime job `144092705189`. Both workflow schema validations and request parse PASS. Executor checkout and artifact-only harness contract PASS. Immutable gate completed with exit 0 at 08:56:10 UTC. |

No local product execution, compilation, rebuild, relink, source, test, fixture, harness, gate or workflow change. No accepted-green loss or new stable event observed. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. No production or CP3/497/D0/H4/V5 promotion.

### Terminal evidence

- Result artifact 15700898951; ZIP SHA-256 65f5a9508a6498b64da893db67b087ad1948f23a9f8355380ff01bf88f52a295; root manifest 67ed2f1583330006bc4299a1587b97d2ca7ef8067a9957127098ddd985efefab. Verified 2244/2244 entries, exact inventory and ZIP entry uniqueness. Harness log 15700764065, ZIP 1eeb92b8a7dbd3a3e9e47db30c1456ad5fbca80f3939a02aebcd5fa4c90d989d; wrapper 15700844023, ZIP 3e82aee987d3f2a81ba9c6bb1888b152fa7df008140798310819a3e6a3b6299a. All match the mailbox. Wrapper matches executor/source, event and harness; exit 0. Boundary: compile/relink/configure/benchmark false, postflight true. No abnormal, missing, skipped, duplicate, control-bad, unexpected-pass, later-positive-red or red-site-bad records.
- All 1118 ledger rows match frozen identities, selectors, binaries, verdict PASS, exit 0, one RUN, one OK, one PASS, no skip, raw log hash and resource command/exit. Exact membership 1118 gated + 81 deferred = 1199. All 1114 inherited logs match: 783 raw-exact, 331 after permitted N1/N2 normalization; zero unequal. All four new logs match their frozen templates under N1/N2. N1 removes only GoogleTest millisecond fields on status/summary lines; N2 CRLF to LF. No additional normalization.
- Row 1115: all sphere supports pass. Rows 1117 and 1118: reversed and self-intersecting quads refused as specified. Row 1116: both isolated census quads refused at local quad 0; region-ordered run refused first in region 0. Exact receipts:

```text
UniformLiftFirstRefusal region=0 lifted-quad-not-positive quad=931
UniformLiftCensusQuad region=1 localQuad=1166 lifted-quad-self-intersecting quad=0
UniformLiftCensusQuad region=7 localQuad=269 lifted-quad-self-intersecting quad=0
```

- Cost: inherited elapsed sum TB214 4294.29 s -> TB215 4302.38 s (+0.19%); all TB215 rows 4476.00 s. New rows 1115/1116/1117/1118: 53.35/15.66/52.22/52.39 s. Maximum 156.25 s (1111); no row >600 s, timeout marker, exit 124 or absent verdict. Largest individual increase 1052: 52.23 -> 56.15 s. Hosted runners uncontrolled; no demonstrated new cost regression; carry timing observation to independent review, not a new stable event. Existing TB214-COST/BG1 scaling obligation remains open.
- No premise failure, certificate hypothesis falsification or derivation error observed. This supports only the pinned per-quad controls, not general validity, intra-region non-adjacent pairs, A8-owned cross-region pairs, production quality or owner tier decisions. Last independent accepted gate TB-REV-214 1114/1114. CP2 491/491, stable 67/17/50, debt1/deferred81. No promotion.
- Snapshot trigger cleanup from the first attempt: run 47060282811, commit 0fa465e9fdc53fc01854ef7717d50f8524751d17 removed only temporary source-snapshot trigger and cleanup manifest. Durable dispatcher preserved. Prior attempts had incomplete start-checklist/ledger verification; initial direct document reads preceded snapshot verification. No local build or product test execution.

### Closeout evidence

- Documentation patch SHA-256 `199365b7fafa49477372526d316243ebd79195731eb8fe6d4750781b3572999a`, diff body `c6fca69fa406737e1dd28e1d5b768b423c794fda3fe5ba807b0a21fef5a4bfa0`, base `b7f4164c0b6da29562c199e4efa54756817e8f4d`. The verified snapshot-to-current comparison showed no changes to the four intended paths before application. Local applicability and whitespace checks passed. Drive bytes matched the patch digest.
- [Closeout run](https://github.com/akashskypatel/Directional/actions/runs/47074702975), event `f7874cb93b2ed4a99e08f268dd42c308fb5e93a9`, request SHA-256 `085a354be87bc3a615a8452c0d937d49ee584451cc9024e943351188c99ae1ab`. Result artifact 15704310587 and log 15702338745 match mailbox ZIP digests. Remote hash checks, applicability, exact path-set check, commit and push succeeded; commit `fcf5f9eee85b96a60a7b96bc53b98abab13e0ca1` changes only handoff, tracker, TODO and changelog. Workflow identity could not trash the staged Drive patch; owner-authorized Drive connector trash returned success. No new temporary repository trigger or workflow file.
- Document drift audit on the verified snapshot plus exact applied documents and committed report: zero errors, one advisory handoff size warning (16010 bytes, budget 16000). No durable heading removed. The first audit omitted the already-committed report; its three link errors cleared when the report blob matched Git authority. No new source or test changes. The current attempt reused the earlier verified snapshot with an exact changed-path comparison rather than taking another full snapshot; full mandatory start-checklist completion is not certified.

## Recommendation

Next M6-CP3-TB-REV-215, independent review only. Reverify archive provenance, frozen comparisons, all four discriminating witnesses, exact arithmetic and emitted-position authority, stage/reason mapping and cost limits. Adjudicate scope and carry OO4/RR3, production threshold census, pair slices, scaling and owner decision; do not rerun, rebuild, weaken tests or promote. The task index and handoff identify TB-REV-215 as the next turn. No review started.
