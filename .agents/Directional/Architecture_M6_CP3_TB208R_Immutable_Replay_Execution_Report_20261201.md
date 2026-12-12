# TB208R immutable replay execution record — 2026-12-01 UTC

## Situation

The immutable TB208R replay completed with 1093/1093 PASS and zero unequal merged raw logs under the frozen N1/N2 comparison. The execution meets the frozen replay criteria. Independent `M6-CP3-TB-REV-208R` review is required before acceptance, YY1 disposition or UU3 closure. Do not dispatch again or grant retrospective CE4 credit.

## Background

Authority: Architecture_M6_CP3_TB_REV_208_Adversarial_Review_20261201.md (YY1–YY3), Future_Chat_Session_Handoff.md and STATUS. TB208 CE4 remains RED at rows 645, 669, 686 and 1006. TB208 passed 1093/1093 tests; UU3 remains open. Stable regression accounting remains 67/17/50, debt 1, deferred 81. No retrospective gate credit or owner tier decision.

## Assessment

- Candidate artifact 15460192167; ZIP SHA-256 1d5eb089dc8311c9f53e03a0027997451e9a54fbd24751b8c383c67dd7254234; source 4a7fb228f9dad35fb8664744a540c802a561a9c0.
- Package manifest SHA-256 8df838ebfbbc32a7bb5dd493f71c07dcce57f7c431096e1600a730c56f59f1b2; source archive SHA-256 ad751759d62036f2f17093913e2cfa0fb7f67c570c7c7680484cf44e8cbc3d82. Verified 28/28 manifest entries, five clean status records, GMP evidence and preserved executable permissions. No local execution.
- Snapshot run 46616586651, job 142535283834, artifact 15470292721, ZIP SHA-256 258d7e5962bc1a95348afa088219b44f159fab60f0d44543a743f19a64740a1b, source 0cb0b1ad6f3594523f76db212d345e3dbd27de94. Verified 6063/6063 files. Snapshot runtimeExecution=false.
- Executor c5cffa3857648975bedd6d76746af925cab593a0; harness SHA-256 423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c.
- Case manifest SHA-256 c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470; membership ledger SHA-256 fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce. Exact snapshot hashes match.
- TB208 reference result artifact 15462494323; run 46595867886; ZIP SHA-256 ac814d5e1b29acccf71afb298bc2610614aa518275f2b649a0781d60a215ce5c; manifest SHA-256 ccc6582ff08b6f61332cbc3a990be336d8b7f077d3407a41957f7926d0ff87f4. Verified 2194/2194 files using the preserved TB208 execution evidence. These are reference results, not replay results.
- Replay request m6-cp3-tb208r-immutable-replay; event commit f52b9eedf58fc20022cb500e4569f4f1daf1f870; request SHA-256 257e3efc64aaa49a2ed9b3ef416df2b2a7a611e28dd39f7f108ce1efeff824bf. All execution inputs match the TB208 request; only request, mailbox, turn and artifact naming changed. No rebuild, product, test, selector, harness, comparator or workflow change.
- Temporary snapshot cleanup requested at 9bfe8e64112f690f80331b836fe7f623ee3e7d08. Branch comparison against entry b50cc2c62eb289fb4a699b26fafa42ef6e3d8a71 confirms only the durable dispatch request differs before this record. Cleanup completed successfully: run 46617635124, cleanup commit b4ca0c1a4f9a3ea48d67023f7030108bdfcefa51, receipt artifact 15470657441, ZIP SHA-256 44f121980becb27fa699011d5f1774bea2ee5df76a55c5991cb670a6b3b082ab verified. Removed the temporary snapshot marker and cleanup manifest. No PR comments removed.
- Terminal replay run 46617182017, runtime job 142537472752, attempt 1, workflow and runtime job success. The mailbox on `workflow-mailbox` reports success at 2026-12-01T10:04:01Z with exact dispatch event, semantic source and request SHA-256. Wrapper execution 09:31:14Z–10:03:31Z (32m17s); `runtimeExecution=true`, `harness_exit=0`. Compile, relink, configure and benchmark flags false. No local project binary execution or semantic changes.
- Replay result artifact 15471809702, ZIP SHA-256 b043d6bf39f723e34a51f4f59873a849b530b0ed1bca6ed8f8ee8e2f45c0541f; result manifest b89da91c3320acab5e3d25ed5bdbff1f04864e4d86cec5becb8237b06d9b3904; verified 2194/2194 entries and exact file inventory. Harness log 15472194848, ZIP 9e8a4e46034e9b361d88807d4f008aa7922fc37267322b78fbf021f9c231a159; wrapper log 15472547917, ZIP 1f82126f7ff8642a19b47b4f6a1d2b027e2cab8d9dc18c6c3265b83f9ab9e965. All three ZIP digests match the mailbox and run artifact inventory. Harness CASE lines match the entire replay ledger; wrapper identity, environment keys, source and driver match the frozen request.
- Boundary: planned/executed/passed = 1093/1093/1093; red/abnormal/missing/skipped/duplicate/control_bad/unexpected_pass/later_positive_red/red_site_bad = 0; membership 1174, postflight true. Exact selector row, owning executable, GoogleTest RUN/OK identity, resource command and exit 0 verified for each row; each raw log SHA-256 matches its own ledger. Five owning executables; 81 deferred identities unchanged.
- Membership TSV SHA-256 identical on both sides: 3d3acf7b1f044c126d47804c3e0b062f362f760aa9d6c442829a6a8f0da160fd. Full ledger SHA-256 differs as expected when raw log elapsed times differ: TB208 ba3b12e35b0ca91e199050e87b8dd224732ecde31aa2390bcbf4794a4eefd1d1, TB208R 682dd491c1d31a5707870a0e604bad585954f5e1fddd4107abe048296bd3cd17. All fields except log_sha256 exactly equal in all 1093 rows; SHA-256 of canonical JSON of the ordered row dictionaries excluding only log_sha256 is 340eba04f05db499adac6dfb10335327439d067d91ba6ffa335595d3a8bb707f on each side. The actual log hashes are independently verified against their raw bytes, not waived. The selector and deferred ledger hashes above match exactly.
- No `M3_CP4AB_FRAGMENT_DIAG` token in any of the 1093 replay or reference raw logs. All ten receipt groups equal in content and SHA-256; see table below.
- Strict merged-output comparison: 760 exact byte matches, 333 N1-only matches, zero additional N2 matches and zero unequal rows. N1 removes only the elapsed-time suffix from GoogleTest OK/FAILED and suite/total summary records; N2 maps CRLF to LF. No stripping, N3, additional tolerance, reorder, or adaptation. The full raw archives are unchanged; the comparison is read-only. All four previous CE4 RED rows reproduce the TB208 ordering, including the split records; all four are N1-only matches. No moved-record difference between TB208 and TB208R to report.
- No new regression candidate, accepted-green loss or stable event. The replay supports the YY1 prediction; it does not independently adjudicate the causal mechanism or close UU3. No performance claim from uncontrolled runner timings. Prior CE4 RED and last independently accepted TB-REV-207 (1091/1091), CP2 491/491, stable 67/17/50, debt1/deferred81 remain unchanged. YY4/YY5, AC2/SA3/UU1/HH2, OO4/RR3, and the owner's Certified-vs-D1 decision remain open. No production or checkpoint promotion.

## Exact receipt equality

| Row | Records | SHA-256 (both sides) |
|---:|---:|---|
| 1045 | 8 | `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` |
| 1050 | 8 | `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` |
| 1056 | 1 | `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f` |
| 1067 | 1 | `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c` |
| 1072 | 1 | `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad` |
| 1083 | 10 | `9e2da4783993b1fae06c643289f4a5a48c18049be06093897851f1b104572845` |
| 1084 | 2 | `511d151913a9aa14563738aaf6321c8f9a06c5e1a5657e14bc7dc86dab07c592` |
| 1085 | 20 | `db1cc427c6e4d84c43c04103bf8954e2f64447fc5bac18ac196554765e72c5e3` |
| 1086 | 3 | `513c6c1a24e1c4b346718b4dce993cdd4d26f962a12fc4be7ed361c0fd56efcf` |
| 1087 | 10 | `469f9823772c0c8733d5fdcfb2de6297a357de28e9adf9503262dd8a024b288a` |

## Pinned raw-log comparison

| Row | Match | N1/N2-normalized SHA-256 (both sides) |
|---:|---|---|
| 645 | N1 | `c37239d36a97993364aaf4927558210fac24d5402351fb676266bb09e1fd70af` |
| 669 | N1 | `315b8998f841641550750c3e6b29e83d23d6e1c44d25a84e4facfa68b185571a` |
| 686 | N1 | `844ff90fc12bc742131f14e008a219d20149e3fe5d373294dd25feed04eba0a6` |
| 1006 | N1 | `8540a54d0c8992da0a681693a805bbd12b8d39c8e2d1d091495bd211b6b21e92` |
| 1092 | N1 | `44b04667fdc2526fe201da90da085a545ca826be3ee1d25f5ca84e13c6bd803c` |
| 1093 | N1 | `adba50ccabe26b50575191ee94d0064079e8f905a1211ff3ddac8eb343cda1e0` |

## Recommendation — independent review only

Next: `M6-CP3-TB-REV-208R`. Reopen the primary TB208/TB208R archives and frozen YY1–YY3 authority. Independently reproduce the package, selector, receipt, ledger, raw-log and execution-boundary checks. Decide YY1 and UU3 only after independent adjudication. If accepted, TB208 becomes the merged-log reference; retain CE4 historical RED. If unequal, route to the prospective stream-output evidence definition. Preserve YY4/YY5 and all other open obligations; no owner tier decision, source mutation, rebuild, new runtime or production promotion in this review. Do not start the review until the execution turn has a COMPLETE STATUS beacon.
