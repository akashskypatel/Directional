# CB-241 — Positive-weight counterfactual (2026-11-30 UTC)

## Situation

`M6-CP3-CB-241-P13-POSITIVE-WEIGHT-COUNTERFACTUAL` passes the compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB240_CB241_TB205_Sphere_Quality_Diagnosis_Exact_Manifest.md); [frozen diff](Architecture_M6_CP3_CB241_P13_Positive_Weight_Counterfactual_Exact.diff), SHA-256 `3cf879a24a11c31c5b62205cbab3d0d9fcca89d21dcde68bddbf3221c5373788`, 8421 bytes, +162/−0, one path `tests/SurfaceCellTracingDisplayTests.cpp`. Preimage `b9f6984aa7280f722c9e8e1f4da97615fba13255492941fefffc3079ca593598`, postimage `4e4d06d2bc9cdec8b9c35b9166a614cbf18f433cfb0ea16c42fa697916fc9cfd`. Forward/reverse application and whitespace checks passed. No adaptation. `AssembledQuadMeshGeometry.PositiveWeightPhiCounterfactualCensusIsPublished` constructs positive mean-value weights for regions 1 and 7, holds the boundary fixed, solves in exact arithmetic, and uses public support, seam, assembly and census interfaces. Row 1086 asserts structural success; it prints the census without a tier assertion.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46423026667`, job `141862895919`, artifact `15378978995`, source `d51ec5ffe2741cba8e6174677ae1991b672505bb`, ZIP `976acde46325b82d882babe34ffe792fcb84114cbb3f701bd525f15425c8534f`, 6034/6034 checks. |
| Apply | Run `46423591678`, job `141864972280`, event `65d0df6f4c7de74ec5acfe1126984f111cd10091`, receipt `15380535126` ZIP `c6b572996ae52042e84719410ab1f47bd7e6a62a0f3a9225a0b09c48410f3c25`, log `15379059112` ZIP `0722df0294e8e735f488c565b21e682f1929afe285f56db652fd71897ccc9a44`. Transport `063f26424ba0f9802722c59b40b91f4eb17e9a6873c0539bf729bb0a02d79832`, body `093bf8fc30c9b2b5d6a3e7cbeb6bb524428c6d31349718747ffc88bec9881644`. Apply/push and remote blob `4bb68ed7a3268d9f81d901e3820037ab5a33e0e6` verified; owner-authorized Drive deletion succeeded. |
| Source | `420cb6ce3fdf437eb283d64fbf6b84c4fb4f074e`, exactly one test file, +162/−0. |
| Compile request | Commit `b80db58196736e7be41b1f297ca0f14386abd0b6`, request/mailbox `m6-cp3-cb241-compile`. |
| Compile | Run `46424132401`, job `141866842401`, mailbox success. Log `15380416274`, ZIP `f2b509fcb7e054b7a5c78255b40a5732d8c9daa3e5dc36dc0c68c3421ef3834f`. |
| Candidate | Artifact `15379154439`, ZIP `2e93eff366036f14d949ede803782ecd82f317ec7eb5b54cf2d66e417ef1098f`, 48439504 bytes; 28/28 checks; manifest `561be17560e9f81c213ed820c6d1310a17394aabfda482b42e8e34085dece02f`; source archive `c21d5c6a51560c80168ddb4262c4b9cadd6d8afeb868d2d0cfbbdcace816f3f6`. 1351/1352 archived regular files match the locally patched snapshot; only the dispatcher request differs (expected apply request hash). Exact test postimage verified; archived frozen manifest and harness unchanged. |
| Cleanup | Run `46424257793`, receipt `15380391281`, ZIP `2d1de914da0e3dd0bc4e26dad3c559e610fdd92902ef10b0dd71a1e77410240f`, commit `6740646daae12a5857751730dcf48de43543d079`. Snapshot trigger and cleanup manifest removed; runtimeExecution=false. |

Eight targets compiled. Preflight and build exit 0. Clean source status and GMP/GMPXX linkage verified with GMP ON. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-204 1084/1084 (membership 1165); CP2 491/491; stable 67/17/50, debt1/deferred81. QD1/QD2 runtime and review pending. HH2 remains open; no tier decision, production or V5/CP3/497/D0/H4 promotion.

The initial policy and document reads preceded the verified snapshot/read-mode decision. Corrected to snapshot mode. Premature mailbox reads did not change source or run authority. Local Git initially rejected snapshot ownership; verified the exact patch in a separate owned work directory. Full start-checklist compliance and cumulative tool-call ledger are not independently attested. No policy, design, product, fixture, selector, harness or workflow change. The document audit has zero errors and the existing ORIENTATION size warning; no unrelated edits are authorized.

## Recommendation

Next `M6-CP3-TB-EXEC-205` only after formal closeout. Execute the frozen 1086-row gate on this candidate without rebuild or adaptation. Independent TB-REV-205 owns acceptance. Owner Certified-vs-D1 decision remains pending.
