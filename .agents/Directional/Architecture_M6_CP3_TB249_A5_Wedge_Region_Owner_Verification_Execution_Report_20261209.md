# M6-CP3-TB-EXEC-249 — A5 wedge-region owner verification execution

## State — COMPLETE, immutable focused slice PASS; independent review pending

[Run 48213697563](https://github.com/akashskypatel/Directional/actions/runs/48213697563), workload job 147996240542, completed successfully; workflow updated at 2026-12-09T02:45:38Z. All 105 exact selections passed, 86/86 actual inherited normalized logs match, all 19 appended cases pass without predeclared log predictions. Preflight/postflight inventories are byte-identical. No new RED, failed process, skipped selection, inherited diagnostic change or observed regression candidate. The execution does not independently discharge BE-1; next solely TB-REV-249.

## Immutable authority and result receipt

| Field | Exact value |
|---|---|
| Semantic source | `c60253ba3ead46c09b92105c20246639de80c39e` |
| CB290 package / build run | `16240304248` / `48210918663` |
| Package ZIP SHA-256 | `b0af5ec7fb23a3c5bd4133347cab5a0451b9f16f547196e20fab8f9aec709793` |
| Package manifest SHA-256 | `fcf310b3c044060dfd7d8a16a1b0ee3140694d2588672aff0d7fa1bf3975cb7f`, 25/25 exact coverage independently rechecked |
| Source archive SHA-256 (CB290) | `d2c11cd982642750518f632d91399f8c5cba3b5d9cc8df5ba592bf860e3152b6` |
| Frozen patch SHA-256 | `b80eef21f0b4b78b611f13a8d6a1b3331f861ed2f33941165c52355ba6f4b700` |
| Frozen 105-row selector | 23,465 bytes; SHA-256 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6` |
| Complete TB248 prefix | 19,672 bytes; SHA-256 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521` |
| Prior result | `16232438478`, run `48194652003`, ZIP 751,881 bytes SHA-256 `53c08e34adcfb753e96ace72c7d5bc4c43897142ccccbe8befa4bcb818d6aa2d`, 262/262 exact coverage; manifest `2b2c7f76b6532914c44bdb948f6bd3d23ea60e49d3917be87b164d85ba2dbef3` |
| Executor commit | `b1f7336c1b54f174d190dd70fedd90b45ef189ec` |
| Harness | `tools/a5_wedge_region_owner_artifact_harness.sh`, blob `fab304d1ba788162b9c47efab8df77cf933c4c36`, SHA-256 `ad952d1c28d13df09697f405ba391ab6268b3a797c7a5fdc4d773a3857ba2f4c` |
| Request event / digest | `f4785c9979dbb81c88c5aff06cd988bccd10450f` / `f1a0a9096617dd2f2cc60e165ada09b2608b65c2ef37ba429c1a560a199430d7` |
| Mailbox | `workflow-mailbox:.workflow-mailbox/m6-cp3-tb-exec-249-runtime/latest.json`, attempt 1, event/source/run and artifacts match |
| Runtime workload | [48213697563 / 147996240542](https://github.com/akashskypatel/Directional/actions/runs/48213697563/job/147996240542), completed/success |
| Result | [16241733867](https://github.com/akashskypatel/Directional/actions/runs/48213697563/artifacts/16241733867), 779,600 bytes; ZIP SHA-256 `2a7feff1a6b23fede7b752d041ca6ef73dfa816d5623fc2e2107aea7f4287b8d` |
| Result manifest | SHA-256 `fb976b2b47ed4f1957220f0b47801d4e1a7c7c03d9d71f57a9b093ebcd8ab47c`; 304/304 non-self entries independently verified, no duplicate or uncovered paths |
| Harness log | `16241104702`, 16,591 bytes; independently verified ZIP SHA-256 `47d0a68779edbdb5b949659b983e438fda8fa85db00026ed441064c237d7ea04` |
| Wrapper log | `16241828950`, reported ZIP SHA-256 `5f2e8c18adf38f6f86dccda34f1350c2b8ff0b2063c45ca3f1208bb0379e5e5c` (metadata only; not independently downloaded) |

Authority: [CB290 build](Architecture_M6_CP3_CB290_P13_A5_Wedge_Region_Owner_Verification_Build_Report_20261209.md), [frozen definition](Architecture_M6_CP3_DEFN_P13_A5_Wedge_Region_Owner_Verification_20261209.md), [exact manifest](gates/Architecture_M6_CP3_CB290_TB249_A5_Wedge_Region_Owner_Verification_Exact_Manifest.md), [105-row TSV](gates/Architecture_M6_CP3_CB290_TB249_A5_Wedge_Region_Owner_Verification_Slice_Case_Manifest.tsv). No selector registration, repair or package rebuild.

## Actual execution

66 compiled API / 10 completion / 29 producer tests, each exact filter selected one RUN/OK/PASSED. Independently recomputed each raw and normalized log digest, checked the exact sequential identity/binary/filter against the archived TSV, verified 105 process and GNU resource exits zero, no abnormal termination, skip or failure, and matched the harness-log JSON rows to the ledger. Recomputed every TB248 raw and normalized digest and compared normalized bytes directly with TB249 predictions and actual logs: 86/86 identical using only the existing CRLF and Google Test numeric timing normalization. Rows 87–105 have no predicted-log entries; 19/19 PASS, judged by assertions. The 14 existing CP2/A5 controls are rows 87–100 and all PASS. The five new compiled producer tests assert the following, with exact singleton findings in negative tests:

| Row / filter | Asserted boundary, observed PASS | Raw log SHA-256 |
|---|---|---|
| 101 `M6CP3.VerifierRejectsOccurrenceRegionOwnerMismatch` | Wrong existing A0 region; exact mutated occurrence/cell finding; reversed record ordering preserves finding. | `da991d0b2ceb18709919a648f50581851da5be7e03e2914d97c93629cee20b77` |
| 102 `M6CP3.VerifierRejectsOutOfRangeOccurrenceRegionOwner` | Missing owner refuses without exception; exact singleton finding. | `2a9464b6d85b33935c8006aeb28239d134901e5cf835fa6ab3292ff437980874` |
| 103 `M6CP3.VerifierRejectsEmptyCornerWedgeAuthority` | Empty wedge bindings and sheet projection refuse; exact singleton finding. | `dcea3b72c8c83d816add9cfcd9e0ecae655ec5432303ce81161c8d44513eb231` |
| 104 `M6CP3.VerifierPreservesRegionBindingUnderSourceFacePermutation` | Real source-face row reversal, independently built products verify; sorted multisets of support/region/wedge topologies equal with multiplicity. | `695f9d99be090c9b4069355f51901e67b6f7381071cb245a05ead82a025f8cec` |
| 105 `M6CP3.VerifierRejectsForeignRegionAfterValidWedgeBinding` | Real cross-region HardRail quotient, valid binding prefix preserved and foreign later binding appended with sheet union; exact singleton owner refusal. | `d40a64b0ff96bd944128cb79a4c6946ae9e9b1ebcc4f59c93bc04d812f50b4ab` |

These are observed exact test passes against the frozen compiled assertions, not separately logged finding payloads or independent mutant experiments. Each negative's asserted complete locus is A5 / SourceIncidenceMismatch / a5:wedge-region-owner, exact cell and occurrence, empty relation and quotient class. Review must rederive non-vacuity and scope independently. The source-row permutation is not full occurrence-identity invariance; valid cross-region quotient membership remains legal.

Row82 receipt remains exactly:

```text
ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable
```

TB249 raw SHA-256 `7ec769b5fa95f4189d3dc50615da746938b1ce7a6867b30d787af9d55191ffde`; normalized SHA-256 `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`, matches actual TB248 bytes after timing normalization. Scoped early torus refusal only, not sheet discrimination.

Pre/post inventory bytes match exactly (SHA-256 `f4afa10de8a2fd0536af6c463569a2e8dfff202fe1809b7bc3022271f3ba1e19`), 1,701 archived source entries, 33 execution-view entries, 442 entries across five executor source/build/test/fixture roots plus separately inventoried CMakeLists.txt, and eight individually tracked authority/input files. The complete runner boundary is PASS, valid_execution=true, complete_slice=true, preflight/postflight=true, runtimeExecution=true, attempted=executed=passed=105, normalized_equal=86, unexecuted=[], errors=[], row_failure_count=0. All mutation, configure, compile, relink, repair, discovery, benchmark, registration, activation, promotion and full-gate flags false; runtime_cutoff=null. Total recorded test wall time 814.99 seconds, maximum observed RSS 106,848 KiB; no performance attribution or claim. Branch comparison to frozen executor shows only dispatcher, STATUS and handoff changes before this evidence closeout.

## Disposition

No observed new regression candidate or accepted-green loss; tracker explicitly carries BE-1 pending TB-REV-249. Stable 67/17/50, debt1/deferred81, membership1215, CP2 491/491, TB220 strict1127/1127, TB221 prospective, TB213 RED, route B open, production accepted=false unchanged. BD-1 scoped discharge remains; BE-2–BE-5 and all other obligations open. No full gate, registration, production or CP3 acceptance. Next solely `M6-CP3-TB-REV-249` runtime-free independent adjudication of BE-1, re-open original artifacts and exact source, test non-vacuity, then freeze at most one bounded successor under review authority. No successor implementation or runtime executed in this turn.

## Closeout checks

Executed the read-only documentation drift audit on the archived source-tree mirror with the exact prospective handoff blob independently reproduced (Git SHA `40f4ff4be8edf7ec8d8e20ffb94018dc2fe4117f`) and completed successor beacon. The two new report paths were represented for link-existence checks only; report content is retained in the repository. Audit: 0 errors, two existing heuristic size warnings (handoff and ROADMAP). Durable headings retained. TODO/handoff next-turn blocks agree; no temporary repository state, no policy, workflow, product, fixture, selector or build-source mutation. The execution report uses artifact receipts and actual assertions, not a new independent architecture adjudication. Review-only duties (ORIENTATION currency, consolidation, review boundary checker) remain the next turn's responsibility.
