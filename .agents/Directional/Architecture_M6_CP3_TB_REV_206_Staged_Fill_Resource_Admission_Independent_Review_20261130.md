# TB-REV-206 — Independent staged fill resource admission review (2026-11-30 UTC)

## Situation

Accept 1089/1089 for the frozen test gate only. SA1 has three pinned witnesses; SA2 is a conservative embed bound, not a new product flag. SA3/UU1/HH2 and UU3 remain open. CP2 491/491, stable 67 events / 17 categories / 50 recurrences, debt1/deferred81 unchanged. No production, V5/CP3/497/D0/H4 promotion. Owner Certified-vs-D1 decision pending.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md), [CB242 build](Architecture_M6_CP3_CB242_P13_Staged_Fill_Resource_Admission_Code_Build_Record_20261130.md), [exact manifest](gates/Architecture_M6_CP3_CB242_TB206_Staged_Fill_Resource_Admission_Exact_Manifest.md), [execution](Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md), [accepted comparator review](Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md).

| Item | Independent check |
|---|---|
| Candidate | 15403395363, ZIP `7db0cd5b375d38ee84daf80d45f7dec85e437df84272385c9384b57d3517a9c4`, 28/28 checks; source/executor `d06f547500a6f2885681a3ef6c8278fb8d22cc6a`. Clean source, compile-only GMP/GMPXX package. |
| Result | 15409955915, ZIP `b65cea89624419647ccfe64e7fe92d4e853db7ca82acb7d7d5285bbc894f3443`, 2186/2186 checks; run 46478537871 / job 142059519634. Runtime and mailbox success, compile and drive_apply skipped. |
| Comparator | 15386196133, ZIP `8965f5857712938700203e73cedaf565fcacafad119d1644335f39e245c479fb`, 2180/2180 checks. |
| Harness log | 15410151124, ZIP `ede9e5a8c5f6c6549cc6e43b1d72bfdd1977f1d7fb89f20c3b8c88885113c1f5`; 1089 ordered CASE lines match ledger. Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. |
| Review snapshot | `e82b87e5033f05af4e863177c435f9d7df3befcb`, run 46491985797 / job 142106856472 / artifact 15412108149, ZIP `6d5758eb5823c65462c3950f9ab868edd06b0b1c35ed8ad408cb21c92d2a3371`, 6043/6043 checks. Candidate is merge base, 24 ahead/0 behind, complete ten-file comparison contains docs/control only. All 440 inspected packaged code, test, benchmark and build files equal the snapshot. |

## Assessment

Recomputed SHA-256 of exact full gate `d4c9f764c5b58bff8e01713a7b7a6eaa35c332f84f4c69739b847afe4803ae4d`; byte-identical header and 1086-row accepted prefix `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`. Independent Python archive analysis checked all 1089 current and 1086 comparator ledger rows: ordered row/identity/kind/binary/test fields, unique identities and pairs, exact frozen expected PASS, one selected test, one OK, one passed, no failed/skipped, resource exit zero, raw log digest, exact membership sets, terminal and immutable execution boundary. Membership 1170 = 1089 gated + 81 deferred; comparator 1167. No project binary ran in Review.

Inherited rows match every non-log-hash ledger field. Raw comparison: 660 exact, 424 N1 (elapsed time only), zero N2 (newline framing), two N3 (complete projection record multiset and ordered remaining text after N1/N2), zero material. Rows 176 and 1084 differ in projection record order; UU3 remains open. Nine receipt groups independently extracted and compared; counts and SHA-256 (no terminal LF):

| Row | Lines | SHA-256 |
|---|---:|---|
| 1045 | 8 | `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` |
| 1050 | 8 | `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` |
| 1056 | 1 | `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f` |
| 1067 | 1 | `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c` |
| 1072 | 1 | `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad` |
| 1083 | 10 | `9e2da4783993b1fae06c643289f4a5a48c18049be06093897851f1b104572845` |
| 1084 | 2 | `511d151913a9aa14563738aaf6321c8f9a06c5e1a5657e14bc7dc86dab07c592` |
| 1085 | 20 | `db1cc427c6e4d84c43c04103bf8954e2f64447fc5bac18ac196554765e72c5e3` |
| 1086 | 3 | `513c6c1a24e1c4b346718b4dce993cdd4d26f962a12fc4be7ed361c0fd56efcf` |

### SA1 — bound and witness scope

Row1087: independently sum eight region records (ring vertices + fill vertices + boundary + breakpoint IDs) = 4300; add 192 source faces to 1336 fill triangles = 1528. Exact-number count 6088 is the recorded test measurement; source distinguishes exact rational point types, which the receipt does not enumerate. Bound 83724 vertex records, 134344 triangle records, 121648 exact numbers; measured-to-bound ratios approximately 5.14%, 1.14%, 5.00%. `QuadAssemblyResourceAdmission.cpp:191–293`: source F=192, pieces P=116, breakpoint B=960, E=5P+3F=1156, D=2312, L=3F+6P=1272, R=D+B=3272. Conservative split and triangulation terms reproduce 134344 and 121648; remaining shape terms of the vertex bound are not all in the receipt. Checked add and multiply reject overflow. Fragment graph uses source face edges and path pieces, splits at registered points and refuses invalid graph; the triangulation inserts breakpoints once, ears are bounded by ring vertices, a dividing-edge split introduces a midpoint and removes a dividing edge without introducing another. The bound is deliberately loose. This is a logical-record bound, not measured peak memory or a proof of every allocation on arbitrary meshes.

`tests/SurfaceCellTracingDisplayTests.cpp:4796–4841`: asserts valid inputs and each bound against actual sizes; nonzero measurements are independently visible in the receipt. It constructs sphere inputs (including triangulations) before calling the admission helper. This proves the pinned logical count comparison, not pre-allocation ordering. Row1088 (4844–4887): exact budget admits, each individual nonzero category one below refuses, overflow via `pathPieces=max/4` reaches checked multiplication, missing/reordered schedule refuses; zero quads is checked. No fixture-specific bypass or assertion weakening. Row1089 (4891–4902): independently calls fill and aggregate admission with the default budget; both pass, but separate calls do not prove the sum. No product caller for the new helper. No general product admission proof.

### SA2 / SA3 — product integration not accepted

The aggregate uses `four_sided_disc_resources(counts, true)`; A4 support accepts an `EmbeddedFourSidedDisc`, and embedding uses `QuadDiscBuilder(true)`. The documented conservative true is consistent with the pinned route. No flag was added. Before any product activation, 65D must call fill admission before fragment allocation, aggregate admission after triangulation but before disc/map/support/assembly allocation, and check the checked sum against one global budget. Refuse overflow and excess with typed failures. Two independent admissions are insufficient; no budget increase. Falsifier: a combined demand above budget or arithmetic overflow can allocate dependent resources, or a refusal has no typed product result.

### Performance and determinism

Recomputed inherited case-wall 1870.53 → 2300.07 s (+22.9635%); new rows 11.96, 11.80, 11.91 s. No accepted-green loss. Uncontrolled hosted runners and an unwired helper do not establish a causal production timing regression. Timing is a non-stable observation. UU3 remains an open diagnostic-order recurrence, not a new stable semantic regression. No stable event added.

## Recommendation

Owner Certified-vs-D1 decision before further definition: Certified before production activation, or permission to evaluate D1 only after independent verification of DESIGN §2.1 items 1–9 and measurement of each item-10 miss. Certified: freeze a positive mean-value weight product DEFN under the exact certificate; D1: name the 11 measured misses in 65D. Then 65D carries SA3/UU1/HH2, option-off, 27-row timing, review, flip after UU3. O53/HH1 → GG3 → Vase → O50 → O41/switch. No canonical successor ID until owner decision. No successor started.

Carry OO4/RR3 product quality, O53/HH1 domain oracle, GG3 chained spans and boundary-phase budget, O50 duplicate removal, O52 quality, B1 held, B2 unmeasured, J6 not exercised, D7 optional independent oracle. PP1/RR2/RR1, NN3a/NN4a, SS1 and O51 retain pinned dispositions; exact span authority before wiring. No change to A3 counts/breakpoints, corner ownership, slivers, fallback, dispatch, veto, validators or budget. No stable accounting change.

## Boundary audit receipt

Remote comparison independently confirms rewrite baseline `8b7299b43764a6ba3444e5bc774a2f1b65e99731` is merge base of review snapshot (9300 ahead, 0 behind). Baseline protected headings from blobs `ad73c549ab9764e9391025bca4cab0cdcd5010fc` (handoff, 4), `36c0683642ec035da3b4f1f2543fcea083b01b5a` (orientation, 1), `afa8d7dc1b47f92b3a0340bfab5e46fcf1285b85` (tracker, 0) remain. Local scratch Git history is not remote history. Product and selector continuity checked from exact snapshot and candidate.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Full gate and prefix above; CP2 491 unchanged. |
| Decisive claims independently re-derived | 1089 rows, 1170 membership, raw digests, nine receipts, comparator, logical count sums and timing. |
| Non-vacuity checked | Three frozen witnesses and implementation static route; exact-number receipt not independently reconstructible, no temporal allocation or global sum proof. |
| Prior obligations discharged/carried | SA1/SA2 accepted within scope; SA3/UU1/HH2, UU3 and remaining obligations in Recommendation. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491; frozen test gate only. |
| New candidates/obligations recorded | None stable; UU3 recurrence and non-stable timing recorded. |
| ORIENTATION currency line | TB-REV-206, 2026-11-30 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Current test gate, pinned witnesses, owner prerequisite and UU3 recurrence updated. |
| CHANGELOG | Single review entry added. |
| ROADMAP | Evidence updated, no checkpoint transition. |
| Selector manifest | Acceptance index updated; no selector byte changed. |
| LESSONS | No new general lesson established. |
| Consolidation under CLEAN_UP_POLICY | CB241 compile report folded verbatim in D3 and indexed, live links updated; current candidate, execution and comparator records retained. |
| Successor frozen | UNKNOWN; owner decision pending, no successor started. |
| Turn boundary held | Runtime-free; documentation only. |
| review_check.py boundary | Unmodified checker exit 1: four history predicates lack remote Git objects in snapshot scratch repo; 39 numbered selector hashes and product/selector mutation checks PASS. All 54 selector files unchanged against scratch baseline. Remote ancestry and five protected headings independently checked above. Drift audit: zero errors; four warnings (pre-existing orientation size and authorized in-place changes to handoff/orientation/roadmap). |
| STATUS lifecycle maintained | First recorded entry 2026-11-30T19:07:53Z; previous beacon TB-EXEC-206 COMPLETE. Final direct beacon follows verified application and cleanup. |
| Pushed to origin, branch in sync | ChatGPT Web remote patch workflow and final compare required; no local authenticated checkout or git status -sb origin-sync claim. |
