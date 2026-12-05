# CB-237 — Resource overflow witness (2026-11-30 UTC)

## Situation

`M6-CP3-CB-237-P13-RESOURCE-OVERFLOW-WITNESS` passes the compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB237_TB203R_Resource_Overflow_Witness_Exact_Manifest.md); [frozen diff](Architecture_M6_CP3_CB237_P13_Resource_Overflow_Witness_Exact.diff), SHA-256 `bf9f92857d518223eb339baf3f2eb5be6f606d33f44b2210d32eb97dad499701`, 4,103 bytes, +35/−6, one path `tests/SurfaceCellTracingDisplayTests.cpp`. Verified preimage `0039db92a4d5c3c035337b73f9ce5e8f1aedf30eda991b8de9f1f40e929fbfc9`, postimage `b583f60563b39663a4dd467622a4826e9103c1022741c62900e9a1630d6a1559`, forward/reverse application and whitespace. No adaptation. The direct size-only function must refuse an overflowing product after a representable boundary sum; the addition and conversion witnesses remain. TT2: no production reachability claim.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46358065432`, job `141646783744`, artifact `15349675798`, source `e7a75ecb73b3a165dd717f78127229e9f186f5c7`, ZIP `bceb543b7d1bcce2c0db5e89b5b2490498e66acb84141cd903074c9f40916e58`, 6014/6014 checks. |
| Apply | Run `46358479945`, event `fecd9922031ee86da22a4d7acf1b6d4e59ca9653`, receipt `15349601533` ZIP `a5dc7b58b2569eb2f2d55f093a3e5b23304d056e3910e801e2d0f5b2b40fa121`, log `15348838611` ZIP `ab1af432fdfe384fa95b0b2216df559ec52b33cd294109d57e0f17846eb3f2e6`. Transport `3c329d56f0b425480cada93b4754afebd89b13f59821c35a91a0c99058dab94e`, body `fb4bfc3205def8a63b6c2c3c109896e954ab6990f426dfc985d27d4c35e3f747`. Apply/push, remote blob `c1dd6af0c6c45e9ca4159bb15ed61508de8409de`, one-path compare, owner-authorized Drive deletion PASS. |
| Source | `a1317bb3b4158286937ef64e847a819cb9b27122`, exactly one test file, +35/−6. |
| Compile request | Commit `a54c12813c6eb6507301af74d59fdd3ba7b93f97`, request/mailbox `m6-cp3-cb237-compile`. |
| Compile | Run `46358922112`, job `141649478598`, mailbox success. Log `15349621762`, ZIP `32c4a05a79a0cedac0508e9dd85c8eb430bf6b18ad48cc17a1c217d03e6bbd33`. |
| Candidate | Artifact `15349626815`, ZIP `6baab3fc2e56fb78e3c35848d5765d4435ec77736eef757a24eb021109cc7543`, 48,237,110 bytes; 28/28 checks, manifest `5b5048a71dc9f6b228e8f7726069d8bf0e2959a007425fb7cfe7f199957d4d76`, source archive `7454e7708ef4bd56a3907956fb32cb824171cda7f4129a57789976820ae73e46`. 1331/1332 archived regular files match the locally patched snapshot; only dispatcher request differs. All frozen test/diff/gate/harness/deferred hashes match. |
| Cleanup | Run `46358955070`, receipt `15348992832`, ZIP `968f5ebfda2898e793b6fa2cb0c40f006d5f361e98932fd3b97a06b954559cfb`, commit `87e929bb2c55a5d3e0eb3dc14d1db33b4a797bcf`. Snapshot trigger and cleanup manifest removed; zero PR comments deleted. |

Eight targets compiled. Preflight and build exit 0. Clean source status, GMP/GMPXX linkage and GMP ON verified. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-202 1072/1072 (membership 1153); CP2 491/491; stable 67/17/50, debt1/deferred81. SS1 runtime and review pending; HH2 aggregate production admission remains carried. No production or V5/CP3/497/D0/H4 promotion.

Initial direct authority reads preceded verified snapshot acquisition. Corrected to snapshot mode. Full start-checklist compliance and cumulative tool-call ledger are not independently attested. No policy, design, product, fixture, selector, harness or workflow change.

## Recommendation

Next `M6-CP3-TB-EXEC-203R` only after formal closeout. Use immutable candidate `15349626815` and the frozen manifest. No rebuild or adaptation. 1082-row gate `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`, harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81; membership 1163). Compare to TB203 artifact `15337362463`, ZIP `374a324c971f3277bb207fba82d4650e7e9d0c4a8ab83d2fdeee0031b319a9e3`: all rows except 1080 N1–N3 equal, receipts 1045/1050/1056/1067/1072 byte-identical, row1080 PASS. STOP on mismatch. Independent TB-REV-203R owns acceptance.
