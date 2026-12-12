# M6-CP3-TB-EXEC-217 — sphere-chain quality attribution execution record

## Situation

The frozen 1123-case execution PASSes. All 1119 inherited raw logs match under N1/N2 only. All four new receipts are complete, and all 25 required derivations match. No STOP. This is execution evidence, not independent review acceptance or production acceptance.

## Background

Authority: [CB-258 build record](Architecture_M6_CP3_CB258_P13_Sphere_Chain_Quality_Attribution_Code_Build_Record_20261203.md), [exact manifest](gates/Architecture_M6_CP3_CB258_TB217_Sphere_Chain_Quality_Attribution_Exact_Manifest.md), [definition](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Quality_Attribution_20261203.md), [QR1–QR6](Architecture_M6_CP3_TB_REV_216_Adversarial_Review_20261203.md). PR #8 remains draft and open. Working branch: `agent/surface_cell_quad/p5-recover-bridge-healing`.

| Evidence | Exact authority |
|---|---|
| Entry | Repository STATUS previously recorded CB-258 COMPLETE with TB-EXEC-217 as successor. TB217 entry commit `184e32b6fb67a927fd55ae5cf8e06003268949cd`. |
| Snapshot | Run `47157387912`, job `144435222832`, artifact `15752216554`, source `79d8a40e72a0a8935971fa10f8bce79ea3162d93`. ZIP `261b79dae1013a38b04761367189dae5df60db8e1eb2989ffc3ceeb825a65bb6`. Source archive `f34ef572578357a52aa85e23b5e1904f00e7cf58c4a937341de8d17f8f808c4d`. 6142/6142 checks PASS. Snapshot mailbox record matches. |
| Candidate | Artifact `15749298811`, source and executor `08259ecbbf531cda087ef6d9827363d18ca7a6f1`. ZIP `52421c7f53577a92228dee7ad313f978eb4752d64d067f98e89fc392963a0df6`, root manifest `c1421c44e141d60c4852658371aa12c191e2a39687f6385cfd46763fecc77407`, source archive `41e15033e5e9c750d6c1fc748d1cd3f01849025ff949016a79fa7edba58af40a`. 28/28 checks PASS. Six executable modes, source SHA, zero build exit, GMP/GMPXX linkage and runtime-free compile metadata checked. |
| Frozen gate | Exact manifest `c0219281c6b6f051e3a2d322223331772f42ccd3d1c4519f8333d43889cbeb7d`; TSV `60504caa9e9e7f13ca0133f05db61cd2f6b1e81a8affa975d0e504ed34de32d4`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`. The packaged source contains the same TSV, harness and ledger. Test postimage SHA-256 `420feaefb6142cd55e508a82c8971e7ed1399e754a0ddbc42a53dcabbdab531d` matches. |
| Comparator | TB216 result `15724976759`; ZIP `615b706bf900b0d68e8a4301e18b740575cf95da8aaed758f86d100ff670a3be`; root manifest `0245613f913b3b04aa33d21d5b1cbe91daff92eaae9e8db4d29d860c3fe7795d`. 2246/2246 checks PASS. Terminal execution boundary reports 1119/1119 PASS, 1200 members, postflight true. |
| Execution | Request commit `5173637aac1b90a1c1e1eb777b0e3bc3a8ce071c`, request blob `f384f8aba7a30dd7422d915d4e0d39efb5d824b6`. Request and mailbox key `m6-cp3-tb217-sphere-chain-quality-attribution`. [Run 47158062839](https://github.com/akashskypatel/Directional/actions/runs/47158062839), runtime job `144437892340`. |
| Cleanup | Run `47158246485`, job `144438427603`, event `9bf6bf5ead0fb2b2a41e4b7a637eb41d5ad30869`, result `15751144291` ZIP `a0ef0a37ffdaf2a0da1faa1c9cbe910a5e280a2e9bc8efcff99ecfb35da1edee`; cleanup commit `c060c6c72f8600b8406833e1f321cdae2cf5e98f`. The result reports success and removal of the snapshot marker. |

## Assessment

The preceding session verified the immutable candidate (28/28 checks), packaged source, six executable modes, GMP/GMPXX linkage and compile-only metadata. The frozen case manifest, deferred ledger, exact manifest and harness hashes match. The first 1119 case rows and the header are byte-identical to TB216. No rebuild, configure, relink, fixture repair, test or product change. No optimizer execution. No duplicate dispatch.

### Terminal evidence

| Evidence | Exact authority |
|---|---|
| Runtime | Run `47158062839`, attempt 1, job `144437892340`, event `5173637aac1b90a1c1e1eb777b0e3bc3a8ce071c`. Runtime wrapper finished 2026-12-03T18:32:25Z with harness exit 0. Mailbox job `144498195366` succeeded. Published 18:33:04Z on `workflow-mailbox` with matching event and source. |
| Request | SHA-256 `201b53f68a28927ac4a3dd79e80ecc02e01621594b634285cd9c46e5d81cadf6`. Both schema validations, request parse, executor checkout and harness contract validation PASS. Compile, noop and drive-apply skipped. |
| Result | Artifact `15758614626`, ZIP SHA-256 `bf23bffb942c122b1a6c1583abbdf6d903ed37dedd8f4bdebdd5942f462385b0`, root manifest `7cf9152a62ee7c5e65263ca8d9b28ce4ffd8037c88a8c7d1e96bcfab9f126ce6`. Exact ZIP inventory, 2254/2254 checks PASS. |
| Harness log | Artifact `15760132210`, ZIP SHA-256 `4519419127e5e9bad8279c35ba6ecd128bdd69b3c4fec9de4caa054d1197363f`. |
| Wrapper log | Artifact `15760256866`, ZIP SHA-256 `044b65f4d604de52749a08b9257f15e965207ed22047a460e57020b2428f1ecc`. |

All three ZIP digests match the mailbox. The wrapper confirms executor, semantic source, event, turn, harness and exit 0. The execution boundary records compile, configure, relink and benchmark false, postflight true, 1123 planned/executed/passed, no RED, abnormal, missing, skipped, duplicate, bad control, unexpected pass, later positive RED or bad RED site. Exact membership is 1123 gated + 81 deferred = 1204 unique binary/test pairs. Each ledger entry matches the frozen case manifest, its raw log SHA-256, one RUN/OK/PASS, no skip, the resource command and exit 0. All 1123 ordered CASE receipts match the ledger. Comparator inventory is exact with 2246/2246 checks PASS.

### Inherited equality and derivations

All 1119 inherited non-log-hash ledger fields match TB216. All 1119 raw logs match: 797 exact, 322 after N1 (GoogleTest timing fields only) and N2 (CRLF to LF), zero unequal. Row 1119 matches under the same rule. No other normalization or tolerance is used.

| Row | Receipt lines | Wall s | Maximum RSS KiB |
|---|---:|---:|---:|
| 1119 | 64 | 327.05 | 59508 |
| 1120 | 64 | 54.71 | 57292 |
| 1121 | 406 | 99.13 | 51024 |
| 1122 | 73 | 143.85 | 53084 |
| 1123 | 23 | 143.21 | 51992 |

The four new tests PASS. The receipt counts, expected region/class sets, rank fields and worst-row ranks match the contract. All reported rank groups have `nan=0`. The 25 required derivations match as binary64 values (21 aggregate fields and 4 input fields). The four row-1120 input lines match row 1119 exactly. Both 64-line gate receipts are byte-identical, including all scalar values and `accepted=false`. Row 1122 records 7270/7270 chart-resolved quads and 65430 samples. Row 1123 records 0 scopeless quads, source and output scopes `0/0,` and 1344 samples. Raw per-region, per-place and worst-case values remain in result `15758614626`, raw/1121.log through raw/1123.log. No attribution or threshold judgment is made here.

There is no premise, inherited-equality, derivation or cost STOP. No row exceeds 450 s or 600 s. The longest row is 1119 at 327.05 s. Total case wall time is 5232.74 s. Inherited wall time is 4791.84 s versus 4806.74 s in TB216 (different, uncontrolled runners). New rows total 440.90 s. These are measurements, not a controlled performance comparison. Carry BG1 and prior census cost evidence to Review.

### Scope and continuity

No new stable regression classification. Independent acceptance remains TB-REV-216 (1119/1119, route B). CP2 491/491, stable 67/17/50, debt 1, deferred 81. The pinned quality failure, general validity, R5d, BG1, owner decision and 65D hold remain open. Historical TB213 RED, TB209 STOP and CE4 RED remain retained. No CP3/497/D0/H4/V5 or production promotion. No successor work.

Procedural limitations from prior attempts: entry reads preceded snapshot materialization and the cleanup marker ledger was created after the marker. Full start checklist read coverage and a complete multi-attempt tool ledger are not established. The prior snapshot cleanup succeeded. The continuation used the verified snapshot and the exact current report preimage. No new semantic files changed.

## Recommendation

`M6-CP3-TB-REV-217` is the sole authorized successor after formal TB-EXEC-217 closeout. Review must independently verify the immutable artifacts, all inherited logs and all four receipts and their derivations. Apply QR1–QR6 and the frozen attribution definition to distinguish H-map, H-auth and H-local. Prepare the route-B owner packet (QR5). Do not make the owner decision, change a tier, alter production or start the pair definition in this execution turn.
