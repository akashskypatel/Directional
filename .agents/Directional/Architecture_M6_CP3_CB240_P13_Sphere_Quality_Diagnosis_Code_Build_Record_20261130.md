# CB-240 — Sphere quality diagnosis (2026-11-30 UTC)

## Situation

`M6-CP3-CB-240-P13-SPHERE-QUALITY-DIAGNOSIS` passes the compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB240_CB241_TB205_Sphere_Quality_Diagnosis_Exact_Manifest.md); [frozen diff](Architecture_M6_CP3_CB240_P13_Sphere_Quality_Diagnosis_Exact.diff), SHA-256 `f4dbd2e6bf0d9b4b4425d011272599907b998311d0bc8a64b2c3434f01436431`, 13,473 bytes, +267/−0, one path `tests/SurfaceCellTracingDisplayTests.cpp`. Preimage `da6d2e62b9a3c8b6098e381e45b2f8290549228b9b6d1fd50f0f5e6fa98348ca`, postimage `b9f6984aa7280f722c9e8e1f4da97615fba13255492941fefffc3079ca593598`. Forward/reverse application and whitespace checks passed. No adaptation. `AssembledQuadMeshGeometry.SphereQualityDiagnosisBindsImplicatedFacesToPhi` recomputes the implicated faces, binds them to the region-local square map and prints compression and geometry measurements. Row 1085 checks non-vacuity, not the compression hypothesis or a quality tier.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46418769041`, job `141848321629`, artifact `15377054126`, source `3bd301f86bbc2a1c6738873bc5eab4b733f2092e`, ZIP `9b15ec19dd92490ab7eeddec8957109f9df3cc2594928ec3ccf129d34a4c222e`, 6033/6033 checks. |
| Apply | Run `46419381999`, job `141850539290`, event `a3881d49152fbf21ae026678ce7b1839fa3a70e0`, receipt `15378575357` ZIP `dc1b1d4cfe77159fe1aad19474b8e88ba69c236f74aa24151a4526845b2ce058`, log `15378485517` ZIP `bf3481c166caf9fc1561dd25d1cd2003624463e28d71a1f2c2b7b1bdb55b7cc8`. Transport `50a1d06c81a3930767bc9c481fe49c38ce589554729e4d76ab02b38c68c124af`, body `4720e3a6ced8b0b3df36e5cfdb14b6ffd6cdb505928582e4f9112b529e259b51`. Apply/push and remote blob `76bc0e44a14286869ada68c673d7276cf5453939` verified. One changed path. Owner-authorized Drive deletion succeeded. |
| Source | `f55f713c8e1ecc00ecc3df5116efe62e13f96b2e`, exactly one test file, +267/−0. |
| Compile request | Commit `3236ded4c4e14420c814d5a048b382fe50ef80a1`, request/mailbox `m6-cp3-cb240-compile`. |
| Compile | Run `46419734086`, job `141851717544`, mailbox success. Log `15377394401`, ZIP `f3b6c7f8eef53e0be32b2a457c1b16bc70b31be763d019dc6200cc8d94d1e6dd`. |
| Candidate | Artifact `15377044945`, ZIP `f0b210637c451236ce49fa35206793d6e5566afca97496c441e2ee0b21d7b3c6`, 48425743 bytes; 28/28 checks; manifest `aad0af8defab17b904b5baff204fa855cca923a9d1a2183fa5c7fff2d85dc010`; source archive `8be61891172668187202fe7e26b569ce7452922461144225681c325f2f6e1b04`. 1350/1351 archived regular files match the locally patched snapshot; only the dispatcher request differs (expected apply request hash). Exact test postimage verified; archived frozen manifests and harness unchanged. |
| Cleanup | Run `46419836359`, receipt `15378645704`, ZIP `1e197424b9f9aac60b0d09f56792b28c9c3838bf4cddcaaa932e1b9b69c00efa`, commit `615a9db4d7f633ea8514bd8e7c69c6462b3af789`. Snapshot trigger removed; 0 PR comments deleted; runtimeExecution=false. |

Eight targets compiled. Preflight and build exit 0. Clean source status, GMP/GMPXX linkage and GMP ON verified. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-204 1084/1084 (membership 1165); CP2 491/491; stable 67/17/50, debt1/deferred81. QD1 runtime and review pending. HH2 remains open; no tier decision, production or V5/CP3/497/D0/H4 promotion.

First closeout apply run `46420412463` rejected the comma-delimited intended-path header before commit; corrected the transport to the required semicolon delimiter. The build source and candidate are unaffected. Initial handoff and policy reads preceded the entry beacon write and verified snapshot acquisition. Corrected to snapshot mode. Full start-checklist compliance and cumulative tool-call ledger are not independently attested. No policy, design, product, fixture, selector, harness or workflow change. The document audit baseline has zero errors and one existing ORIENTATION size warning; no unrelated edits are authorized.

## Recommendation

Next `M6-CP3-CB-241-P13-POSITIVE-WEIGHT-COUNTERFACTUAL` only after formal closeout. Use exact CB-241 diff on the CB-240 postimage; compile only. TB-EXEC-205 and independent TB-REV-205 own runtime evidence and acceptance. Owner Certified-vs-D1 decision remains pending.
