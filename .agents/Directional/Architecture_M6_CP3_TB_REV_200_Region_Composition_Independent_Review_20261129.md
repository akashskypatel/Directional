# M6-CP3-TB-REV-200 — independent region composition review (2026-11-29 UTC)

## Situation

Accept the **pinned 1051-row test gate**, not a production implementation or general-purpose input certificate. All ten new guards pass. Two static gaps in broader refusal and work-limit coverage remain open. No build, runtime, source, test, fixture, selector or workflow changes occurred during this review.

## Background — exact authority

- Semantic source and executor `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d`; candidate `15299291615`, ZIP `a956dd43149559677fb6bbb93a3cdbad6345ce8ece9bc1680fcdfe78058c9d2e`, 28/28 checks. GMP/GMPXX link evidence; `runtimeExecution=false`; clean candidate source status.
- TB200 [run 46235398631](https://github.com/akashskypatel/Directional/actions/runs/46235398631), runtime job `141260292840`, attempt 1. Result `15300512488`, ZIP `4482cd5a254c804128d5cd4de591fc11569e4570027344dd732bccecc2ae481b`, 2110/2110 checks. Mailbox agrees with event `828d0a3ffb27e07b2e29b9ab8f3be23efca1e10d`, source above and success; compile, drive apply and noop skipped. Comparator `15295435625`, ZIP `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba`, 2090/2090 checks.
- Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Frozen CB228 and CB229 diffs hash `0c48f470664afcee34b497463fd6c3aaf1557792bae2b4e8f8089878ccc1ea24` and `a8b2a7665d2bd7b69700163350249dcb1025fc00deb2f82547f488865bdff6f4`; reverse CB229 then CB228 against packaged source, verify CMake/test preimages, reapply both, zero diff against candidate. Six final source hashes agree with the [exact manifest](gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md). Both test hunks append. No production caller in src; callers are tests.
- Current repository source snapshot `eacf6e6914557a930eefe5ee3ee2c4a283673436`, run `46238875370`, artifact `15300833600`, ZIP `c3253a63523f23b4e2bbc8adf317bb2cd5d4932648e11db79c222a1d24092cf2`, 5972 checks. Connector comparison shows 20 commits ahead, zero behind semantic source; only documentation/control-path differences.

## Assessment — independent evidence

Recompute manifest `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`, 1051 rows. Header plus first 1041 hash `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24` and equal the previous file byte-for-byte. Independently join ledger, filters, raw log hashes, process exit records, one RUN/OK per selected row, and membership tuples (1051 gated = 1041 GUARD + 10 POSITIVE; 81 deferred hash `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`). All pass; zero missing, duplicate, skipped or abnormal. Compare 1041 inherited raw logs: 778 byte-identical, 263 N1 (elapsed test timing only), zero unexplained. Ledger identity fields agree. No accepted-green loss.

| Guard | Independent static adjudication |
|---|---|
| 1042 | `RegionSquareMap.cpp:91–286`: exact j/n side coordinates, equal spacing of pending vertices, rational uniform-neighbour solve; exact positive triangle orientation and strictly increasing side coordinates plus corners. Test rechecks orientation and side ordering. Together with the previously accepted MM3 oriented-disk premise these establish injectivity by degree for the eight inputs. |
| 1043 | Real upstream `NoCornerSides` on genus_two; no genus map or support claim. |
| 1044/1049 | Full result equality on repeat, independent map repeat and support repeat against the maps. |
| 1045 | Receipt hash `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e`; all eight maps built, 116 free vertices, maximum denominator bits 75. Regions 1/7 print 0.000000: test uses exact > 0 and receipt alone converts to double for display. The exact positive magnitude is not printed; no zero-area or quality conclusion. |
| 1046 | Duplicate breakpoint tags preserve triangles/vertices and require BoundaryNotHomeomorphic. Triangle reversal preserves undirected edges and changes the orientation certificate; exact refusal at the triangle. Work limit 1 requires WorkLimitExceeded, but exercises only the early path. |
| 1047 | `RegionQuadSupport.cpp:145–218`: exact barycentric inverse, canonical source point factories, compare corner point from oriented arc, compare each ordinal to breakpoint_source_point. Test calls independent expected-point evaluator and checks all boundary vertices; includes chained-span direction. |
| 1048 | Test enumerates all image hosts with exact orientation and separate barycentric helper; compares canonical point identities. Shared-host count positive. This is shared triangulation image edge/vertex reach, not necessarily original source mesh edge/vertex reach. Does not separately count the two image host types. |
| 1050 | Receipt hash `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f`; eight regions, 7270 quads, 7740 per-region quad vertices, 924 per-region boundary vertices, 912 shared image edge/vertex hosts, 7600 face-interior source points. Counts are sums across regions, not globally unique vertex counts. |
| 1051 | Tampered face-interior breakpoint moved halfway toward successor with map unchanged; refusal must be BoundaryNotConforming at that boundary vertex. Work limit 1 requires WorkLimitExceeded, not evidence of late point-location exhaustion. |

Both receipt hashes rederived from LF-joined raw lines without final LF and match the [execution report](Architecture_M6_CP3_TB200_Region_Composition_Execution_Report_20261129.md). All eight regions were tested. Independent row1040/1050 multiplication gives 1,492,112 triangle–quad-vertex containment checks (max region 253,600); max free solve size 21. Each stage has default work limit 2^30; map charges elimination/back substitution and major loops, locator charges per triangle, per vertex/triangle and boundary point. Neither budget is a wall-time or bit-memory cap; HH2 remains open. The composite is mathematically injective on these certified disks, but the implementation outputs vertices, not explicit curved cell edges or a wired RegionCellComplex. No claim of source-cell orientation or global mesh quality.

### Carried static obligations, not observed runtime regressions

**NN3a (non-stable):** `RegionQuadSupport.cpp:146–174` allows multiple strict-interior hits if the canonical point is identical. A duplicate mapped triangle with positive area and the same source chart/vertices would produce equal points, hence pass that check, whereas NN3 requires a typed refusal for two triangle interiors. On a certified injective oriented-disk image this cannot occur; the pinned gate remains valid. The RC2 contract explicitly covers unequal canonical identities and missing hosts, but does not discharge NN3's extra refusal. Before a production caller, prove the certified map/triangulation pairing and unique strict-interior host contract or implement the typed refusal with an independent witness. Falsifier: duplicate a triangle containing an interior quad vertex while retaining its positive orientation and identical source point; acceptance falsifies general refusal. Missing host and unequal host paths are visible in code but not reason-specific runtime witnesses in this gate. Do not weaken the certificate or silently treat all multiple hits as invalid (shared edges/vertices are valid).

**NN4a (non-stable):** `RegionQuadSupport.cpp:192–207` enumerates ordinals and searches indexed entries without charging every enumeration/search step. An inconsistent large spanCount can expand this loop despite a small certified disc and positive remaining budget. Both limit-1 guards stop early, not within elimination/location/boundary enumeration. On the accepted bounded inputs, the measured sizes and certified schedule limit the work; the broad refusal is not established. Owner: domain completion/resource contract HH2 and composition readiness before production wiring. Falsifier: a mismatched large spanCount or late budget exhaustion that does not return a typed refusal within the documented charged bound. No clamp, count change, fixture adaptation or general performance claim. Resolve input validation and charged operation definition, and prove aggregate resource bounds; do not add unrelated acceleration.

**Disposition:** LL4/JJ4 and NN1/NN2 accepted for pinned map and exact boundary conformity; NN3 shared image identity accepted only for certified inputs, NN3a carried. NN4 explicit bounded stage work demonstrated on pinned inputs; NN4a/HH2 carried. NN5 split honored; MM3 premise and MM4 sphere-only scope preserved; MM1/MM2 and TB199-KK2 remain discharged for pinned witnesses. O53/HH1/HH2 carry to domain completion; II5 to 65B, GG3 before Vase, O50 to 65D, O52 quality only, O51 pinned trace witness, D7 optional independent oracle, B1 held, B2 unmeasured, J6 not exercised. Stable 67/17/50, debt1/deferred81, CP2 491/491. No V5/CP3/497/D0/H4 promotion. No new stable event.

## Recommendation — one frozen successor

`M6-CP3-DEFN-P13-A2B-RECIPROCAL-TRACE-INTERVALS` (65B) only after formal closeout. Definition Review, runtime-free; exact reciprocal interval identity and orientation/order across two region occurrences; preserve A3 counts, breakpoints and corner ownership. Falsifiers: missing reciprocal occurrence, unequal exact endpoints/count, incorrect reversal/order, accepting a mismatched/tampered identity, changed count/breakpoint/corner owner. Stop on missing authority or unresolved owner decision. No production integration or execution. NN3a/NN4a must be closed before a production caller, not folded into this independent 65B experiment. Do not start the successor in this session.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Full and exact 1041 prefix hashes above; no frozen bytes changed. |
| Decisive claims independently re-derived | Archive checks, case join, comparisons, receipt counts, exact diff round trip and source checks above. |
| Non-vacuity checked | Exact positive/orientation, conforming boundary, shared reach and reason-specific tampers above; deeper budget and overlap refusal not proved. |
| Prior obligations discharged/carried | Enumerated in disposition. |
| Stable accounting | 67/17/50, debt1, 81 deferred; candidate 15299291615, result 15300512488, 1051 manifest above. |
| New candidates/obligations recorded | NN3a/NN4a, non-stable, tracker entry; no stable loss. |
| ORIENTATION currency line | TB-REV-200, 2026-11-29 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Gate scope, receipt, next priority, carried gaps updated; stale current composition warnings replaced. |
| CHANGELOG | New entry. |
| ROADMAP | Current gate and next priority updated, no checkpoint transition. |
| Selector manifest | Acceptance entry; no frozen bytes changed. |
| LESSONS | Existing evidence/scope and non-vacuity rules apply; no new lesson. |
| Consolidation under CLEAN_UP_POLICY | Current comparator and composition authority retained. Removed superseded TB191/192 orientation preamble; its durable facts are retained in the TB-REV-191 adversarial review and A2a arrival DEFN (plus §4/§7 and tracker). Historical retirements not re-audited without Git history. |
| Successor frozen | 65B; scope and falsifiers above. |
| Turn boundary held | Runtime-free, docs only. |
| review_check.py boundary | No product or selector mutation; every frozen selector matches snapshot baseline. Four historic-baseline checks FAIL because source archive lacks commit 8b7299b43 and ancestry. All durable headings from verified current snapshot retained; full history audit not claimed. |
| STATUS lifecycle maintained | Entry published, final beacon required after successful patch application and hygiene. |
| Pushed to origin, branch in sync | Verify exact patch workflow push and connector branch head before final beacon. Local snapshot has no remote-tracking ref. |

**Documentation audit:** Initial patch exceeded the orientation size error threshold (48913 bytes; prior 47694). The follow-up removes the redundant historical preamble, with facts retained in the two owning records, and shortens repeated NN3a/NN4a prose. Protected landing-file edits are authorized by the owner for this turn; no policy, definition or selector change. Historical ancestry checks remain unavailable in the snapshot. Initial navigation/policy reads preceded the entry beacon and the timer began after initial retrieval; full start checklist and tool-call total are not independently attested. First closeout patch run 46239745986, result 15301911190, verified applied commit 293d1a682bcd3fa112255f7de8b1747f90d3b05a.
