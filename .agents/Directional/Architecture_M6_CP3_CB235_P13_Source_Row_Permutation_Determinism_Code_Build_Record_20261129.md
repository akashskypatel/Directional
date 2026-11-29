# CB-235 — Source-row permutation determinism (2026-11-29 UTC)

## Situation

`M6-CP3-CB-235-P13-SOURCE-ROW-PERMUTATION-DETERMINISM` passes the compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md), [frozen diff](Architecture_M6_CP3_CB235_P13_Source_Row_Permutation_Determinism_Exact.diff), SHA-256 `bd69f70aa8d8548e0105e161b4c4804f23981cf2b2c63ef90bd51d0fef4656c5`, 9,235 bytes, +173/−0, `tests/SurfaceCellTracingDisplayTests.cpp` only. Preimage `b3d12116266e433dd8c1e45a31b65a6641b77f5cefa8023a8d834adb44198e20`; postimage `dfb4a692009933fc0d33e735c1482b750434310b372aaace89736b5c323bb2b8`. Exact local preimage, postimage, patch application, whitespace and remote blob checks passed. The full-index transport differs only in the Git index abbreviations. No adaptation.

HR2/RR1: test `CertifiedQuadComplexAssembly.SourceFaceRowPermutationLeavesTheComplexUnchanged` permutes source face rows and the corresponding raw field rows together. It checks exact vertex-point multisets, oriented quad cycles, seam point runs, census and origin counts. The witness compiles. It did not execute. No production caller or runtime determinism claim.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46321063775`, job `141529100752`, artifact `15334171334`, source `bedcd793cc1bf35ad942d38da40d78bb0c95e9d2`, ZIP `9b1ef6e09f96cf449c25bb3330c23a30b144a8700f3958cf2414d5bcb0b25c3a`, source archive `80e7136a6c3862cd0daca1310111a1c18f4b0235a97787736b8308842451ae3a`, 6007/6007 checks. |
| Application | Run `46321394648`, job `141530261443`, event `3e942dbf69aa4e91e11d06caa6de2e4f81fb923c`, receipt `15334270895` ZIP `fc4c5c69c45c85f76fe1e0b0c1792cddc5fb7fd79ca0e3a0c6ecfcde1d703310`, log `15334196171` ZIP `d22487f7a5cce94985d14a0b777c31d420e47847877b73a4fda21cd1203fd4ba`. Transport `426b4155531f53a1325d834618b330d420b1db5bef759d33be4d2ab5e501f91a`, body `7613dec172d5b393061274f28ff79a2d6fe5baae6f252bdee3c59d165b695f4b`. Apply/push, remote blob and owner-authorized Drive deletion passed. |
| Source | `15c61a277f21d3aa881f3125f887a7536bf7f220`, one test path, +173/−0. Git blob `6ea3a009ef8c736f8ec0f49caf8eee3e8ce5a850`. |
| Compile request | Commit `d6a7d1cd02516cf6919f78b487f19dec6f693f31`, request/mailbox `m6-cp3-cb235-compile`. |
| Compile | Run `46321738445`, job `141531351751`, mailbox success. Log `15334660338` ZIP `c613326ed4c30a5cfbca7cae3b89d248d41039661a27c07c49b1811cd4e3ff0e`. |
| Candidate | Artifact `15334186732`, 48185435 bytes, expiry `2026-12-06T23:11:31Z`, ZIP `7bfac9fc943e8745698b31f759e605de7cc334333e51279730baf5f43e1e1d0d`, SHA256SUMS 28/28, manifest `acf9b6b8f8df88f90ffb54f4bac98d206773f81767be9a7d1cc29f3188974736`, source archive `fffaab8c5c61b5d31e03a78f60774ca73ce9eb777c4913be2424442c5ab0b40e`. One postimage, unchanged harness, gate, deferred ledger and three frozen diffs verified. Compared 1,325 archived regular files with the snapshot; only the authorized test postimage and the dispatcher request differ. |
| Cleanup | Run `46321761142`, receipt `15334281293` ZIP `e8dd1f3e6ccc8406d8a08060ddb037b59dd925b1f1cf8c7e7db15ac0f722e546`, commit `81b46748267c0564967fbc1dba80832119317052`. Snapshot trigger and cleanup manifest removed; zero PR comments deleted, runtimeExecution=false. |

Eight targets compiled. Preflight and build exit 0. Five empty source-status records. GMP/GMPXX link evidence and GMP ON verified. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-202 1072/1072 (membership 1153). CP2 491/491. Stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. PP1, RR1, HH2, OO4, O53/HH1 and GG3 remain runtime or production obligations.

Initial direct authority reads preceded verified snapshot acquisition. Corrected to snapshot mode; full start-checklist compliance and cumulative tool-call ledger are not independently attested. No policy, design, fixture, selector, harness or workflow change.

## Recommendation

Next `M6-CP3-CB-236-P13-AGGREGATE-RESOURCE-ADMISSION` only after formal closeout. Follow the existing exact manifest. CB-236 and TB-EXEC-203 remain separate turns. Row 1078 is the determinism falsifier; do not adapt the witness to a product defect. No production caller.
