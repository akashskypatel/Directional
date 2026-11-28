# CB-222 — Four-sided disc planar embedding (2026-11-28 UTC)

## Situation

`M6-CP3-CB-222-P13-FOUR-SIDED-DISC-PLANAR-EMBEDDING` passes the compile-only gate. Root `STATUS` governs formal closeout. The successor is `M6-CP3-TB-EXEC-197`. No production caller, test or benchmark ran.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Exact_Manifest.md); [embedding DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md), ED1–ED6. [Frozen diff](Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Exact.diff), SHA-256 `3752b0b92ac33e56a64e00531a0a84ff1d49b0d94aebad7794df92fb4d73100d`, 27,130 bytes, +479/−21. All three preimages and all three postimages match. Apply, reverse-apply and whitespace checks pass. All three remote Git blob identities match. `embed_four_sided_disc_in_unit_square` adds closed-form exact positions; `verify_planar_quad_disc_in_unit_square` adds typed independent geometry checks. No local solve, source-side region composition, production wiring or new test authority is claimed. Four guard tests compiled; they did not run.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46167492575`, job `141048204034`, artifact `15271633877`, source `cba64a9dba3320fe9ea1437205205a6b43f4d8d3`, ZIP SHA-256 `7ffb257f17c074209a72d163f8a1c7250ce47eeaa757237a89f06c2749dc2413`, 5928/5928 checks. |
| Application | [Run 46167719468](https://github.com/akashskypatel/Directional/actions/runs/46167719468), job `141048979497`, event `132ea1bf06ca99a1f13a0d99895eba20931c832f`, result `15272337749` ZIP `16facc541a0f48bce7956161d16e839840c46c49c5f33b4082807efd644d7475`, log `15272173284` ZIP `e51559e6bf02d59ca7bde1127a41c7582e1a794cad23b888d3c5390ce1f318d9`. Full transport patch SHA-256 `2a2769c41161261fa586e64d77fdd7842e174a1ba30c838a4b00a1ffeb034759`, body `e7e27372a8a53e9740c78bb8a3e16839ef7e56b7adba0738558ca470321cbb4c`, apply and push exit 0. Owner-side Drive deletion confirmed. |
| Source | `44b6367b1a293ae367e5369798dcb002a184dda2`. Exactly three paths; +479/−21. |
| Compile request | Commit `cd1386502e9581884a944479b536631f0bfc95cb`; request/mailbox `m6-cp3-cb222-compile`. |
| Compile | [Run 46167842465](https://github.com/akashskypatel/Directional/actions/runs/46167842465), job `141049411450`, mailbox success, compile log `15272870146` ZIP `6239fdb715e53c1f0e2344227b08bf94e97e9f40279645b52c04eb6c320f58e9`. |
| Candidate | Artifact `m6-cp3-cb222-result-result-46167842465`, ID `15271934635`, 46950645 bytes, expiry `2026-12-05T16:58:17Z`; ZIP SHA-256 `244683d7e161bf83275dc5d26be37c85ae14b953725a8c743e11d3c19e0cfd07`; SHA256SUMS 28/28, root manifest `207a6ca9a7c19e4ff3ea7eed61acdb51b703b5b3c4338c37e0f7a6fbc73f85de`, source archive `7f52c16d5f4f47698d70ccf4fd64cd71440172b9b273823c69e23c68c74d002d`; all three postimages match. |
| Cleanup | Run `46168050781`, receipt `15271484898`, ZIP `d9dd44122ef3bcff5b41759495f11a74f2a0bf991a7993718906394586c51915`, commit `be4120635a3335aeb63f30d81abd608895e7d6e9`; Snapshot marker removed; zero remaining PR conversation or inline review comments; runtimeExecution=false. |

Two static libraries, six executable files, eight targets; build and preflight exit 0; all five source-status files empty; GMP and GMPXX linkage verified; `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No local compile, runtime, or unapproved code change. The packaged harness, 1023-row manifest and deferred ledger match their frozen SHA-256 values. The first 1019 rows equal the TB196 manifest byte for byte, and only four GUARD rows were appended. Membership is 1104 (1023 gated, 81 deferred). TB-REV-196 remains the last independently accepted test gate (1019/1019). CP2 491/491; stable 67/17/50, debt1/deferred81; O51 pinned, D7 numeric oracle carried, O52 quality, O50 open, B1 held, B2 unmeasured; O53 and HH1/HH2 carried. No V5 or CP3/497/D0/H4 promotion.

Documentation audit: local static audit before and after closeout; pre-existing orientation and roadmap size warnings; protected navigation edits are required by closeout and preserve durable sections. No policy, design, selector, fixture, harness or workflow changed. Procedural limitations: initial direct manifest/policy inspection preceded snapshot acquisition; the snapshot was then verified before source edits. The standalone turn-based coding agent skill fetch returned 404; the complete start-of-turn policy/lesson checklist was not independently attested. Repository turn policies and the exact definition/manifest governed the work. No semantic acceptance is inferred from either procedure.

## Recommendation

Next `M6-CP3-TB-EXEC-197`, immutable candidate `15271934635`, exact source/executor `44b6367b1a293ae367e5369798dcb002a184dda2`. Use frozen 1023-row manifest SHA-256 `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`, harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, comparator TB196 result `15265246492` ZIP `ed16ec508923a3edd8448a040cc2b48cd5e5eaf7f8fd43ace40c775f23749a14`. Require all 1023 rows to PASS, rows 1–1019 (including row858) N1–N3-equal to TB196, and all four new guards PASS. A mismatch is STOP; record exact failing input and check; do not repair. No production wiring, A3 count changes, corner ownership change, sliver deletion, B1/fallback repair, dispatch or veto change, or CP3/497/D0/H4 promotion. No successor work in CB-222.
