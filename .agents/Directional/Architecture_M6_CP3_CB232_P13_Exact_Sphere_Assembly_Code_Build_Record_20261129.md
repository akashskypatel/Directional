# CB-232 — Exact sphere assembly (2026-11-29 UTC)

## Situation

`M6-CP3-CB-232-P13-EXACT-SPHERE-ASSEMBLY` passes the compile-only gate. Root STATUS governs formal closeout. Authorized successor `M6-CP3-CB-233-P13-SPHERE-GEOMETRY-AND-VALIDATION` did not start in this turn.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB232_CB233_TB202_Sphere_Assembly_Exact_Manifest.md), [frozen diff](Architecture_M6_CP3_CB232_P13_Exact_Sphere_Assembly_Exact.diff): SHA-256 `84f84819c806ad466a8f009d451d7bb5f7aeba72b51328d6b56d94b4dfac606d`, 32,556 bytes, +719/−0. Four expected paths only; exact preimages and postimages, forward and reverse application and whitespace checks passed. No adaptation. Assembly merges only by certified seam pairs and schedule-side span-end walk nodes; point equality alone cannot merge vertices. Typed refusals and the independent OO3 topology counters compiled, not executed. No production caller.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46284310465`, job `141413400417`, artifact `15319173173`, source `a4f5e03d6b62bea5f52019aa8701e5cbd22c54b8`, ZIP `3eed5cddfe1e525c95978dc772bfbae9bad162baab81e88264c058f3a8b7871f`, source archive `9eb89671236296cbe02a411045add55d30f5a173a9356998cf934996e5c51688`, 5989/5989 checks. |
| Application | Run `46284632438`, job `141414533039`, event `80baea5e6cbc41d13f09ed57c9010cceffe20a03`, receipt `15319656308` ZIP `014d484f2bfc5b809d385592ab9aa67ca7be0e468ef022c20722d7f95c15bb4b`, log `15319501696` ZIP `910d1e512afd2377a1b1e3c454c16e2e3b7d4ab68d4443dd3a6ba8aca6133537`. Transport `d39b39261fbce397bf46abaddc3ab13858dcf0ced99d724aa5f523127d076b29`, body `d8e77290ee2788ff5512eb67b1b33a3044d59dd162eede09dc0975fa42047827`; apply/push and owner-authorized Drive deletion passed. |
| Source | `4a6f582ff0834062b666bdd25330be7b153740fa`. Four paths +719/−0. |
| Compile request | Commit `86e4424497a6508af916fd4685f0ff1d6c0d7403`, request/mailbox `m6-cp3-cb232-compile`. |
| Compile | Run `46284891542`, job `141415297542`, mailbox success; log `15320076241` ZIP `c5260f140b7161c5c6b588136389e6fd6c00d03cacee057a613ac115da6763e9`. |
| Candidate | Artifact `15319727518`, 47962764 bytes, expiry `2026-12-06T16:37:19Z`; ZIP `67e8eccee4ab535c6b8777979e1323383a3b327abdd9fa47ade0cc03bc290590`; SHA256SUMS 28/28, manifest `6e305be2d002a45d82bd0741ffa49eab2755ace4532091da75113d008ade1268`, source archive `b79c12032c36c92fd09c41374977680df9e88e9f0563e36e1566ea0d38f8b037`. Four postimages, unchanged harness, gate and deferred ledger verified. |
| Cleanup | Run `46284934903`, receipt `15320071014`, ZIP `90a3830a997f4f4d9458f7732b815760965a54bea658b11068db99b68854725d`, commit `e6e3b956c0368c3c264d315dc0bdf7e6e9a564e6`. Snapshot trigger and cleanup manifest removed; runtimeExecution=false. |

Eight targets; preflight and build exit 0; five empty source-status files; GMP/GMPXX link evidence, GMP ON. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-201 1061/1061 (membership 1142); CP2 491/491; stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. OO3 remains a prediction; PP1, HH2, OO4, O53/HH1, GG3 and other carried obligations remain.

Documentation audit: zero errors, one pre-existing orientation-size warning. No policy, design, fixture, selector, harness or workflow change. Initial direct authority reads preceded the verified snapshot. Complete start checklist and cumulative tool-call count are not independently attested. Local Git ownership refusal was corrected without source change. The first package verifier selected the wrong harness path; the snapshot manifest identified the correct shell harness, and its exact hash passed. No runtime or successor work.

## Recommendation

Next `M6-CP3-CB-233-P13-SPHERE-GEOMETRY-AND-VALIDATION` only, Code + Build. Apply exact frozen diff `8c4555740a34dfde43beb7eb0152622319ffd7e3f67e47b7423a731d7cfe7df1` (17,559 B, +339/−0; four paths) on the CB-232 postimages. Compile the eight GMP/GMPXX targets, no runtime. STOP on mismatch; no adaptation. TB-EXEC-202 then uses CB-233's candidate, frozen 1072-row manifest `22e4078aa5f2b11007c5daaa982ca556493c53270201a639f79af869e3d785c4`, unchanged harness and deferred ledger; no acceptance before TB-REV-202. Row 1063 is the OO3 hard falsifier; record receipts 1067/1072 verbatim. No production wiring. Do not start the successor in this turn.
