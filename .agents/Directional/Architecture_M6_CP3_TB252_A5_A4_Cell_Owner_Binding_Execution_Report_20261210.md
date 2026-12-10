# M6-CP3-TB-EXEC-252 — actual A4 cell-owner binding execution

2026-12-10 UTC. **COMPLETE on the frozen execution scope: 122/122 PASS; BF-1 independent adjudication pending.** Sole successor M6-CP3-TB-REV-252. No semantic acceptance, full gate, registration, activation or promotion.

## Immutable provenance

Authority: [approved definition](Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_20261210.md), [definition review](Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_Adversarial_Review_20261210.md), [exact manifest](gates/Architecture_M6_CP3_CB293_TB252_A5_A4_Cell_Owner_Binding_Exact_Manifest.md), [CB293 build report](Architecture_M6_CP3_CB293_P13_A5_A4_Cell_Owner_Binding_Build_Report_20261210.md).

| Item | Exact identity |
|---|---|
| Semantic source | `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4` |
| Compile run/package | [48444187187](https://github.com/akashskypatel/Directional/actions/runs/48444187187) / [16354590799](https://github.com/akashskypatel/Directional/actions/runs/48444187187/artifacts/16354590799), 42,453,249 bytes |
| Package ZIP SHA-256 | `11f325a7fe701591ce7d8b8cf57d895199a53405509a99b3f5de579c45b5a8a8` |
| Executor/harness | `c261f48f82a2ecf2a6d8690ecc74a65f86761ebe`; [a5_a4_cell_owner_artifact_harness.sh](tools/a5_a4_cell_owner_artifact_harness.sh), blob `1e37125f5a26845a919f19f791ec962f30bb0913`, SHA-256 `2c79c16d73f5902ddc48b6d4c9e8e3ae81ca06846dc88c19a66f00f2452e885e` |
| Dispatcher request/event | `2ddd27404e5757b84b245bddb4cbadba85084270`, SHA-256 `4dbcb082d99d62c1c4e18f89a609ea41ac093ef46e9fc1b8a8e66a0e61c3980a`; no environment overrides |
| Mailbox | workflow-mailbox/m6-cp3-tb-exec-252; attempt 1 success, source/event/run matched |
| Runtime run/job | [48448343840](https://github.com/akashskypatel/Directional/actions/runs/48448343840) / 148817964159 SUCCESS; compile, noop and drive_apply skipped |
| Result | [16354933901](https://github.com/akashskypatel/Directional/actions/runs/48448343840/artifacts/16354933901), 834,131 bytes, ZIP SHA-256 `fe1afa0f4675dfe3f9189d3380d98530c8ddaf493ef38b99c112323094146379` |
| Harness log | [16356860276](https://github.com/akashskypatel/Directional/actions/runs/48448343840/artifacts/16356860276), ZIP SHA-256 `cfd349618ebd1bc7b4e1e7cede1109af0e81c2640735dfd6249d67435339055e` |
| Actual TB251 comparator | run 48421613650 / [16343474438](https://github.com/akashskypatel/Directional/actions/runs/48421613650/artifacts/16343474438), 823,970 bytes, ZIP SHA-256 `d810d2ef54f2df6d19931ee1a90208a2e87e77d63a0a1b71971012405ca91c2f` |

Reopened all four original ZIPs. Recomputed complete, unique, non-self checksum coverage of result 369/369, prior 355/355 and package 25/25; SHA256SUMS digests respectively `b7310cabe27910af46ff7462952ed0c69e8b15c861bffac3a40db0e54e4ad89e`, `4bbc32b395d4c24176c14c8e03781f844f993c807b815022c2d58fbb3ac3dba1`, `3d41dc426d84ef6c425ee4257d6854fa4c35205a28aeb9945398f77f72a30f75`. All 122 harness log JSON records and FINAL boundary equal the result ledger/boundary.

## Exact runtime receipts

Selector 26,656 bytes SHA-256 `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`; its exact header+117 prefix (25,827 bytes) SHA-256 `3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c`. All 122 unique identities and filters match the archived selector, one fresh process per identity, 66 API / 10 completion / 46 producer. Independently rechecked exact RUN/OK/PASSED, process and resource exit 0, selected binary/filter, raw and normalized log hashes and per-row elapsed/RSS records. No skipped, failed or unexecuted row. All 117 inherited current and stored prediction logs equal independently normalized original TB251 raw logs; only frozen CRLF and GTest timing normalization applied. 56/117 raw logs byte-identical. Ordered inherited normalized hash digest `ab959f8257eeeccc02371c1f5d2ed656cf129683fc46537e58c94bff607bf11e`.

| Row | Exact new producer test (M6CP3.) | Raw SHA-256 | Normalized SHA-256 |
|---:|---|---|---|
| 118 | VerifierRejectsAuthenticA4ForeignRegionTuple | `7e283654de6c865bd4e9766f8d2656755d28711a055d3359ef8f4638823cebe6` | `d6c2d66812da8296fb93d422494878c75e6c18de2c8feb19055baa5f783c3909` |
| 119 | VerifierRejectsForeignA4CellId | `5f7e40c9962652bdd7f66002eac67ebd2827311811dbde7a532cf55186507735` | `7ceb628651decb41c0657c5f1c966677cb03ee608b41d03e22ad419b7f7c9a43` |
| 120 | VerifierRejectsWholeA4ComponentOmission | `39ee2b14bf1a4c02107e15b1d8cd52801338a84c0d19294ef8860fea8aa18992` | `a7658cdbf94c82fdf7c6f1cff53515b8a3af75596fc9f321bbf6411d699f4a58` |
| 121 | VerifierRejectsEmptyA5CellDomain | `6f44f3246883758d68b30671e4fec1342d05d694109f8fceb23b8f40d72534b3` | `5e4dcf25519497d625b5d72fbe7e87dcfda747ca65964f83f72f488d3d871912` |
| 122 | VerifierRejectsSplitA4SourceAuthority | `ff241f347d257bcb6ba610e7da59b6a0740f783fb6823211e54269b455fcd9d0` | `9f8d131d872f8507e7c2804fd6dfd03de7fc9aafdde6f869dd995c3165d26f8f` |

All five unpredicted rows pass their frozen assertions; prediction fields null and no fabricated predicted logs. The next review independently assesses the producer premises, actual A4/A0 authority, two-way domain and exact failure partitions, rather than treating GTest PASS as sufficient proof of non-vacuity. Row113's prior output unchanged under frozen normalization. The separate mixed-component later-binding witness remains unproved.

Row82 exact retained receipt: `ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. Current raw `d6cbf79422d2fc2450630d5fefb80920c9c476e2b6c9d584cb960f8d5148381c` (timings differ); normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5` exactly matches actual prior. ISO-1 early refusal only.

## Immutable inventory, resources and boundary

Pre/post inventory bytes equal, SHA-256 `39a0ccc74cdee4e358b911585770f5aed8302d903c1fafc866a6d4541125e0e4`, no errors. Recomputed 1,727 regular source files, PAX source commit and archive SHA-256 `8178350c8c9a602b0d9ea5a9a2254138039ab24c6f28a6cd8c2222a73ba720e8`; 26 package, 356 comparator, 33 execution-view and 530 semantic executor inventory records match original bytes, sizes and executable modes (group/other write masking). Runtime dependencies show GMP in all three binaries, GMPXX in API/producer; completion dynamically needs GMP only, its generated build linkage covered GMP/GMPXX in CB293. Live branch compared to pinned executor contains only documentation, lifecycle and dispatcher request changes. No executable run locally; no source, test, fixture or package mutation.

Boundary: 122 planned/attempted/executed/passed; 117 normalized matches; valid_execution, complete_slice, preflight, postflight and runtimeExecution true. No global/row errors; no runtime cutoff, configure, compile, relink, repair, discovery, benchmark, registration, activation, full gate or semantic promotion. Resource wall sum 700.32 s, peak RSS 106,880 KiB; observational only. No new regression candidate or accepted-green loss.

## Closeout and next turn

Keep current CB293/TB252 and TB251 comparator authority, frozen definition/manifest/patch and harness for independent review. No temporary repository caller/marker/payload was created; the durable request slot and mailbox remain intact. Documentation drift audit (read-only local reconstructed navigation tree, exact current handoff and orientation Git blob identities reproduced from archived source and connector diff; added report/build links checked on live tree): 0 errors, three heuristic navigation-budget warnings (handoff 31,859 bytes, orientation 24,384 bytes, ROADMAP 16,876 bytes). Orientation now crosses its 24,000-byte advisory threshold; no automatic trimming or protected-information deletion. Handoff and TODO mandatory next-turn blocks byte-equal; all explicit durable headings preserved, no product/test/selector or workflow mutation. No new stable event or debt. Membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; TB213 RED; route B open; production accepted=false. BE-1/BE-2a/BE-2b/BD-1 and ISO-1 early refusal remain scoped; BF-2, BG-1, BE-3/4/5, HF-2/ISO-2, M7 and downstream owners separate.

**Next solely M6-CP3-TB-REV-252:** reopen original packages/results, independently derive immutable identities and all 117 prior log matches, scrutinize five frozen falsifiers and source/domain/refusal semantics against DESIGN and frozen M6 §§6.1–6.2. Review runtime-free; no repair, selector change, registration or promotion. If BF-1 is accepted on its exact scope, freeze only the separate BF-2a wedge uniqueness definition as authorized; otherwise issue bounded corrective review authority. No production acceptance.
