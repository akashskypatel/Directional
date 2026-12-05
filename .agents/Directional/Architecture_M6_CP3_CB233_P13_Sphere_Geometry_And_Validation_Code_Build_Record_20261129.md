# CB-233 — Sphere geometry and validation (2026-11-29 UTC)

## Situation

`M6-CP3-CB-233-P13-SPHERE-GEOMETRY-AND-VALIDATION` passes the compile-only gate. Root STATUS governs formal closeout. Authorized successor `M6-CP3-TB-EXEC-202` did not start in this turn.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB232_CB233_TB202_Sphere_Assembly_Exact_Manifest.md), [frozen diff](Architecture_M6_CP3_CB233_P13_Sphere_Geometry_And_Validation_Exact.diff): SHA-256 `8c4555740a34dfde43beb7eb0152622319ffd7e3f67e47b7423a731d7cfe7df1`, 17,559 bytes, +339/−0. Four paths only. Exact preimages and postimages match. Forward and reverse application and whitespace checks passed. No adaptation. The A7 evaluator uses exact dyadic coordinates and rounds the sum once, ties to even. A8 checks the assembled pure-quad mesh, manifold topology and Euler characteristic. Inversion is a receipt, not a gate assertion. No production caller; witnesses compiled, not executed.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46286489191`, job `141420250727`, artifact `15319134990`, source `560fe05e9e42f75f5f5267061de0e053ccd3f271`, ZIP `203e4c6e700fd82c0c20663d186de20a01904fd463efab812d094e232d6807b2`, source archive `2a9b943329f9c418adefc283166194e9da18a8be9ccc29a71671022756928ceb`, 5992/5992 checks. |
| Application | Run `46286949676`, job `141421763949`, event `3f0d1d8101ae9633daafccf603f36d6c38d39383`, receipt `15319484789` ZIP `b625591f097daaf591fe05da9e9affe23086a2e7acb9eef5b67870f4ba05ed95`, log `15320810142` ZIP `1a6951936fa89688745c478d710b6ffd7f7bcbf543ce215fd8b13cbcd08982e6`. Transport `c9e9b7d775473102c42e8c85e384c7681267bb9cb3e7cfac4a76dd3b71212cde`, body `61f74ae7473927b1195ae10e021f79bb15c4a293d11740e497e4fdd5da0b6538`. Apply/push, four remote blob checks and owner-authorized Drive deletion passed. |
| Source | `a5f9312bd34449958a3bc7002683d94eca65e8bd`. Four paths +339/−0. |
| Compile request | Commit `75ee12407ba08f5ee8d119fd135d7c2dc9962ce1`, request/mailbox `m6-cp3-cb233-compile`. |
| Compile | Run `46287102525`, job `141422280007`, mailbox success; log `15321235003` ZIP `9ee43b2632c3ee3bf21380433da3098b31e9ce843b49550e5bc6e0ee51516e69`. |
| Candidate | Artifact `15320109925`, 47991484 bytes, expiry `2026-12-06T17:02:06Z`; ZIP `e7e8701cba8416387567437a182c6cedde6c05922aebd549c0ebd8d143a21d8a`; SHA256SUMS 28/28, manifest `4ef39b742c53f1fd90540fe8bd20c4e18117e8201a1a06b436ea493aec46c706`, source archive `54ca51cb218d0d74171ea3748e4a50f74d4a86c0d08ce01fe8cebd93a4627f97`. Four postimages, unchanged harness, gate and deferred ledger verified. |
| Cleanup | Run `46287133911`, receipt `15320461923`, ZIP `985e22987cadf726e1fe01954f51d70cb8af2fe27efff777737ae2ca30294ca2`, commit `add4b8334e28ed1c67d5fb0210b21add460c9ac0`. Snapshot trigger and cleanup manifest removed; runtimeExecution=false. |

Eight targets; preflight and build exit 0; five empty source-status files; GMP/GMPXX link evidence, GMP ON. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-201 1061/1061 (membership 1142); CP2 491/491; stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. OO3 remains a prediction; PP1, HH2, OO4, O53/HH1, GG3 and other carried obligations remain.

Documentation audit: baseline zero errors and one pre-existing orientation-size warning. No policy, design, fixture, selector, harness or workflow change. Initial direct authority reads preceded the verified snapshot. External turn-based skill read returned 404. Complete start checklist and cumulative tool-call count are not independently attested. Local Git ownership refusal was corrected without source change. No runtime or successor work.

## Recommendation

Next `M6-CP3-TB-EXEC-202` only, artifact-only Test + Benchmark. Verify the immutable candidate; do not rebuild or repair. Frozen gate `22e4078aa5f2b11007c5daaa982ca556493c53270201a639f79af869e3d785c4`, 1072 rows; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81; membership 1153). Rows 1–1061 N1–N3 equal TB201 `15309579314`; rows 1062–1072 PASS; row 1063 OO3 hard falsifier; receipts 1067 and 1072 verbatim. Inversion count is a receipt only. Record each row wall time. STOP on mismatch; no adaptation. Independent review follows. Do not start successor in this turn.
