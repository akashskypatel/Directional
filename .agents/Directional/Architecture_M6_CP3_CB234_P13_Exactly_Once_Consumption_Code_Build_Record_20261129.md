# CB-234 — Exactly-once consumption (2026-11-29 UTC)

## Situation

`M6-CP3-CB-234-P13-EXACTLY-ONCE-CONSUMPTION` passes the compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md), [frozen diff](Architecture_M6_CP3_CB234_P13_Exactly_Once_Consumption_Exact.diff), SHA-256 `2bba6da2076973053a1704da36a95eadd1d9ea8b81790895f39d2b7bd74d7106`, 23,861 bytes, +342/−6. Five paths only. All exact preimages and postimages match. Full-index transport differs from the frozen diff only in the Git index abbreviations. Patch application and whitespace checks passed. No adaptation.

HR1 derives the expected seam inventory independently from the A2b plan walks. It checks owners and side consumption. It also checks that each region-local vertex belongs to exactly one global class. Five refusal witnesses cover omitted schedules, wrong owner, under-consumption, duplicate origin with compensating omission, and inconsistent orientation. They compiled but did not run. No production caller. A3 span binding remains baseline-validator authority. Chained spans can fail the new consumption check; no chain occurs on the pinned sphere. Carry this limitation to GG3.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46314108585`, job `141506986205`, artifact `15331535261`, source `57f114603095f817f178ed2f38fe4e3a8798d727`, ZIP `139720f877b768007bbb054043ae9358046fab3bc9f2bc711b576bf523dd3ebd`, source archive `6baac227410c67d45fe83423ca145f654d488c1e1a3190d03032dd70ce7b8450`, 6006/6006 checks. |
| Application | Run `46319037449`, job `141522759300`, event `4254b4a029a652b3f97abb2be69f083b758a6a3b`, receipt `15333038290` ZIP `305f7e08db76bbabf1891bc8bbae081cbde938ee7ded7d5a6a57af7fbfdcd6f1`, log `15333515511` ZIP `2d627340da214abc0e60c9bcb838f8f723d11772c3a71e669ce2d1f89acd5892`. Transport `b10d7ffd2fbd35c69617430f72a4c57d5b4a491951d1eb470988cef37eee55c0`, body `503a27f75d019e58d2b9899f3ebd52b90d600d9bb2a4120f4cfa9767103b12be`. Apply/push, five remote blob checks and owner-authorized Drive deletion passed. |
| Source | `c66c5e0e07a4ef8855a15c18843e18cede6fa3af`. Five paths +342/−6. |
| Compile request | Commit `a5559529332f2562fec18565e39fdfecc0414172`, request/mailbox `m6-cp3-cb234-compile`. |
| Compile | Run `46319228850`, job `141523355406`, mailbox success. Log `15332904452` ZIP `1e22f5165e7a9f527415ab7038c1dd7861f7d345828c160f36715281279d2abb`. |
| Candidate | Artifact `15332649954`, 48143635 bytes, expiry `2026-12-06T22:44:04Z`; ZIP `72ba9dc59605fc39e6d4b78ecb021d9c80fa7c3d74508f0fb9cd388f93a7ce90`; SHA256SUMS 28/28, manifest `539a2830244c53e403aa8ef4c4ebe994c035139ec6735be1ef24da81e2d78cd0`, source archive `a21dd4551bac9c252cb87294edbeeb0516f8e66978ce6d2a2dcf00c47c302308`. Five postimages, unchanged harness, gate, deferred ledger and three frozen diffs verified. |
| Cleanup | Run `46319505628`, receipt `15332784881`, ZIP `79b62fce5f85032b26f19598746522561b560f0018ef0c3eb109190b9f16f06f`, commit `4adb8e0dce6065125760a9cbdd2d636fe22fdcb2`. Snapshot trigger and cleanup manifest removed. Zero PR comments deleted. runtimeExecution=false. |

Eight targets compiled. Preflight and build exit 0. Five empty source-status records. GMP/GMPXX link evidence and GMP ON verified. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-202 1072/1072 (membership 1153). CP2 491/491. Stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. PP1, RR1, HH2, OO4, O53/HH1 and GG3 remain runtime or production obligations.

Documentation audit: baseline zero errors and one pre-existing orientation-size warning. No policy, design, fixture, selector, harness or workflow change. Initial direct authority reads preceded the verified snapshot in an earlier attempt. Earlier local Git ownership failure was corrected. Earlier responses did not perform their final beacon rewrite. Full cumulative start-checklist compliance and the cumulative tool-call ledger are not independently attested. No runtime or successor work.

## Recommendation

Next `M6-CP3-CB-235-P13-SOURCE-ROW-PERMUTATION-DETERMINISM` only. Apply the frozen tests-only diff SHA-256 `bd69f70aa8d8548e0105e161b4c4804f23981cf2b2c63ef90bd51d0fef4656c5`. Verify the single preimage and postimage. Compile the same eight GMP/GMPXX targets. Do not execute binaries. STOP on mismatch. CB-236 and the 1082-row TB-EXEC-203 gate follow only in their own turns. Row 1078 is the determinism falsifier. Do not adapt the witness to a defect. No production caller.
