# TB-EXEC-202R — sphere assembly execution (2026-11-29 UTC)

## Situation

The corrected immutable test gate completed: 1072/1072 PASS, 1153 membership entries (81 deferred), all 1061 inherited comparisons equal under N1–N3. OO3's frozen sphere topology prediction passes. Independent review is pending; the last accepted gate remains TB-REV-201 (1061/1061), CP2 491/491; stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. No successor work started.

## Background and authority

The [CB-233R correction record](Architecture_M6_CP3_CB233R_TB202_Gate_Identity_Correction_Record_20261129.md) governs this execution. The [original invalid attempt](Architecture_M6_CP3_TB202_Sphere_Assembly_Execution_Report_20261129.md) remains immutable.

| Item | Exact authority |
|---|---|
| Candidate source | `a5f9312bd34449958a3bc7002683d94eca65e8bd` |
| Executor | `38599f5938a1469f68dfb6952c2daafb530d844d` |
| Candidate artifact | 15320109925 |
| Candidate ZIP SHA-256 | `e7e8701cba8416387567437a182c6cedde6c05922aebd549c0ebd8d143a21d8a` |
| Root checksum manifest | `4ef39b742c53f1fd90540fe8bd20c4e18117e8201a1a06b436ea493aec46c706` |
| Source archive | `54ca51cb218d0d74171ea3748e4a50f74d4a86c0d08ce01fe8cebd93a4627f97` |
| Corrected gate | `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` |
| TB201 comparator | 15309579314; ZIP `69f603c5a82aeafebfbf7731f9ea1de4aa0483a2380babc630f3a14bc9bf560e` |
| Request identity and mailbox key | `m6-cp3-tb202r-exec` |
| Dispatch event commit | `e4e769c7b1ac61131dcb808cbbdbf5cc7a16bcaa` |
| Request SHA-256 | `3c40236d7d3ce93b46b6863a696a45abd5e8501808a90d71e06ca2b22a0599f5` |

Terminal [run 46295955345](https://github.com/akashskypatel/Directional/actions/runs/46295955345), attempt 1, [runtime job 141449968910](https://github.com/akashskypatel/Directional/actions/runs/46295955345/job/141449968910). Both schema validators, parser, runtime and mailbox succeeded; compile, drive_apply and noop skipped. Wrapper 18:34:19Z–18:56:27Z, harness exit 0. Mailbox `.workflow-mailbox/m6-cp3-tb202r-exec/latest.json` on `workflow-mailbox` and immutable `runs/46295955345-attempt-1.json`; publication 18:57:00Z. Exact event, source and request digest match. No second test request.

## Assessment

| Archive | Artifact ID | ZIP SHA-256 | Internal checks |
|---|---:|---|---:|
| Candidate | 15320109925 | `e7e8701cba8416387567437a182c6cedde6c05922aebd549c0ebd8d143a21d8a` | 28/28 |
| TB201 comparator | 15309579314 | `69f603c5a82aeafebfbf7731f9ea1de4aa0483a2380babc630f3a14bc9bf560e` | 2130/2130 |
| TB202R result | 15325175434 | `ff86176432a180e6661c615e0cca7ad5b68a3ce238a51605fa0ba1f8a3784699` | 2152/2152 |
| Harness log | 15324871247 | `7eb96db592d1950e725fd56950b03be57bdcef2412fa482d8c5d8ce7f496bb21` | ZIP verified |
| Wrapper log | 15324663017 | `8c4276aab19ef5fc51ade413cafd2b33746a04fe239417f19ec07030262605d9` | ZIP verified |

Result SHA256SUMS `272cdb8ac6248f217e694445c88e5d437eadecce1f9a8921d43690f9e38a9f46`; ledger `770568277f5758416d6a967547044e5103550f9ef1725d5dad87bcba5c78526c`; membership `fca9dc3dec274280b1e7612f3f85c0aec50293453a2d8eca75c234d000d1b89f`; boundary `a2d2b3ce8fd0c1bf94800e1dfe2df71c373189c0b4449839e88226cb4902bd77`.

Preflight: prior verified snapshot 15322330801 (`5b2409892e1c414789f2ee9f23636522afcc6679`, 5996/5996 checks) plus exact correction patch `27c0861bd7d1e2caaf294e2b1ba8e7942c4e692a4db31f3857ae99a00c6de6bc` recovered from File Library. Corrected gate blob matches the executor; original and corrected gate have identical header and 1061-row prefix (`b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`). Only the new identities differ. The unchanged harness returned `SELF_CHECK_PASS cases=1072 deferred=81`. The candidate source/archive, six executable modes, five empty source-status records and GMP/GMPXX build evidence were verified. All five runtime dependency logs show GMP and no missing dependency. The dispatcher slot matches the request digest. No configure, compile, relink, benchmark, package repair, test/fixture/harness or product change. No native Directional binary ran locally.

The offline checker independently matches every manifest row to its ledger identity, raw-log digest, exact GoogleTest filter, one RUN/OK/PASS and resource command/exit. Full file inventories match checksum manifests. Harness CASE lines and final counters agree with the ledger and boundary. Membership equals the frozen 1072 gated and 81 deferred tuples with no extra, missing or duplicate entry. Zero RED, abnormal, missing, skipped, duplicate, bad control, unexpected pass, later-positive RED or bad red site; postflight true. All 491 CP2 prefix cases pass.

| Inherited comparison | Rows | Exact | N1 | N2 | N3 | Unexplained |
|---|---:|---:|---:|---:|---:|---:|
| TB201 → TB202R | 1061 | 647 | 410 | 0 | 4 | 0 |

All inherited non-hash ledger fields match. N1 changes only elapsed GoogleTest status times; N2 changes CRLF to LF; N3 compares complete `M3_CP4AB_FRAGMENT_DIAG record=region_support_projection` records split at the prefix as a multiset, with multiplicity and ordered non-record remainder preserved. Both sides contain 3288 complete projection records in inherited rows. N3-only rows 164, 174, 176, 179. Offline controls verify timing and line-ending equivalence, complete-record reorder, and reject removed, repeated or changed records, changed diagnostic values and changed test names. No new normalization or semantic exception.

| Row | Frozen guard | Verdict | Wall (s) |
|---:|---|---|---:|
| 1062 | `CertifiedQuadComplexAssembly.AssemblesEverySphereRegionIntoOneClosedComplex` | PASS | 12.26 |
| 1063 | `CertifiedQuadComplexAssembly.SphereComplexHasThePredictedCountsAndValences` | PASS | 11.99 |
| 1064 | `CertifiedQuadComplexAssembly.EveryVertexPointEqualsItsProvenancePoints` | PASS | 11.91 |
| 1065 | `CertifiedQuadComplexAssembly.WalkNodeVerticesAreThePlanNodePoints` | PASS | 12.03 |
| 1066 | `CertifiedQuadComplexAssembly.RepeatedAssembliesAreEqual` | PASS | 12.12 |
| 1067 | `CertifiedQuadComplexAssembly.AssemblyReceiptIsPublished` | PASS | 11.99 |
| 1068 | `CertifiedQuadComplexAssembly.RefusesEachTamperForItsOwnReason` | PASS | 12.14 |
| 1069 | `AssembledQuadMeshGeometry.EvaluationRoundsTheExactSumOnce` | PASS | 12.00 |
| 1070 | `AssembledQuadMeshGeometry.RepeatedMeshesAreBitEqualAndMatchTheEvaluator` | PASS | 12.06 |
| 1071 | `AssembledQuadMeshGeometry.SphereMeshValidatesAsClosedManifoldPureQuads` | PASS | 17.07 |
| 1072 | `AssembledQuadMeshGeometry.GeometryReceiptIsPublished` | PASS | 17.26 |

Each of the 1072 wall times and peak resident-memory measurements is retained in `resources/<row>.time.txt` in result 15325175434. The sum is 1317.52 s; peak 91268 KiB at row 899. TB201 measured 1437.04 s and 91128 KiB. The case set differs and the runner timing is uncontrolled, so no performance regression or speed-up is established.

### Verbatim receipts

Row 1067:

```text
SphereQuadComplexAssembly built=1 V=7272 E=14540 F=7270 chi=2 components=1 valences=3:14,4:7252,5:6, originsPerVertex=1:6816,2:444,3:12,
```

Row 1072:

```text
SphereQuadMeshGeometry pureQuads=1 nonManifold=0 inverted=0 degenerate=0 tJunctions=0 selfIntersecting=3 chi=2 edgeLength=[0.0121309,0.653221] quadArea=[1.08852e-05,0.0231879] quadsOpposingSourceNormal=1 doubleArithmeticDiffers=11575
```

### Interpretation and regression disposition

Row 1063 independently counts the returned quads and passes every OO3 assertion: V=7272, E=14540, F=7270, χ=2, one component, 14 valence-3, 7252 valence-4, 6 valence-5 vertices. The 1067 receipt confirms the same counts and 6816 single, 444 double and 12 triple origins. These are measured for the frozen sphere only. Row 1068's three typed tamper checks pass; two other refusal witnesses (`WorkLimitExceeded`, `InconsistentOrientation`) remain open. Row 1071 asserts pure quads, valid index ranges, zero counted nonmanifold elements and χ=2, not full geometry validity.

**OO4 — non-stable geometry findings:** Row 1072 records `selfIntersecting=3` and `quadsOpposingSourceNormal=1`. The first value counts `SelfIntersectingFace` issues (`PureQuadCompletion.cpp:4269–4270`), not necessarily distinct faces: `MeshValidator.h:150–153` checks projected intra-quad crossing or vanishing vector area, and `:421–448` reports the first intersection of non-adjacent polygon triangles. The second value counts the non-positive dot product of a quad vector area and interpolated area-weighted corner source normals (`SurfaceCellTracingDisplayTests.cpp:4090–4108`). `inverted=0` counts `FlippedFace` issues, whose edge orientation check is option-dependent (`MeshValidator.h:73,203–208`); it is not an independent source-relative orientation proof. Exact chart injectivity does not establish non-crossing straight 3D chords. The receipt supplies no issue face IDs or geometric witnesses, so neither the offending locations, overlap between counters, nor causal producer is established. Do not attribute them to slivers, unequal-region embedding, rounding or a specific validator defect without evidence. The frozen test intentionally prints these values; they are not frozen PASS assertions. No accepted-green loss or stable regression count change. The regression tracker carries these observations under OO4. The independent review must adjudicate the evidence, and the scheduled quality census must locate and classify the findings against DESIGN §2.1 and A8, including whether the output is structurally valid, which gates apply, and whether the optimizer can correct it. Do not promote any production disposition now.

## Recommendation

Next `M6-CP3-TB-REV-202` only, runtime-free independent review of the immutable result and source. Re-derive the complete comparison, membership, raw receipts and frozen OO3 census; adjudicate the A4/A7/A8 test authority, including the scope of the validator and OO4 observations. Keep HH2 aggregate budget, PP1 independent seam occurrence binding, missing assembly refusal witnesses, OO4 quality census, 65D staged dispatch, O53/HH1 four-sided domain completion, GG3, O50/O52, B1/B2 and J6 at their prior dispositions until their owning turns. No production wiring, changes to A3 counts/breakpoints or corner ownership, sliver deletion, B1/fallback repair, dispatch/veto change, or V5/CP3/497/D0/H4 promotion. PR #8 remains draft/open.

Procedure notes: the initial response used the verified prior snapshot plus exact identity correction instead of a new snapshot, and yielded before the full gate finished. No product bytes changed. The continuation recovered the final mailbox and verified documentation snapshot `ce4fbf9f76f647cf457e9bc6f89be9b3a2bb7af9`, run 46297918641, job 141456051585, artifact 15325005242, ZIP `500d6404017163344d07eb9fd0a31cef45f073eeaed3c23d8ceab49d0aaeec13`, source archive `c4326e6d1df0faf805815ece03d6f3480f0916f40847d7dff319b27ce1b3d4bc`, 5999/5999 checks. The full start checklist and cumulative tool-call ledger across both responses are not independently attested. No temporary test caller, no duplicate execution request, no policy edit.
