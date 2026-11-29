# CB-233R — TB202 gate identity correction (2026-11-29 UTC)

## Situation

TB-EXEC-202 was an invalid orchestration attempt (zero native test processes). [Original execution report](Architecture_M6_CP3_TB202_Sphere_Assembly_Execution_Report_20261129.md) remains unchanged. This correction is control-plane only under Turn_Cadence rule 5. No build, native runtime, test, benchmark, or product acceptance occurs.

## Background and authority

- Snapshot source `5b2409892e1c414789f2ee9f23636522afcc6679`; run 46291151994, artifact 15322330801, ZIP `60ccb7dc9f1ea33522c4a00e3a9f1ceacfde3dd71d531c5fa302a66ba361dee4`. Archive and 5996/5996 file checks passed.
- Original [frozen gate](gates/Architecture_M6_CP3_CB232_CB233_TB202_Sphere_Assembly_Full_Gate_Case_Manifest.tsv) SHA-256 `22e4078aa5f2b11007c5daaa982ca556493c53270201a639f79af869e3d785c4`. 1072 rows, 1063 unique identities; duplicate identity at row 1063.
- Immutable CB-233 candidate artifact 15320109925, source `a5f9312bd34449958a3bc7002683d94eca65e8bd`, ZIP `e7e8701cba8416387567437a182c6cedde6c05922aebd549c0ebd8d143a21d8a`.
- Harness `.agents/Directional/tools/m6_cp3_targeted_artifact_harness.sh`, SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Deferred ledger SHA-256 `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81 entries).

## Assessment — exact correction and checks

[Corrected gate](gates/Architecture_M6_CP3_CB233R_TB202R_Sphere_Assembly_Full_Gate_Case_Manifest.tsv) SHA-256 `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7`. Rows 1062–1072 use the original identity prefix `defn-a4-sphere-assembly:` followed by the lowercase full test name (suite and test). No other field changes. The header and rows 1–1061 equal the entire TB201 manifest byte-for-byte (SHA-256 `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`). Row order, all 1072 binary/test pairs, expected outcomes and asserted sites are unchanged. All 1072 identities and test names are unique. The existing parser in `--self-check` mode rejected the original with `SELF_CHECK_FAIL row 1063: duplicate identity defn-a4-sphere-assembly:certifiedquadcomplexassembly` (exit 1); the corrected gate returned `SELF_CHECK_PASS cases=1072 deferred=81` (exit 0). No native test ran. The original gate, ledger, harness, product source, tests, fixtures and workflows were not changed. No semantic result or regression event is claimed. Last accepted TB-REV-201 1061/1061; CP2 491/491; stable 67/17/50, debt1/deferred81. No V5/CP3/497/D0/H4 or production promotion.

**Executor commit:** pending exact remote application and readback. The executor must contain the corrected gate and the unchanged harness and deferred ledger. Record its full SHA separately from the immutable candidate source before the final COMPLETE beacon. Do not dispatch TB in this turn.

## Recommendation

Next `M6-CP3-TB-EXEC-202R` uses the immutable package, corrected gate and recorded executor commit. Row 1063 remains the OO3 hard falsifier; preserve receipts 1067 and 1072 verbatim. The inversion count is a receipt only. Compare rows 1–1061 under N1–N3 to TB201 result 15309579314; rows 1062–1072 must PASS. Keep all 81 deferred entries; intended membership 1153. Record each row's wall time. STOP on mismatch without adapting. TB-REV-202 is conditional. Preserve all carried obligations and production restrictions.
