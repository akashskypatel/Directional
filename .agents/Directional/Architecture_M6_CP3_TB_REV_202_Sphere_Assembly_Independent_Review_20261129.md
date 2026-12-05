# TB-REV-202 — Independent sphere assembly review (2026-11-29 UTC)

## Situation

Accept the corrected TB202R pinned test gate, 1072/1072, and the OO3 topology prediction on the prescribed sphere only. This is not acceptance of a production caller, a geometrically valid mesh, a disposition tier, V5, CP3, selector497, D0 or H4. The prior CP2 acceptance remains 491/491. Stable accounting remains 67 events / 17 categories / 50 recurrences; one produced-witness debt and 81 deferred identities remain.

## Background — immutable evidence

- [TB202R execution](Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md): run 46295955345, result 15325175434, ZIP `ff86176432a180e6661c615e0cca7ad5b68a3ce238a51605fa0ba1f8a3784699`. Independently downloaded, outer digest and 2152/2152 internal hashes verified. Harness log 15324871247, ZIP `7eb96db592d1950e725fd56950b03be57bdcef2412fa482d8c5d8ce7f496bb21`, verified; all 1072 CASE lines agree with ledger.
- [TB201 comparator](Architecture_M6_CP3_TB201_Seam_Reciprocity_Execution_Report_20261129.md): result 15309579314, ZIP `69f603c5a82aeafebfbf7731f9ea1de4aa0483a2380babc630f3a14bc9bf560e`, 2130/2130 internal hashes independently verified.
- Candidate 15320109925, source `a5f9312bd34449958a3bc7002683d94eca65e8bd`, executor `38599f5938a1469f68dfb6952c2daafb530d844d`. Candidate package digest and compile provenance are retained in the execution report; the candidate ZIP was not downloaded again in this review. Exact source snapshot run 46300087512, artifact 15325941177, source `ad36ebce8a97e0fb5c1fb61e50f2847c850a103f`, ZIP `203223098f4bd1913aee16d36d54268f8aebf3c09e88ae5a8b5369ebbcb3ba45`; 5999/5999 file hashes pass. GitHub comparison from candidate source to snapshot: 38 ahead, zero behind, common ancestor equals candidate, all changed paths are documents, control state and corrected gate; no code, test, build or fixture drift. All six final code/test/build postimages independently match the [exact manifest](gates/Architecture_M6_CP3_CB232_CB233_TB202_Sphere_Assembly_Exact_Manifest.md).
- [Invalid TB202 attempt](Architecture_M6_CP3_TB202_Sphere_Assembly_Execution_Report_20261129.md) remains unchanged (zero test processes). Original manifest `22e4078aa5f2b11007c5daaa982ca556493c53270201a639f79af869e3d785c4` contains 1072 rows but 1063 distinct identities. Corrected manifest `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7` has 1072 distinct identities. Independently compared all non-identity fields; no other difference. Full TB201 prefix including header `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`; CP2 491-row prefix `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`. Original and corrected prefix byte-identical to TB201. Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81); both hashes independently verified.

## Assessment — independent adjudication

Parsed the immutable ledgers and all raw logs offline. Matched each manifest row by row number, kind, identity, full test name, executable and expected result. Verified unique identity and executable/test pair, raw-log digest, exact one RUN/OK/PASS, one run/passed, zero skips, exit zero and resource command/exit. The exact membership set equals 1072 gated plus 81 deferred, no extras, missing or overlap. Gated composition: 1062 GUARD, 10 POSITIVE; producer 688, completion 176, validation 89, compiled API 77, authority kernel 42. Every inherited non-hash ledger field agrees.

| Comparison | Exact | N1 timing | N2 line ending | N3 record order | Unexplained |
|---|---:|---:|---:|---:|---:|
| TB201 → TB202R (1061 rows) | 647 | 410 | 0 | 4 | 0 |

N3 rows 164, 174, 176, 179 only. Compared complete projection records with multiplicity; preserved ordered non-record content. No new normalizer or ignored semantic field.

### New guards and non-vacuity

All eleven ran in separate processes and passed. Source: `tests/SurfaceCellTracingDisplayTests.cpp`, assembly cases at lines 3708–3932, geometry cases at 3986–4131. Reviewed producer implementations and the existing validator; no runtime in this review.

| Row | Discriminating check and evidence boundary |
|---|---|
| 1062 | Eight supports required; typed assembly result must contain a complex, not failure. |
| 1063 | Independent sets of undirected edges and vertex neighbours, graph traversal for components, face count from quads; checks all predicted counts and excludes other valences. |
| 1064 | Every published vertex has a nonempty origin list, valid region/local ID and the exact source point of each origin; total origins equal total local count. Total alone is not independent exact-once origin coverage (duplicate plus omitted could cancel). |
| 1065 | From the plan's paths and schedules, checks each span-end local vertex's global point and node-sharing class; 12 node keys required. This is not an independent malformed-schedule inventory. |
| 1066 | Reassembly of the same inputs must equal the cached assembly result. No row-permutation or thread-order proof. |
| 1067 | Receipt only. The raw receipt exists and is reproduced below. |
| 1068 | Three discriminating tamper cases: remove an actual seam with interior ordinals → `OpenOrNonManifoldEdge`; change a distinct seam point → `IdentifiedPointsDiffer`; replace at least one used corner by an uncertified equal-point vertex → `OpenOrNonManifoldEdge`. No positive witness for a low budget or inconsistent orientation refusal. |
| 1069 | A face point with nonintegral barycentric weights must exist. Independent binary decomposition and exact rational sum, compared against both adjacent doubles on each axis; repeated bit equality. Proves nearest rounding for that point, not every input or ties-to-even at midpoint. |
| 1070 | Two full geometry conversions; size and vertex identities/quads agree between repeats. Every coordinate bit equals repeat and evaluator output. This is an integration/determinism check, not an independent rounding oracle for every vertex. |
| 1071 | All quad indices valid, position count agrees, pure quads, zero reported nonmanifold elements, chi 2. No self-intersection, source-normal or geometric-validity assertion. |
| 1072 | Receipt only. The raw receipt exists and is reproduced below. |

The exact merge producer unions only plan-node keys or seam-pair interior ordinals; point equality is used to refuse inconsistent identified classes, not to discover merges. It checks closed opposite edge incidence and connectivity. This meets QQ2 on the pinned case; it does not certify arbitrary caller inputs. A7 reads input doubles as exact dyadics, adds exact weighted terms and chooses the nearest representable double (tie uses even significand). A8 is the existing limited validator. QQ3 passes its frozen scope. A4/A7/A8 remain unwired to production.

Verbatim row 1067:

```text
SphereQuadComplexAssembly built=1 V=7272 E=14540 F=7270 chi=2 components=1 valences=3:14,4:7252,5:6, originsPerVertex=1:6816,2:444,3:12,
```

OO3 accepted: 7272 − 14540 + 7270 = 2; 4×7270 = 2×14540 = 29080; 14 + 7252 + 6 = 7272; 3×14 + 4×7252 + 5×6 = 29080; valence defect 14 − 6 = 8. Origin classes sum to 7272 global vertices and 7740 local origins, a reduction of 468. Row 1063 independently asserts the topology census. These arithmetic checks are not an independently reconstructed mesh from a vertex/face dump; none was published.

Verbatim row 1072:

```text
SphereQuadMeshGeometry pureQuads=1 nonManifold=0 inverted=0 degenerate=0 tJunctions=0 selfIntersecting=3 chi=2 edgeLength=[0.0121309,0.653221] quadArea=[1.08852e-05,0.0231879] quadsOpposingSourceNormal=1 doubleArithmeticDiffers=11575
```

**OO4 remains open.** `PureQuadCompletion.cpp:4269–4270` counts `SelfIntersectingFace` issues, not unique faces. `MeshValidator.h:150–153` includes the projected intra-quad test or vanishing vector area; `:421–448` reports a first non-adjacent triangle intersection. The output does not identify which path emitted each issue. `FlippedFace` counts are not a source-relative orientation proof: the edge-orientation check is option dependent. `SurfaceCellTracingDisplayTests.cpp:4090–4108` uses the dot product of the quad vector area and the sum of interpolated area-weighted corner source normals, with a non-positive comparison. One such result does not establish a negative value or a particular face. The two counters can overlap. No causal producer, location, unique face census, or tier is established. Exact planar injectivity and exact vertex support are insufficient to prove straight 3D chord validity. Do not attribute the issues to slivers, arithmetic, embedding, or the validator without independent evidence. No new stable regression: no accepted-green loss; measurements were intentionally not asserted. Timing and memory are uncontrolled, nonidentical case sets; no performance claim.

### Prior obligations and recommendation

- QQ2 and QQ3: discharge for the frozen isolated sphere witnesses only. OO3 accepted. Preserve original invalid orchestration evidence. NN3a remains discharged; NN4a charged-loop and pinned guard evidence accepted only on its frozen contract.
- QQ1 / HH2: carry global checked work, size and memory budget across all four stages, including boundary enumeration and allocation before charge. PP1: carry independently derived expected region/walk/span/orientation inventory, exact side consumption and omitted-both/wrong-owner negative witnesses. Add exact-once origin inventory (row 1064 counts alone cannot exclude a duplicate and omission). Before production require discriminating `WorkLimitExceeded` and `InconsistentOrientation` witnesses, neither exercised by row 1068. No stable event.
- OO4: next quality census must identify actual issue faces/pairs and separate intra-face, inter-face, zero-area and non-positive normal cases; independently verify geometry, classify DESIGN §2.1 structural versus calibrated A8 quality gates and optimizer applicability; no tier or repair before evidence. O52 remains quality, not permission to delete slivers.
- QQ4: carry staged 65D dispatch, option-off witness then separate flip, affected 27 sphere-network rows. No production caller until QQ1 hardening and OO4 review. O53/HH1 four-sided domain and independent per-tuple oracle remain open after sphere; GG3 rail/cut corners and chained spans; Vase end-to-end ungated; O50 duplicate retirement; O41 and switch. O51 pinned, B1 held, B2 unmeasured, J6 unexercised, D7 independent numeric evidence open. No A3 count/breakpoint/corner change or fallback/validator weakening.

Exactly one next turn after formal closeout: `M6-CP3-DEFN-P13-A4-PRODUCTION-READINESS-HARDENING`, definition only. Freeze independent inventory, checked aggregate budgets, allocation guards and typed refusal witnesses; STOP if independent expected authority is unavailable, an omitted/wrong/duplicate occurrence could receive a certificate, any loop/allocation lacks checked global admission, or a refusal witness cannot discriminate its named failure. Do not implement or run in that turn; subsequent CB/TB/REV must be separately authorized. OO4 and 65D remain later.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Corrected 1072, exact 1061 and CP2 491 hashes above; no frozen selector or gate bytes changed. |
| Decisive claims independently re-derived | All 1072 ledger and raw logs, 1153 membership, inherited normalizations, exact source postimages, receipt arithmetic and code assertions above. |
| Non-vacuity checked | Rows 1062–1072 above; remaining exact-once origin and two refusal witnesses carried. |
| Prior obligations discharged/carried | QQ1–QQ4, OO3/OO4, NN3a/NN4a, HH1/HH2, PP1, O50–O53, GG3, B1/B2, J6, D7, O41 above. |
| Stable accounting | 67/17/50, debt1/deferred81; CP2 491/491; pinned 1072 accepted on candidate 15320109925 only. |
| New candidates/obligations recorded | OO4 receipts adjudicated; exact-once origin inventory carried to PP1/HH2 readiness; no stable event. |
| ORIENTATION currency line | Updated to TB-REV-202, 2026-11-29. |
| ORIENTATION §3 / §4 / §7 / §8 | Updated current gate, witness, priority and carried obligations; no new generalized pattern. |
| CHANGELOG | Review entry added. |
| ROADMAP | Current gate and priority updated; checkpoint remains active. |
| Selector manifest | Corrected gate acceptance indexed, original invalid gate preserved. |
| LESSONS | Existing single-authority, non-vacuity and receipt-vs-proof rules apply; no new generalized rule. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB-232 build record folded verbatim into volume D3 with exact filename, digest, historical commit and live references repaired. Current runtime report, original invalid attempt, correction, candidate CB-233 and TB201 comparator authorities retained. |
| Successor frozen | One definition turn named above; falsifiers and prohibitions stated; no successor work. |
| Turn boundary held | Runtime-free, no product/test/fixture/gate/selector/workflow mutation. |
| review_check.py boundary | Local checker passes product/test/build and all selector checks; exact history tests fail because the snapshot has no original Git objects. Independent GitHub comparison establishes rewrite base `8b7299b43764a6ba3444e5bc774a2f1b65e99731` is an ancestor (9063 ahead, zero behind); fetched all three original durable headings and verified they remain. No historical check claimed from synthetic Git. Documentation drift audit: zero errors, four warnings (pre-existing orientation size; three authorized living-document edits); protected headings retained. |
| STATUS lifecycle maintained | Entry 2026-11-29T19:17:12Z; root STATUS is sole formal closure authority. |
| Pushed to origin, branch in sync | Web snapshot has no origin checkout; remote apply/push receipt and exact branch/blob comparison are the verification boundary. Formal root STATUS is conditional on those checks and cleanup. No local `git status -sb` sync claim. |
