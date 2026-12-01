# M6-CP3-TB-REV-209R — independent review (2026-12-01 UTC)

## Situation

**WC2 PASS — independently accepted for the frozen test gate only.** No STOP condition occurred. The original TB209 STOP and historical CE4 RED remain. The review did not execute a Directional binary, rebuild, or modify product, test, fixture, selector or harness bytes.

## Background

Authority: [WC1/WC2 definition](Architecture_M6_CP3_DEFN_P13_Summed_Admission_Witness_Correction_20261201.md), [exact manifest](gates/Architecture_M6_CP3_CB250_TB209R_Summed_Admission_Witness_Correction_Exact_Manifest.md), [CB-250 build](Architecture_M6_CP3_CB250_P13_Summed_Admission_Witness_Correction_Code_Build_Record_20261201.md), [TB209R execution](Architecture_M6_CP3_TB209R_Summed_Admission_Witness_Correction_Execution_Report_20261201.md), [original independent STOP](Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md), [adversarial review ZZ1–ZZ6](Architecture_M6_CP3_TB_REV_209_Adversarial_Review_20261201.md).

## Assessment — independent evidence

| Item | Verified identity/result |
|---|---|
| Review snapshot | Source `bef729afd095a4045f4baaedcc532d8156b63478`, run `46698187357`, job `142824170152`, artifact `15513649263`, ZIP `aeb0627809313705b686a63f41eaadde7d847fa4d7537171275a5ad885421961`, inner archive `f197efd0eab8eb825d0a217269e277775b4bd978acd241aa2fc5d4fc2b0ed428`, 6085/6085 checks. |
| Candidate | `15507548501`, source `881336779d93912cf021201ecdec2913dcc5f2ce`, ZIP `08f3d941779cc7f10548e191df0b54ac72593f3773099edba9dae72f1115e00a`; root manifest `5ae45f5acba108a77b5f833be2b12dafa43559e0feff3e6be6d25aafa281b4db` (28/28); source archive `f4015011cdcc81a9eaa625f7672d0e62a52dcdaf61b199042b2ad99b3a933ec5`. Preflight/build exit 0, clean source records, executable modes, GMP/GMPXX linkage, runtimeExecution=false. |
| Reference | TB209 `15501335286`, ZIP `314e9816c119ac7ba24dfc3e110818a2fb0d19ed0ccb31e6b274f793183aabb6`, manifest `9813e5ec214d5e430a0ce8d7513f9ef1d19fdef65b9d862fc439ce905384256a`, 2204/2204; reference bytes only, no acceptance. |
| Result | TB209R `15512851985`, ZIP `90249c87bc127ab1f72533928fedbaa6847aba84e6d7e0a8f83038f347d5dcdb`; manifest `c540dce9e6e84cb7dc801aded90320765f8155c2278865b1d0c4b64d5de28825`, 2204/2204. Run `46688949411`, runtime job `142791107211` success; event `607cddce5e4efef40b4992acadfefd3ce4be16c1`. Compile, apply, noop skipped. |
| Harness | SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; unchanged. Harness artifact `15513011725` ZIP `31beb1927777c93e25d9f89170a31793197f07278239dae6889629435935e126`; wrapper `15512981842` ZIP `e79b76841c3b8450eaa2e33ab1ea8be48c8f01b331ef9316b39751bf64c3f193`. Independent comparison of all 1098 CASE records with ledger, terminal exit 0, wrapper exit 0; zero missing, skipped, duplicate, unexpected pass, abnormal or red; postflight true. |
| Case and membership authority | TSV `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`, 1098 unique gated identities; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 deferred; exact 1179 membership. 1093 prefix `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`; 1091 prefix `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`. Ledger `26b5ca6fe8c59a095029d09f32a079f67cc74e3e27e47c4fe75cbe638e778edd`; membership `9015e1720843dca0eb29436ec9216e1f4a549f397534e40f66145522ef4eaf47`. |

A new independent read-only Python comparison validated complete manifest inventories and SHA-256 values; every row's raw log hash, test identity, owning binary, exact filter, one RUN, one OK, one passed and process exit; identical membership bytes and non-log-hash ledger fields. N1 removes only the GoogleTest elapsed-time suffix; N2 maps CRLF to LF. The comparison did not apply N3, reorder records, strip diagnostics or count lines as a pass condition. 645 raw equal, 453 N1-only, 0 additional N1/N2, 0 unequal. Each of rows 1094–1098 is N1-only equal. No fragment tokens. All 1098 pass; no nonzero exit. Independent comparison TSV SHA-256 `35866913efe0edcf156963d44678637e2a3704e35d89b490533019d6f5d083d1`. The original TB209 records are a byte reference, not an accepted gate; its STOP remains. Prior review established inherited 1093 equality to both TB208 references; no new claim of universal stream scheduling reproducibility.

### Static review — scope and non-vacuity

The exact source comparison from `550f4b533fed55f6440ab89c538f627e14d115f6` to `881336779d93912cf021201ecdec2913dcc5f2ce` lists only one product/test surface change: `tests/SurfaceCellTracingDisplayTests.cpp`, +30/-9. The removed lines are comments; the frozen diff SHA-256 `ee11f95e3af5c94d95b32ae40661c9ca67f2cac46435cd7e9f66ca66f77ff750` matches. Candidate file SHA-256 `ac8242558a09e85315d95919794f0c63c22d7360986e986f3593d4202741ff88`; reverse application in a separate scratch copy returns SHA-256 `ef6cb59d413dac6ed930235bbfd259e2fca96819a4b4e4c706c0bb7dd596da9b` and Git blob `0516e2acb1481ebda5e42c74e3a46707670a8836`. Forward apply check passes. No executable was run.

| Row | Evidence and falsifier |
|---|---|
| 1094 | Pinned ordered admission accepts the measured sphere stages against one budget. Not a general preflight bound. |
| 1095 | Lines 5750–5808: fragments budget (empty/0); triangulation budget (fragment demand/1), followed by out-of-order aggregate (same); aggregate budget (fragment + triangulation demand/2); fresh out-of-order triangulation (empty/0). Each refusal call checks independent expected total/count immediately before and after, plus typed stage/reason. A mutation that adds demand or increments/reset count on refusal, or reports the wrong reason, falsifies the assertions. The expectations use test-side demands, not admission state getters. No mutation run was required or performed. |
| 1096 | Actual embeds flag checked on the pinned sphere. |
| 1097 | Bit-equal stage-by-stage composition on the pinned sphere only; not independent geometry correctness, allocation proof or production reachability. Unchanged. |
| 1098 | Comment-only correction. A removed guard or untyped/wrong-stage refusal can fail the witness. Moving a check after allocation but before completion can still pass. `src/geometry/RegionQuadMeshChain.cpp:84/88,97/101,116/120` gives static order for the three named stage boundaries only, not a whole-chain allocation bound. |

The WC2 corrected scope is satisfied, including row 1095's refusal-state witness and the corrected claim for row 1098. UU3 is discharged/reaffirmed on the frozen replay scope (1092/1093 and subsequent exact comparison), not universal deterministic stream scheduling. The existing 334 shared sphere diagnostic records remain. YY4 separate stream capture at first authorized harness change; YY5 definition after 65D. AC2/SA3/UU1/HH2, checked global budget before allocation, including seam/mesh demand and admission scratch, remain open. WW2 quadratic demand, OO4/RR3 geometry, O50, O53/HH1, GG3, Vase, O41/switch, B1 held, B2 unmeasured, J6 not exercised. No new stable/non-stable regression or accepted-green loss. CP2 491/491; stable 67/17/50, debt1/deferred81. No production, CP3/497/D0/H4/V5 promotion or tier decision.

## Recommendation

Accept WC2 only. Freeze exactly one successor, `M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER`, under [slice R2(b)](Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_Blocker_Resolution_20261201.md). Definition only: default-off option, component-path caller, typed declines, exact option-off equality on every row, and a non-vacuous option-on structural witness. Missing or untyped declines, a witness without product reach, an option-off difference or missing resource authority are falsifiers. Do not start this turn here. Owner Certified-vs-D1 decision is required before the flip, not before the option-off definition.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 1093 and 1091 prefixes above; byte-frozen selectors untouched. |
| Decisive claims independently re-derived | Candidate, both runtime manifests, 1098 rows, all log bytes and CASE records, 1179 membership, exact source change. |
| Non-vacuity checked | Row 1095 independent state/reason assertions; scope and falsifiers above; 1098 allocation timing not tested. |
| Prior obligations discharged/carried | WC2 accepted; UU3 pinned scope; carried obligations above. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491. |
| New candidates/obligations recorded | None; tracker updated with dispositions. |
| ORIENTATION currency line | TB-REV-209R 2026-12-01 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 updated in place; §4 linked witness reference updated; §8 existing TB-REV-209 pattern only, no new recurrence. |
| CHANGELOG | Review entry added. |
| ROADMAP | Current gate and next definition updated; no milestone movement. |
| Selector manifest | Acceptance indexed; no selector bytes changed. |
| LESSONS | Evidence, acceptance, and scope: **Gate membership is the proof boundary**; Witnesses, tests, and independent oracles: **A witness must be capable of falsifying its assertion**. No new lesson. |
| Consolidation under CLEAN_UP_POLICY | CB-248 and CB-249 superseded build reports folded byte-for-byte into volume D3; original names, hashes, preimages and references preserved. Current CB-250 and both runtime records retained. |
| Successor frozen | Exactly `M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER`, falsifiers in recommendation and handoff. |
| Turn boundary held | Runtime-free; no product/test/selector mutation. |
| review_check.py boundary | Snapshot-only Git history limitation: the local script cannot find the historic rewrite commit. Remote comparison independently establishes rewrite base `8b7299b43764a6ba3444e5bc774a2f1b65e99731` is ancestor; protected headings retrieved at that exact ref and checked against local postimages, with no missing headings. Local source/selector checks pass; do not report the unmodified script as green. |
| STATUS lifecycle maintained | Entry beacon IN_PROGRESS at 2026-12-01T17:00:12Z; final COMPLETE beacon conditional on verified publication/cleanup. |
| Pushed to origin, branch in sync | Publication and cleanup receipts are checked after this patch is applied; this record does not claim an unobserved push. |

Procedure limitation: handoff and policy reads preceded snapshot materialization; entry beacon was first repository mutation. Exact tool-call ledger not maintained; complete checklist/ledger not attested. No change to protected policies. The current review used a verified immutable snapshot rather than a clone.

Document drift audit: 0 errors / 0 warnings on the preimage and prepared closeout.
