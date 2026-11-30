# TB-EXEC-205 — sphere quality diagnosis execution (2026-11-30 UTC)

## Situation

Execution complete. Independent acceptance pending. 1086/1086 PASS; all 1084 prior rows equal (779 exact, 305 N1, zero N2/N3/material); seven receipt groups byte-identical; membership 1167 (81 deferred). Row 1085 reproduces all 11 implicated faces. Zero of 11 are below their region p5 compression threshold, so the frozen compression-tail hypothesis is rejected. Row 1086 passes: the test-side positive-weight map moves all 41 free vertices in regions 1 and 7, preserves V7272/E14540/F7270, and reports zero quad hits, zero pair hits, zero opposed source normals. No product change or general geometry proof. Independent review pending; last accepted gate TB-REV-204 1084/1084. No tier decision or V5/CP3/497/D0/H4 promotion. CP2 491/491; stable 67/17/50, debt1/deferred81.

## Background

Authority: [CB-241 build](Architecture_M6_CP3_CB241_P13_Positive_Weight_Counterfactual_Code_Build_Record_20261130.md), [CB-240 build](Architecture_M6_CP3_CB240_P13_Sphere_Quality_Diagnosis_Code_Build_Record_20261130.md), [frozen execution contract](gates/Architecture_M6_CP3_CB240_CB241_TB205_Sphere_Quality_Diagnosis_Exact_Manifest.md), [TB204 comparator](Architecture_M6_CP3_TB204_Sphere_Quality_Census_Execution_Report_20261130.md).

| Item | Exact authority |
|---|---|
| Source and executor | `420cb6ce3fdf437eb283d64fbf6b84c4fb4f074e` |
| Candidate | 15379154439; ZIP `2e93eff366036f14d949ede803782ecd82f317ec7eb5b54cf2d66e417ef1098f` |
| Root manifest | `561be17560e9f81c213ed820c6d1310a17394aabfda482b42e8e34085dece02f` |
| Source archive | `c21d5c6a51560c80168ddb4262c4b9cadd6d8afeb868d2d0cfbbdcace816f3f6` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Gate | `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`, 1086 rows |
| Deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 deferred, 1167 total |
| Comparator | 15364252863; ZIP `01bc2aabeb71dd5352a8bf5ab35d7e5b2f456501303501f7af2b348c7e17712e` |
| Snapshot | Source `264894e88bb214f585c204c3b1c97def843e112b`, run 46427277060, job 141877474719, artifact 15381887174, ZIP `78383180f67ddbc4e7d2486356023469844a7f7df35cf43d575a2b44dec0bb03` |
| Dispatch | Event `a951deb8f4fb0af2e0758625354c9a9a7a3a3757`, key `m6-cp3-tb205-exec`, request SHA-256 `7a712fe01ce6a38c7f300085dc46ae7f49eec296e200d3bc723fa3ace12a910a`, blob `b768661eeeb44ebc656c2f5c560d5304af9840ab` |
| Runtime | [run 46427987225](https://github.com/akashskypatel/Directional/actions/runs/46427987225), job 141880060140, attempt 1, success; mailbox 2026-11-30T13:56:07Z |
| Result | 15386196133; ZIP `8965f5857712938700203e73cedaf565fcacafad119d1644335f39e245c479fb`; root SHA256SUMS `9f2b4a83383574b82e9717477a6b018c6a4f0ee5576583e7f1620964bd15f295` |
| Harness log | 15386976067; ZIP `58b8e7759b7b02cc1443ff70959e0c70b6e9c74b994b226d79d089702d473817` |
| Reusable log | 15386526100; ZIP `d79d9e4647901687a9f4ff3253354d36c2405b0e27fb5d68984fb56954f0a539` |

## Assessment

Snapshot 6035/6035, candidate 28/28, comparator 2176/2176 and result 2180/2180 manifest checks passed. The ZIP hashes match the mailbox. The candidate metadata confirms compile exit 0, GMP/GMPXX linkage, clean source, correct test postimage and executable archive modes. The gate, harness, prefix and deferred ledger hashes match the frozen contract. Both workflow schema checks, parser, runtime and mailbox publisher succeeded. Compile, patch and noop jobs were skipped. The reusable log confirms exact executor, semantic source, harness and `harness_exit=0`.

The execution boundary reports planned/executed/passed 1086 each, membership 1167, `postflight=true` and `exit=0`. Red, abnormal, missing, skipped, duplicate, control_bad, unexpected_pass, later_positive_red and red_site_bad are all zero. Compile/relink/configure/benchmark are false. Every ledger row matches its frozen identity, binary, test and expected PASS. The local checker verified each raw-log digest, single GoogleTest selection, PASS, resource exit and ordered harness CASE record. The terminal harness summary matches the boundary. Membership equals the exact disjoint sets of 1086 gated and 81 deferred pairs. No project binary ran locally. No rebuild, repair, product, test, fixture, selector or harness mutation occurred.

The 1084 inherited ledger rows match every non-log-hash field. Raw logs: 779 byte-identical, 305 with GoogleTest status elapsed-time changes only (N1), zero N2, zero N3, zero material differences. Both archives contain 3674 region-support projection records in these rows. No N3 normalization was necessary in this pair. This does not discharge the previously observed cross-process order drift (UU3).

| Prior receipt row | Lines | SHA-256 (no terminal LF) | Comparison |
|---|---:|---|---|
| 1045 | 8 | `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` | byte-identical |
| 1050 | 8 | `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` | byte-identical |
| 1056 | 1 | `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f` | byte-identical |
| 1067 | 1 | `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c` | byte-identical |
| 1072 | 1 | `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad` | byte-identical |
| 1083 | 10 | `9e2da4783993b1fae06c643289f4a5a48c18049be06093897851f1b104572845` | byte-identical |
| 1084 | 2 | `511d151913a9aa14563738aaf6321c8f9a06c5e1a5657e14bc7dc86dab07c592` | byte-identical |

### QD1 — row 1085

PASS; raw SHA-256 `e085d12baf9e2b5e92db7f679b29c2d10d6d062e35b7a4fd0063626dbe9b8dfd`. The 11 recomputed face IDs equal the union of all TB204 row-1083 hits. The hit counts match: two quad hits, six pair hits, one opposed normal. Every face has one reported region-local binding. The φ area ratio is square area per unit 3D area, normalized by the region median. Region 1 p5 is 0.384763; region 7 p5 is 0.381438. Every implicated face is above its region p5. The minimum implicated percentile is 13.3222. The two quad self-intersection faces are at percentile 100. Thus the predeclared compression-tail hypothesis is rejected. This is a diagnostic outcome, not a failed gate. Other distortion mechanisms and the underlying cause remain open. Verbatim receipts:

```text
SphereDiagnosisImplicated faces=2337,2338,2367,2397,6154,6264,6266,6269,6270,6271,6338, quadHits=2 pairHits=6 opposed=1
SphereDiagnosisRegion region=0 quads=1201 phiAreaRatio min=0.564719 p1=0.635187 p5=0.65845 median=1 max=9.12349
SphereDiagnosisRegion region=1 quads=1201 phiAreaRatio min=0.23304 p1=0.326719 p5=0.384763 median=1 max=6.65569
SphereDiagnosisRegion region=2 quads=32 phiAreaRatio min=0.778541 p1=0.778541 p5=0.778541 median=1 max=6.02661
SphereDiagnosisRegion region=3 quads=1201 phiAreaRatio min=0.362043 p1=0.369845 p5=0.500975 median=1 max=6.79484
SphereDiagnosisRegion region=4 quads=32 phiAreaRatio min=0.778541 p1=0.778541 p5=0.778541 median=1 max=6.02661
SphereDiagnosisRegion region=5 quads=1201 phiAreaRatio min=0.317369 p1=0.336429 p5=0.456756 median=1 max=18.0049
SphereDiagnosisRegion region=6 quads=1201 phiAreaRatio min=0.649262 p1=0.687903 p5=0.727987 median=1 max=6.92977
SphereDiagnosisRegion region=7 quads=1201 phiAreaRatio min=0.230684 p1=0.323728 p5=0.381438 median=1 max=60.861
SphereDiagnosisFace face=2337 region=1 localQuad=1136 phiSignedArea=0.000403855 phiMinAngleDeg=49.0247 phiAreaToRegionMedian=0.957527 area3d=0.000945791 edges3d=0.0356493,0.0599097,0.0445766,0.0352136 diagonalLineDistance=0.000711514 phiAreaRatio=0.677708 percentileInRegion=13.7386
SphereDiagnosisFace face=2338 region=1 localQuad=1137 phiSignedArea=0.000408844 phiMinAngleDeg=48.2774 phiAreaToRegionMedian=0.969355 area3d=0.000931406 edges3d=0.0338827,0.018082,0.039786,0.0599097 diagonalLineDistance=0.00121212 phiAreaRatio=0.696676 percentileInRegion=14.2381
SphereDiagnosisFace face=2367 region=1 localQuad=1166 phiSignedArea=0.000412925 phiMinAngleDeg=48.3895 phiAreaToRegionMedian=0.979032 area3d=9.84671e-05 edges3d=0.0445766,0.0182442,0.0246231,0.0408615 diagonalLineDistance=0.000794511 phiAreaRatio=6.65569 percentileInRegion=100
SphereDiagnosisFace face=2397 region=1 localQuad=1196 phiSignedArea=0.000421995 phiMinAngleDeg=47.7927 phiAreaToRegionMedian=1.00054 area3d=0.00101821 edges3d=0.0246231,0.0277252,0.0359381,0.0429969 diagonalLineDistance=3.32755e-17 phiAreaRatio=0.657786 percentileInRegion=13.3222
SphereDiagnosisFace face=6154 region=7 localQuad=85 phiSignedArea=0.00168098 phiMinAngleDeg=77.9564 phiAreaToRegionMedian=3.98555 area3d=0.00277826 edges3d=0.0447917,0.160293,0.0876683,0.0418003 diagonalLineDistance=0.000320912 phiAreaRatio=0.950365 percentileInRegion=46.7111
SphereDiagnosisFace face=6264 region=7 localQuad=195 phiSignedArea=0.000417007 phiMinAngleDeg=48.5763 phiAreaToRegionMedian=0.98871 area3d=0.000567313 edges3d=0.0201417,0.0876683,0.0525286,0.0341866 diagonalLineDistance=0.0017707 phiAreaRatio=1.15457 percentileInRegion=54.9542
SphereDiagnosisFace face=6266 region=7 localQuad=197 phiSignedArea=0.000412925 phiMinAngleDeg=48.3895 phiAreaToRegionMedian=0.979032 area3d=0.000781296 edges3d=0.0142087,0.0696901,0.0255927,0.0491055 diagonalLineDistance=0.00106657 phiAreaRatio=0.830149 percentileInRegion=23.98
SphereDiagnosisFace face=6269 region=7 localQuad=200 phiSignedArea=0.000417914 phiMinAngleDeg=47.6422 phiAreaToRegionMedian=0.99086 area3d=0.000542819 edges3d=0.0255927,0.0718502,0.0942373,0.0460373 diagonalLineDistance=6.39778e-17 phiAreaRatio=1.2093 percentileInRegion=67.0275
SphereDiagnosisFace face=6270 region=7 localQuad=201 phiSignedArea=0.000426984 phiMinAngleDeg=47.0454 phiAreaToRegionMedian=1.01237 area3d=0.000612788 edges3d=0.0947687,0.0195197,0.028118,0.0718502 diagonalLineDistance=1.10581e-17 phiAreaRatio=1.09447 percentileInRegion=53.8718
SphereDiagnosisFace face=6271 region=7 localQuad=202 phiSignedArea=0.000413832 phiMinAngleDeg=47.5642 phiAreaToRegionMedian=0.981183 area3d=8.63332e-05 edges3d=0.0195101,0.070956,0.0702343,0.0220423 diagonalLineDistance=3.13345e-16 phiAreaRatio=7.52916 percentileInRegion=99.6669
SphereDiagnosisFace face=6338 region=7 localQuad=269 phiSignedArea=0.000421769 phiMinAngleDeg=47.8126 phiAreaToRegionMedian=1 area3d=1.08852e-05 edges3d=0.0331399,0.0325131,0.0383862,0.0384405 diagonalLineDistance=0.000166397 phiAreaRatio=60.861 percentileInRegion=100
```

### QD2 — row 1086

PASS; raw SHA-256 `459b35acfcd19eae7c6ae4de127cb33c346702ae71f8e523b0d934543b7e8acd`. The test-side mean-value positive-weight map remaps only regions 1 and 7. All 21 and 20 free vertices moved, respectively. The frozen assertions for map, support, seam and assembly success and nonempty mesh passed. The census reports zero quad hits, zero intersecting non-adjacent pairs, zero opposed normals. Vertex/edge/face counts match the baseline. The pair count tested changes from 9737 to 7768. This is evidence that an alternate map can remove the measured issues on this fixture. It neither reverses the QD1 falsifier nor proves a general cause, complete geometry validity, production readiness or tier. Verbatim receipts:

```text
PositiveWeightPhiRegion region=1 freeVertices=21 movedVertices=21
PositiveWeightPhiRegion region=7 freeVertices=20 movedVertices=20
PositiveWeightPhiCensus V=7272 E=14540 F=7270 quadSelfIntersecting=0 pairsTested=7768 pairIntersecting=0 opposedSourceNormal=0 implicated=
```

### Resource observations and regression disposition

Inherited process wall-time sum: TB204 1818.39 s, TB205 1827.22 s (+0.49%). Rows 1085 and 1086 took 16.09 s and 27.22 s. The new rows have no previous counterpart. Hosted runners are not a controlled timing comparison; no causal or stable performance regression is established. The pinned quality defect (OO4/RR3) remains open in the product. The counterfactual is test-only. No accepted-green loss, new stable regression or new product defect was observed. Stable totals remain 67 events / 17 categories / 50 recurrences; CP2 491/491, produced-witness debt 1, deferred 81. Accepted gate remains TB-REV-204 1084/1084.

Snapshot trigger cleanup succeeded in the preceding continuation: run 46428715142, artifact 15384990719. The current continuation reused the verified snapshot after a commit comparison proved the intended source and gate paths unchanged. It did not dispatch another gate. An initial local verification script could not resolve `./`-prefixed archive member names; the reader was corrected without changing any archive or verification assertion. All checks then passed. The local source archive is not a Git checkout; exact branch differences are checked through the GitHub connector.

## Recommendation

The only authorized successor is `M6-CP3-TB-REV-205`, after the execution closeout. Independently check the result and all frozen predicates, including the QD1 falsifier and QD2 scope. Do not rerun, repair or change the tests during review. Do not decide the tier or promote the gate in this execution turn. Present the diagnosis to the owner after TB-REV-205. Retain UU1/HH2, UU3, O53/HH1, GG3, Vase and the remaining obligations. PR #8 stays open, draft and unmerged.
