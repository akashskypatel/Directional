# TB-EXEC-203R — resource overflow witness execution (2026-11-30 UTC)

## Situation

The immutable TB203R gate executed once. All 1082 cases passed. All 1081 unchanged rows match TB203 under N1–N3; all five receipt groups are byte-identical. Row 1080 passes the corrected overflow witness. Independent TB-REV-203R owns acceptance. No successor work started.

## Background

Authority: [CB-237 build record](Architecture_M6_CP3_CB237_P13_Resource_Overflow_Witness_Code_Build_Record_20261130.md), [exact manifest](gates/Architecture_M6_CP3_CB237_TB203R_Resource_Overflow_Witness_Exact_Manifest.md), [TB203 comparator report](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md).

| Item | Exact authority |
|---|---|
| Source and executor | `a1317bb3b4158286937ef64e847a819cb9b27122` |
| Candidate | 15349626815, ZIP `6baab3fc2e56fb78e3c35848d5765d4435ec77736eef757a24eb021109cc7543` |
| Root manifest | `5b5048a71dc9f6b228e8f7726069d8bf0e2959a007425fb7cfe7f199957d4d76` |
| Source archive | `7454e7708ef4bd56a3907956fb32cb824171cda7f4129a57789976820ae73e46` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Gate | `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`, 1082 rows |
| Deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 deferred, 1163 total |
| Comparator | TB203 result 15337362463, ZIP `374a324c971f3277bb207fba82d4650e7e9d0c4a8ab83d2fdeee0031b319a9e3` |
| Snapshot | Source `aacf8cd1d07914ce9694350f639568880a47ebe7`, run 46361886956, job 141658724281, artifact 15350686807, ZIP `dd6c225c9370772bb5cd620426e66b3cf0ac93cc0debde6fa8e9f35d32e9ae52`, 6015/6015 file checks |
| Dispatch | Event commit `2889519a3f5ade9065e9aa2da26f8f0f69684187`, request/mailbox key `m6-cp3-tb203r-exec`, request SHA-256 `25b6569fc8eafee0d8312893de577ce5a69c1d51add6f3b677a0f6e26df54b0b` |

## Assessment

[Run 46362200898](https://github.com/akashskypatel/Directional/actions/runs/46362200898), attempt 1; [runtime job 141659819792](https://github.com/akashskypatel/Directional/actions/runs/46362200898/job/141659819792). Both schema checks, parser and runtime passed; compile, drive_apply and noop skipped. Wrapper 05:50:24Z–06:13:17Z, harness exit 0. Mailbox `.workflow-mailbox/m6-cp3-tb203r-exec/latest.json` on `workflow-mailbox` reports success at 06:13:42Z; event, source, request digest and artifact metadata match. The gate ran without a response-time cutoff or a retry.

| Archive | ID | ZIP SHA-256 | Checks |
|---|---:|---|---:|
| Candidate | 15349626815 | `6baab3fc2e56fb78e3c35848d5765d4435ec77736eef757a24eb021109cc7543` | 28/28 |
| TB203 comparator | 15337362463 | `374a324c971f3277bb207fba82d4650e7e9d0c4a8ab83d2fdeee0031b319a9e3` | 2172/2172 |
| TB203R result | 15352096042 | `908f7815dc7946de4523c3fa31d4362e807afcd15641bbe44b998aa8d979c085` | 2172/2172 |
| Harness log | 15351384591 | `8f3cf475c7b6e9d9ef9ca1b764ef00a287fd435af89b5b06be7ef6f941ba08e3` | ZIP verified |
| Wrapper log | 15351776860 | `6056b0df6c902ac80623d80be02b0dcbf7e60869c1e4628ffb5e5005adbdfed0` | ZIP verified |

Result `SHA256SUMS` `cb330c21408f9fc3cdefd485c179fdcc272f818b52c73ac168cfbcf461c15569`; ledger `8f1070f1b2f2e611db14d3a471ba6a190bc06ba5b0077259973978c0848b0611`; membership `62015729fa0dbd6b837cab3273012107a64bd86f2f52f0038d6ee717eb20895b`; boundary `90f2fb33b7f638f7b9eba452efec0872c145b2fb55152bc52e8cf833fed46702`. The result file inventory equals the self-excluding checksum manifest. The candidate root manifest, source archive and executable modes passed preflight. The candidate and snapshot contain the frozen harness, gate, deferred ledger and CB-237 test postimage. GMP runtime dependencies present on all five selected binaries; no missing dependencies. Boundary: configure=false, compile=false, relink=false, benchmark=false, postflight=true. No rebuild, repair, source, test, fixture, selector, harness or workflow change. No local project binary ran.

### Gate and comparator

All 1082 ledger rows match the frozen row, identity, binary, test, kind and expected PASS. Each raw log hash matches. The exact GoogleTest filter selects one test; one RUN, OK and PASSED record; process exit 0. The resource receipt binds the binary and filter and exit 0. All 1082 harness CASE lines match the ledger. Membership exactly equals the frozen 1082 gated and 81 deferred tuples (1163); membership also equals TB203. No missing, duplicate, skipped, abnormal, RED, unexpected pass, control_bad, later_positive_red or red_site_bad case. CP2 prefix 491/491 PASS.

| Comparison with TB203 | Rows | Exact | N1 | N2 | N3 | Unexplained |
|---|---:|---:|---:|---:|---:|---:|
| All except row 1080 | 1081 | 566 | 513 | 0 | 2 | 0 |

All non-hash ledger fields match. N1 changes only GoogleTest status times; N2 only CRLF to LF; N3 compares complete `M3_CP4AB_FRAGMENT_DIAG record=region_support_projection` records as a multiset, with multiplicity and ordered non-record remainder preserved. N3-only rows 172 and 174; 3624 projection record prefixes in the 1081 rows on each side. Offline controls accept elapsed-time, line-ending and complete-record order differences, and reject removed, duplicated or modified records and changed test names. No new normalization or exception. Row 1080 also matches under N1, but the frozen test body changes; its assertion results, not log similarity, are the runtime evidence. The row runs and passes, including the direct size-only preconditions and CountOverflow assertion. No runtime mutation test or general production reachability claim; TT2 and the static discrimination argument remain independent review obligations.

### Receipts

The five source-emitted receipt groups are byte-identical with TB203, including newline bytes. SHA-256 below uses the prior report's LF-joined lines without a trailing LF.

| Row | Lines | SHA-256 |
|---:|---:|---|
| 1045 | 8 | `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` |
| 1050 | 8 | `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` |
| 1056 | 1 | `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f` |
| 1067 | 1 | `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c` |
| 1072 | 1 | `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad` |

OO3 remains V7272/E14540/F7270, χ2, one component, valences 3:14/4:7252/5:6. OO4 remains three intersection issue records and one non-positive source-normal dot product; not necessarily four distinct faces. No geometric validity or Certified/D1 tier claim. Retain the full receipts in the TB203 report and exact result artifacts.

### Timing and memory

| Group | TB203 wall sum (s) | TB203R wall sum (s) |
|---|---:|---:|
| 1–491 | 358.60 | 201.83 |
| 492–1015 | 985.55 | 573.48 |
| 1016–1041 | 190.50 | 114.54 |
| 1042–1072 | 600.12 | 356.44 |
| 1073–1082 | 206.53 | 116.03 |
| All 1082 | 2341.30 | 1362.32 |
| Row 1080 | 11.75 | 6.67 |

Wall sum −41.81%; CP2 prefix −43.72%. Peak resident memory 91128 KiB at row 899 versus 91276 KiB at row 899. Row 1080 peak 32084 KiB versus 32092 KiB. The prior +62.03% inherited timing observation does not reproduce in these uncontrolled hosted-runner measurements. The broad change includes the unchanged CP2 prefix. Root cause is not established; do not attribute a product speedup or a regression to CB-237. A controlled same-runner comparison with unchanged prefix and paired packages is necessary for attribution. No timing acceptance threshold. Retain the non-stable observation and unchanged stable totals.

### Disposition

No accepted-green loss or unexplained inherited difference. SS1 correction passes the runtime gate; independent TB-REV-203R must decide witness discrimination, scope and expanded gate credit. HH2 aggregate production admission remains open. Last accepted TB-REV-202 1072/1072; CP2 491/491; stable 67/17/50, debt1/deferred81. GG3 chained-span refusal and boundary-phase control, OO4, O53/HH1, O50/O52, B1/B2 and J6 remain at their prior dispositions. No V5/CP3/497/D0/H4 or production promotion.

Cleanup: run 46362414187, job 141660419540, result artifact 15350916842 (ZIP SHA-256 `5edb7d672b18269e9f244b451284aa42e557fd2442205502cb73d966a6f8288a`), cleanup commit `10a41d32fd2d4e32eac8312a66d1e3296fc714e5`. The snapshot trigger was removed by the cleanup workflow. Zero PR comments were deleted. The local document drift audit had 0 errors and one existing ORIENTATION size warning. Initial direct authority reads preceded the verified snapshot. Snapshot mode was subsequently used. Full start-checklist compliance and the tool-call ledger are not independently attested. No semantic evidence or acceptance is inferred from these checks.

The current continuation reused the prior verified snapshot. Compare `aacf8cd1d07914ce9694350f639568880a47ebe7` to `89b4d73217570915915ccb49a295f4812afa9eae`: only the progress record, dispatcher, removed snapshot trigger and STATUS differ. The progress record preimage was verified at blob `1bd267855fa479a258ced5eb909d7c05a6d25df4`; the other four intended preimages are unchanged. No policy or product bytes changed. PR #8 remains draft/open.

## Recommendation

Next `M6-CP3-TB-REV-203R` only after formal closeout. Runtime-free independent review of CB-237 candidate 15349626815, result 15352096042, comparator 15337362463, exact source and frozen manifest. Verify the complete 1082-case and 1163-member inventories, unchanged 1081 rows, five receipt groups, row 1080 preconditions and multiply-guard discrimination, TT2 reachability scope and timing classification. Preserve TT3 aggregate-before-allocation and 27 sphere-row timing obligations for 65D. Then OO4/RR3 sphere quality census and owner's Certified-vs-D1 question, 65D option-off/flip, O53/HH1, GG3, Vase, O50 and O41/switch. No successor work, production wiring, A3 count/breakpoint or corner ownership change, sliver deletion, B1/fallback repair, validator weakening, dispatch/veto change or promotion in this turn.
