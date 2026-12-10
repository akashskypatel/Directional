# M6-CP3-CB-294 — BF-2a wedge uniqueness build record

2026-12-10 UTC. **COMPLETE on exact Code + Build scope only.** No Directional runtime, discovery or benchmark; BF-2a remains open until TB-EXEC-253 and TB-REV-253.

## Exact applied source

Authority: [DEFN](Architecture_M6_CP3_DEFN_P13_A5_Wedge_Uniqueness_20261210.md), [exact manifest](gates/Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Exact_Manifest.md). Immutable pre-source `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4`; entry beacon `88407e925850f1cca94b887d3d30f5887a94b4b3`. All 533 semantic Git entries matched before application. Exact 25,241-byte patch SHA256 `b70ecf72d981af65e45893c1ff0638b5f2dabe6b50e6d9ca002765b42f949b29`. Connector-side SHA256 checked against standard abc vector; forward/reverse replay, exact pre/post sizes and hashes, and complete unchanged earlier test prefix passed. Published source `7a646b59a8535d291a41be10082ccbb7683916bd` (tree `dc64ee32364c8c019f4d2af49f92c7772ba8cd52`). Both packaged postimages independently reverse/forward replayed with `git apply --whitespace=error` in isolated scratch; preimages also equal actual TB252 source inventory. Only +465/-0 semantic lines:

| Path | Preimage Git blob | Postimage Git blob | Delta |
|---|---|---|---|
| src/pipeline/RemeshPipeline.cpp | 2838a37efe31430550e30abda348b6594f8303f9 | 4556b2e95fd052af2a21638f4a1f64cf3b0e9f9d | +18/-0 |
| tests/SurfaceCellTransitionQuotientTests.cpp | cba653d25145928b672dcf7bb76de399209fff4b | fbe3ba85136484615ba87e386130f546d96530d6 | +447/-0 |

## Immutable compile/package receipt

| Field | Verified value |
|---|---|
| Dispatcher event | `3d901ac985a164520404f45ba56d88770f2a8fe0` |
| Run/job | [48472100917](https://github.com/akashskypatel/Directional/actions/runs/48472100917) / 148898816603, attempt 1 SUCCESS |
| Mailbox | workflow-mailbox, m6-cp3-cb-294-compile; event/source/run matched |
| Package | [16366288835](https://github.com/akashskypatel/Directional/actions/runs/48472100917/artifacts/16366288835), 42,542,955 bytes |
| ZIP SHA256 | `49aed08b7d2a649b4a87c0083f06f9b320589b6a13c51e2f94d0601646fd4bb9` |
| Package SHA256SUMS | `a67a8a60fc10f58074d4367e1d5fbc1abaa6418f5acbae6b507b466ce92ea436`; 25/25 unique exact non-self checksums |
| Source tar SHA256 | `aa89be189af144af12dd0df2d9fdd1b40830312fde362223584e27536d27d6f0`; PAX comment equals source |
| Inventory | 1,736 regular archive files + three gitlinks; reconstructed exact recursive Git tree; 1,739 non-tree entries, sorted path/mode/blob TSV SHA256 `ece1e8078a6444af23bd61a5ccb5a10de6a181c45787bab6d281415e19de79d6`; 530 archived semantic files/533 semantic Git entries |
| Compile log artifact | 16365912880, mailbox digest `f8fb238157c198516d08d3195059db0d7e4a40f91a204529d56fa707cad0fcb3`; package build log checksum verified |
| Boundary | build/preflight exits 0; five empty source statuses; GMP ON, generated GMP/GMPXX link command, PRE_TEST, runtimeExecution=false; test_benchmark skipped |
| Dependencies | nine revisions, all three gitlinks verified; entire dependency-revisions.txt SHA256 `89562a1955c06b30388f30b4e518cfb55f426c512a5a8d14b9a67e09546ef613` exactly matches actual CB293 inventory |
| Cache | durable fixed schema, 141/145 hits, four misses |

| Compiled binary (mode 0755) | SHA256 | Selected static bodies |
|---|---|---:|
| directional_compiled_api_tests | 63c8c960c88c134216e850cb36b8ba284d846821b73d44f621740b8de7fd6397 | 66 |
| directional_surface_cell_completion_tests | c4e479c46621c57b3c0686966a4d1ba1e06f73b8a94af899705a37a9a93da64d | 10 |
| directional_surface_cell_producer_tests | 30c6bd999d699fc75517668d2520496729264fc956026cece9dfaf9c3664c684 | 51 |

Static ELF DT_NEEDED: GMP in all three, GMPXX in API/producer; completion has GMP only while generated link command includes both. Namespace-aware nm test-body check 127/127. No local compile, discovery or executable launch. No changed dependencies or workflow infrastructure.

## Immutable TB253 authority

[Harness](tools/a5_wedge_uniqueness_artifact_harness.sh), executor `5de70431fce94476d575f9acb6fab39b69241d74`, blob `0c5ef7e9a647e7f390caf63237c1897c187b7d5d`, mode 100755, 33,884 bytes, SHA256 `e7ab78edf16b3eb809552d328cfe2ec70b0082e63d267697c5b5ae6f9b0cef04`. Mechanical DEFN section 5 adaptation; exact six frozen file hashes checked in both source and executor. New comparison authenticates all 122 row/identity/test/binary/raw/normalized tuples and ordered digest against the frozen inheritance JSON, while expected bytes are derived only from original raw logs. Shell/Python syntax pass; AST comparison changes only preflight and execute_case (prediction label); normalizer, result classifier, execution loop, resource collection, archive validation and dependency policy unchanged. Offline static preflight against verified original ZIPs (local artifact reads instead of authenticated download; readelf instead of host ldd) passed with 127 bodies and 122 predictions. This is not CI runtime preflight or test evidence.

Selector 27,614 bytes, SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`; exact prior 26,656-byte selector prefix SHA256 `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`; 127 unique GUARD/PASS filters, 66/10/51, unregistered. Original TB252 result 16354933901/run 48448343840, 834,131 bytes, ZIP SHA256 `fe1afa0f4675dfe3f9189d3380d98530c8ddaf493ef38b99c112323094146379`; SHA256SUMS `b7310cabe27910af46ff7462952ed0c69e8b15c861bffac3a40db0e54e4ad89e`, 369/369 complete unique coverage, equal pre/post inventories. All 122 exact PASS raw logs independently normalized using unchanged predecessor function; zero row/process/resource errors and original 117 matched prediction files, rows118–122 previously unpredicted. Frozen 58,372-byte inheritance JSON SHA256 `9e93615190dcdd58862538953ef4b6a635072fb7d672b2d310ced57e1ad67085`; 122/122 exact tuples match, ordered row-tab-normalized-SHA256-newline digest `8874b7456e2deb88570021dda8084c0adc842548f50830890596119a1c375059`.

Row82 raw `d6cbf79422d2fc2450630d5fefb80920c9c476e2b6c9d584cb960f8d5148381c`, normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`; exact receipt `ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. Rows123–127 have no predictions.

## Disposition and closeout

Only M6-CP3-TB-EXEC-253 next, immutable package above and exact harness in pinned executor, empty environment. 127 fresh filters, 122 inherited normalized matches, five new in-body assertions, complete checksums and immutable inventories; preserve any RED/invalid evidence. No rebuild, repair, registration, activation, full gate or semantic promotion. Separate TB-REV-253 adjudicates only BF-2a. BF-2b, BG-1, BE-3/4/5, HF-2/ISO-2, M7 and all carried owners remain separate; mixed-component later-binding runtime witness unproved. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false.

No temporary repository state; dispatcher retained and mailbox isolated. Handoff and TODO next-turn blocks and active sequence agree, ORIENTATION currency and tracker synchronized, protected policies/frozen authorities/selector/index/ROADMAP unchanged. Candidate-document drift audit: zero errors, two existing heuristic size warnings (handoff and ROADMAP); preserve required authority and history rather than trim. Final direct STATUS write after durable closeout. No successor dispatch in CB294.
