# TB209R execution — summed admission witness correction (2026-12-01)

## Situation

`M6-CP3-TB-EXEC-209R` finished its original immutable execution. 1098/1098 tests PASS; 1098/1098 raw logs equal (645 exact, 453 N1-only, 0 additional N1/N2, 0 unequal). WC2 PASS — independent review pending. No successor work started. TB209 STOP and historical CE4 RED remain. No gate credit before independent TB-REV-209R.

## Background — exact authority

- CB-250 compile-only candidate artifact `15507548501`; source and executor `881336779d93912cf021201ecdec2913dcc5f2ce`; ZIP SHA-256 `08f3d941779cc7f10548e191df0b54ac72593f3773099edba9dae72f1115e00a`; root manifest SHA-256 `5ae45f5acba108a77b5f833be2b12dafa43559e0feff3e6be6d25aafa281b4db`; source archive SHA-256 `f4015011cdcc81a9eaa625f7672d0e62a52dcdaf61b199042b2ad99b3a933ec5`.
- Exact gate manifest `gates/Architecture_M6_CP3_CB248_CB249_TB209_Summed_Resource_Admission_Full_Gate_Case_Manifest.tsv`, SHA-256 `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`, 1098 rows. Deferred ledger `gates/Architecture_M6_CP3_RP01_Off_Gate_Deferred_Ledger_v5.tsv`, SHA-256 `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 rows; total membership 1179.
- Harness `.agents/Directional/tools/m6_cp3_targeted_artifact_harness.sh`, SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`.
- TB209 reference result artifact `15501335286`, ZIP SHA-256 `314e9816c119ac7ba24dfc3e110818a2fb0d19ed0ccb31e6b274f793183aabb6`, root manifest SHA-256 `9813e5ec214d5e430a0ce8d7513f9ef1d19fdef65b9d862fc439ce905384256a`. TB209 STOP remains authoritative. No retrospective credit.
- Scope: [exact manifest](gates/Architecture_M6_CP3_CB250_TB209R_Summed_Admission_Witness_Correction_Exact_Manifest.md), [WC2 definition](Architecture_M6_CP3_DEFN_P13_Summed_Admission_Witness_Correction_20261201.md), [build record](Architecture_M6_CP3_CB250_P13_Summed_Admission_Witness_Correction_Code_Build_Record_20261201.md).

## Assessment — input authority and terminal execution

Candidate and reference ZIPs were downloaded and independently verified. Candidate: 28/28 manifest checks; archive hash, source identity, executable modes, compile exit 0, runtimeExecution=false and GMP evidence verified. Harness, manifest and deferred ledger hashes match. Reference: 2204/2204 manifest checks; all 1098 row identities, raw log hashes, RUN/OK/PASS records, resource command/exit records and all 1179 membership entries match the frozen authority. Reference postflight true, exit 0. Reference resource logs total approximately 1981 seconds, so the original uninterrupted corrected gate can exceed one bounded chat turn.

| Control | Exact value |
|---|---|
| Entry beacon | `26c4e8be95ef972fe519037a0580ee65e1a6fde8` |
| Request/event commit | `607cddce5e4efef40b4992acadfefd3ce4be16c1` |
| Request ID / mailbox key | `m6-cp3-tb209r-witness-correction` |
| Request file SHA-256 | `5de8f37b9dc740dd6d48d6831ade498d456c343b4ecfdcefe0c679ebf714f98b` |
| Run | [46688949411](https://github.com/akashskypatel/Directional/actions/runs/46688949411) |
| Runtime job | `142791107211` |
| Result artifact | `15512851985` ZIP `90249c87bc127ab1f72533928fedbaa6847aba84e6d7e0a8f83038f347d5dcdb` |
| Observed state | Both schema checks, request parse, executor checkout, harness contract and runtime job passed. |
| Snapshot | Run `46689011412`, artifact `15509293131`, source `d0965ba62379e45ec1fe3f174390bfe887549c9e`; 6084 manifest checks |

No product, test, selector, gate manifest, harness or build change. No local binary execution. No successor work. No change to stable counts 67/17/50, debt 1, deferred 81, CP2 491/491, or accepted gate. UU3 remains open; owner Certified-vs-D1 remains pending. No promotion or benchmark claim.

## Terminal evidence

- Original run `46688949411`, runtime job `142791107211`, attempt 1. No duplicate dispatch. Runtime start/end: `2026-12-01T16:16:06Z` / `2026-12-01T16:41:51Z`. Mailbox report: `2026-12-01T16:42:19Z`.
- Result artifact `15512851985`, ZIP `90249c87bc127ab1f72533928fedbaa6847aba84e6d7e0a8f83038f347d5dcdb`, root manifest `c540dce9e6e84cb7dc801aded90320765f8155c2278865b1d0c4b64d5de28825`. 2204/2204 checksum entries and exact file inventory verified.
- Harness log `15513011725`, ZIP `31beb1927777c93e25d9f89170a31793197f07278239dae6889629435935e126`, extracted log SHA-256 `34a7954ad6ce8d356fe7a2232468f5709e420e22839cef113c384cfbeaf949ea`. Wrapper log `15512981842`, ZIP `e79b76841c3b8450eaa2e33ab1ea8be48c8f01b331ef9316b39751bf64c3f193`, extracted log SHA-256 `69028fbb47a7508af97c46a5081c492bc82446ec615b53546e9b0326a0d9b4d7`. All 1098 CASE records agree with the ledger. No selection or resource-command discrepancy.
- Ledger SHA-256 `26b5ca6fe8c59a095029d09f32a079f67cc74e3e27e47c4fe75cbe638e778edd`. Membership SHA-256 `9015e1720843dca0eb29436ec9216e1f4a549f397534e40f66145522ef4eaf47`. Membership is 1179 (1098 gated, 81 deferred). Exact membership bytes and all non-log-hash ledger fields equal the reference. Boundary: `{"artifact":15507548501,"source":"881336779d93912cf021201ecdec2913dcc5f2ce","state":{"planned":1098,"executed":1098,"passed":1098,"red":0,"abnormal":0,"missing":0,"skipped":0,"duplicate":0,"control_bad":0,"unexpected_pass":0,"later_positive_red":0,"red_site_bad":0,"membership":1179,"postflight":true},"error":"","compile":false,"relink":false,"configure":false,"benchmark":false,"exit":0}`.
- Whole-log equality against TB209 `15501335286`: 645 exact, 453 N1-only, 0 additional N1/N2, 0 unequal. Unequal rows: `[]`. N1 removes only GoogleTest elapsed-time suffixes from result/framing records. N2 converts CRLF to LF. No N3, line deletion, reorder, numerical tolerance or strip/count contract. The raw archives remain unchanged. Per-row raw and normalized SHA-256 comparison ledger `45c3c32fc035989f8002c48b653dfc773e9f863e7fc47359e17adf9d24e3ee7c` in the preserved evidence. Fragment diagnostic token rows: `[]` (informational).
- Snapshot for terminal documentation: run `46693578533`, job `142807431326`, artifact `15512631788`, source `786661986c486826fa592394c651925601d85ec1`, ZIP `706ab4be471c9878a79b039f3e711969d4db82772a512b5f428b5c910a92cf79`, archive `9f1ffabe86b999d10b2d6e2cceea12a1111c039b9746bde014311a5327aa8aff`, 6085/6085 checks. Snapshot cleanup run `46694130576`, result `15512088915`, ZIP `b337f8af66f17d25ed7b971f9b6d595e9156ced3e5ba9e4ad9e88204c58ea01e`, commit `05f8e663ca3c3bcdf0cef5f7c31dc9f6881a746d`.

### Corrected and adjacent witnesses

| Row | Verdict | Raw log SHA-256 | Equality |
|---:|---|---|---|
| 1094 | PASS / 0 | `d261be6f9016f608bddd5bc6221ecc1d8b3367467cbc7ccc98bef3f9408501ab` | N1 |
| 1095 | PASS / 0 | `9307ebf2939f3eab4fab55d97e54dbd9c4641bd24563366decad36bd5791cc18` | N1 |
| 1096 | PASS / 0 | `e9340b5b2c2ff966bb01734ea7f68c99940604e6ee715eaedf1d397583aaa84a` | N1 |
| 1097 | PASS / 0 | `d3c63605851a2110da9d12a35ec7696d03980a00d7d0aa65574fdee3b5e8e807` | N1 |
| 1098 | PASS / 0 | `61ddfd937e457fe8a13bb328230eaa1726ec15557b3fcf0489464dc902b2ca82` | N1 |

Row 1095 checks the full admitted total and stage count before and after the refusals, including out-of-order calls. Row 1098 changes comments only. It does not establish allocation ordering. Row 1097 measures composition equality only. All witnesses remain limited to the pinned sphere scope. No production caller or tier evidence.

No new regression candidate or accepted-green loss was observed in this execution. WC2 is supported by the measured full gate, subject to independent review.

## Recommendation

Next `M6-CP3-TB-REV-209R` only. Independently reopen the candidate, reference and terminal artifacts. Re-derive all row verdicts, exact membership, N1/N2 whole-log comparisons and the scope of rows 1095, 1097 and 1098. Preserve TB209 STOP and historical CE4 RED. Keep UU3 open pending review. CP2 491/491, stable 67/17/50, debt 1 and deferred 81 remain unchanged. Owner Certified-vs-D1 is pending before the 65D flip. No promotion, product changes, allocation-order runtime claim or retrospective gate credit.
