# TB221 — Region quad separation certificate slice (artifact-only execution)

## Situation

`M6-CP3-TB-EXEC-221-SEPARATION-SLICE`: **10/10 PASS**, all five inherited logs equal (3 exact, 2 N1/N2), no STOP. This is the isolated Slice A gate, not the 1134-row full gate. No Review follows PASS. Start `2026-12-04T09:07:52Z`. Slice B has not started.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Region_Pair_Intersection_20261204.md) D1–D12 and D7 addendum; [exact manifest](gates/Architecture_M6_CP3_CB262_CB262B_TB221_Region_Pair_Intersection_Exact_Manifest.md) SHA-256 `1dc105ecc9b92f810c0133cfc8fc235a432fe5827de502d81e463f2cc0b172f1`; slice TSV SHA-256 `d638f0637aa612789511caa6107ac401ad5840c1ad4a0c28370926cf2159fde9`.

| Evidence | Exact authority |
|---|---|
| Candidate | `15823763055`; source `b90fd081f7b84c54f5ca85691a5698450977fac5`; ZIP `f4b52b64dcb6ee757658638e603adde19b284767c400aa4a82622f2a547f3f94`; root manifest `6ca19c229dc62400203f8f14b39807239dedc7906ec68ba4b95b693ca8511a40`; 28/28 checks; source archive `6d6a4490edf7bd66f4f86197dc3b6587fed930e65a01983855b5016b6fb8c905`. |
| Comparator | TB220 `15811638805`; ZIP `daedccc79c5312c9160c27aa57a194382dd870edfc7b5a61d5988427237cb5e1`; manifest `03c03fc08cf6d7370ec7935972f152ea46bfbd9ed63b013c38e273233edc949d`; 2262/2262 checks. |
| Snapshot | `297c6672587e3a0ef7496537c9393beda596308d`; run `47303776877`, job `144941627744`, artifact `15825588662`, ZIP `0da290a5c4cdb7bc067c35c3e5a7bcdca3ab00ba9936e71dacc544101c99e87c`, 6171/6171 checks. |
| Harness | [script](tools/region_quad_separation_slice_artifact_harness.sh); executor `d29210de5a6bcb9617f68e48020ef6abc57f8ed0`; blob `1d2b52e117dfd2ea203e99ab68615ddc16a1db0e`; SHA-256 `29458b440c444417dcda752c9c8ffe028aceb37a76182f2ea27736237168e144`. Apply run `47304825379`, job `144945290468`, result `15826500491`, log `15826257058`; verified ZIP digests; Drive patch `5716c3b1b40d984466e53faf98148c6848123a751b356681faa09b98a6f2c06b`, owner deletion succeeded. |
| Execution | [Run 47305095365](https://github.com/akashskypatel/Directional/actions/runs/47305095365), attempt 1, runtime job `144946275533`; event `10284b9258d76f8eb8de1e1b846b1c2a64f5375a`; mailbox `m6-cp3-tb221-separation-slice`, success. |
| Result | `15826741363`, ZIP `59dfa18b4699b008a302e37f6d56761f93e1197ae2943167c7e27d9c4ce9693a`; 23/23 checks, exact inventory. |
| Harness log | `15826975535`, ZIP `5e2725ae20389a1752825bf15d2cf293dd8f9bb541f365411cc5aa9b245855b1`. |
| Wrapper log | `15826766310`, ZIP `8de22fa082c7de2a60b90a65be3d365deb6d271c2658aa8eaa5bde008e706ebd`. |
| Temporary cleanup | Run `47305180863`, job `144946398862`, result `15825707470` ZIP `002587372ee46f4ec99a111c4b61d2af0da3d2481126f23f4e03887f383a96a0`, log `15826211090` ZIP `eb7843494addc7c7ac257e76a7c3718cf2c645fbadb719add8a0c63dbaf87068`; cleanup commit `edd091a09d5635233712a15796b6b70183b99279`. Removed only the snapshot marker and cleanup manifest. |

## Assessment

- The immutable artifact-only workflow passed on its first execution. Source archive SHA-256 and PAX commit match. All three Slice A post blobs and both unchanged Slice B chain pre blobs match the exact manifest in the snapshot and package. All three frozen input manifests match the package. Compile/preflight status 0, clean source statuses, exact GMP/GMPXX linkage. No rebuild, relink, repair, local runtime or semantic/test/fixture/selector edits.
- Independent local evidence analysis verifies each frozen case identity, exit code, GoogleTest run/pass marker, raw log digest, inherited comparison, measured time and ceiling. All 10 processes passed; N1 is GoogleTest timing fields only, N2 CRLF only. Postflight candidate, comparator and execution-view inventories match preflight. Total case wall time 90.65 s; peak reported resident memory 36940 KiB. Hosted runner timings are not causal performance attribution.

| Slice row | Comparator row | Result | Log comparison | Wall s | Ceiling s |
|---:|---:|---|---|---:|---:|
| 1 | 1069 | PASS | N1/N2 | 45.00 | 89.48 |
| 2 | 1070 | PASS | N1/N2 | 45.65 | 91.04 |
| 3 | 1103 | PASS | exact | 0.00 | 30.00 |
| 4 | 1107 | PASS | exact | 0.00 | 30.00 |
| 5 | 1109 | PASS | exact | 0.00 | 30.00 |
| 6 | - | PASS | new | 0.00 | 600.00 |
| 7 | - | PASS | new | 0.00 | 600.00 |
| 8 | - | PASS | new | 0.00 | 600.00 |
| 9 | - | PASS | new | 0.00 | 600.00 |
| 10 | - | PASS | new | 0.00 | 600.00 |

### New witness scope

Rows 6–10 establish the frozen assertions only: a reaching immersed-strip overlap passes the earlier lift check but is refused by the separation predicate; exact closed contact and either split are distinguished from a positive gap; scope excludes cross-region and shared-vertex pairs; the work charge resets per region (three quads and three pairs cost six steps, with exact shorter-limit refusal positions); invalid mesh/support bindings are refused. These are successful test assertions, not independently printed measurements. Chain wiring and the chain-level short-limit witness remain for Slice B and the full gate.

No new regression or accepted-green loss observed. Stable 67/17/50, debt1/deferred81; CP2 491/491; TB220 1127/1127 remains the accepted full frozen gate. Production `accepted=false`; owner route-B decision pending in parallel. D11, shared-vertex fan winding, cross-region A8 responsibility, calibrated quality limits and all carried obligations remain open. No CP3/497/D0/H4/V5 promotion.

Procedural limits: initial policy/handoff reads preceded source snapshot verification; the cleanup inventory was not published at marker creation. The complete start checklist and turn-wide tool-call ledger are not established. The prior compile report remains retained because its source/package facts and live references remain current authority. The narrow slice does not supersede the TB220 full-gate evidence. These procedural limits do not weaken runtime evidence or grant product acceptance.

## Recommendation

After formal STATUS closeout, the sole successor is `M6-CP3-CB-262B-P13-REGION-PAIR-INTERSECTION-CHAIN`. Apply exactly the frozen Slice B diff `Architecture_M6_CP3_CB262B_P13_Region_Quad_Separation_Chain_Exact.diff`, SHA-256 `c0b325d28647500d234cebd159dd419925226cf5623bea7b828ec252e18c7585`, 10951 B, three paths +138/-3; verify pre/post blobs and compile/package the exact eight targets with GMP/GMPXX. Do not run tests in that turn. The following TB-EXEC-221 uses the full 1134-row manifest (membership 1215, 81 deferred) and D8/D9 STOPs; TB-REV-221 follows it. No Review on this slice PASS and no successor work started.
