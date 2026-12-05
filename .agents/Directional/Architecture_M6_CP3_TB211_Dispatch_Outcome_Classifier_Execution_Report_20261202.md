# M6-CP3-TB-EXEC-211 — immutable execution report

## Situation

The CB-252 candidate passed immutable preflight. The original TB211 execution completed. 1105/1105 PASS; 1105/1105 expected logs equal (593 exact, 512 N1-only, 0 additional N1/N2, 0 unequal); membership 1186 (81 deferred). Execution gate PASS; independent review pending. No successor work started.

## Background — frozen authority

- Candidate artifact 15567105363; source/executor ef60317247e41edc5a3fe682f5cdfb7571ef2b0f.
- Candidate ZIP SHA-256 abc5302ae68f6beb303c4725f1b9974f84a036dd011d20e6ff07d4164edc0b05; root manifest 9562d800f4760e3bfd31f6da111d5a3f7a7d2e768d1ceadc314d2f08f595bc12; source archive 64d91765d3fa1dcdc196a00e6f9c5fee1a38079b9c80fe158a4a0dd424a1433e.
- Reference TB210 artifact 15541791880; ZIP f1f89fff722c86539977fca39250f9d4d825cba27c4fbd2289ace90e88f3146a; root manifest accf4c1c532be77c973bec2187e58cbcf0a4491947848c0487c9c8b3a1778788.
- Exact manifest: gates/Architecture_M6_CP3_CB252_TB211_Dispatch_Outcome_Classifier_Exact_Manifest.md; SHA-256 cca510ab219e52bfee2025c0d203f59dc3ab6b15b1d9bab52667ee700e98052f.
- Gate TSV SHA-256 3a823d6e3369dbe900ac6996f91848788eca27a9610d5be020fd1ba70e8b0344; harness SHA-256 423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c; deferred ledger SHA-256 fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce.

## Assessment

- Snapshot event/source 69997e954d3aa44d29b5d996e1c5dcc998a857ac; run 46803636992; job 143196161970; artifact 15566848513; 6100/6100 checksums PASS.
- Candidate 28/28 checksums PASS; exact inventory, clean source, compile exits, executable modes, GMP linkage, and no runtime execution at build verified.
- Reference 2212/2212 checksums PASS; all 1102 records and raw hashes verified. Gate prefix is unchanged from TB210. Harness self-check 1105 gated/81 deferred, self-test 30/30 PASS.
- Dispatch event **2a6344d898bf1248db761e6ef8e4e1f478f6a9e9**; durable request blob 2d13c8d3e59089393b511b4b7352d09a8dfc0f1b, SHA-256 4811ff3a86d5771c1afd6ea9a9b8a387140860738f64f529848696f62005fb3d. Request ID and mailbox key: m6-cp3-tb211-dispatch-outcome-classifier.
- The initial mailbox lookup returned 404 before publication. No duplicate dispatch or cancellation. Terminal run evidence follows.
- Expected new raw logs derived from TB210 row 1101 according to the exact manifest: 1103 e171d410f05a95e5fefe1d70098465084ccfbbdd255110c64de2101b1df2d035; 1104 390db27db9c867d6f876867a52a499b934fa6e7cd5e0c10e228801780b23f52b; 1105 a8e34784c65a6710d7a2f4d646af5aba437b3acb980b8500580e03eb5c1f8b8e. Shared fixture block lines 7–340 SHA-256 cdd9197fa7caaa6e0b0ed5bb2a95a0b44a06510901b9454734712a21d40fc64a. Apply only N1/N2 (elapsed time and CRLF).
- No generated product executable ran locally. No production, test, selector or build source changed. No runtime acceptance was claimed during preflight; the terminal gate result follows. Stable totals 67/17/50, debt 1, deferred 81 unchanged. Existing handoff, CB record, gate and prior TB evidence remain load-bearing.
- Procedural miss: initial direct policy/document reads preceded the verified snapshot; the snapshot path was then used for test authority. Full tool-call ledger not recovered after context compaction.

## Resume and terminal evidence

- Original entry 2026-12-02T03:34:34Z; resume 2026-12-02T04:00:26Z, beacon `13dc59897e6236d8be13667b5cbf457a0e2810e5`. Exact resume snapshot `fa2c21eb3ab1e7cf250f78a6598f828d5f431554`, run `46806882693`, job `143207153609`, artifact `15568771933`, ZIP `0bddbdd4577163fa5020c3c17849aa79c3cac622debc12f99d9ed0a2cde1b90f`, source archive `7341859f610cb46571ba811644277f9d190d2b7d2c8b84afb507218a8858c30f`; 6101/6101 checks. Original dispatch request SHA-256 unchanged. Resume documentation audit zero errors and warnings. Latest resume 2026-12-02T05:08:00Z, beacon `695105f83073d088c3b2214bbf6d5d64a70345e0`; current branch comparison to snapshot contains only STATUS and removal of the temporary trigger, not any intended document path.
- [Original run 46804100946](https://github.com/akashskypatel/Directional/actions/runs/46804100946), attempt 1, runtime job `143197863364`, event `2a6344d898bf1248db761e6ef8e4e1f478f6a9e9`. Schema validation, parse and runtime job success; unrelated operations skipped. Runtime wrapper start/end 2026-12-02T03:39:31Z / 2026-12-02T04:30:45Z (verified wrapper log; job response omits timestamps). Mailbox publication 2026-12-02T04:31:14Z on `workflow-mailbox` only; original event and source match.
- Result artifact `15570169891`, ZIP `a60eccc1d96e28a24c26e984b8ca0b5c97fbc09d3331a72518d1368533351013`, root manifest `dfdebcaf91dd4f409a2dc12b166c9d542cc6c277a751fba5bf18f4b707cdc0e8`. 2218/2218 checksum entries and exact inventory verified.
- Harness diagnostic artifact `15570870966`, ZIP `5c6014fa4bac98bebdc4d9c19ae67cf02e6d5f601cb82f1e3f6ad2262e7fea5f`, extracted log `7cf9864f5b73f17702437bac69b335a1e08946130328d640d77666bad08aa027`. Wrapper diagnostic artifact `15570990926`, ZIP `6b0349846f8f72b0fac221c32050e7a469f18b0f57e45e5c1cf6917fd6635d40`, extracted log `d06bee1113cef1ec04984a3818cdabea2448726040ac949bcf6e418d19a55a6c`. All 1105 CASE records match the ledger. Wrapper source and harness checks and exit verified.
- Ledger SHA-256 `2c9763595a46da3b83cd328d1b9cf77933923e0db7f984d6010ef9fa51f18730`; membership SHA-256 `fdea6a923e82fa8b060df113e01ca9c3e0ba59f8e867fba941ae77c2bf41cdb6`; execution boundary SHA-256 `7f14f0bf0b050eaf8103a0b30d27bc97846e23d872ddb95847fa7398d7a067be`. 1186 exact members: 1105 gated, 81 deferred. The delta from TB210 is precisely the three new identities. All inherited non-log-hash fields, every test/filter/RUN/OK/PASS record, raw log checksum and resource command/exit verified.
- Execution boundary: `{"artifact":15567105363,"source":"ef60317247e41edc5a3fe682f5cdfb7571ef2b0f","state":{"planned":1105,"executed":1105,"passed":1105,"red":0,"abnormal":0,"missing":0,"skipped":0,"duplicate":0,"control_bad":0,"unexpected_pass":0,"later_positive_red":0,"red_site_bad":0,"membership":1186,"postflight":true},"error":"","compile":false,"relink":false,"configure":false,"benchmark":false,"exit":0}`.
- Raw logs: 593 exact, 512 N1-only, 0 additional N1/N2, 0 unequal. N1 removes only GoogleTest elapsed-time suffixes; N2 maps CRLF to LF. No N3, stripping, reordering or tolerance. Rows 1–1102 match TB210; rows 1103–1104 match row 1101 with the name changed and the exact 334-line fixture block removed; row 1105 retains that block once with only the name changed. Comparison ledger SHA-256 `aa784d4e74ed2098001154f0f6c988ebb2563c2d59fbd03456661be4c852eeab`.

### New runtime witnesses

| Row | Scope | Raw log SHA-256 | Equality |
|---:|---|---|---|
| 1103 | Stage/reason outcome table and unknown/wrong-stage rejection | `3fd0eb032fb7d5a07006f02df1aa5359cb80ce824b427c31f65acbab14dd17b9` | N1 |
| 1104 | Admission refusal retains stage and failure | `9c14c8816fff50796f41d0b324741d580427bd549ff69ffd67bc90ed1eb91c6b` | N1 |
| 1105 | Pinned sphere SeamsAndMesh BudgetExceeded refusal is Rejected | `8e201c920638fbd66db2539e7153cf155ce5cb9266c276a0fc3f004ee514cba5` | N1 |

Receipt verifier adjustment: the wrapper repeats its executor, semantic source and turn identity; both occurrences must agree exactly. Wrapper timestamps replace unavailable job API timestamps. This changes evidence parsing only, not the frozen test assertions or log comparisons. Document audit: required handoff maintenance is authorized by the current continuation instruction and Durable_Handoff_Policy items 1–6 and 15; no durable heading removed. No frozen test falsifier or inherited raw-log difference. No new observed regression candidate or accepted-green loss. The three new tests prove only the frozen classifier witnesses, not production dispatch, a component caller, provenance or degraded-region creation. Independent review is pending. CP2 491/491; stable 67/17/50, debt1/deferred81. TB209 STOP and historical CE4 RED retained. No production or CP3/497/D0/H4/V5 promotion. Owner Certified-vs-D1 remains pending.

## Recommendation

Next `M6-CP3-TB-REV-211` only. Independently verify candidate `15567105363`, result `15570169891`, reference `15541791880`, exact manifests, all 1105 row verdicts and the N1/N2 comparisons. Re-derive the three new expected logs and examine classifier coverage of the DR4 outcome table, fail-closed defaults, and admission stage/reason/region preservation. Verify that the source-comment change has no arithmetic effect. No production credit or tier decision. Do not rebuild, execute runtime, alter tests or validators, or promote the pipeline. Preserve all prior acceptance boundaries. No review work started.
