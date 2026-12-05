# TB-REV-203R — independent resource overflow witness review (2026-11-30 UTC)

## Situation

Accept all 1082 cases of the frozen test gate. TB203-SS1 is discharged for the isolated multiplication guard. The prior 1072-case acceptance remains intact. This does not approve production use, geometric validity, a quality tier, or V5/CP3/497/D0/H4 promotion. CP2 remains 491/491; stable regression accounting remains 67 events, 17 categories, 50 recurrences, one produced-witness debt and 81 deferred cases.

## Background — immutable authority

| Archive | ID | ZIP SHA-256 | Internal checks |
|---|---:|---|---:|
| CB-237 candidate | 15349626815 | `6baab3fc2e56fb78e3c35848d5765d4435ec77736eef757a24eb021109cc7543` | 28/28 |
| CB-236 comparator candidate | 15335445782 | `d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d` | 28/28 |
| TB203R result | 15352096042 | `908f7815dc7946de4523c3fa31d4362e807afcd15641bbe44b998aa8d979c085` | 2172/2172 |
| TB203 comparator | 15337362463 | `374a324c971f3277bb207fba82d4650e7e9d0c4a8ab83d2fdeee0031b319a9e3` | 2172/2172 |

CB-237 source/executor `a1317bb3b4158286937ef64e847a819cb9b27122`, build run 46358922112, eight compile targets, GMP/GMPXX, `runtimeExecution=false`. Root manifest `5b5048a71dc9f6b228e8f7726069d8bf0e2959a007425fb7cfe7f199957d4d76`; source archive `7454e7708ef4bd56a3907956fb32cb824171cda7f4129a57789976820ae73e46`. Comparator source `e52f327cff10df2b1d5f58705e6fc556259ab375`, archive `31b67bd57bc23c081b80c29b253cc9ec1634c682b79b0f11c289cbe714d7d152`. Exact [CB-237 manifest](gates/Architecture_M6_CP3_CB237_TB203R_Resource_Overflow_Witness_Exact_Manifest.md), [execution report](Architecture_M6_CP3_TB203R_Resource_Overflow_Witness_Execution_Report_20261130.md), [previous independent review](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md) and [adversarial review](Architecture_M6_CP3_TB_REV_203_Adversarial_Review_20261130.md) govern this review.

TB203R run 46362200898, job 141659819792, event `2889519a3f5ade9065e9aa2da26f8f0f69684187`, request SHA-256 `25b6569fc8eafee0d8312893de577ce5a69c1d51add6f3b677a0f6e26df54b0b`. Immutable mailbox attempt 1, schema validators, parser, runtime and publisher report success. Other workload jobs skipped. Wrapper log SHA-256 `6056b0df6c902ac80623d80be02b0dcbf7e60869c1e4628ffb5e5005adbdfed0`; harness exit 0, start 05:50:24Z, finish 06:13:17Z. Result boundary records no configure, compile, relink or benchmark and no RED, missing, skipped, abnormal, duplicate or unexpected cases.

## Assessment

Recompute the gate hash from the exact manifest: `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`. The first 1072 rows including header are byte-identical to accepted TB202R, hash `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7`. Deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Both result ledgers contain 1082 unique row IDs, identities and binary/test pairs, match all frozen entries, and report one exact selected/run/passed test per row and exit zero. Recomputed each log hash and matched each time receipt to its binary/filter and exit. Membership is byte-identical between results, 1163 unique pairs, 1082 gated plus exactly the 81 deferred pairs.

All 1081 unchanged rows match: 566 exact, 513 N1, zero N2 and two N3-only (172 and 174). N1 removes only elapsed times on GoogleTest status lines; N2 converts CRLF to LF; N3 compares complete projection diagnostic records as a multiset and preserves the order of all other bytes. Both unchanged sets contain 3624 projection records. No other log difference is accepted. Row 1080 PASS is a separate corrected witness.

| Receipt row | Lines | SHA-256 (exact selected lines with terminal LF, equal in both packages) |
|---:|---:|---|
| 1045 | 8 | `8bb7fefeb044864a99558967a0253f394d745df83c3a137e472dde119b8e709b` |
| 1050 | 8 | `8a1af04e927734bb3304afd05e20d05b28b68fc3d5232a88634065f99018cfa3` |
| 1056 | 1 | `31c4778205aa3b7c3b56e8f4152baabf641b5f2e15269722394d8669596450f2` |
| 1067 | 1 | `e48514038e2d9c387e01fd90877ab1bd7ee74ee4641ec49b0b43d10e232ed53a` |
| 1072 | 1 | `afe030d8ad8211e90b1376dbcd99f7af630beb26e32170d16ac3e8aa3522e913` |

### TT1 / SS1 — non-vacuity

The two verified candidate source archives differ only in `tests/SurfaceCellTracingDisplayTests.cpp` across 502 inspected files in src/include/tests/benchmarks/cmake/external/python/tutorial. Frozen diff SHA-256 `bf9f92857d518223eb339baf3f2eb5be6f606d33f44b2210d32eb97dad499701`, 4103 bytes; forward apply check against CB-236 and reverse check against CB-237 passed. Exact test preimage `0039db92a4d5c3c035337b73f9ce5e8f1aedf30eda991b8de9f1f40e929fbfc9`; postimage `b583f60563b39663a4dd467622a4826e9103c1022741c62900e9a1630d6a1559`. The identity and earlier boundary-addition, aggregate and conversion cases remain.

The old witness overflowed the boundary sum before multiplication. The corrected direct call uses four equal sides k = 2^(digits/2). On this 64-bit target k = 2^32; the test asserts positive k, representable 4k+2, even 4k, and k > maximum/k. In `QuadAssemblyResourceAdmission.cpp:77–101` the boundary addition and parity checks pass, then the product at lines 88–89 is 2^64 and the checked multiply at lines 18–21 refuses. If that guard is removed, unsigned multiplication wraps to zero; later vertices = 2k+1 and embedded coordinate slots = 4k+2 both fit, and the function returns demand instead of CountOverflow. The assertion then fails. This is a static counterfactual, not an executed mutation test. Row 1080 executed PASS and no precondition failed. Discharge SS1 and accept HR3 at the isolated logical resource-count unit. No claim of all allocation or byte bounds.

### TT2 / TT3 — scope and timing

The public disc quadrangulation entry caps each side at 2^16 (`FourSidedDiscQuadrangulation.h` and the entry validation). Thus the largest equal-side product there is 2^32 on 64-bit. The direct unit call is necessary to exercise this overflow. The aggregate admission still has no production pipeline caller; HH2 remains open. The first 65D caller must admit the aggregate before any dependent allocation, and its TB must record per-row timings on the 27 sphere rows. A dependent allocation before successful admission or absent typed refusal falsifies that obligation.

Wall-time sum (seconds): all 1082 rows 2341.30 → 1362.32 (−41.81%); accepted prefix 2134.77 → 1246.29; CP2 358.60 → 201.83; rows 492–1015 985.55 → 573.48; 1016–1041 190.50 → 114.54; 1042–1072 600.12 → 356.44; 1073–1082 206.53 → 116.03. Peak RSS 91276 → 91128 KiB, both row 899. Separate uncontrolled hosted runners. The earlier +62.03% observation is not reproduced here; neither observation establishes a product regression or speedup. No stable accounting change.

### Carried obligations

HR1/RR2/PP1 (1073–1077) and HR2/RR1 (1078) retain pinned credit, with exact span binding still governed by the baseline validator and no chained sphere spans. HR3 (1079–1082) accepted at isolated logical resource counts; TT1/SS1 discharged, TT2 scope confirmed, TT3/HH2 carried to 65D. RR4 uniqueness checked. NN3a/NN4a accepted on frozen contracts. OO3: V7272/E14540/F7270, Euler characteristic 2, one component, valences 3:14/4:7252/5:6. OO4/RR3 still open: three intersection issue records and one non-positive source-normal dot product, not necessarily four distinct faces. No geometric validity or Certified/D1 tier claim. O53/HH1 to domain completion; GG3 chained-span refusal and boundary-phase budget control before Vase; O50 duplicate removal, O51 pinned, O52 quality; D7 numerical oracle not a precondition; B1 held, B2 unmeasured, J6 unexercised, Vase and O41/switch unchanged. No unrelated repair.

## Recommendation — successor only after formal closeout

`M6-CP3-DEFN-P13-SPHERE-QUALITY-CENSUS` (OO4/RR3), definition only. Freeze a diagnostic CB/TB/REV to identify exact offending face pairs and regions and the reporting intra-face or inter-face predicate. Classify under DESIGN §2.1 item 10 and ask the owner the Certified-vs-D1 question after the census. Stop if an issue cannot be bound to its exact face/pair and region, or classification requires changing a predicate or owner policy. Do not change the pinned witness or decide the tier. After that, 65D option-off then separate flip, HH2/TT3, O53/HH1, GG3, Vase, O50, O41/switch in that order. No successor work in this review.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 1072-row `bf77e4e0…cce7`; 1082-row `4ee8019f…c455`; byte-identical prefix. |
| Decisive claims independently re-derived | Four archives, 4400 internal checks; all rows, membership, log comparisons, receipts, timing and source/test difference. |
| Non-vacuity checked | SS1 direct multiply discrimination by static counterfactual; prior pinned witnesses unchanged. |
| Prior obligations discharged/carried | Listed above with owners and boundaries; no universal production claim. |
| Stable accounting | 67/17/50, debt1, deferred81; CP2 491/491; pinned TB203R 1082/1082 accepted. |
| New candidates/obligations recorded | None new; SS1 discharged, HH2/TT3, OO4/RR3 and timing observation carried. Tracker updated. |
| ORIENTATION currency line | TB-REV-203R 2026-11-30. |
| ORIENTATION §3 / §4 / §7 / §8 | Current gate, witness scope, successor and superseded SS1 disposition updated. |
| CHANGELOG | Entry added. |
| ROADMAP | Current gate and successor updated; no milestone advancement. |
| Selector manifest | Additive acceptance entry, no selector bytes changed. |
| LESSONS | Existing Witnesses, tests, and independent oracles: **An overflow witness must defeat every earlier checked step, or it tests the wrong guard.** No new pattern. |
| Consolidation under CLEAN_UP_POLICY | Current navigation and duplicate live gate claims updated in place. Prior CB237, TB203, TB203R and both TB-REV-203 records are load-bearing exact manifest/comparator/correction authority; retain. No destructive historical fold without a complete live-reference and retention audit. |
| Successor frozen | One definition turn above; falsifiers stated. No definition work started. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/harness/workflow edits. |
| review_check.py boundary | Local exact snapshot has no repository history: exit 1 on missing rewrite baseline and three baseline blobs. Code/selector checks pass. GitHub comparison confirms rewrite base `8b7299b43764a6ba3444e5bc774a2f1b65e99731` is ancestor of exact snapshot `eaa30cfca29ac82e17e5235517c084d67c384687` (behind 0). Compared protected headings against the exact entry snapshot: handoff 4/4, orientation 1/1, tracker 0/0. This is not a full historical checker pass. |
| `STATUS` lifecycle maintained | Entry beacon published for M6-CP3-TB-REV-203R, original start 2026-11-30T06:38:22Z; closeout beacon after repository transport and cleanup only. |
| Pushed to origin, branch in sync | GitHub Web uses verified snapshot/dispatcher patch application, not a local origin checkout. Publication and remote verification are separate closeout actions; do not infer success from this prepared report. |
