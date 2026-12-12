# M6-CP3-TB-EXEC-219-DISC-SLICE — four-sided disc balanced parameters, narrow execution record

## Situation

The frozen 22-case slice passes, including both new disc tests, all inherited comparisons and immutable postflight. The first attempt is invalid due to an execution-control defect; the corrected run is the sole accepted slice evidence. No full gate or product promotion.

## Background

Authority: [CB-260 build](Architecture_M6_CP3_CB260_P13_Four_Sided_Disc_Balanced_Parameters_Code_Build_Record_20261204.md), [definition](Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md) D1–D11, [exact manifest](gates/Architecture_M6_CP3_CB260_CB261_TB219_TB220_Four_Sided_Disc_Balanced_Embedding_Exact_Manifest.md) SHA-256 `88dcc55d5eeb7ddda1d94ec3afc29b9b1e82ae7252a20ffeff66ff592f1699b0`. Slice TSV SHA-256 `e6e37403d0dbae7cd6b12ca918af2b414de610962be8458ca839ee909ec2ea99`, 22 rows (not the full membership ledger). No deferred membership change.

| Evidence | Exact authority |
|---|---|
| Candidate | `15792117956`; semantic source `b63d5a2332332771373ef1ae6bebc0066b453a67`; ZIP `5438170b8a6592d0888e2a56906e80eb5477babdfea1d67c3dfc63e0a9e57a3c`; root manifest `d10b9ed0c5587ec46a532aab1fc4d9bcd9ee49b09a05c7fd739534b4e25bc149`; 28/28 checks. |
| Comparator | TB218 `15780961441`; ZIP `54681eb8e7d77eeb898b4e60e4646f01cfde366b0ea061c3c9e1d30c6dc4d5ab`; root manifest `6277f54660b60628b78e736334add65b0c7121e07eec8d75de164003b4962014`; 2258/2258 checks. |
| Initial source snapshot | `d2231c311a039d22f9800f23f6423b88023d020a`, run 47249543132, job 144761583192, artifact 15797621414, ZIP `6dcc0418a9095b52d280fba82fde30af74689955e024f57975bf2cb9042a0f18`; 6159/6159 checks. Reuse verified snapshot: compare to retry dispatch confirms only continuation, request, harness, STATUS and deleted temporary marker changed. |
| First attempt (invalid) | Run 47250606023, job 144765243038, result 15801670725, ZIP `9961f87dca412f53ce43a4d77f87b1ad20b4b8f9169f2e3340878c4bf7d52520`. See [historical continuation](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-220-folded-tb219-continuation) for the original defect and recovery record. |
| Correction | Drive apply run 47252503511, job 144771761405, result 15801901618 (`aae9de479a68cd863679e0d86dc38931ffd4cf0b57da7c44cef1c1e96ba3b0f2`), log 15802661596 (`10c5eec3dacbfe938cce2725c3f5f645327b4702e041aa117139c5f26643742d`); verified ZIPs and one-line exact postimage. Correction commit `c75b3e8b0f9583ffe7f12027c7d2e02a35c79eea`. Drive patch SHA-256 `d3e3337ca3223ba0d3ca63bf0dcabe1b9c40718130f91f659e396e039f93a73e`; owner-side trash succeeded. |
| Corrected executor | `c75b3e8b0f9583ffe7f12027c7d2e02a35c79eea`; harness blob `2977c63dbf24f0f3e3bdad9acafa2d0482c00d81`; SHA-256 `4627ff49c87fb1386bb8575869fe5657113d70a6a95b2ae9d54342cb98560732`. |
| Execution | [Run 47252719516](https://github.com/akashskypatel/Directional/actions/runs/47252719516), attempt 1, runtime job `144772401372`; event `d9d6159b7aff1d42f4da5b6bb8005af3c6b17061`; request/mailbox `m6-cp3-tb219-disc-slice-retry1`. |
| Result | `15801957169`, ZIP `23f9b6eda9f9edbfdac04cbde06b533f004c5bfcbe00a0fef1b336707b9d15c1`; 48/48 checks and exact inventory. |
| Harness log | `15801462036`, ZIP `472cdb38c52e70e965297ed4cec06532d98c872ed33e3d4b959e46d6ce65b177`. |
| Wrapper log | `15802773452`, ZIP `ed9d2f03a9acf85f4e8dd7b2fb9aa4296f6fc13cd1f240ab85fbc85615d695de`. |

## Assessment

- Corrected workflow success; both schema validations, parse, executor checkout, harness validation, execution and evidence publication pass. Compile and drive-apply skipped. Wrapper confirms exact source/executor/harness and exit 0. All three ZIP digests match the mailbox.
- 22/22 one-case processes pass; 20/20 inherited logs equal (2 exact, 18 N1/N2). Independent local receipt analysis verifies exact identities, exit codes, pass markers, log hashes, resource records, and N1 (only GoogleTest timing fields) / N2 (CRLF) comparisons. No test execution in the local container. No rebuild, relink, repair, or changes to frozen semantic source, tests, fixture files or manifests. Runtime dependencies include GMP; compiled API tests also link GMPXX. Postflight compares candidate, comparator and execution-view file inventories to the preflight values and succeeds.
- Row 1 verifies the box-10 domain counts 5000/100/2300; row 5 verifies embedding acceptance for the 2300 in-domain cases; row 6 verifies sphere schedule symmetries. Row 9 asserts 985 quads/1052 vertices for each tested pentagon-triangle symmetry and the hand-case counts 20/31, 56/71, 25/36 (D4). Row 10 asserts 32768 even inputs, 256 grids, 19688 embedded cases and zero certificate/admission mismatches, including zero admission for refused inputs. Row 11 asserts the construction-admission relation. These counts are frozen assertions verified by successful process results, not independent printed numeric receipts.
- All time limits met; total case time 177.53 s; row 10 11.26 s versus 329.54 s maximum; longest row 13 39.04 s. Peak reported resident memory 47324 KiB. Timing is measured on a hosted runner and is not a performance attribution.

| Slice row | Comparator row | Result | Log comparison | Wall s | Ceiling s |
|---:|---:|---|---|---:|---:|
| 1 | 1016 | PASS | N1/N2 | 0.14 | 30.00 |
| 2 | 1017 | PASS | N1/N2 | 0.02 | 30.00 |
| 3 | 1018 | PASS | exact | 0.00 | 30.00 |
| 4 | 1019 | PASS | exact | 0.00 | 30.00 |
| 5 | 1020 | PASS | N1/N2 | 0.57 | 30.00 |
| 6 | 1021 | PASS | N1/N2 | 0.10 | 30.00 |
| 7 | 1022 | PASS | N1/N2 | 0.01 | 30.00 |
| 8 | 1023 | PASS | N1/N2 | 0.00 | 30.00 |
| 9 | - | PASS | new | 0.00 | 600.00 |
| 10 | - | PASS | new | 11.26 | 329.54 |
| 11 | 1079 | PASS | N1/N2 | 6.78 | 30.00 |
| 12 | 1080 | PASS | N1/N2 | 6.59 | 30.00 |
| 13 | 1081 | PASS | N1/N2 | 39.04 | 122.46 |
| 14 | 1087 | PASS | N1/N2 | 6.66 | 30.00 |
| 15 | 1088 | PASS | N1/N2 | 6.66 | 30.00 |
| 16 | 1089 | PASS | N1/N2 | 6.49 | 30.00 |
| 17 | 1090 | PASS | N1/N2 | 6.74 | 30.00 |
| 18 | 1094 | PASS | N1/N2 | 6.58 | 30.00 |
| 19 | 1095 | PASS | N1/N2 | 6.55 | 30.00 |
| 20 | 1096 | PASS | N1/N2 | 6.64 | 30.00 |
| 21 | 1099 | PASS | N1/N2 | 33.39 | 104.52 |
| 22 | 1100 | PASS | N1/N2 | 33.31 | 103.94 |

### Invalid attempt and correction

The first attempt completed the 22 processes but returned `postflight=false`: a Python generator called `locals()` in its own frame rather than inspecting the module variables. The inventory comparison was not executed. The exact one-line correction uses `globals()` for the module scope, retains all before/after inventory comparisons, and was applied against unchanged target preimage. The first run's process evidence is retained only as invalid-attempt provenance; it is not semantic acceptance. The successful repeat re-executes the entire frozen slice with the original package. No product fault or accepted-green loss was demonstrated by the invalid attempt.

### Scope and carried obligations

No new stable regression event or accepted-green loss; stable 67/17/50, debt1/deferred81; CP2 491/491; prior accepted full gate TB218 1125/1125. No full 1127-row gate, no lifted sphere/field/quality evidence, no production acceptance. DEFN D11 general-input quality risk remains registered; O50, O53, HH1, YY4/YY5, HH2, B1, B2, J6 and all owner decisions remain open. Do not promote CP3/497/D0/H4/V5. The inter-slice full gate is knowingly red; no such execution was requested. No successor implementation started.

Procedural limits: on resumption, the STATUS beacon was updated first and prior verified snapshot reused after comparing the unchanged documentation and semantic paths. Some control-plane reads and patch dispatch preceded completion of policy rereads; the complete start-checklist and turn-wide tool ledger are not established. No new snapshot was necessary for unchanged preimages. The first documentation transport (run 47253675819, job 144775694309) rejected comma-delimited intended paths after a successful local apply; no remote commit occurred. Corrected transport uses the workflow’s semicolon-delimited path metadata, with no semantic changes. These limits do not grant semantic credit or weaken postflight.

## Recommendation

The sole successor is `M6-CP3-CB-261-P13-SPHERE-CHAIN-BALANCED-ROW-REGISTRATION`, after formal STATUS closeout. Apply only the frozen slice-2 diff and compile/package the exact eight-target set with GMP/GMPXX. Do not execute tests in that CB turn. On compile PASS, TB-EXEC-220 executes the frozen full 1127-row gate; TB-REV-220 adjudicates the residual only. No Review follows TB219 PASS.
