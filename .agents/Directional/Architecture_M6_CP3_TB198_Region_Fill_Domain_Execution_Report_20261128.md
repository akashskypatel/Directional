# M6-CP3-TB-EXEC-198 — region fill domain (2026-11-28 UTC)

## Situation

The immutable CB-224 gate executed once: 1030/1030 PASS and 1023/1023 inherited results match TB197 under the frozen rules. Independent acceptance remains with TB-REV-198. Root STATUS governs formal closeout. No rebuild, repair, repeat dispatch, V5 or production activation.

## Background — immutable authority

- [Exact manifest](gates/Architecture_M6_CP3_CB223_CB224_TB198_Region_Fill_Domain_Exact_Manifest.md), [CB-224 record](Architecture_M6_CP3_CB224_P13_Region_Fill_Fragments_Code_Build_Record_20261128.md), [fill-domain DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Fill_Domain_20261128.md), FD1–FD4.
- Candidate 15280787125, compile run 46188426309, source and executor `69cadbe1779d94fd44d1f8a93c019ce9033416ec`, ZIP `04ac9be71c48ba3744385f8af37133e1162bcb9261907d8879f03726e73710bc`, root manifest `5517c0f8edb21c2bf11a0c433c2d080d2868fbf9bc217d55bfa3d26993f92712`, source archive `02a99f5541c41380655a41870d33fe44ab06bfa31b53aca56e7a3d06982d8b85`. Package checks 28/28 in CB-224; TB harness preflight and postflight succeeded; this execution check uses the harness receipts, not an independent new candidate-package download.
- Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; [1030-row manifest](gates/Architecture_M6_CP3_CB223_CB224_TB198_Region_Fill_Domain_Full_Gate_Case_Manifest.tsv) `af860db7ef04a17ce93a3d523f2b1488c104a2f698bcf3ca04d0d0317852d4f2`; header plus rows 1–1023 `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`. Deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 rows. Expected membership 1111.
- Snapshot run 46190202399, job 141119070179, artifact 15280658794, source `b433edef92baeaafca16f56628e457b4f9f80bfc`, ZIP `a81ecf6e39dc2eb619bed7baf7b91f283f868960acc84b2decc40120288c2378`, archive `8eb3425663dd711023b3fe872e59466fc3894d0315b92746fb4fb45ddeb15daf`, 5940/5940 checks. Resume head `867142801fb5f03fe926ed562c8a9414176d9ba2`. Connector comparison to candidate source shows only documentation, request/trigger and STATUS changes; no source, test, fixture, harness, selector, build or workflow change.
- Dispatcher commit `aefa468df44f8bb96c20dc66d98d97ceecf72ca3`, request blob `dfe9ac19e8ae1acc733a234f801f4142dfe77c39`, request SHA-256 `e9576c6c607f3e465833cfee7b8783d60c446f67a16b3fbe6773202332b150e4`. Request generated with the repository SHA-256 validator; local Git blob hash matches the connector receipt. Mailbox `.workflow-mailbox/m6-cp3-tb198-exec/latest.json` at ref `workflow-mailbox` only. Require event SHA equal to dispatcher commit and source SHA equal to candidate/executor. [Run 46192416191](https://github.com/akashskypatel/Directional/actions/runs/46192416191), attempt 1, published 2026-11-28T21:55:21Z. Event/source/request identities match. Schema validators 141125998710 and 141125998934, parser 141126046671, runtime 141126110412 and mailbox 141130909781 completed successfully; compile, drive_apply and noop skipped.

## Assessment — immutable execution evidence

TB197 result 15273792349, run 46169698911, ZIP `ec69e6fc861137ddaa460a1e394bcb270587107bc01fb1caa4019fde41f38ee0`: 2054/2054 internal checks, exact file coverage, 1023/1023 ledger joins to inherited selector rows, raw SHA-256 checks, exact RUN/OK/PASSED counts, resource commands and exit receipts, 1104 exact membership entries (1023 gated + 81 deferred). Valid execution boundary, no compile/relink/configure/benchmark. Root manifest `a53af2990e1fca451bfdabc457fad3fc372333603259b88d28feaf9c84f2846d`, ledger `812593e2b7dfe286855c4f3e8b13f65121b7961a028b2b6db5329c0ee2b95378`, membership `a5f6f7fdd457fe8205a6e507f82f307055aee2c85d469dbf7c58baca7b6b5b44`, boundary `2f6a550fa9b293b56cf8e7a9cf5f0adbbe70de616bd79adc3ba95951f8ed7f1a`.

| Artifact | ID | ZIP SHA-256 |
|---|---|---|
| TB198 result | 15281799637 | `a497c365b5226193430667935389897a957a29234fdeda1d0f26871921061620` |
| Harness log | 15281809607 | `1b40d11769b7ebf04b209e1fe6733dccd54bbfffc90f1f58736071a62126d7b3` |
| TB197 comparator | 15273792349 | `ec69e6fc861137ddaa460a1e394bcb270587107bc01fb1caa4019fde41f38ee0` |

All three ZIP hashes match. TB198 result 1912267 B, expiry 2026-12-12T21:54:48Z. 2068/2068 internal checks, no extra or uncovered files. Root SHA256SUMS `76a3ab1bf78ddde1063945eaa811afe02e8bbd2b787bf8148f5f233f6087a7bd`, ledger `7fdf231f5bfdb9e432db524848ef8ece4df4a260f48fa0160d312ad68e97c5dd`, membership `af7d64464848c74027b361a36c97f7d36778915896b3508d93748cf8ae1aeab7`, boundary `0fb664b3ac760b3be4d0f0b3852222a514e466e1267a60ca6ec912ffc989d252`.

- Ordered manifest/ledger identities, binary/test filters, one RUN/OK/PASSED per row, raw log hashes, resource commands and exit receipts all match. 1020 GUARD + 10 POSITIVE = 1030 PASS; 1030 GATED + 81 DEFERRED = 1111 members. All failure counters zero, postflight true, exit 0. Boundary records configure, compile, relink and benchmark false; candidate/source match.
- All inherited non-log-hash ledger fields equal. Rows 1–1023: 791 byte-identical, 232 N1 (GoogleTest elapsed-time fields only), zero N2, zero N3, zero material differences. Row858 N1 only: TB197 `24a5b99d2b72a66e09ec4baac3a766ce773211dcf25fd7543f3d16437ae4d01e`, TB198 `167127685c0b6b13b846e8d1572958f2ddd19a83acfd41a2addd4c4f76ecd3e6`.
- Sum of process wall receipts 1077.14 s (TB197 1009.08 s), peak resident memory 91172 KiB (TB197 91108 KiB), both row899. Seven additional tests ran. Not a controlled performance comparison.

### New guards

| Row | Frozen test | Verdict | Raw SHA-256 | Wall s |
|---|---|---|---|---|
| 1024 | EverySphereAndGenusSpanBreakpointLiesInOrderOnItsSupport | PASS | `6c1edca8a4eee8b698e412e8e3895ad14caeb3f47dab460f858b1a7e8af70be8` | 9.28 |
| 1025 | RejectsAnOrdinalOutsideTheSpanAndAnUnknownSpan | PASS | `d50b50b769a0305fca8a81938fcec33be8ddb560c2f3f595ae0ff6c0bb06f058` | 8.78 |
| 1026 | BuildsTheFragmentsOfEveryRegionOnTheSphereAndGenusPlans | PASS | `d00b9f16d6033930ee0d49dc34daf9f919c38c7a181b2f04969062138f81d189` | 9.06 |
| 1027 | FragmentsTileEverySourceFaceExactlyOnce | PASS | `ed381660b57902018536eb3b4857d2818766717bef17127a80db6da66fa0f213` | 9.09 |
| 1028 | FragmentsCoverEachRegionsFacesAndFollowItsWalk | PASS | `40654c67e46893ce6b4a356ed722eb48cd73c08e5aec9ece5abb032bae1284a1` | 9.08 |
| 1029 | FragmentReceiptIsPublished | PASS | `f166ca3500871397af02ffd4f3997d0395bb5b0f5219c81d90e594fc75699502` | 9.15 |
| 1030 | RepeatedBuildsGiveEqualFragments | PASS | `24a12785a63edeea16ab4725ad4813a5163c554c97009c67c484011cf09a67ea` | 9.14 |

Row1029 verbatim receipt:

```text
SphereRegionFillFragments built=1 regions=8 fragments=294 perRegion=53,32,16,46,16,46,53,32 zeroArea=0 collinear=0 slideTouching=20 faceInteriorWalkNodes=0
GenusRegionFillFragments built=1 regions=14 fragments=244 perRegion=36,36,42,12,12,42,4,28,4,4,4,4,4,12 zeroArea=0 collinear=0 slideTouching=0 faceInteriorWalkNodes=0
```

No frozen test falsifier fired (1024 evaluator, 1026 build/refusal, 1027 exact face coverage, 1028 region/walk binding). Row1029 counts are measurements, not a triangulation or composition proof. FD2 walk check excludes edge pieces (slides, rails and cuts); binding remains open. No accepted-green loss or new regression candidate. Last independently accepted gate TB197 1023/1023. CP2 491/491; stable 67/17/50, debt1/deferred81; O51 pinned, D7 numeric oracle carried, O52 quality, O50 open, B1 held, B2 unmeasured, O53/HH1/HH2 carried. No V5 or CP3/497/D0/H4 promotion. PR #8 draft/open/unmerged. No local Directional binary execution.

Procedure: entry 2026-11-28T21:09:43Z, resumes 2026-11-28T21:34:13Z and 2026-11-28T21:59:09Z. Latest resume beacon 1d3fc9bd3c9da4f585b4aa8071394fb44ad8b03a. Prior response used premature direct document reads; resume uses recovered verified snapshot. Full start checklist is not independently attested. Temporary snapshot trigger cleanup verified: run 46192617092, event 96762995d032125234e5c06d345f7cb02eb64892, cleanup commit e5091eeac1798ff2d86985a3d0c2a4ef7b37115c, result artifact 15282112389, ZIP SHA-256 04e3214244312807ad1f2516e1a7a6c58be4ef19b9d7361dcaf72f519d422c70. The receipt confirms removal of the exact snapshot trigger and zero PR comment deletions; runtimeExecution=false. No new runtime evidence from cleanup. Closeout: six-document patch SHA-256 `ac40b1d62dc4a8401751bb1d776ec3dc75571b6e6d4469394131a6defe78d0ec`; run `46194857358`, result `15282963075`, applied commit `4d1daf4e7062628105bd812ab59e4181aed0b95c` verified at branch head. Drive staging copy moved to Trash; Library backup retained. Audit: 0 errors; 2 existing size warnings and 3 authorized protected-document changes. TB197 comparator and snapshot were downloaded for reuse. No need for a second snapshot unless semantic authority changes.

## Recommendation

Next `M6-CP3-TB-REV-198`, after formal execution closeout. Independently reopen CB-224 candidate, result, TB197 comparator and frozen FD1–FD4 authority; re-derive the 1030 outcomes, 1023 inherited matches, seven guards and exact fragment coverage and binding evidence. Review the receipt and test premises; do not infer triangulation, source-region composition or production validity. Keep HH1/HH2 and O53 carried. No runtime, repair, production wiring, A3 count/breakpoint changes, sliver deletion, B1/fallback repair, dispatch/veto change or CP3/497/D0/H4 promotion in review.
