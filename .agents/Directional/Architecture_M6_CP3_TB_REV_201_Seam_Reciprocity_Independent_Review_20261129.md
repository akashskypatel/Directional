# M6-CP3-TB-REV-201 — independent seam reciprocity review (2026-11-29 UTC)

## Situation

1061/1061 pinned test cases accepted; 1051 inherited match (783 exact, 267 N1, one N3); 1142 members, 81 deferred. Sphere only. CP2 491/491; stable 67/17/50, debt1. No production or V5/CP3/497/D0/H4 promotion. The review accepts the isolated pinned test gate, not general seam completeness or a production mesh. No runtime, build, product, test, fixture, gate or harness changes.

## Background

Authority: [TB201 execution](Architecture_M6_CP3_TB201_Seam_Reciprocity_Execution_Report_20261129.md), [RT1–RT3 definition](Architecture_M6_CP3_DEFN_P13_A2b_Reciprocal_Trace_Intervals_20261129.md), [exact manifest](gates/Architecture_M6_CP3_CB230_CB231_TB201_Seam_Reciprocity_Exact_Manifest.md), [TB-REV-200](Architecture_M6_CP3_TB_REV_200_Region_Composition_Independent_Review_20261129.md) and its adversarial review. PR #8 stays draft/open.

| Artifact | Independent ZIP SHA-256 | Verified entries |
|---|---|---:|
| Candidate 15307923494, source `2077cd85bd56161ce8609513bdc88aaf5ee89a00` | `74e7ee45a37b239856265b533c6707535ab99b857de6a522aab925a1234fb913` | 28/28 |
| TB200 result 15300512488, source `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d` | `4482cd5a254c804128d5cd4de591fc11569e4570027344dd732bccecc2ae481b` | 2110/2110 |
| TB201 result 15309579314, run 46258542601, job 141332753150 | `69f603c5a82aeafebfbf7731f9ea1de4aa0483a2380babc630f3a14bc9bf560e` | 2130/2130 |
| Review snapshot 15310337703, run 46262599960, source `c81fcac8b6e65a36f2dac9e813f7fc382e1bbf51` | `299f74b192d796f2d39716ce24e4a037655cacec8e6b39f5954af709fe681f9c` | 5984/5984 |

Candidate source archive, both frozen CB diff hashes and six postimages match the linked exact manifest. Source-status evidence empty; compile-only eight targets with GMP/GMPXX. Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Remote comparison: no product/test/harness changes; runtime, validators, parse and mailbox success; compile/drive_apply/noop skipped.

## Assessment

Independent checks: manifest `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`, header + 1051-row prefix byte-identical to prior manifest `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`. Deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` exact 81 tuples. Independent check of full inventories, ledger/log SHA-256, exact filter, one RUN/OK/PASS, command/resource exit, all ledger bindings and membership: 1051 guards + 10 positives; 1061 gated + 81 deferred = 1142. Zero red/skip/missing/abnormal/duplicate/unexpected control; postflight true. Inherited non-hash ledger fields match; 783 exact, 267 N1 elapsed-time-only, 0 N2, one N3 (row 164, six complete projection records, three distinct with multiplicity preserved; ordered remainder equal). No unexplained difference. Rows 1047–1051 match under N1.

| Row | Independent adjudication of frozen guard |
|---|---|
| 1052 | PASS: nonempty certified result on actual sphere support input. |
| 1053 | PASS: independent A2b walk arc-use count, positive shared count, agrees with returned seam cardinality. Cardinality is not an independent set-equality oracle. |
| 1054 | PASS: per-occurrence schedule index and reversed ordinal, exact `breakpoint_source_point` comparison and reciprocal point equality; includes endpoints. |
| 1055 | PASS: repeated result equality. |
| 1056 | PASS: verbatim receipt below; print-only row is not the acceptance oracle. |
| 1057 | PASS: dropped region support; flipped orientation with arc/count/region total unchanged; one changed seam point with unchanged disc; exact refusal reasons, point tamper checks span and ordinal. |
| 1058 | PASS: duplicate positive triangle with same canonical host point must refuse; shared-edge valid control. `RegionQuadSupport.cpp:175–203` counts strict interiors and refuses multiple hits. NN3a discharged on frozen contract. |
| 1059 | PASS: inflated span count mismatch refused before enumeration; `:120–142` checks against baseline and sums exact side counts. |
| 1060 | PASS: charged schedule walks + triangle setup + location work reach the predicted mid-location refusal; default succeeds. Not a boundary-phase exhaustion witness. |
| 1061 | PASS: hardened support matches independent location and disc at every quad vertex; inherited rows 1047–1051 unchanged. |

```text
SphereSeamReciprocity certified=1 seams=18 seamPoints=480 chainedSpanArcs=0
```

**PP1 — non-stable, static seam completeness obligation.** `src/geometry/SeamReciprocityCertificate.cpp:64–73` counts aggregate uses per arc; `:91–123` enumerates supplied schedule-side ranges, without requiring full consumed side count; `:126–143` builds its span inventory solely from supplied schedules and skips allowed counts other than two. If a shared span is absent from both schedules, no independent expected span is enumerated and no missing-span check runs for it. Opposite flags and counts do not prove the two expected region/walk owners. Static finding; no malformed fixture executed. 1053 compares counts, not identity sets; 1057 drops one support, not both schedules or wrong owners. RT1's general exact-consumption statement remains unproved outside the pinned domain. Before production: independent inventory or verified premises; reason-specific omitted-both, wrong-owner, under-consumption tests and valid controls. No change to A2b, A3 counts, breakpoints or corner owner. Do not weaken the semantic contract.

**NN4a:** explicit ordinal enumeration and linear search comparisons now spend budget (`RegionQuadSupport.cpp:223–242`); the pinned validation and mid-location guards pass. Pinned explicit-operation contract accepted; aggregate allocation, integer width, lookup-internal and exact arithmetic complexity unproved. HH2 must freeze checked aggregate resources and a boundary-stage exhaustion control before production. This is a carried obligation, not another stable event.

**Carried:** MM1/MM2 and TB199-KK2 discharged for pinned fixtures. LL4/JJ4/NN1/NN2 and MM3 accepted for pinned map/triangulation; general solve budget JJ4 carried with HH2, JJ5 exact coverage applies to pinned input. NN3a discharged as above, NN4a accepted with HH2 open. NN5 split and MM4 sphere-only honored. II5/OO1 65B isolated pinned certificate accepted; PP1 remains before any production caller. O53 four-sided domain gap (2200 of 2700 undecided; 256 additional fillable and 244 impossible per prior review), HH1 independent per-tuple oracle and HH2 checked aggregate resource bounds carry to domain completion. OO3 assembly falsifiers: 7740−924=6816 interior vertices, 480−2×18=444 seam-interior vertices, plus 12 junctions = 7272; 7270 faces imply 14540 edges for a closed all-quad sphere, chi=2. Valence 3×14 and 5×6 are prior predictions, not measurements of a constructed sphere. OO4 quality census pending. GG3 rail/cut/chained seams unmeasured before Vase; O50 to 65D; O52 quality only, O51 pinned trace witness, D7 optional oracle, B1 held, B2 unmeasured, J6 unexercised. No stable event.

## Recommendation

`M6-CP3-DEFN-P13-A4-FOUR-SIDED-DOMAIN-COMPLETION` only after formal closeout. Definition only; freeze per-tuple admissibility, independent oracle, checked work/size and typed refusal. STOP before CB without proof, oracle or checked resource contract. Falsifiers: wrong tuple acceptance/refusal, lost boundary occurrence, changed A3 count, invalid disc/index/orientation, overflow or excessive allocation. PP1 and composition resource obligations close before production. No successor work.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact hashes above. |
| Decisive claims independently re-derived | Artifacts, membership, inherited comparison, receipt and guards above. |
| Non-vacuity checked | Exact reasons and input controls above; PP1 and HH2 limitations retained. |
| Prior obligations discharged/carried | Explicit dispositions above. |
| Stable accounting | 67/17/50, debt1, deferred81, candidate 15307923494, result 15309579314, 1061 gate only. |
| New candidates/obligations recorded | PP1, non-stable; tracker and RT1 qualification. |
| ORIENTATION currency line | TB-REV-201, 2026-11-29. |
| ORIENTATION §3 / §4 / §7 / §8 | Updated in place. |
| CHANGELOG | Review entry added. |
| ROADMAP | Current gate/next scope updated; no milestone transition. |
| Selector manifest | Acceptance added; no frozen byte changes. |
| LESSONS | Existing lessons on non-vacuity and independent oracles (160, 171); no new rule. |
| Consolidation under CLEAN_UP_POLICY | CB-228/229 reports folded in full; links repaired. |
| Successor frozen | `M6-CP3-DEFN-P13-A4-FOUR-SIDED-DOMAIN-COMPLETION`; falsifiers above. |
| Turn boundary held | Runtime-free; no product/test/selector mutation. |
| review_check.py boundary | Product/selector checks PASS locally; historical ancestry check fails on snapshot. Connector verifies 8b7299b43 is ancestor, all five protected headings preserved. |
| STATUS lifecycle maintained | Entry 2026-11-29T12:27:23Z, IN_PROGRESS; final beacon last. |
| Pushed to origin, branch in sync | Verified push receipt and remote compare (13 exact paths); no local tracking ref in snapshot. |

Procedure: initial policy reads partly truncated; full start checklist and exact tool ledger not attested. Separate harness/wrapper logs not reopened. Drift audit: 0 errors, 4 warnings (authorized protected landing edits; existing orientation size). Apply run 46263607926, receipt 15310598518, log 15310339026; remote path compare PASS. Drive owner trash succeeded. Cleanup run 46263764389, receipt 15310983515, verified ZIP, runtimeExecution=false. Final STATUS is authoritative.
