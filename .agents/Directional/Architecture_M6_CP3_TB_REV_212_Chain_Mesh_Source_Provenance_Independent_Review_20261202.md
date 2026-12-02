# M6-CP3-TB-REV-212 — independent review (2026-12-02 UTC)

## Situation

Accept the frozen 1109-row gate and four isolated source-provenance and ownership witnesses. No runtime in this review. No product or checkpoint promotion. No successor work started.

## Background — immutable authority

| Item | Exact identity |
|---|---|
| Candidate | 15584802334; source/executor `ad0f7518aaea22cd75c5d5abe437969320d45641`; ZIP `4f095e87ed60e4c09ae916aef30ced7c5806ff0d171912ec8020cf579b44652b`; 28/28 checks |
| Result | 15588641665; ZIP `c4ecbb2836d416ba958aeca9938a97ed0145c1f569455585590e46b7f6f4bde2`; 2226/2226 checks |
| Reference | 15570169891; ZIP `a60eccc1d96e28a24c26e984b8ca0b5c97fbc09d3331a72518d1368533351013`; 2218/2218 checks |
| Run | 46845218995; runtime 143335934947 and mailbox 143355930147 succeeded; compile skipped; event `7302db6b061afba66cd36ad5f81ccb6369b036df` |
| Exact manifest | `ac8f631ca0cc9290f3a8fc8e2c13d3bcdae552fcd9177794d57983d948dc9689` |
| Gate / prior prefix | `355b031c0c61f04466d670f0da84eca0481d2c3663853984218569b11519e132` / `3a823d6e3369dbe900ac6996f91848788eca27a9610d5be020fd1ba70e8b0344` |
| Deferred / harness | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` / `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Review snapshot | `7897d9391a4217faae5aaa0ad409de25ccea4ad4`; run 46857409461, artifact 15591704204, ZIP `75cfbc74aeb989d3d6d26c0ce6293d9af66dbf3e1a1ff8318df4b4264515d087`; 6108/6108 checks |

## Assessment

Independent read-only parser verifies exact inventories, all 1109 verdicts, raw log hashes, filter/RUN/OK/PASS records, resource commands and exits, ordered CASE receipts and membership. Same ledger/log checks pass for all 1105 reference rows. Prefix byte-identical; 1190 unique members = 1109 gated + 81 deferred. Inherited comparisons: 591 exact, 514 N1-only. New comparisons: two exact, two N1-only. N1 removes only GoogleTest elapsed-time suffixes; N2 (CRLF to LF) unnecessary; no N3. Re-derived new log expectations by name substitution in reference rows 1105/1103; their raw hashes match the frozen manifest. The 334-line fixture block occurs once and unchanged in rows 1106 and 1108 (SHA-256 `cdd9197fa7caaa6e0b0ed5bb2a95a0b44a06510901b9454734712a21d40fc64a`); absent in 1107 and 1109. Boundary receipts and original runtime/compile separation verified. Candidate metadata records eight compiled targets, GMP/GMPXX link evidence, six executable modes, empty source status, compile-only boundary and zero build/preflight exit codes.

Frozen diff `ccf307ebbdd055eac607a973bf951566659083875814c0c45013fd4628ef23ba` reverse-applied in scratch; preimages `1c1627dd`, `19f0e9c9`, `77b34fe5` match; forward application restores all three candidate postimages `6b7c5ae7`, `9f406eaf`, `0ba690c8` with exact SHA-256. Source archive PAX commit matches. GitHub compare shows no product, test, selector or gate drift from semantic source to snapshot.

- R1–R4: `AssembledQuadMeshGeometry.cpp:104–201` binds source face rows and count, checks canonical exact point and rounded chain position, chooses lowest supporting row for vertex/edge and exact topology row for face, refuses missing support or mixed region/sheet. Writes row-order rounded weights, source component/sheet, unchanged position, zero distance, exact SourceTriangle support and lineage. Certified closure and no hard features are caller premises, not independent guarantees of this conversion. No recovery, caller, dispatch, option, validator or quad-lineage change. R5 (a)–(e) remain open.
- Row 1106 (`SurfaceCellTracingDisplayTests.cpp:6461`): real sphere chain, nonzero vertex count, per-vertex support and position checks, unchanged mesh and matching lineage. Comparison uses numeric equality, not a dedicated signed-zero bit-pattern witness; static copy preserves positions. Sphere face-permutation count unmeasured, not an acceptance claim. No full geometric validation.
- Row 1107: synthetic source row (2,0,1) requires face weights (1/6,1/2,1/3), edge (0,3/4,1/4), vertex (1,0,0). Wrong key-order face weights reconstruct (1/6,1/2,0) instead of (1/3,1/6,0); wrong edge weights reconstruct (0,3/4,0) instead of (1/4,0,0). Positive and negative checks discriminate.
- Row 1108 (`:6596`): real sphere, no hard rails, >=2 vertices, actual ownership validator (`PureQuadCompletion.cpp:1352`) and closure (`:1035–1057`). Each vertex has chart, one region, one sheet matching its row. Missing support and wrong owner cause separate exact typed rejections. Thus the pinned sphere premises hold, including tolerance-resolved support agreement with exact support. No claim for hard features, cross-sheet seams or full final validator.
- Row 1109: accepted two-face control picks face row 1 and shared edge row 0. Separate region/sheet split and missing vertex/edge/face support give exact typed refusal at vertex 1; count/unbound authority refusal has no vertex; moved position and noncanonical point fail at vertex 1. Scope is first offending vertex; not general arbitrary malformed mesh validation.

1109/1109 independently accepted for the frozen test gate only; 593 exact, 516 N1-only, zero additional N1/N2 or unequal logs; membership 1190 (81 deferred). Four isolated source provenance, row-order, lineage/ownership and typed refusal witnesses accepted. TB209 STOP and historical CE4 RED retained. UU3 discharged on the frozen replay scope only. CP2 491/491; stable 67/17/50, debt1/deferred81. No CP3/497/D0/H4/V5 or production promotion. Owner Certified-vs-D1 PENDING before the flip. WW2, AC2/SA3/UU1/HH2 production-wide bounds/preflight and 27-row timing, YY4/YY5, OO4/RR3, O50, O53/HH1, GG3, Vase and O41/switch carried; B1 held, B2 unmeasured, J6 not exercised. TB199-KK2 pinned only; AB2–AB3 accepted only on the chain logical-record model. DR4 and AC2 comment correction retain their isolated acceptance. R5 (a)–(e) remain for the caller definition. No new stable event or accepted-green loss.

## Recommendation

NEXT_TURN: M6-CP3-CB-254-P13-SPHERE-CHAIN-FINAL-VALIDATION
Owner: test-only Code + Build; compile only, no runtime.
Authority: Architecture_M6_CP3_TB_REV_212_Chain_Mesh_Source_Provenance_Independent_Review_20261202.md; Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md R1–R5; DESIGN.md §6.5 and §5.3; accepted candidate 15584802334 and result 15588641665, source ad0f7518aaea22cd75c5d5abe437969320d45641.
Do: Freeze and append a discriminating test of full source-authoritative final validation of the actual prescribed-sphere chain mesh. Use sphere_chain_products, assembled_mesh_source_provenance, the existing ownership closure and actual source authority; use the same final validator and source constraints as the pipeline (SurfaceMeshOptimizer.cpp:2958; RemeshPipeline.cpp:14999). Require nonempty complete converted mesh, provenance and ownership closure, and actual validator reach; report the exact first refusal if any. No invented charts, rail authority, quad lineage, source or quality guarantees. Preserve all 1109 prior gate rows byte-for-byte; freeze exact new test/gate manifest and compile the eight GMP/GMPXX targets. Runtime only in a separately authorized TB and independent review.
STOP: LocalSheetMismatch, missing required authority, any other full-validator refusal, unsupported R1 premise, fabricated or unavailable source constraint, incomplete mesh, changed prior gate or any need for production/validator changes. Record RED/STOP without weakening the test or correcting product code; route to review for causal definition. No predicted PASS or tier claim.
Then: TB/REV -> quad-lineage DEFN -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: edit product, caller/option, pipeline/dispatch/veto/phi/budget/admission/validator, existing tests or selectors; execute runtime; use N3, strip/reorder logs; decide the tier, promote CP3/497/D0/H4/V5.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact 1105-row prefix above; selectors unchanged. |
| Decisive claims independently re-derived | Inventories, all verdicts/logs/receipts, membership, expected output, exact diff pre/postimages, build evidence. |
| Non-vacuity checked | Four rows and static limits above. |
| Prior obligations discharged/carried | Isolated DR4/AC2, pinned and production scopes listed above. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491. |
| New candidates/obligations recorded | No observed new regression. Full validation and caller obligations carried; tracker updated. |
| ORIENTATION currency line | TB-REV-212, 2026-12-02 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 updated; §4 reference updated; §8 no new defect pattern. |
| CHANGELOG | Entry added. |
| ROADMAP | Gate and priority updated; checkpoint unchanged. |
| Selector manifest | Acceptance indexed; no selector bytes changed. |
| LESSONS | Existing gate-membership and non-vacuity lessons apply; no new number. |
| Consolidation under CLEAN_UP_POLICY | CB-252 build record preserved verbatim in volume D3, indexed; live links repaired. TB211 reference retained. |
| Successor frozen | `M6-CP3-CB-254-P13-SPHERE-CHAIN-FINAL-VALIDATION`; scope/falsifiers above; not started. |
| Turn boundary held | Runtime-free; documentation only. |
| review_check.py boundary | Product/selector PASS. Snapshot-only Git lacks historical ancestry/preimages; GitHub compare confirms rewrite-base ancestry and all protected headings retained. Drift audit: 0 errors; authorized durable document updates warned. |
| STATUS lifecycle maintained | Entry 2026-12-02T10:02:08Z. Final COMPLETE conditional on verified publication and cleanup. |
| Pushed to origin, branch in sync | Pending verification; final STATUS is authoritative. |
