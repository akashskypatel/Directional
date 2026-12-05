# TB-EXEC-204 — sphere quality census and region-draft determinism execution (2026-11-30 UTC)

## Situation

Execution complete, independent acceptance pending. 1084/1084 PASS; 1082 prior rows equal (625 exact, 455 N1, 2 N3; rows 172/174); all five receipt groups byte-identical; membership 1165 (81 deferred). Independent review pending. No new stable event; CP2 491/491, stable 67/17/50, debt1/deferred81. Last accepted gate remains TB-REV-203R 1082/1082. No tier or production decision.

## Background

Authority: [CB-239 build](Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Code_Build_Record_20261130.md), [exact manifest](gates/Architecture_M6_CP3_CB238_CB239_TB204_Sphere_Quality_Census_Exact_Manifest.md), [TB203R comparator](Architecture_M6_CP3_TB203R_Resource_Overflow_Witness_Execution_Report_20261130.md).

| Item | Exact authority |
|---|---|
| Source and executor | `86011e0db824c1a9646bfcfa154dff3fde466842` |
| Candidate | 15360482361; ZIP `b529693af05c92c1892297f3aae1ba7f463b9e82489d65c8b095b879e83c7259` |
| Root manifest | `f9316b5dc798e3007476ff96285e0efc364ba12867dddbee2e73b28b956481f3` |
| Source archive | `638abcde3ec15aa3de7344deb6bdcb7c2c6cea58bf33ea23e9d61ac53a3b073a` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Gate | `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`, 1084 rows |
| Deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 deferred, 1165 total |
| Comparator | 15352096042; ZIP `908f7815dc7946de4523c3fa31d4362e807afcd15641bbe44b998aa8d979c085` |
| Snapshot | Source `63cdaa95572f7e16778487275f0a3bd27aa140b4`, run 46388349214, job 141744392366, artifact 15361931855, ZIP `2ff1f487bd3050459f1870393d1ff232e208e01feffc92e4c85249216f004572` |
| Dispatch | Event commit `a05bc099ec0dda1f6a2385f99886f39c61f78953`, request/mailbox key `m6-cp3-tb204-exec`, request SHA-256 `a5fdf576909e2a96ecf3dfcfde9118327d601882bddcd9221c7102e94c02cbd4` |
| Runtime | [run 46388780957](https://github.com/akashskypatel/Directional/actions/runs/46388780957), job 141745965375, attempt 1, success; mailbox published 09:46:47Z |
| Result | 15364252863; ZIP `01bc2aabeb71dd5352a8bf5ab35d7e5b2f456501303501f7af2b348c7e17712e`; root SHA256SUMS `517c4cdf52af1a35e4c0b5fb9eb7116d143b9fab35237cbefeacb42066342ec2` |
| Harness log | 15363798352; ZIP `67ecf2fcb88ebe1bef340003ee9af6c1a2c0b784c6e2bcd149d813c69ff40a6c` |
| Reusable log | 15363738306; ZIP `3973e321c8e5713d577d559486381f6403e34b2ee68e353bb1210416202da546` |

## Assessment

Snapshot 6025/6025; candidate 28/28; comparator 2172/2172; result 2176/2176 file hashes verified. Candidate compile exit 0, GMP/GMPXX, exact archived test postimages and executable modes. Mailbox event/source/request digest matches. Both schema jobs, parser, runtime and mailbox publisher success. Compile, patch and noop skipped. Reusable log confirms exact executor, semantic source, harness hash, runtimeExecution=true, harness_exit=0. Execution boundary: planned/executed/passed 1084 each; red, abnormal, missing, skipped, duplicate, control_bad, unexpected_pass, later_positive_red and red_site_bad all zero; membership 1165; postflight true; compile/relink/configure/benchmark false; exit 0. No project binary executed locally. All case identities, binary/test pairs, raw log hashes, exact GoogleTest selections, single PASS and resource exit receipts checked. All 1084 harness CASE records match ledger in order; terminal summary matches boundary. Gate prefix and deferred ledger hashes match frozen inputs. The 1165 membership entries equal the exact gated/deferred set.

All 1082 prior ledger rows equal excluding raw-log SHA-256; raw logs 625 exact, 455 N1, 0 N2-only, 2 N3 (172/174). N1 only GoogleTest status times; N2 only CRLF to LF; N3 complete projection records with multiplicity and ordered remainder unchanged. Both have 3640 projection records. No other normalization. N3 ordering drift persists; its cause is not established.

| Prior receipt row | Lines | SHA-256 (no terminal LF) | Comparison |
|---|---:|---|---|
| 1045 | 8 | `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` | byte-identical |
| 1050 | 8 | `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` | byte-identical |
| 1056 | 1 | `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f` | byte-identical |
| 1067 | 1 | `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c` | byte-identical |
| 1072 | 1 | `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad` | byte-identical |

### QC1 / UU2 — row 1083

PASS, raw SHA-256 `5b569f563261152d8e72cdcad9b89a849c5cf004a1c5d6052e6dd202b48f896f`. The validator findings are covered by the census test. Two self-intersecting quads, six intersecting non-adjacent pairs, one opposed source normal; implicated regions 1 and 7. The three validator issues were a lower bound, not the complete hit count. No cause or tier inferred. Verbatim receipts:

```text
SphereQualityHit predicate=quad_self_intersects face=2367 regions={1}
SphereQualityHit predicate=quad_self_intersects face=6338 regions={7}
SphereQualityHit predicate=triangles_intersect3 faces=2337,2397 regions={1}
SphereQualityHit predicate=triangles_intersect3 faces=2338,2397 regions={1}
SphereQualityHit predicate=triangles_intersect3 faces=6154,6269 regions={7}
SphereQualityHit predicate=triangles_intersect3 faces=6264,6269 regions={7}
SphereQualityHit predicate=triangles_intersect3 faces=6266,6271 regions={7}
SphereQualityHit predicate=triangles_intersect3 faces=6270,6271 regions={7}
SphereQualityHit predicate=opposes_source_normal face=6338 regions={7}
SphereQualityCensus faces=7270 quadSelfIntersecting=2 pairsSharingVertex=29074 pairsPrunedDisjoint=26384004 pairsTested=9737 unprunableFaces=0 pairIntersecting=6 opposedSourceNormal=1 validatorSelfIntersecting=3
```

### QC2 / UU3 — row 1084

PASS, raw SHA-256 `cd7e447626dd9929ff1db5e849ab5a31a0e165348e72e221d555ba493d4e884a`. Fixed-input in-process region id/order and canonical boundaries match; canonical boundary multisets match under the frozen permutation. Component 1 id order does not coincide under permutation; this is measured, not asserted. This does not explain cross-process N3 drift. Complete verbatim output:

```text
Running main() from ../../Directional/Directional/external/googletest/googletest/src/gtest_main.cc
Note: Google Test filter = SurfaceCellAuthorityContractCutover.RegionBoundariesAreRunStableAndSourceFaceRowPermutationInvariant
[==========] Running 1 test from 1 test suite.
[----------] Global test environment set-up.
[----------] 1 test from SurfaceCellAuthorityContractCutover
[ RUN      ] SurfaceCellAuthorityContractCutover.RegionBoundariesAreRunStableAndSourceFaceRowPermutationInvariant
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=8 source_submesh_boundary_edges=8 interior_barrier_edges_one_side=0 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=8 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=1 support_E_int=8 support_V_total=9 support_E_total=16 support_F=8 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=8 source_submesh_boundary_edges=8 interior_barrier_edges_one_side=0 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=8 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=1 support_E_int=8 support_V_total=9 support_E_total=16 support_F=8 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=1 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=1 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=8 source_submesh_boundary_edges=8 interior_barrier_edges_one_side=0 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=8 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=1 support_E_int=8 support_V_total=9 support_E_total=16 support_F=8 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=8 source_submesh_boundary_edges=8 interior_barrier_edges_one_side=0 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=8 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=1 support_E_int=8 support_V_total=9 support_E_total=16 support_F=8 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=1 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=1 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=8 source_submesh_boundary_edges=8 interior_barrier_edges_one_side=0 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=8 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=1 support_E_int=8 support_V_total=9 support_E_total=16 support_F=8 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=8 source_submesh_boundary_edges=8 interior_barrier_edges_one_side=0 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=8 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=1 support_E_int=8 support_V_total=9 support_E_total=16 support_F=8 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=1 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=0 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
M3_CP4AB_FRAGMENT_DIAG record=region_support_projection region=1 source_faces_connected=true excluded_source_vertices=6 source_submesh_boundary_edges=6 interior_barrier_edges_one_side=2 interior_barrier_edges_both_sides=0 trace_cut_source_faces=0 split_source_fragments=4 fragment_corner_attributions=0 whole_minus_reduced_euler=0 support_V_int=0 support_E_int=3 support_V_total=6 support_E_total=9 support_F=4 support_chi_reduced=1 support_chi_whole_source_faces=1
RegionDraftPermutationReceipt component=0 regions=1 permutedRegions=1 idOrderCoincides=1
RegionDraftPermutationReceipt component=1 regions=2 permutedRegions=2 idOrderCoincides=0
[       OK ] SurfaceCellAuthorityContractCutover.RegionBoundariesAreRunStableAndSourceFaceRowPermutationInvariant (5037 ms)
[----------] 1 test from SurfaceCellAuthorityContractCutover (5037 ms total)

[----------] Global test environment tear-down
[==========] 1 test from 1 test suite ran. (5037 ms total)
[  PASSED  ] 1 test.
```

### Resource observations

| Row range | TB203R wall sum (s) | TB204 wall sum (s) |
|---|---:|---:|
| 1-491 | 201.83 | 266.72 |
| 492-1015 | 573.48 | 744.29 |
| 1016-1041 | 114.54 | 146.04 |
| 1042-1072 | 356.44 | 471.98 |
| 1073-1082 | 116.03 | 157.84 |
| 1-1082 | 1362.32 | 1786.87 |
| 1083-1084 | 0.00 | 31.52 |
| 1-1084 | 1362.32 | 1818.39 |

Peak resident set: 91128 → 91340 KiB, row 899 in both. Different uncontrolled hosted runners; no causal performance attribution or timing gate. No new stable regression. OO4/RR3 remains the owner tier/quality mechanism question; UU1 staged admission and embeds remain 65D. UU2/UU3 execution passes, independent review pending.

The initial connector document reads preceded the verified snapshot. Full cumulative start-checklist and tool-call accounting not attested. No product, test, fixture, selector, harness, workflow or PR metadata mutation. Historical build and comparator authorities are retained because the independent review needs them.

## Recommendation

Next `M6-CP3-TB-REV-204` only after formal STATUS closeout. Independently review package, gate, exact receipts, census coverage and pruning, fixed-input and permutation diagnostic, normalization and drift limits. Do not grant tier or product acceptance without the owner decision. No rebuild, runtime replay, validator relaxation, or V5/CP3/497/D0/H4 promotion. UU1, O53/HH1, GG3 and Vase remain pending.
