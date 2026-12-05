# M6-CP3-TB-REV-199R — independent scheduled breakpoint fraction witness review (2026-11-29 UTC)

## Situation

**Accept the pinned 1041-row test gate.** TB199-KK2 is discharged as a non-stable test-authority defect. The review independently checked the frozen candidate, exact execution, selector prefix, raw evidence and correction. This does not accept production, M6-CP3/497/D0/H4, V5 or a source-region composition. No Directional runtime, build, product or test change occurred in this review.

## Background — immutable authority

| Item | Identity and independent check |
|---|---|
| Current branch snapshot | `66c68ff0f668973dd43d226968a1c88324212b6c`; run `46226243389`, job `141231881721`, artifact `15296321252`; ZIP SHA-256 `770e5c5fcd045170221adbbcea88277eeb876817a505a4c5609bedc6ce4bde2a`; source tar SHA-256 `9b4906074cac19573b9b8695283b78b4fcb75d8e00d003e2e6c8cef453e6dd7e`; 5959/5959 checks. GitHub comparison confirms semantic source is an ancestor, 19 commits ahead and zero behind, no product, test, fixture, build, gate, harness or workflow change. |
| CB-227 | Candidate `15293702950`, compile run `46221004574`, job `141215585854`; source and executor `884d644f29e2f1529b7e4f8b971835921f941b1f`. ZIP `e6cc10c88ed43f6476653d177c0ad999d1a92a4af85cf3673eabc32b8b2227f1`; 28/28 checks; manifest `41b8fa5faf7fea434e0671f659ad173ce9d15fab299c445fd6f407b9df1ed33a`; source archive `8ce25cd12c8802c9a51ced553a966a7a103ee41e2dd6bcdee8645e27c4d09b76`. Build and preflight exit 0; five source-status receipts empty; runtimeExecution=false; GMP/GMPXX linked. |
| TB198 comparator | `15281799637`, ZIP `a497c365b5226193430667935389897a957a29234fdeda1d0f26871921061620`, 2068/2068 checks; 1030 PASS. |
| TB199 comparator | `15290977872`, ZIP `a496b4c3db0b6980ac8a11c398ed535ccbc1a2af453d15337808eb4fd663095d`, 2090/2090 checks; 1040 PASS, row1033 RED. |
| TB199R result | `15295435625`, ZIP `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba`, 2090/2090 checks. Run `46222669019`, runtime job `141220793293` success; mailbox key `m6-cp3-tb199r-exec`, dispatch commit `e6cad37177f1cfdfb29dc9732729af9304ef6015`; request hash `afd36e1a6ad09bff909a02df9e0c20bc4c4522a2c418bee25849e12da90f8fc1`. Both validation jobs, parse and mailbox publication succeeded; compile, drive_apply and noop skipped. Execution boundary: source and candidate match, postflight=true, configure/compile/relink/benchmark=false, exit=0. |

Authority: [execution report](Architecture_M6_CP3_TB199R_Breakpoint_Fraction_Witness_Execution_Report_20261129.md), [CB-227 record](Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Code_Build_Record_20261129.md), [exact manifest](gates/Architecture_M6_CP3_CB227_TB199R_Breakpoint_Fraction_Witness_Exact_Manifest.md), [MM1–MM4](Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md). All hashes are SHA-256 unless specified otherwise.

## Assessment

### Gate identity and comparisons

The 1041-row manifest hashes to `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`. Its header and first 1030 rows are byte-identical to the accepted TB198 manifest (`af860db7ef04a17ce93a3d523f2b1488c104a2f698bcf3ca04d0d0317852d4f2`). Deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. For all 3112 records across the three archives, independently joined row, kind, identity, test, binary, log hash, exact selected filter and resource command/exit. All current rows executed once, none missing, abnormal, skipped, duplicated or RED. 1031 guards + 10 positive rows; exactly 1122 unique members (1041 gated + 81 deferred), 0 unexplained results. Membership equals the manifest plus deferred ledger, not only the count.

| Comparison | Rows | Exact | N1 | N2 | N3 | Unexplained |
|---|---:|---:|---:|---:|---:|---:|
| TB198 → TB199 (calibration) | 1030 | 584 | 442 | 0 | 4 | 0 |
| TB198 → TB199R | 1030 | 778 | 252 | 0 | 0 | 0 |
| TB199 → TB199R (all except 1033) | 1040 | 577 | 459 | 0 | 4 | 0 |
| TB199 → TB199R (new rows except 1033; subset) | 10 | 1 | 9 | 0 | 0 | 0 |

N1 changes only elapsed GoogleTest timing fields; N2 normalizes line endings; N3 compares complete region-support-projection diagnostic records as a multiset with identical multiplicity and identical ordered non-record remainder. N3 rows 164, 172, 174, 176. All compared non-log-hash ledger fields equal. No accepted-green loss. The row1033 diagnostic prefix is byte-identical (`c19c512347aa620c5673bacfc3b6b1375b71dde2013455301754a9c7d5d6ffd0`); only the two count failures and expected test-result records change. No new coordinate mismatch.

### TB199-KK2, MM1–MM2 — discharged for the pinned fixtures

The frozen diff hashes to `1dd7af1a2d55305775982e8a46c7b008dcd81bd0355e46e3755697bc1a10a71c`; 6058 bytes, +58/−19. Reverse application to the packaged test yields `50388b549f2df3139f16dd87bf22efa05d47968178ba81e6be8afcb11c90b2ec`; reapplication yields `383f2e3d21ddf8b3bfb96e550462be281c4236045e81d9da8450943a156162df`. Both checks pass. The single hunk changes row1033's comment and body only. Static review reads the packaged source, not a proposed patch in isolation.

- For each of the two fixture runs, row1033 visits every scheduled span and every ordinal from zero through the exact count. Missing baseline, missing location, out-of-range support, unsupported carrier, wrong result type or invalid fraction fails. On a face carrier it retains the exact three-coordinate barycentric fraction comparison. On an edge carrier it compares the exact edge parameter against start + fraction × (end − start), with the existing carrier-coordinate reader. No unsupported carrier is silently ignored. Failure text identifies fixture, span, ordinal and carrier.
- Both fixtures require positive total reach. The prescribed sphere also requires positive face reach and positive non-midpoint interior reach. Genus_two requires zero reached face ordinals and positive edge reach. Actual numerical per-fixture ordinal counts are not printed; do not invent them. Row1029's 244 whole-face fragments, row1031's exact partition and row1035's 184 edge-piece occurrences corroborate the genus premise; row1024 checks all scheduled ordinals and carrier order. The baseline binding validator checks the oriented path against the published schedule support. MM2 explicitly replaces the earlier proposed duplicate topology-to-schedule enumeration inside row1033 with these existing checks. That is the frozen authority; this is not independent numerical coverage beyond those witnesses.
- Non-vacuity: row1034 selects an actual sphere span with a face-supported interior non-midpoint ordinal, confirms the actual fraction, applies the symmetric warp 3t²−2t³ that preserves ends, midpoint, order and reversal, and must reject the moved point. The unchanged PASS proves that a fraction error can fail the oracle. Row1032 rejects a duplicate half-face (KK1); row1036 rejects a duplicate counted occurrence (KK3). All four controls, including 1031 and 1035, pass unchanged. A missing sphere witness, genus face reach, wrong fraction or missing ordinal still fails. No additional edge-specific synthetic mutant was frozen or executed in this review.

The old RED was a test premise error, not a demonstrated interpolation defect. The correction preserves the intended positive witness and adds exact edge checks. The isolated fill-domain and triangulation tests are accepted only on the pinned inputs. No stable event is created.

### LL3/MM3 — pinned sphere triangulation premise

Rows 1037–1041 pass unchanged: all eight sphere regions, typed genus refusal (`NoCornerSides`), repeated triangulation equality, receipt and work-limit refusal. Recomputed row1040: the eight receipt lines are identical to TB199, SHA-256 `ec4bb90c7ebfde2b660b4d3e4aae6b24cd9fdf7ed9ad8a75eebbfefc43e85148` (LF joins, no trailing LF). 1336 triangles, 1236 region-local vertices (not globally unique), 116 interior vertices, 26 midpoint splits by region (0, 12, 0, 0, 0, 3, 0, 11), zero same-side and 116 different-side dividing edges. A dividing edge is an interior edge with two boundary endpoints. The measured splits show the same-side rejection premise is not hypothetical. The topological condition for the weakly convex boundary map is accepted for these regions; actual injective composition also requires the homeomorphic boundary map, exact solve and orientation checks. No composition has been run or proved. The defensive `DividingEdgeOnOneSide` check has no separately frozen honest negative witness under the split construction.

### Carried obligations

| Obligation | Disposition and owner |
|---|---|
| KK1/KK3, LL1/LL2, MM1/MM2, TB199-KK2 | Pinned partition, occurrence, and corrected fraction tests accepted; old fixture-scope error discharged; no general theorem or production claim. |
| LL3, MM3 | Pinned split/triangulation premise accepted. Actual map and bounded exact solve remain with composition. |
| LL4, JJ4, MM4, DD5/ED4 | Next definition: exact square boundary positions, exact uniform solve under a work budget, certified oriented disc premise, exact location and orientation; sphere only. Later production binding remains open. |
| LL5, D7, O51 | Receipt limits retained; O51 accepted for pinned trace ownership; D7 independent exact numeric derivation still carried, not a corners/composition precondition. |
| O53, HH1, HH2 | Domain completion definition; 2200 of 2700 tuples undecided, 256 fillable beyond UC4, 244 impossible. Independent per-input oracle and arithmetic/resource limit; HH2 before unbounded caller. |
| II5, GG3 | Reciprocal 65B before production disc; rail/cut corners before Vase. |
| O52, O50, B1, B2, J6 | O52 equal-side slivers remain quality only; O50 duplicate removal open; B1 fallback held per DESIGN §5.2; B2 off-gate cause unproved; J6 unexercised. Owners and veto unchanged. |

Stable 67 events / 17 categories / 50 recurrences; debt 1, deferred 81. CP2 491/491. Gate authority now TB199R 1041/1041; checkpoint remains M6-CP3. No V5/497/D0/H4 promotion.

## Recommendation

Freeze one successor only: `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION` (definition only, sphere only). The successor name is assigned to the already authorized prose step. It must define LL4 square corners, j/n_k boundary breakpoints and even spacing inside each interval; JJ4/MM3 exact uniform-weight rational solve under explicit work budget; exact location of CB-222 quad vertices in source-region triangles with face-barycentric support; exact orientation checks. Stop on missing/non-homeomorphic boundary, same-side dividing edge, singular or over-budget solve, missing or ambiguous location (except certified shared support equivalence), nonpositive orientation or any failure of the eight pinned sphere regions. Genus_two is refused upstream. The successor freezes its detailed falsifiers before a separately authorized implementation and artifact gate. No successor work in this review. Preserve A3 counts, breakpoints, corner ownership, slivers, B1/fallback, dispatch and veto. No promotion.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact 1030 prefix and 1041 manifest hashes above; no bytes changed. |
| Decisive claims independently re-derived | 3112 manifest/log/resource joins, 1122 membership, all comparisons, exact diff reverse/reapply, source ancestry, row1033 assertions and row1040 arithmetic. |
| Non-vacuity checked | Positive fixture-specific carrier/ordinal reach, exact fractions, warp and partition/occurrence negative witnesses; no inferred numeric census. |
| Prior obligations discharged/carried | Table above, including LL1–LL5, MM1–MM4, KK1–KK3, HH1/HH2, JJ4, ED4, DD5, II5, GG3, O50/O51/O52/O53, D7, B1/B2 and J6. |
| Stable accounting | 67/17/50, debt1/deferred81, pinned 1041/1041 accepted; CP2 491/491. |
| New candidates/obligations recorded | None; TB199-KK2 discharged in tracker, existing obligations carried. |
| ORIENTATION currency line | TB-REV-199R, 2026-11-29 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Updated gate, witnesses, next priority and resolved premise. |
| CHANGELOG | One independent review entry added. |
| ROADMAP | Current pinned gate and next scope updated; no checkpoint transition. |
| Selector manifest | Additive acceptance entry; no frozen selector or gate changes. |
| LESSONS | Existing **The oracle may be correct for only one path or witness class** and **A negative witness must assert that the old oracle accepts the input and the new oracle rejects it, for the specific reason** apply. No new duplicate rule. |
| Consolidation under CLEAN_UP_POLICY | Execution-pending report folded verbatim and indexed in [volume D3](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb199r-folded-execution-pending-record). TB199R execution, TB199 RED, prior accepted comparator and frozen lineage retained as live evidence. |
| Successor frozen | `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION`; scope, falsifiers and stop rules above; no successor execution. |
| Turn boundary held | Runtime-free; documentation only, no product/test/fixture/selector/harness/build/workflow mutation. |
| review_check.py boundary | Snapshot-only local Git baseline lacks historical rewrite commit; separate remote source ancestry, exact staged paths, durable heading preservation, selector/manifest and apply checks. Boundary tool exit 1 on unavailable historical-object checks; no claim of full historical audit. |
| STATUS lifecycle maintained | Entry IN_PROGRESS 2026-11-29T04:45:38Z. Root STATUS controls formal completion; final direct write only after verified closeout and cleanup. |
| Pushed to origin, branch in sync | Remote dispatcher apply and branch comparison required before final beacon; no origin-tracking ref in synthetic snapshot. |

Procedural limitations: the initial navigation/policy reads preceded the entry beacon; the timer was started after initial retrieval. The full start checklist was not independently attested. These limitations do not substitute for or invalidate the measured artifact evidence. No product repair or successor execution.
