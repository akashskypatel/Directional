# TB-EXEC-220 — Four-sided disc balanced embedding — execution report

## Situation

Execution PASS: 1127/1127 registered cases; no D6 exact mismatch, behaviour-risk RED or D8 cost STOP. Immutable postflight PASS. Independent residual review remains pending; production `accepted=false`.

## Background

Authority: Future_Chat_Session_Handoff.md; Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md (D6/D8); CB-261 compile record; frozen TB220 gate inputs. PR #8 remains draft, open and unmerged. Entry STATUS commit ee32b4f4ac5089f1bb1663f970f0620d4bb0f5e0.

- Candidate artifact 15806165605, build run 47259375429, job 144794894135.
- Source and executor SHA: 104ea1ced84912d345d8c091f9342b336b1fde25.
- Candidate ZIP SHA-256: 9c7b2276d5abbd6ed01d79dcb161ad8132c5de1ad2b33baa85b6830727763277.
- Candidate root manifest SHA-256: b15e595fba48617c68276c901f98499565c4e882da380a8ba6fdc6b4ac1f97cf.
- Source archive SHA-256: 7e059a7b22a5a4318faa0d21ab19bea128ec66fa8e3fc4df1e88efae9cc1f9f0.
- Frozen manifest SHA-256: 88dcc55d5eeb7ddda1d94ec3afc29b9b1e82ae7252a20ffeff66ff592f1699b0.
- TB220 TSV SHA-256: 06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f.
- Deferred ledger SHA-256: fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce.
- Harness tools/m6_cp3_targeted_artifact_harness.sh SHA-256: 423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c.
- TB218 comparator artifact 15780961441, ZIP SHA-256 54681eb8e7d77eeb898b4e60e4646f01cfde366b0ea061c3c9e1d30c6dc4d5ab, root manifest SHA-256 6277f54660b60628b78e736334add65b0c7121e07eec8d75de164003b4962014, case TSV SHA-256 cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3.

## Assessment

Preflight: source snapshot 6163/6163 checksum checks; candidate 28/28 exact inventory and checksums; five empty source-status files; six archived executable modes; exact source identity; compile and preflight exits zero; GMP and runtimeExecution=false boundaries. Harness self-test 30/30 (synthetic tests only); self-check 1127 cases and 81 deferred. Selector membership 1208. First 1124 registrations unchanged; row 1125 renamed; two new rows. Comparator 2258/2258 exact inventory and checksums; 1125 PASS ledger entries with raw log hashes verified; 1206 members; immutable postflight true. TB219 disc slice was 22/22 PASS. No local product execution or rebuild.

Dispatcher event commit 312a0c1d12c8c3534460862dba7a5fbe832e3a30; request blob 30b1367735a545f37f2df4900f212d5a847a2bdc. Request and mailbox key: m6-cp3-tb220-four-sided-disc-balanced-embedding. Artifact retention request: 14 days. Workflow run 47262459626, runtime job 144805151868, terminal success (mailbox 2026-12-04T05:12:37Z). Schema, request and harness validation passed; compile/noop/drive apply skipped. Use https://github.com/akashskypatel/Directional/actions/runs/47262459626/job/144805151868 .

Snapshot run 47262104841, artifact 15806687463, ZIP SHA-256 a786c5e78c9803138a8108d9b25785372868346b970dbbf65016a5ca39675a0e, archive SHA-256 640be8c326d80ec577d1672ebcacf591878c040b5938cacd1e44850413fd1c14. Source snapshot event 077ec5f5c03d7872eb95d5f7f56d0fbb4739dbed. Cleanup run 47262560014 passed; result 15808015986 and log 15807931248 checksums verified. Cleanup commit f97d57369f67ab6d20f420eea988ebe83b5d9011 removed the snapshot trigger and manifest only; zero PR comments deleted. Document drift audit on snapshot: zero errors, one existing ROADMAP size warning.

Procedural deviations: initial authority documents were read directly before snapshot selection; cleanup manifest registration followed trigger creation; complete tool-call ledger and mandatory start-checklist completion were not established. Exact snapshot subsequently verified. The existing full-gate harness executes the full run before D6/D8 comparison; no new harness or test change. The prior TB218 gate took 5398.83 seconds, which exceeds the 20-minute chat bound. Do not cancel or partition the running gate to fit the chat bound. The full gate was not repeated. The existing harness applies D6/D8 comparisons after execution, not during execution; no STOP condition occurred. Historical start-checklist and tool-call ledger completion remain unproved. No new regression is established. CP2 491/491, prior stable 67/17/50, debt 1 and deferred 81 remain unchanged; production acceptance remains false.

### Terminal evidence (2026-12-04 UTC)

- Result artifact `15811638805`: ZIP SHA-256 `daedccc79c5312c9160c27aa57a194382dd870edfc7b5a61d5988427237cb5e1`; manifest SHA-256 `03c03fc08cf6d7370ec7935972f152ea46bfbd9ed63b013c38e273233edc949d`, exact inventory and 2262/2262 checksums. Harness log artifact `15811384415`: ZIP SHA-256 `007fb9b8158c20ea2faa8a280a0ca2b0f9795ba0ccfecb93b298e2adb588948b`. Baseline TB218 exact ZIP and 2258/2258 checksums also verified. No configure, rebuild, relink, repair, benchmark or product execution in the continuation container.
- 1127/1127 PASS, individually fresh processes; exact identity, ledger, exit, single-test PASS and raw-log hashes verified. 1208 unique members (1127 GATED, 81 DEFERRED). First 1124 registrations unchanged, 1125 renamed, 1126–1127 added. No missing, duplicate, skipped or abnormal case. Immutable postflight PASS.
- D6 inherited: 1111/1111 equal (785 exact, 326 N1/N2, zero unequal); non-hash metadata equal. Exceptions only 1050, 1067, 1072, 1083, 1085, 1086, 1116, 1119–1125. Row 1063 differs only in GoogleTest timing suffixes. Behaviour-risk rows 1085/1110/1112/1115/1116 PASS. Row 1085: faces 5907/5933/5934/5935, one quad hit, two pair hits, one opposed. Row 1116 retained refusal `region=0 lifted-quad-not-positive quad=70` and hit `region=7 localQuad=945 face=5934 lifted-quad-self-intersecting quad=0`. No vanished negative control.
- Exact assembly 1067: V5976/E11948/F5974, chi2, one component; valences 3:14/4:5956/5:6; origins per vertex 1:5520/2:444/3:12. Row 1050: six unequal-side discs each 985 quads, 1052 vertices, 132 boundary vertices; grid regions 2/4 each 32 quads, 66 vertices. Positive-weight row 1086 retains zero quad self-intersection, pair intersection and opposed normal. Row 1083: 5974 faces; 23890 pairs sharing vertex, 17817267 pruned disjoint, 194 tested, zero unprunable faces or intersection/opposed/validator-self-intersection counts.
- Rows 1119/1120: 64 fields each, exact agreement; `accepted=false`; 5974 quads, 5976 vertices, 8 singularities, 53766 forward/1344 reverse samples; field edges 23896 total/924 seam/22972 interior. Row 1123 reverse triangulation count 11948 derived from the source assertion (not printed separately). Rows 1124/1125: 258/363 lines; layout and dimensions match; three aggregate lifted ranks agree with row 1121. Grid regions 2/4 field and forward receipts equal the baseline. New rows 1126/1127 PASS; exhaustive in-domain box through 16 is a pinned witness, not general production acceptance.
- D8: summed case wall time 4692.81 s vs 5398.83 s (−13.08%, uncontrolled runners), cap 5938.7 s. Maximum row 1119 = 230.25 s (prior 329.54 s), cap 600 s. No inherited row exceeds max(30 s, 2×prior). Row 1125 = 76.70 s, 1126 = 0.00 s, 1127 = 15.39 s, 1116 = 14.64 s. No cost STOP; no controlled performance claim.

### Measured quality, not acceptance

| Measure | TB218 | TB220 |
|---|---:|---:|
| Square pooled min angle (deg) | 5.65984 | 35.89796 |
| Square pooled P5 angle (deg) | 23.50225 | 78.82209 |
| Bulk min/P5 angle (deg) | 5.65984 / 21.98562 | 45 / 78.96063 |
| Field median / P95 (deg), row 1119 | 24.75716 / 43.2980 | 7.35229 / 18.9567 |
| Interior field median (deg), row 1121 | 25.20246 | 7.505535 |
| Lifted min/P5 angle (deg) | 4.19908 / 26.07337 | 24.50157 / 63.00845 |
| Lifted max/P95 angle (deg) | 178.2837 / 154.515 | 169.7557 / 117.5649 |
| Aspect P95/P99 | 8.027 / 12.464 | 2.65485 / 4.27925 |
| Scaled Jacobian min/P5 | 0.001636 / 0.29931 | 0.133673 / 0.813639 |
| Surface distance P95/max | 1.12423 / 1.31075 | 0.359406 / 0.550421 |
| Size ratio P95 | 1.80283 | 2.12131 |
| Forward distance P95 | 0.0478983 | 0.0503682 |

The last two directional predictions miss; carry the misses to Review (not a D6/D8 STOP). Interior field median by region 0–7: 7.40744, 7.35637, 7.02313, 7.81485, 7.02313, 7.79360, 7.29698, 7.49820 deg. The 15.0-degree falsifier and residual attribution belong to the independent Review. No root-cause, production-quality, tier or checkpoint promotion.

## Recommendation

Next `M6-CP3-TB-REV-220`, residual-only independent Review on the retained result, TB218 comparator and frozen D1–D11. Verify D6/D8 and evaluate the registered 15.0-degree falsifier, residual quality and directional misses; prepare the owner route-B decision if a residual remains. Keep general-input risk D11 and all existing obligations open. No new execution or repair; no CP3/497/D0/H4/V5 or production promotion. CP2 491/491; stable 67/17/50, debt1/deferred81. The execution turn does not start Review.
