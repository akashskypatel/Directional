# M6-CP3-TB-EXEC-251 — A5 chart-component verification execution

## Disposition

**COMPLETE — 117/117 exact PASS; independent BE-2b adjudication pending.** Artifact-only execution on frozen CB292 package. No source/test/fixture/harness mutation, compile, configure, relink, repair, discovery, benchmark, registration, activation, full gate or promotion. Next solely M6-CP3-TB-REV-251.

Authority: [TB-REV-250-R1](Architecture_M6_CP3_TB_REV_250_R1_Adversarial_Review_20261209.md), [completed definition](Architecture_M6_CP3_DEFN_P13_A5_Chart_Component_Identity_20261209.md), [exact manifest](gates/Architecture_M6_CP3_CB292_TB251_A5_Chart_Component_Verification_Exact_Manifest.md), [CB292 build report](Architecture_M6_CP3_CB292_P13_A5_Chart_Component_Verification_Build_Report_20261209.md).

## Immutable provenance

| Item | Exact identity |
|---|---|
| Semantic source | `07ceb5695e6e805e33e50ee5700c614da8065b49` |
| CB292 compile run / package | [48406287799](https://github.com/akashskypatel/Directional/actions/runs/48406287799) / [16334468548](https://github.com/akashskypatel/Directional/actions/runs/48406287799/artifacts/16334468548) |
| Package ZIP SHA-256 | `c96987227856ffed4ce99ad62184b71470a21152b4583ff15577f47a05df89d1` |
| Executor / harness | `ead357cc135bd4a024e818a3154ba4b3edb06cc1`; [a5_chart_component_artifact_harness.sh](tools/a5_chart_component_artifact_harness.sh), mode 100755, blob `c8136a6e18a4432db9a20718e6b5a53808492894`, SHA-256 `fa4fff5ee7fc08f5dae852fbb57c088e627bc213b50cc2795bcdc51b66f9813c` |
| Request event / SHA-256 | `3cc168d8ff570e068bb627e8e5b22de1e2e247eb` / `ac0c4615bcab3446dbc237c609b9da4cf7ff2aaf86ac4eba946f8dba054333d0` |
| Mailbox key / attempt | `m6-cp3-tb-exec-251-runtime` on workflow-mailbox; attempt 1 success |
| Runtime run / job | [48421613650](https://github.com/akashskypatel/Directional/actions/runs/48421613650) / 148724358016 (success; compile, drive_apply and noop skipped) |
| Result artifact / ZIP bytes | [16343474438](https://github.com/akashskypatel/Directional/actions/runs/48421613650/artifacts/16343474438) / 823,970 |
| Result ZIP SHA-256 | `d810d2ef54f2df6d19931ee1a90208a2e87e77d63a0a1b71971012405ca91c2f` |
| Result SHA256SUMS SHA-256 | `4bbc32b395d4c24176c14c8e03781f844f993c807b815022c2d58fbb3ac3dba1` |
| Harness log artifact / ZIP SHA-256 | [16342773461](https://github.com/akashskypatel/Directional/actions/runs/48421613650/artifacts/16342773461) / `84b493c42af7e4d12572ccc80f1f396288ac90f737d3ce9079cd98f50d016f17` |
| Actual prior TB250 result | [16320565125](https://github.com/akashskypatel/Directional/actions/runs/48370421588/artifacts/16320565125); ZIP SHA-256 `48a0ff6ddb6e5c296841ca58767de22fd6563786a90f5e8279dac6b7fc94b7ba` |
| Prior / package SHA256SUMS SHA-256 | `4e8120490b2f9ef7db706bf33fd6bb5464e07b58a72df15fd72787b4350ed76d` / `8341496bd307bdef011a3c6aef7cf1ef4f92360c12dde8b039d5e90a97b2a24c` |

## Exact execution and recomputed receipts

Reopened original TB251, actual TB250 and CB292 ZIPs. Verified all 355/339/25 non-self checksum entries, exact coverage, unique paths and ZIP digests. All 117 rows match the archived frozen selector, unique identity/filter, exact single-test RUN/OK/PASSED markers, selected binary, process and resource exits zero, raw and normalized SHA-256 and resource values. Distribution 66 API, 10 completion, 41 producer. No skips, abnormal termination, errors or RED. All 117 harness-log JSON row objects equal the result ledger; FINAL boundary equals execution-boundary.json.

Selector 25,827 bytes SHA-256 `3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c`; exact TB250 prefix 25,003 bytes SHA-256 `f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f`. All 113 current normalized raw logs and stored prediction files equal independently normalized actual TB250 logs using only frozen CRLF and numeric Google Test timing normalization. 42/113 raw logs are byte-identical. Prior rows 1–105 had matching predictions; 106–113 had none/null. All now have actual prior observations. Rows 114–117 were unpredicted, as required.

| Row | Exact producer filter | Raw log SHA-256 | Normalized SHA-256 |
|---:|---|---|---|
| 114 | M6CP3.VerifierRejectsMalformedWedgeChartComponentIdentity | `c70ce0c453ef2ab5ba2eea057ea16050db11017c2fe42bbe17b523544cae00db` | `435caf8fb6316e67ae32dffa5b5625fca85b6c0ac27cae3d45599b1aab64d825` |
| 115 | M6CP3.VerifierBindsWedgeComponentToIndependentHardRailMembership | `8c06597d42a2b630110d3514f680f75cde0cbfb065266de6c041b090baf8ba68` | `2ab1dbc4a91cc6da52d9bf24ba7867b63e2edbb66ec6634edb8c6c8bdd5ed2ef` |
| 116 | M6CP3.VerifierPreservesWedgeComponentsUnderSourceFacePermutation | `f457f2c2345660015b0985f53ba82d92838ee9df4d415d38ac77201fc526c852` | `33a6f0155a85b721813c70c91ca9e00fc1fb4bd99c7ace6f373acf48b19efd4d` |
| 117 | M6CP3.VerifierPreservesPriorFailuresBeforeWedgeChartComponent | `54901f075b2afb26e581c33cdcf5a03c05c9c5bc709a963beafc53bd67c87029` | `e56f7cc0c6fe30ad8256dabfb645642c239630f486af74afca7a05929004020f` |

All four PASS their frozen assertions. Row 114 is the eight component-only field/schema mutations; row 115 authentic equal-size foreign hard-rail membership with independent full member sets; row 116 actual source-row permutation and real multi-sheet positives; row 117 whole earlier source-incidence partition priority including different occurrences. Exact finding contract A5 / SourceIncidenceMismatch / a5:wedge-chart-component, cell/occurrence only. Row 113 remains byte-equivalent under frozen normalization, preserving omitted-feature exact failure set and public/diagnostic/tally assertions. Review must independently inspect implementation and fixture non-vacuity, including whether each test discriminates the intended fault. No mixed-component later-binding runtime witness or independent mutant execution was established.

Row 82 retained exact receipt: `ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. Raw SHA-256 `d3b6636b3fa4abae229e062bd3df6946266970df2ecf5eb35e7bfe57dea54a96`; normalized SHA-256 `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`. Early refusal only.

## Immutable inventories and resources

Pre/postflight JSON bytes identical, SHA-256 `88cd253765b0ec6ba99fd8ea8519827a998664552857c196b99614e510a7ae33`, no errors. Source tar SHA-256 `d0b56b40ef145af36b421ed782a997de7b3eee793a17533287aa1dee79f531b1`, exact PAX commit. Recomputed all 1,716 source regular-file bytes, sizes and extracted modes, 26 package entries, 340 actual prior result entries, 33 execution-view entries and all 530 semantic executor paths against archive (including root files and dependency/workflow inputs); extracted mode equivalence uses group/other write masking. Both authority maps and package/prior ZIP identities match. The actual TB250 inventory comparison differs at precisely the two frozen files; archived product blob `141e748c32155c808df033a9a620c1e5d5765fdb`, test blob `2923c2774c1568c88140df6941c0d9094e2f5911`; entire 626,708-byte test prefix hashes to original blob `3aaf4a6eed269acd372e1012db324aa306200ee8`. Runtime dependencies resolve GMP for all three, GMPXX for API and producer; completion only requires GMP dynamically, authoritative build link includes both. Live branch compare to frozen executor shows only documentation, lifecycle and dispatcher request changes.

117 planned/attempted/executed/passed; normalized_equal 113; preflight/postflight/complete_slice/valid_execution true; no unexecuted rows, errors or failures; runtime cutoff null, all forbidden mutation/promotion flags false. Test wall sum 696.60 seconds, max RSS 106,960 KiB; observational records, not a comparative performance claim. No new regression candidate, accepted-green loss or stable event.

## Closeout and successor

Exact current and prior immutable evidence retained for independent review; no repository temporary state, no redispatch, no repair. Regression tracker records executed-but-not-reviewed BE-2b. Handoff/TODO agree on sole successor. Candidate navigation-document drift audit: 0 errors, two pre-existing heuristic navigation-budget warnings (handoff 30,749 bytes and ROADMAP 16,876 bytes). Local audit used the verified source archive and reproduced exact current handoff/orientation Git blobs; new report paths checked against the live tree. Durable headings and protected policies retained; no automatic trimming. Current/prior comparator records remain live for independent review, so no evidence deletion.

**Next M6-CP3-TB-REV-251.** Independently reopen original artifacts and adjudicate BE-2b only, including complete typed equality, independent membership oracle, global partition priority and explicit unproved mixed-component later-binding witness. BF-1 actual A4 owner remains a separate conditional definition after review, not authorized implementation. BF-2, BE-3/4/5, HF-2/ISO-2, M7, registration, activation, promotion and full gate remain out of scope. BE-1/BE-2a/BD-1 scoped acceptance and ISO-1 early refusal retained. Membership 1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt 1/deferred 81; TB213 RED; route B open; production accepted=false.
