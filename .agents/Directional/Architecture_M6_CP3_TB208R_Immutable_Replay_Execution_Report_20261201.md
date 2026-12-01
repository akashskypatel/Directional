# TB208R immutable replay execution record — 2026-12-01 UTC

## Situation

M6-CP3-TB-EXEC-208R-IMMUTABLE-REPLAY is incomplete. The authorized full replay request is committed. Its terminal result has not been observed. Do not dispatch again or start TB-REV-208R.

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
- No new runtime regression evidence or gate result is available. Do not alter stable accounting.

## Recommendation — resume this same turn

1. Read the replay mailbox at .workflow-mailbox/m6-cp3-tb208r-immutable-replay/latest.json on orphan ref workflow-mailbox. Verify event f52b9eedf58fc20022cb500e4569f4f1daf1f870, request and immutable source identity before using the result. A missing mailbox is not proof of failure. Do not overwrite the dispatch slot while the replay is active.
2. Download and verify the result, manifest, run and job receipts. Check 1093/1093 PASS, exact ledger/selector/receipt equality to TB208, zero M3_CP4AB_FRAGMENT_DIAG tokens.
3. Compare every merged raw log to TB208 with only N1 (GoogleTest elapsed time) and N2 (CRLF line endings). No stripping or further normalization; zero tolerance. Record each unequal row and exact moved records with both line numbers. No adaptation. Preserve evidence and update the execution record, regression tracker and handoff before marking the turn complete.
4. TB-REV-208R is the independent review, not part of this execution turn. Only that review can adjudicate YY1 and UU3.

The original full execution took more than 20 minutes. Yield without interrupting the replay. The current handoff remains authoritative for the same turn; this record and the durable dispatch slot identify its pending action.
