# M6-CP3-TB-REV-198 — independent region fill-domain review (2026-11-28 UTC)

## Situation

Accept the pinned TB198 test gate, not a general geometric partition theorem or a production output. The current review is runtime-free. Root STATUS governs formal completion; no successor execution is authorized in this turn.

## Background — immutable authority

| Artifact | Identity | ZIP SHA-256 | Internal manifest |
|---|---|---|---:|
| Source snapshot | 15284250644; run 46196386760 | `d3865c8561203aa40b1c86d2fda8aa60db5b8f5b572e421d38ea2d4e0ef7c17e` | 5941/5941 |
| CB-224 package | 15280787125; run 46188426309 | `04ac9be71c48ba3744385f8af37133e1162bcb9261907d8879f03726e73710bc` | 28/28 |
| TB198 result | 15281799637; run 46192416191 | `a497c365b5226193430667935389897a957a29234fdeda1d0f26871921061620` | 2068/2068 |
| TB197 comparator | 15273792349; run 46169698911 | `ec69e6fc861137ddaa460a1e394bcb270587107bc01fb1caa4019fde41f38ee0` | 2054/2054 |

Snapshot source `f6f1f271164b29903b204cafbbf72aba0509c2bb`. Package source `69cadbe1779d94fd44d1f8a93c019ce9033416ec`; packaged source archive `02a99f5541c41380655a41870d33fe44ab06bfa31b53aca56e7a3d06982d8b85`. All 426 product/test/build/benchmark files in the package and snapshot are byte-identical, with identical path inventory. Exact CB-224 and CB-223 diffs reverse-apply and reapply in sequence; all frozen file preimages/postimages match. GMP and GMPXX link evidence, eight compiled targets, clean final source status and runtimeExecution=false checked. No production callers found.

## Assessment

- Frozen 1030-row manifest SHA-256 `af860db7ef04a17ce93a3d523f2b1488c104a2f698bcf3ca04d0d0317852d4f2`; first 1023 rows plus header byte-identical to comparator `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`. Deferred v5 SHA `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`.
- All 1030 rows: independent join of manifest and ledger, raw SHA, one matching RUN/OK/PASSED, exact binary/filter and resource exit 0; no skipped/failed/missing/duplicate. All 1023 inherited ledger fields except log hash equal. 791 exact; 232 equal after only elapsed GoogleTest fields normalize; no CRLF or record-order normalization needed. 1111 unique membership rows exactly match gated 1030 and deferred 81. Peak recorded RSS 91172 KiB; not a controlled performance measure.
- Boundary JSON matches candidate/source, planned/executed/passed 1030; failure counters zero, postflight true, exit 0; compile/relink/configure/benchmark false. Ledger SHA `7fdf231f5bfdb9e432db524848ef8ece4df4a260f48fa0160d312ad68e97c5dd`; membership SHA `af7d64464848c74027b361a36c97f7d36778915896b3508d93748cf8ae1aeab7`.

### New guards (static non-vacuity and measured PASS)

| Row | Evidence and limitation |
|---|---|
| 1024 | Nonempty plan and support; every ordinal, endpoint, exact carrier, order, reversal and independent edge formula. KK2: face fraction not independently pinned. |
| 1025 | Unknown span and out-of-range ordinals plus unreadable location typed refusals. |
| 1026 | Both fixture builds require produced domains, not an equal failure. |
| 1027 | Independent exact barycentric reconstruction, positive simple rings and exact area sum per source face. KK1: sum is not a partition proof alone. |
| 1028 | Region face sets and directed face-piece sets match. KK3: set equality loses multiplicity; edge pieces excluded. |
| 1029 | Receipt measured, not an assertion; both built=1, counts sum independently. |
| 1030 | Repeated domain results equal; row1026 supplies positive build evidence. |

Verbatim row1029:

```text
SphereRegionFillFragments built=1 regions=8 fragments=294 perRegion=53,32,16,46,16,46,53,32 zeroArea=0 collinear=0 slideTouching=20 faceInteriorWalkNodes=0
GenusRegionFillFragments built=1 regions=14 fragments=244 perRegion=36,36,42,12,12,42,4,28,4,4,4,4,4,12 zeroArea=0 collinear=0 slideTouching=0 faceInteriorWalkNodes=0
```

### Independent source and oracle findings

FD1 implementation at `src/geometry/GlobalConformityBaseline.cpp:868–915` computes the exact affine barycentric/edge expression, checks range, and uses canonical factories. KK2 (non-stable): row1024 at `tests/SurfaceCellTracingDisplayTests.cpp:997–1046` reconstructs the fraction and tests strict order but only compares the prescribed fraction independently for edge support. A hypothetical face-only warp t→3t²−2t³ preserves endpoints, order, and reversal but is not affine. This is a static counterexample to oracle completeness, not a measured mutant or a defect in the actual interpolation. Require independent fraction equality including non-midpoint face witnesses before binding.

FD2 builder at `src/geometry/RegionFillFragments.cpp:130–270` creates exact edges, checks crossings and same rays, and enumerates directed halfedge successor cycles. On a certified connected planar subdivision with proper boundary intervals and no degeneracy, opposite directed incidences and bounded oriented face cycles give partition coverage. The test does not separately establish that premise on arbitrary input. KK1 (non-stable): row1027 at `tests/SurfaceCellTracingDisplayTests.cpp:1240–1285` checks each simple positive ring and total area. In the unit barycentric triangle, two copies of ring [(0,0),(1,0),(0,1/2)] each have twice-area 1/2; the sum is 1 but half the face is uncovered. Require independent exact segment splitting, opposite interior incidence, once-only exterior coverage and no crossing/overlap; no drop of the existing area/simple-ring checks. Do not infer duplicate fragments actually occurred.

KK3 (non-stable): row1028 at `tests/SurfaceCellTracingDisplayTests.cpp:1290–1349` compares directed face-piece sets, so repeated occurrences may collapse. Edge pieces (slides, rails, cuts) are expressly excluded; no full boundary-binding proof. Require counted, oriented occurrences and exact correspondence with the planned walk and A3 breakpoints, including edge pieces. No observed product RED; the frozen FD1–FD2 assertions all pass. The general coverage wording of FD2 is corrected in its definition without weakening the requirement. JJ5 strengthened by KK1. Existing lessons: Gate membership is the proof boundary; Partition and relation assertions must check structure; Compile, runtime, and acceptance are independent evidence.

### Carry forward

JJ1/HH1 independent domain membership and O53 (256 fillable beyond UC4, 244 impossible, 2200 undecided) to domain completion; HH2 aggregate arithmetic/resource refusal before any unbounded caller. JJ2 no single-side triangle and KK1–KK3 to triangulation/binding. JJ3 A3 evaluator accepted for pinned tests, O50 duplicate retirement to 65D. JJ4 exact per-region composition with work budget remains separate. ED4 certified oriented-disc premise retained; II5 reciprocal trace intervals 65B before produced disc. GG/CR/FF/DD pinned scope unchanged; GG3 rail/cut corners before Vase; UC2 owner override retained. O51 pinned; D7 exact numeric oracle carried, not a precondition; O52 quality M7/O23; B1 held, B2/V5 unmeasured; row971 measured contract discharged; J6 not exercised; O42/O43, S4/S6/S7/W6, chain switch, parameter deletion → V3b → R1 → O48 and CB-207D held. CP2 491/491, stable 67/17/50, debt1/deferred81; no CP3/497/D0/H4/V5/production promotion.

## Recommendation — exactly one successor, not started

```text
NEXT_TURN: M6-CP3-DEFN-P13-A4-DISC-FILL-TRIANGULATION
Owner: Definition only, runtime-free. A4D2 part 3 and A4D3 source-domain triangulation and boundary binding; no composition, production wiring or build.
Authority: Architecture_M6_CP3_TB_REV_198_Region_Fill_Domain_Independent_Review_20261128.md; fill-domain DEFN FD1–FD4; A4D1–A4D5; DESIGN §3, §4.8, §4.9, §5.1, §6.3, §7.4; JJ2–JJ5.
Freeze a bounded CB and independent falsifiers: KK1 exact per-face partition (no overlap, holes or duplicate rings; exact oriented segment incidence and outer triangle coverage); KK2 evaluate each exact face-piece fraction against the scheduled numerator/denominator, including an interior non-midpoint; KK3 compare directed occurrences with multiplicity, bind all edge pieces (slides/rails/cuts) and every A3 breakpoint once, preserve reciprocal order and ownership. Retain orientation, source component/sheet, disk certificate, positive triangles and no triangle with all three vertices on one logical square side (JJ2). Define a typed refusal and checked resource limit. Negative witnesses must fail for the intended reason, including duplicate half-face with equal total area and symmetric monotone wrong interpolation.
STOP on missing source authority, unproved partition/identity/disk premise, missing owner decision, changed A3 count or breakpoint, lost or duplicate occurrence, wrong orientation/sheet or unbounded work. Do not adapt tests to invalid output.
Later only: region composition (exact uniform solve and work budget, JJ4) -> 65B (II5) -> four-sided domain completion (O53/HH1/HH2) -> sphere region construction -> rail/cut corners -> Vase -> 65D (O50) -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 1023 prefix exact; manifest and deferred hashes above. |
| Decisive claims independently re-derived | 1030 row and resource joins, 1023 log comparisons, 1111 membership, row1029 totals, 426-file census, frozen patch pre/postimages. |
| Non-vacuity checked | Rows1024–1030 and KK1–KK3 above. No mutant execution. |
| Prior obligations discharged/carried | JJ1–JJ5, HH1/HH2, O53/O50, ED4/II5 and other obligations above. |
| Stable accounting | 67/17/50, debt1/deferred81; pinned test gate 1030, CP2 491/491. |
| New candidates/obligations recorded | KK1–KK3 non-stable, tracker and successor; no stable event. |
| ORIENTATION currency line | TB-REV-198, 2026-11-28 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Gate, witness, open priority updated; existing partition-oracle pattern applies. |
| CHANGELOG | One review entry. |
| ROADMAP | Current test authority and successor; no checkpoint transition. |
| Selector manifest | Additive review entry; no frozen bytes changed. |
| LESSONS | Existing titles cited, no new generic rule. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB222 compile record folded with full text, filename, hash, lines and links. TB197 comparator retained as direct evidence used by this review. |
| Successor frozen | `M6-CP3-DEFN-P13-A4-DISC-FILL-TRIANGULATION`; explicit falsifiers and stop conditions above. |
| Turn boundary held | Runtime-free; no code/test/fixture/build/workflow/selector mutation. |
| review_check.py boundary | Synthetic snapshot lacks historical rewrite commit; historical checks cannot pass. Separate local staged path and protected-heading check, code census and patch apply checks. Boundary tool exit 1 (four historical-object checks); ledger tool exit 1 (three historical-object checks). All present selector checks passed; exact snapshot heading preservation and append-only changelog content independently checked. |
| STATUS lifecycle maintained | Entry IN_PROGRESS at 2026-11-28T22:22:19Z. Final direct write only after verified remote commit and cleanup. |
| Pushed to origin, branch in sync | Require remote dispatcher applied-commit evidence and branch comparison before final STATUS; no local origin-tracking ref in snapshot. |

Procedural limits: initial direct document reads preceded snapshot mode; stopped piecemeal reads and used verified snapshot. Historical ledger scan cannot prove history from a synthetic baseline. Do not infer formal completion from this report; root STATUS controls it. No source repair or successor work.
