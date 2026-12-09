# M6-CP3-TB-EXEC-250 — A5 chart-binding verification execution

## Disposition

**COMPLETE — 113/113 exact PASS; independent BE-2a adjudication pending.** Artifact-only execution on the frozen CB291 package; no product/test/fixture/harness mutation, rebuild, repair, registration, activation, promotion or full gate. This is execution evidence, not independent acceptance of BE-2a. Next sole authorized turn: **M6-CP3-TB-REV-250**.

Authority: [TB-REV-249-R1](Architecture_M6_CP3_TB_REV_249_R1_Adversarial_Review_20261209.md), [chart-owner definition](Architecture_M6_CP3_DEFN_P13_A5_Chart_Owner_Verification_20261209.md), [exact manifest](gates/Architecture_M6_CP3_CB291_TB250_A5_Chart_Binding_Verification_Exact_Manifest.md), [CB291 build report](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-251-folded-cb291-build-2026-12-09-utc).

## Immutable provenance

| Item | Exact identity |
|---|---|
| Semantic source | `7b444d8b3283d7fd9bcd78432930584012ffc295` |
| CB291 compile run / package | [48356611338](https://github.com/akashskypatel/Directional/actions/runs/48356611338) / [16309123562](https://github.com/akashskypatel/Directional/actions/runs/48356611338/artifacts/16309123562) |
| Package ZIP SHA-256 | `fdf097a808eef8ee2665c5814dc74bb5dffbb442bcac7888ad3455fc3f853a89` |
| Executor / harness | `b339e209ddfdba9ac50a722feca6a5bec13e29d0`; [a5_chart_binding_artifact_harness.sh](tools/a5_chart_binding_artifact_harness.sh), SHA-256 `d06c7bb5dcba5d8f8e9ce6bc911d48bbae12c322010212cd9ba75d4903030894` |
| Request event / SHA-256 | `1e09eeadb16688d2ba505bd044a5136f210c8ea9` / `9f841d0dd269dc2ea30212d09e197acfbf97085d168b0b611fdd2ef9f6a53588` |
| Mailbox key / attempt | `m6-cp3-tb-exec-250-runtime`; attempt 1, success |
| Runtime run / job | [48370421588](https://github.com/akashskypatel/Directional/actions/runs/48370421588) / 148541266387 (success; compile/drive/noop skipped) |
| Result artifact / ZIP bytes | [16320565125](https://github.com/akashskypatel/Directional/actions/runs/48370421588/artifacts/16320565125) / 811,901 |
| Result ZIP SHA-256 | `48a0ff6ddb6e5c296841ca58767de22fd6563786a90f5e8279dac6b7fc94b7ba` |
| Result manifest SHA-256 | `4e8120490b2f9ef7db706bf33fd6bb5464e07b58a72df15fd72787b4350ed76d` |
| Harness log artifact / ZIP SHA-256 | [16320145681](https://github.com/akashskypatel/Directional/actions/runs/48370421588/artifacts/16320145681) / `312f82cd913d39b4193b58a55d08a76a9fdaded96f0ef5ef4fff07d3b7838e07` |
| Actual prior TB249 result | [16241733867](https://github.com/akashskypatel/Directional/actions/runs/48213697563/artifacts/16241733867); ZIP SHA-256 `2a7feff1a6b23fede7b752d041ca6ef73dfa816d5623fc2e2107aea7f4287b8d` |
| Prior manifest / package manifest SHA-256 | `fb976b2b47ed4f1957220f0b47801d4e1a7c7c03d9d71f57a9b093ebcd8ab47c` / `adeed7508847c00c3c195ee924fe5d3e87d9382cd8a2fb8a9faeb5bae6fd233d` |

## Exact execution and independent receipt verification

Reopened the original result, actual prior result and immutable package ZIPs, verified full SHA256SUMS coverage (339/339, 304/304, 25/25), distinct members and exact ZIP digests. The archived source tar SHA-256 is `1be1bdf28f041fc8afc76d44f8108b0c939ea2a874f1c7fde5c8f04a6370b90f`; PAX commit comment matches the semantic source. Verified exact selector (25,003 B, SHA-256 `f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f`) and its byte-exact TB249 prefix (23,465 B, SHA-256 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6`). All 113 distinct rows match the frozen identities, binary/filter, exact RUN/OK/PASSED receipt and both process/resource exits zero. Counts: 66 API, 10 completion, 37 producer. No skips, abnormal termination or RED. All 113 harness-log JSON row objects equal the ledger; its final boundary equals execution-boundary.json.

All 105 inherited predictions independently derived from actual TB249 raw log bytes using only the frozen CRLF/Google Test timing normalization; 105/105 current normalized logs and prediction bytes equal those actual prior normalized bytes, 45/105 raw logs byte-identical. Rows 1–86 also retain actual TB249's matched prediction receipts; rows 87–105 were not predicted in TB249. Rows 106–113 were unpredicted in TB250; no prediction fabricated.

| Row | Exact selected producer test | Raw log SHA-256 |
|---:|---|---|
| 106 | M6CP3.A5ChartBarriersConsumeTypedHardFeatureAuthorityAcrossRelationKinds | `d365a4ef4a9fd219a4f6bcfdcd0b7aece0aaf6625dd798c15740fdac4acf0376` |
| 107 | M6CP1.NonzeroZ4WitnessPassesProductionCompletionOwnership | `efa2681159e878c169dd32023a8e82afecfbc0434a5553ff090368f654a92399` |
| 108 | M6CP1.A5PhaseFrontSourceFailuresKeepDistinctDiagnostics | `39676a861ab92fbd172665f99bfa9293e308721121bac2a646e3a00747a1b7c6` |
| 109 | M6CP3.VerifierRejectsWedgeChartIdSubstitution | `efdc2968fddc1b84685322a02bf5e030cd4c6752d7fff6f0258965285e0ae07d` |
| 110 | M6CP3.VerifierRejectsWedgeChartFaceSubstitution | `0c20edbeb2d4fcbc525b3e931c42c3fda62f3ac21e46e7dc44ac3e5fc8ab55f6` |
| 111 | M6CP3.VerifierRejectsLaterWedgeChartAfterValidPrefix | `e73d0a513691890f70021205f80cba22444070c12e8d0d07f3bc224ccd63a77f` |
| 112 | M6CP3.VerifierPreservesWedgeChartsUnderSourceFacePermutation | `54d7c337bf9c9b7cf0499cf83161b6caeb0e35da0a4fa2f17ddcf27ad3c2badd` |
| 113 | M6CP3.VerifierUsesPhaseFrontChartBarriersAcrossCallRoutes | `2aae5be1b11fc5da5e635b36e6e09491d1f70c255aca0c9d6c50d1c71e87f35c` |

All eight PASS. Rows 106–108 are existing controls. Rows 109–111 test existing/absent chart ID, actual chart face and a later binding after a valid prefix, with exact frozen complete findings. Row 112 tests actual source-row permutation and a real multi-face wedge, not full occurrence/quotient identity or multi-region permutation. Row 113 evaluates the independent two-chart hard-rail oracle, actual PhaseFront feature forwarding, exact failure set with empty features, one direct verifier graph construction (8 faces/16 edges), public and diagnostic routes. Those assertions passed in the frozen binaries; this does not establish an independently executed mutant experiment. Review must inspect code and assertions for non-vacuity and refusal precedence.

Row 82 receipt retained exactly: `ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. Current raw SHA-256 `68c982d7b6e31380d965ede389daf6f8310dee2aef728618fb73f3160ecdfecf`; normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`, matches prior. This remains early refusal only.

## Immutable inventory and resources

Pre/post JSON bytes identical, SHA-256 `33d8b8ec3ae2b981ced2fe654b3576bb4e99805ca57b427781151bf71ba84344`, zero errors; 1,709 source entries, 26 package entries, 305 prior-result entries, 33 execution-view entries, 517 executor directory entries, 20 individually tracked authority files. Recomputed all 1,709 archived source bytes and sizes against inventory, source modes matched after archive extraction's group-write stripping (0664→0644 and 0775→0755); pre/post modes identical. Recomputed 530 non-agent, non-lifecycle archive paths relative to TB249 inventory: exactly `src/pipeline/RemeshPipeline.cpp` and `tests/SurfaceCellTransitionQuotientTests.cpp` changed, archived postimage blobs `aa674874a98ab92a6a6e872510b51037c640eb21` and `3aaf4a6eed269acd372e1012db324aa306200ee8`. Both inventories' package and prior ZIP contents independently matched. Branch comparison against frozen executor before evidence closeout showed only documentation, STATUS and dispatcher request changes. No rebuild/repair/configure/relink/discovery/benchmark/registration/activation/promotion/full-gate flags. Runtime cutoff null; 113 attempted/executed/passed, 105 normalized equal; no unexecuted, global errors or row failures; preflight/postflight/valid_execution/complete_slice true.

Recorded total test wall time 1,003.53 s; maximum observed peak RSS 106,752 KiB. These are observed resource records, not a performance comparison or quality-gate claim. No new accepted-green loss, RED or regression candidate; regression tracker records the executed-but-not-reviewed BE-2a obligation.

## Closeout and successor

Exact prospective handoff and orientation blobs independently reproduced on the immutable source-tree mirror and checked by the read-only documentation drift audit against the completed successor beacon: handoff `94699568866adbf425b2d10040b57afc14ba33e0`, orientation `311ea941e02f94de10470394cf6ac2c151b2ab6a`. 0 errors, two pre-existing heuristic size warnings (handoff and ROADMAP); no normative rewrite or protected deletion. Report paths represented for local link-existence audit; actual report contents retained in repository. TODO and handoff share next-turn authority. No temporary repository state; current and prior immutable reports retained for independent adjudication. Rejected redispatch or semantic repair: existing successful run is the exact frozen authority.

**Next: M6-CP3-TB-REV-250.** Independently reopen original evidence and adjudicate BE-2a only. Freeze at most one authorized bounded successor; BE-2b full chart-component identity is conditional next definition, not implementation authorization. BE-1/BD-1 scoped acceptance retained, ISO-1 early refusal only; BE-2b, BF-1/BF-2, BE-3/4/5, HF-2/ISO-2, M7 and all other prior owners retained. No registration, activation, promotion, full gate or accepted-green advancement. Membership 1215, CP2 491/491, TB220 strict 1127/1127, TB221 prospective, stable 67/17/50, debt 1/deferred 81, TB213 RED, production accepted=false, route B open.
