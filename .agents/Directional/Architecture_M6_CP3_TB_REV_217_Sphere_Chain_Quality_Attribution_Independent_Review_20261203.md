# M6-CP3-TB-REV-217 — sphere-chain quality attribution independent review (2026-12-03 UTC)

## Situation

Accept the 1123/1123 frozen test gate and the four receipt-only attribution rows for the pinned sphere chain. Production remains rejected (`accepted=false`); CH3 route B stands. No product, test, fixture, selector, harness, build or workflow change. No compile, relink, configure, benchmark, optimizer or Directional binary execution.

## Background

Authority: [TB217 execution](Architecture_M6_CP3_TB217_Sphere_Chain_Quality_Attribution_Execution_Report_20261203.md), [definition D1–D7](Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Quality_Attribution_20261203.md), [QR1–QR6](Architecture_M6_CP3_TB_REV_216_Adversarial_Review_20261203.md), [exact manifest](gates/Architecture_M6_CP3_CB258_TB217_Sphere_Chain_Quality_Attribution_Exact_Manifest.md), [TB-REV-216](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md).

| Object | Independently checked authority |
|---|---|
| Review snapshot | Source `cce6f67a1cbaddbcfbcb9f42d5250571986cad90`; run 47181665827 job 144522483647, artifact 15764565279, ZIP `fb93b041b09c56c8809973e10c018daf819fefbef8c69f56aaebd2613527c893`, source tar `326ea5b598457240fd68e3dcbc9845e8c70fca32f93427c169228e4e582ebeb7`; 6143/6143 file hashes. Connector comparison: semantic source is merge base, 26 ahead/0 behind; only documents/control paths changed. |
| Candidate | `15749298811`; source `08259ecbbf531cda087ef6d9827363d18ca7a6f1`; ZIP `52421c7f53577a92228dee7ad313f978eb4752d64d067f98e89fc392963a0df6`, root manifest `c1421c44e141d60c4852658371aa12c191e2a39687f6385cfd46763fecc77407`, source tar `41e15033e5e9c750d6c1fc748d1cd3f01849025ff949016a79fa7edba58af40a`. Exact inventory 28/28, six executable modes, clean source status, compile/preflight exit 0, GNU Multiple Precision (GMP/GMPXX) links, runtimeExecution=false. Source/test postimage verified against package; no product drift. |
| Frozen authority | Exact manifest `c0219281c6b6f051e3a2d322223331772f42ccd3d1c4519f8333d43889cbeb7d`; TSV `60504caa9e9e7f13ca0133f05db61cd2f6b1e81a8affa975d0e504ed34de32d4`; 1119 prefix `62016608a4fb98423337aa7fd863d4b4ee41e7737ceb2a0955d51b88ebc3d10f`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; test SHA `420feaefb6142cd55e508a82c8971e7ed1399e754a0ddbc42a53dcabbdab531d`. Packaged and snapshot bytes agree. |
| TB217 | Run 47158062839, job 144437892340, event `5173637aac1b90a1c1e1eb777b0e3bc3a8ce071c`; result 15758614626, ZIP `bf23bffb942c122b1a6c1583abbdf6d903ed37dedd8f4bdebdd5942f462385b0`, root manifest `7cf9152a62ee7c5e65263ca8d9b28ce4ffd8037c88a8c7d1e96bcfab9f126ce6`; exact 2254/2254. Harness log 15760132210, ZIP `4519419127e5e9bad8279c35ba6ecd128bdd69b3c4fec9de4caa054d1197363f`; wrapper 15760256866, ZIP `044b65f4d604de52749a08b9257f15e965207ed22047a460e57020b2428f1ecc`; source/event/harness match, exit 0. |
| TB216 comparator | Result 15724976759, ZIP `615b706bf900b0d68e8a4301e18b740575cf95da8aaed758f86d100ff670a3be`, root manifest `0245613f913b3b04aa33d21d5b1cbe91daff92eaae9e8db4d29d860c3fe7795d`; exact 2246/2246. |

## Assessment

Independent offline parsing checked every ledger identity, exact raw-log hash, one RUN/OK/PASS, no skip, resource command/filter/exit, membership disjoint from the 81 deferred cases, ordered CASE receipts, execution boundary and both inventories. All 1119 inherited non-log-hash ledger fields match; 797 logs byte-identical, 322 equal under N1 (GoogleTest timing suffixes only) and N2 (CRLF to LF). No other normalization. Receipt rows 1120–1123 have 64, 406, 73, 23 lines. All 382 rank groups have zero NaNs, expected partitions/counts, monotonic ranks; 100 worst records with ordered rank/value. All 25 prescribed derivations match at binary64 precision. Same 64 input/report fields and same zero issue/rail counts in 1119 and 1120. The test gate would STOP on a premise, missing/mismatched inherited row, missing receipt or derivation, or elapsed >600 s; no such event. Receipt PASS does not assert a quality threshold. The 7270 quads, 7272 vertices, eight singularities, 65430 forward samples and 1344 reverse samples establish nonempty measurement. No claim of independent implementation of product metrics or general validity.

### Production conjunction (CH3, QR1–QR3)

Reapply the unchanged `SurfaceMeshOptimizer.cpp:2933–2950` limits to row 1119; row 1120 gives exactly the same result. Failures: field median 24.75716° > 7.5°, P95 43.29803° > 15°; quadToSource max 1.24660 > 0.50, sourceToOutput P95 1.12423 > 0.15 and max 1.31075 > 0.50; angle P5 26.07337° < 35°, P95 154.51535° > 145°; warpage max 132.44362° > 60°; aspect P95 8.02700 > 4 and P99 12.46417 > 8. Passes: forward P95 0.0478983, normal P95 10.21427°, size P5 0.690588 and P95 1.802831, warpage P95 27.35435°, scaled Jacobian P5 0.29931. Minimum scaled Jacobian 0.0016364763564114676 > 0. All measured zero-count validity conjuncts pass, required targets 8/8, strict/provenance/source-authoritative validation used, flags consistent with closed sphere, no missing rails or strict issues. Feature/aggregate surface statistics and angle extrema are diagnostic, not extra gate conjuncts.

### Attribution under D6 and QR1–QR3

**Field — H-map supported, H-auth falsifier not triggered.** Seam edge occurrences: 924, median 0°, P95 14.071956770427096°. Interior: 28156, median 25.202458259149552°, P95 43.338803616647951°; all-edge median 24.757159993146672°. Both seam ranks are strictly lower than interior ranks in all eight regions; six large regions' interior medians are near 25°, two small regions near 7.02°. All ten worst field edge occurrences are interior (regions 3/5/6). The positive mean-value map (DESIGN §4.9) has no field-quality term. This supports the pinned producer-architecture explanation, not proof of general causation or field correctness on other inputs. The field and size metrics do not read vertex chart authority; the 1120 equality alone cannot discriminate field-frame errors.

**Shape — H-map supported for interior distortion; H-local partial.** 6408 of 7270 quads are interior. Interior warpage max 132.44362° (P99 64.68869°), aspect P99 9.26675 (limit 8), aspect P95 3.36621 (passes 4); seam aspect P95 13.20889, irregular 15.10649, corner 16.80479. Eight of ten worst aspect quads touch corner/irregular places, two seam; none interior. Thus aspect P95 supports a concentrated defect. Interior minimum-angle P5 17.62526°, maximum-angle P95 162.54414° indicate distortion, but the gate pools minimum and maximum angles; the receipt lacks pooled per-place ranks. Do not equate those per-metric ranks to the gate's pooled percentiles. Worst angle/warpage/Jacobian results are not all local: the worst ten warpages are interior across six regions; worst maximum angles five interior/five irregular, worst minimum angles six irregular/two corner/two interior, worst Jacobians six interior/four irregular. H-local cannot explain the whole shape family; no new threshold.

| Worst measure | Global quad | Region/local quad | Place | Value |
|---|---:|---|---|---:|
| Scaled Jacobian | 241 | 0/241 | interior | 0.0016364763564114676 |
| Minimum angle | 211 | 0/211 | irregular | 4.1990790903752577° |
| Maximum angle | 5080 | 6/212 | interior | 178.28370664078284° |
| Warpage | 1472 | 1/271 | interior | 132.44361894481244° |
| Aspect | 31 | 0/31 | corner | 16.810994667942655 |

**Distance — H-auth not supported by the measured falsifiers; H-local supported for worst samples only.** All 64 gate fields byte-identical with authority present/absent. Forward chart resolved 7270/7270; every worst-10 sample has all 192 chart faces, scope 0/0; eight distinct quads, four irregular/six seam samples in four regions. Worst pairs occur at regions 6 (local 30/31), 0 (0/1), 3 (30/31) and 5 (0/1). Reverse: zero scopeless quads, source and output scopes both 0/0, no nearest-none among worst samples; all reported nearest quad scopes contain the sample scope. Six worst samples from faces 128/129/131/136/138/139 map to quad 4899 (region 6 local 31 seam); next four from 180/181/182/189 map to quad 0 (region 0 local 0 irregular). Reverse distance median 0.00407483, P95 0.03284298, max 0.06198373; target-size median 0.03643213, worst-sample target 0.04728881; normalized median 0.11748928 and P95 1.12423371. Forward P95 0.04789832 is small; all six forward class medians are at most 3.46e-15; interior P95 0.031997 versus seam 0.391968, irregular 1.10801 and corner 1.10206. These are same-scope sampled distances. The reverse P95 is not only a worst-ten tail; these receipts cannot establish the cause of all reverse errors, actual missing topology or the unscoped nearest result. H-auth tested only on this pinned input and this authority change; no R5 general caller authority is proved. No measurement-authority DEFN required by the preregistered falsifier here.

### Cost (QR4)

| Row | Wall s | Peak resident memory KiB |
|---|---:|---:|
| 1119 | 327.05 | 59508 |
| 1120 | 54.71 | 57292 |
| 1121 | 99.13 | 51024 |
| 1122 | 143.85 | 53084 |
| 1123 | 143.21 | 51992 |

All rows below 450 s planned ceiling and 600 s STOP. The point estimates were overestimates for 1120 and slightly for 1121; no upper-bound miss. New rows sum 440.90 s; inherited 4791.84 vs 4806.74 s on uncontrolled runners. No performance speedup or cause proved. Retain prior 329.60 s census estimate miss and BG1 dense exact solve bit complexity. No stable event (no accepted-green loss).

## Recommendation — QR5 owner decision packet

| Option | Evidence and risk |
|---|---|
| (i) Field-aware in-producer placement with certified injectivity retained | Best supported by H-map and partial H-local. Address interior field/shape and named local defects independently. Keep exact emitted-geometry certificates, shared boundaries, resource bounds and strict source validation. Falsify by failure to improve the preregistered ranks on the same frozen mesh/constraints, changed validity, or lost injectivity. Needs owner authorization and a separate definition. |
| (ii) Validity-only chain pre-gate then optimizer | Requires explicit DESIGN/policy change. Optimizer has no untangling and rejects inverting trials. Reach is unmeasured; current near-degenerate shape and reverse coverage make this risky. No counterfactual run authorized. |
| (iii) D1/degraded admission | Not supported by these measurements: 24.76° field median, ten quality failures, extreme shape and distance. Owner decides Certified-vs-D1 and exact D1 eligibility; no tier decision or gate weakening here. |

Recommend that the owner consider option (i), but do not choose an option or freeze a quality-stage definition. Owner QR5 decision blocks 65D and quality-stage definitions only. Under QR6, proceed with independent validity definitions after this review closes. Pair checks remain mandatory; their need is not disproved by the pinned sphere's zero pair hits. A8 retains cross-region pairs. Preserve CH1/CH2 pinned authority, CH4/CH5 non-equivalence, AF1/AF2 pinned only, AF3/BG2–BG5 slice 1 accepted, AF4 owner gate, AF5/R5 a–e, R5d lineage, BG6 emitted-double scope, BG1 scaling, OO4/RR3 general validity/quality, DR3, hard-feature/isolation-seam scope, AC2/SA3/UU1/HH2 production budget and 27-row timing, UU3 frozen-replay only, YY4 first harness change/YY5 after 65D, O53/HH1, GG3, Vase, O50 and O41/switch. B1 held, B2 unmeasured, J6 not exercised. Owner AF4 confirmation, ORIENTATION move and REVIEW_TURN_POLICY §3.1 wording pending; ROADMAP bloat warning carried. Historical TB213 RED, TB209 STOP, CE4 RED unchanged. CP2 491/491; stable 67 events/17 categories/50 recurrences, debt 1/deferred 81. No CP3/497/D0/H4/V5 or production promotion.

Sole authorized successor after formal closeout: `M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION`. See handoff for exact definition-only scope, reaching negative witnesses and STOP conditions. Not started.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 1119 prefix and full 1123 TSV checked above. |
| Decisive claims independently re-derived | Exact archive inventories, frozen identities, 1119 comparisons, receipt counts/ranks, 25 derivations, production conjunction and cost. |
| Non-vacuity checked | Nonempty samples, strict and source authority, premise/receipt/derivation STOP; pinned measurement only. |
| Prior obligations discharged/carried | See QR1–QR6 and carried owners above. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491; frozen 1123 gate only. |
| New candidates/obligations recorded | H-map/H-local pinned findings and residual distance attribution; no stable event. Tracker updated. |
| ORIENTATION currency line | TB-REV-217, 2026-12-03 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Current gate and priority updated; no fixture state transition or new recurring pattern. |
| CHANGELOG | Entry added. |
| ROADMAP | Current pinned scope updated; no checkpoint move. |
| Selector manifest | Additive gate index only; frozen bytes unchanged. |
| LESSONS | Existing evidence-scope and non-vacuity rules apply, no new rule. |
| Consolidation under CLEAN_UP_POLICY | CB257 compile record folded verbatim into D3, indexed and live links repaired; TB216 comparator retained as referenced authority. |
| Successor frozen | Sole pair definition and STOP in handoff. |
| Turn boundary held | Runtime-free, docs only; no product/test/fixture/selector/build/harness mutation. |
| review_check.py boundary | Local snapshot has no historical rewrite object; full checker PASS not claimed. Exact staged-path and selector checks and remote compare used. |
| Document drift | 0 errors, 4 warnings: authorized living-document edits and existing ROADMAP size warning. |
| STATUS lifecycle maintained | Entry `2026-12-03T19:07:55Z`; final direct beacon after verified publication/cleanup. |
| Pushed to origin, branch in sync | Remote apply and cleanup verification required before COMPLETE; local snapshot has no origin tracking ref. |

Procedural disclosure: initial policy/handoff batch read preceded entry beacon; no other write preceded it. Snapshot marker ledger recorded late. The scratch Git authority checker cannot establish ancestry from a tar snapshot; GitHub compare confirms ancestry and only document/control changes. Offline verifier initially rejected the candidate's `./` path spelling and the per-region forward count format; corrected parsing of the declared formats, no evidence or test changed. Full multi-attempt tool ledger and full historical baseline checker not available. No successor work performed.
