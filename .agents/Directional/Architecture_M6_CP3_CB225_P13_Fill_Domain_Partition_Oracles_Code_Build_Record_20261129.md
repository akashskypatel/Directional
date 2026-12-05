# CB-225 — Fill-domain partition oracles (2026-11-29 UTC)

## Situation

`M6-CP3-CB-225-P13-FILL-DOMAIN-PARTITION-ORACLES` passes the compile-only gate. Root `STATUS` governs formal closeout. Next: `M6-CP3-CB-226-P13-REGION-FILL-TRIANGULATION`. No runtime, production caller or successor implementation.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Exact_Manifest.md), [fill-triangulation DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Fill_Triangulation_20261128.md), TR1–TR3. [Frozen diff](Architecture_M6_CP3_CB225_P13_Fill_Domain_Partition_Oracles_Exact.diff), SHA-256 `27f6f04c8fa2a84b8b06447d8067b4d7068d547bf1f7a0ade36c7f8582dc4d02`, 32,883 bytes, +669/−0. Sole path `tests/SurfaceCellTracingDisplayTests.cpp`; preimage `82708ddacd6be37903343eb09711a6580111ba2d95d4a83233dad2ad4b87dd85`, postimage `e9fa063d1b1b11d09a18e6c51906835fb99abcffa633d9df821024aaed2b6409`. Both match. Apply, reverse-apply and whitespace checks pass. Six new test-only guards, rows 1031–1036, cover exact segment incidence partition, scheduled fractions and directed occurrence multiplicity, each with a negative witness. No existing tests changed.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46206142254`, job `141169212915`, artifact `15288015446`, source `a06665bee65b77118c31b182f5edd9e26236513b`, ZIP `66c8d85e00faae6218ab35f6a6fb8e23dd9bec1b4066adef116e1e257ccc370c`, 5947/5947 checks. |
| Application | [Run 46206401433](https://github.com/akashskypatel/Directional/actions/runs/46206401433), job `141170070261`, event `85101c4da0958a53a1dca32c0328c8fe91de66be`, result `15288075709` ZIP `7ba15521dcd38340bb2f1f52ae18bad3534a2b9ee948505547be4de19a2843ee`, log `15288160454` ZIP `1cadfbb48b196db5a4e9e81394dd96c07f1df8aa7a168a33f1379e855afc6a20`. Transport `abdd943d55bd2c31e924fce4fe1b278216b533ceadc76e6946427b41a26a9f85`, body `19dcad9f29985709ee31d74b55b1d9f563990d50b045b6c143fae90f9deb71d6`. Apply/push exit 0; owner-authorized Drive deletion succeeded. |
| Source | `f2cc7b790a2a756a98e5d96161c9d92be5ea47c3`. Exactly one path; +669/−0. |
| Compile request | Commit `b1f509173279285ec186d236c7c45f1de8398da0`; request/mailbox `m6-cp3-cb225-compile`. |
| Compile | [Run 46206645434](https://github.com/akashskypatel/Directional/actions/runs/46206645434), job `141170885148`, mailbox success; log `15288530299` ZIP `3961284d0ccd8d5effdbc3c313260edba600fbe13febc4749aa365ba127f1107`. |
| Candidate | Artifact `15287808054`, 47346313 bytes, expiry `2026-12-06T00:31:28Z`; ZIP SHA-256 `6bdab31e5a66128807229de3dfde946099f0db719b6cd9a12f8a33cc9f05c48d`; SHA256SUMS 28/28, manifest `9e18c92c3b5d62d72740a35b4ddb6ae65c77aba8304e2f5faa83667bb867c558`, source archive `87137c0746ea7fe660e7c384c649c79228cfc4cbcce3e632a36168f0a828334f`; exact test postimage match. |
| Cleanup | Run `46206672878`, receipt `15287588528`, ZIP `6288104bdd89da9f06a4fcfb4b8de56dfe48016dbce6a9987f4fe6100b3ef101`, commit `80440ecd36c70064d8a552349b5014dfbef6c0bb`; snapshot marker removed, zero remaining PR conversation/inline review comments, runtimeExecution=false. |

Eight targets; build and preflight exit 0; empty source-status files; GMP/GMPXX linkage verified. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No test ran. TB-REV-198 stays accepted for the pinned 1030/1030 gate (membership 1111). CP2 491/491; stable 67/17/50, debt1/deferred81. KK1–KK3 await TB-EXEC-199; LL3/LL4, JJ4, O53/HH1/HH2, II5, GG3 and other carried obligations remain. No V5 or CP3/497/D0/H4 promotion.

Documentation audit: pre-existing orientation size warning. Narrow navigation changes preserve durable sections. No policy, design, fixture, selector, harness or workflow changed. Initial policy/navigation reads preceded the snapshot; this did not meet the snapshot-first procedure. Full start-checklist execution and exact cumulative tool-call count are not independently attested. The turn-based skill retrieval did not succeed. The timer was started after initial retrieval. No runtime or successor work.

## Recommendation

Next `M6-CP3-CB-226-P13-REGION-FILL-TRIANGULATION`: apply only frozen diff `bf1647c2682e1cc7cb0c1a62828b8b0614ab56bdf97cd493ddae08ca29bc01d2`, verify all four paths and compile only. Then TB-EXEC-199 on the CB-226 package, 1041 rows, manifest `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`, comparator TB198 `15281799637`; 1030 inherited N1–N3-equal, 11 new PASS, row 1040 verbatim. No claim of runtime acceptance before TB and independent review.
