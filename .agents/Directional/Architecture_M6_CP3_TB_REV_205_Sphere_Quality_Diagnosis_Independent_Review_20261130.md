# TB-REV-205 — independent sphere quality diagnosis (2026-11-30 UTC)

## Situation

Accept 1086/1086 for the frozen test gate only. No product, tier or checkpoint acceptance. QD1 rejects the defined compression-tail hypothesis. QD2 is a positive test-side intervention, not a product change. Owner tier decision is pending.

## Background — exact authority

[TB205 execution](Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md), [frozen manifest](gates/Architecture_M6_CP3_CB240_CB241_TB205_Sphere_Quality_Diagnosis_Exact_Manifest.md), [diagnosis DEFN](Architecture_M6_CP3_DEFN_P13_Sphere_Quality_Diagnosis_20261130.md), [TB-REV-204](Architecture_M6_CP3_TB_REV_204_Sphere_Quality_Census_Independent_Review_20261130.md). Candidate 15379154439 / semantic and executor source `420cb6ce3fdf437eb283d64fbf6b84c4fb4f074e`, ZIP `2e93eff366036f14d949ede803782ecd82f317ec7eb5b54cf2d66e417ef1098f`; source archive `c21d5c6a51560c80168ddb4262c4b9cadd6d8afeb868d2d0cfbbdcace816f3f6`. Candidate 28/28 manifest checks, eight GMP/GMPXX targets compiled, clean packaged source, executable modes retained. Result 15386196133, ZIP `8965f5857712938700203e73cedaf565fcacafad119d1644335f39e245c479fb`, 2180/2180; harness log 15386976067 `58b8e7759b7b02cc1443ff70959e0c70b6e9c74b994b226d79d089702d473817`; comparator 15364252863 `01bc2aabeb71dd5352a8bf5ab35d7e5b2f456501303501f7af2b348c7e17712e`, 2176/2176. Execution run 46427987225 / job 141880060140. Review snapshot `18ec0cad1b8161215594bdfc57b655ceb5325933`, run 46445466718 / job 141941744181 / artifact 15390808494, ZIP `5ac799f378f0909cabc61cf177aee8b43449a90fb06bc39f5bc09fddc8a58ec4`, 6036/6036. All outer hashes verified. Candidate is merge base of review snapshot, ahead 20/behind 0; complete ten-file comparison contains docs and control state only. All 440 packaged files in code/test/benchmark/build surfaces equal the snapshot. Exact CB240/241 diffs hash to `f4dbd2e6bf0d9b4b4425d011272599907b998311d0bc8a64b2c3434f01436431` and `3cf879a24a11c31c5b62205cbab3d0d9fcca89d21dcde68bddbf3221c5373788`; reverse application restores intermediate `b9f6984aa7280f722c9e8e1f4da97615fba13255492941fefffc3079ca593598` and original `da6d2e62b9a3c8b6098e381e45b2f8290549228b9b6d1fd50f0f5e6fa98348ca`. No runtime in this Review.

## Assessment

Exact full gate SHA-256 `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`; 1084-row prefix `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`; 1082-row prefix `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`. Recomputed row order, identity and test uniqueness, binary and expected PASS, single raw test selection/PASS and digest, resource exit 0, ordered harness CASE lines, exact membership partition (1086 gated / 81 deferred / 1167 unique), terminal summary and immutable postflight. Every inherited ledger field other than the raw digest agrees; 779 exact, 305 N1 elapsed-time-only, no N2/N3/material. All seven receipts equal (row 1045 8, 1050 8, 1056 1, 1067 1, 1072 1, 1083 10, 1084 2; hashes match the execution report). No stable event or accepted-green loss. Timing +0.49% on uncontrolled runners is not a causal regression.

### QD1 — frozen falsifier

Independent set union of row1083 hits: 2337, 2338, 2367, 2397, 6154, 6264, 6266, 6269, 6270, 6271, 6338. Row1085 supplies exactly one binding for each and eight region distributions summing to 7270 quads. Two quad hits, six pair hits, one opposed normal. Region 1 p5 0.384763; region 7 p5 0.381438; zero implicated faces below their region p5; minimum implicated percentile 13.3222; both self-intersecting faces at 100. Frozen falsifier reached. Source `tests/SurfaceCellTracingDisplayTests.cpp:5146–5250` derives IDs from the census, checks a nonempty implicated set, disc equality, every origin lookup and binding. It divides square signed area by half the norm of the cross product of the 3D diagonals, normalized by the regional median. This is a vector-area proxy, not triangulated area or a local Jacobian; cancellation on folded quads can make its ratio large. Raw coordinates and full distributions are not published, so independently re-evaluating every geometric measurement is not possible from the archive. Accept the predeclared diagnostic outcome, not the stronger claim that uniform weights cannot cause distortion. The comment naming regions 1 and 7 as most compressed is not a general causal proof. No source edit in Review.

### QD2 — pinned intervention

`mean_value_square_map` at lines 5262–5354 computes positive finite mean-value weights from evaluated source coordinates, converts each finite double weight to its exact rational representation, solves the two linear systems by exact elimination, copies boundary positions and changes free positions only. The weight computation itself is floating point. Row1086 lines 5361 onward replaces only region 1/7 supports, asserts two remaps, map/support success, seam certificate, assembly success and nonempty mesh. The public support locator rejects non-positive image triangles. Receipt: region 1 free/moved 21/21, region 7 20/20; V7272 E14540 F7270 (Euler 2), unchanged counts; measured quad self-intersections 0, pair hits 0 (7768 tested vs 9737), opposed normals 0. This is non-vacuous movement through existing public structural stages. Counts are deliberately measured, not asserted; a zero count is not independent proof of every collision or all DESIGN §2.1 criteria. The test reuses the validator/pruning scope of row1083; no all-pairs coordinate oracle or general source-supported quality proof is published. Accept QD2 only for this pinned sphere and frozen diagnostic contract. OO4/RR3 product quality remains open; no production map activation, no tier decision.

## Recommendation

Owner decision required: Certified (D0) before production activation, or permission to evaluate QualityRelaxed (D1) only after independent verification of DESIGN §2.1 items 1–9 and measurement of each item-10 miss. No canonical successor ID is frozen until the owner decides. If Certified: freeze a quality-mechanism DEFN under the exact certificate; if D1: name measured misses in 65D. Then UU1/HH2 staged admission, 65D option-off and flip (UU3 before flip), O53/HH1, GG3, Vase, O50 and O41/switch. Do not start successor work.

Carry UU1/HH2 aggregate admission before dependent allocation, actual embeds flag or conservative bound, 27-row timing before flip. UU3 cross-process semantic determinism remains open despite zero N3 changes here. Carry HH1/O53 domain oracle, GG3 chained-span and boundary-phase budget, O50 duplicate removal, O52 quality, B1 held, B2 unmeasured, J6 not exercised, D7 optional independent oracle. PP1/RR2/RR1, NN3a/NN4a and SS1 remain accepted only on their pinned scopes; exact span authority before wiring. No change to A3 counts/breakpoints, corner ownership, slivers, dispatch, veto or validators. Stable 67 events / 17 categories / 50 recurrences; debt1/deferred81; CP2 491/491 unchanged.

## Boundary audit receipt

Real GitHub comparison establishes rewrite baseline `8b7299b43764a6ba3444e5bc774a2f1b65e99731` is the merge base of the snapshot (9261 ahead, 0 behind). Exact baseline protected headings obtained from blobs `ad73c549ab9764e9391025bca4cab0cdcd5010fc` (handoff, 4), `36c0683642ec035da3b4f1f2543fcea083b01b5a` (orientation, 1), `afa8d7dc1b47f92b3a0340bfab5e46fcf1285b85` (tracker, 0). The local snapshot has no repository history; a scratch Git baseline is used only for exact-byte patch verification, not history claims. All five protected headings remain in place. Candidate comparison and packaged source equality establish semantic continuity.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Full gate and both prefixes above; CP2 491 unchanged. |
| Decisive claims independently re-derived | 1086 rows, 1167 membership, all raw digests and seven receipts, inherited comparator, QD1 set and thresholds, QD2 counts and static route. |
| Non-vacuity checked | QD1 binds all 11; QD2 positive finite weights, exact solve, both remaps, stage assertions and 41 moved vertices. No general geometry claim. |
| Prior obligations discharged/carried | QD1/QD2 frozen diagnostic scope accepted; remaining obligations in Recommendation. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491; 1086/1086 test gate only, candidate 15379154439 / result 15386196133. |
| New candidates/obligations recorded | None stable; measurement limitation carried under OO4/RR3 in tracker. |
| ORIENTATION currency line | TB-REV-205, 2026-11-30 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Updated current gate, witnesses and owner prerequisite; prior §8 UU3 caution retained; no new general pattern. |
| CHANGELOG | Single review entry added. |
| ROADMAP | Updated evidence; no checkpoint transition. |
| Selector manifest | Acceptance index updated; no selector bytes changed. |
| LESSONS | n/a: no new general lesson established. |
| Consolidation under CLEAN_UP_POLICY | Folded superseded CB240 build record in volume D3 and index, repaired live links. Retain current package/execution and comparator authority. |
| Successor frozen | UNKNOWN; owner decision per QD3. No successor started or invented. |
| Turn boundary held | Runtime-free; docs only. |
| review_check.py boundary | Unmodified checker exit 1: four history-dependent checks lack Git objects in the scratch snapshot. Product and selector checks PASS, 39 numbered selector hashes match in the checker; all 54 files in the selector directory match the exact snapshot by independent byte comparison. The four history predicates are independently verified above by exact remote compare and protected headings. Document drift audit: 0 errors, 5 warnings (landing-page size and authorized in-place edits). No claim of checker exit 0. |
| `STATUS` lifecycle maintained | Entry 2026-11-30T15:00:00Z; previous repository beacon was TB-EXEC-205 COMPLETE, so this is first recorded entry for Review; final direct beacon follows verified application and cleanup. |
| Pushed to origin, branch in sync | ChatGPT Web remote write path, not local authenticated checkout. Local patch check, remote application/compare and final beacon required; no local git status -sb origin-sync claim. |
