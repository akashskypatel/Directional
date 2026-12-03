# M6-CP3-TB-EXEC-217 — sphere-chain quality attribution execution record

## Situation

Execution is active. This record is a continuation checkpoint, not a terminal test result. Resume this same execution. Do not dispatch again or start TB-REV-217.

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

The first 1119 selector rows and header are byte-identical to TB216. Static selector and ledger checks PASS: 1123 gate cases, 81 deferred, no duplicate identities or tests and no overlap. The harness self-check and 30-case self-test PASS. No project binary ran locally. The dispatcher and reusable schema checks, request parse, executor checkout and harness contract validation PASS. The immutable runtime gate is active. Compile, noop and drive-apply jobs were skipped. The remote runtime verdict and actual membership are not yet established.

The TB216 execution record measures 4806.74 seconds for its 1119 rows. TB217 adds four costly receipt rows. The current response must not impose a time cutoff on the full gate. Do not cancel, partition, rerun or launch a duplicate gate to satisfy the chat timer.

No source, tests, fixtures, thresholds, harness, workflow or frozen manifest changed. No rebuild, configure, relink, optimizer execution or successor work. No new semantic evidence or regression classification. The last accepted runtime remains TB-REV-216. CP2 491/491, stable 67/17/50, debt 1, deferred 81. No promotion.

The documentation audit on the verified snapshot reports zero errors and one existing ROADMAP size warning. Entry reads preceded snapshot materialization, and the cleanup marker ledger was created after the marker. Full mandatory read coverage and an exact tool-call ledger are not established. The handoff and TODO still authorize TB217; do not replace the live dispatcher request with a documentation patch while this execution owns its concurrency slot.

## Recommendation

Continue TB-EXEC-217 from the existing run. Read this record and the frozen handoff. Check the mailbox on ref `workflow-mailbox` at `.workflow-mailbox/m6-cp3-tb217-sphere-chain-quality-attribution/latest.json`. Verify event and source against the request above. If the workload is active, preserve it and yield without duplicate dispatch. When terminal, retrieve its exact result and diagnostic artifacts once. Verify outer and internal checksums, source, execution boundary, actual membership and ledger against the frozen gate. Compare all 1119 inherited raw logs to TB216 under N1/N2 only. Verify the complete four receipts, all manifest derivation identities, and row resource/exit records. Record all estimate misses above 450 seconds and STOP conditions above 600 seconds, exit 124, missing verdict, premise or derivation failure. Do not judge attribution. Retain the previous evidence and update the regression tracker, this record, changelog, TODO and handoff after terminal verification. Only then close this turn. TB-REV-217 is the authorized successor, not current work.
