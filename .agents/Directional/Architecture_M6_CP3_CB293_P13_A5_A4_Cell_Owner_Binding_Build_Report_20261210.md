# M6-CP3-CB-293 — actual A4 cell-owner binding build report

2026-12-10 UTC. **COMPLETE on exact Code + Build scope only; no Directional runtime. BF-1 remains unaccepted until TB-EXEC-252 and TB-REV-252.**

## Exact applied source

- [Frozen manifest](gates/Architecture_M6_CP3_CB293_TB252_A5_A4_Cell_Owner_Binding_Exact_Manifest.md) and [approved definition review](Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_Adversarial_Review_20261210.md).
- Pinned pre-source `07ceb5695e6e805e33e50ee5700c614da8065b49`; entry beacon `16ed4244cfc2fd93fb2fe269615dd8d75b34841c`. The 533 semantic Git entries (path/mode/blob, excluding .agents and CHANGELOG/STATUS/TODO) were identical to the pin before application.
- Verified patch exactly 39,160 UTF-8 bytes, SHA-256 `bcf91bf1a0ea1e4ee92af1c0defedb294ee8ec1dfef0c4a744a7f440e7822463`, Git blob `a9ec21a305c12dfdbf9754c66e0ada66071fcd02`. Connector-side byte-level forward and reverse replay verified context and hunk counts; hash implementations checked against standard abc vectors. All three exact pre/post Git blobs independently computed. Returned Git tree checked before commit; exact semantic delta verified after publication. Repeated reverse/forward git apply --check and actual replay on the three packaged source files in isolated scratch; all six hashes again matched.
- Source `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4`; tree `eebd1b6f1ecff42761e7192a619899a0f929ee2e`. Only three prescribed semantic paths changed (+575/-27):

| Path | Preimage | Postimage | Delta |
|---|---|---|---|
| include/directional/pipeline/RemeshPipeline.h | ae207321e45ffb32ed346c0fac3a29bc690285fb | ef5bf099ae77d15cd9237454ce63e926910ec8c0 | +14/-4 |
| src/pipeline/RemeshPipeline.cpp | 141e748c32155c808df033a9a620c1e5d5765fdb | 2838a37efe31430550e30abda348b6594f8303f9 | +93/-8 |
| tests/SurfaceCellTransitionQuotientTests.cpp | 2923c2774c1568c88140df6941c0d9094e2f5911 | cba653d25145928b672dcf7bb76de399209fff4b | +468/-15 |

## Compile/package receipt

| Field | Verified value |
|---|---|
| Dispatcher event | `618dad814081c6fefea4f5795fe00cf22914df90` |
| Run/job | [48444187187](https://github.com/akashskypatel/Directional/actions/runs/48444187187) / 148803683334, attempt 1 SUCCESS |
| Mailbox | workflow-mailbox, m6-cp3-cb-293-compile; exact event/source/run and success |
| Package | [16354590799](https://github.com/akashskypatel/Directional/actions/runs/48444187187/artifacts/16354590799), 42,453,249 bytes |
| ZIP SHA-256 | `11f325a7fe701591ce7d8b8cf57d895199a53405509a99b3f5de579c45b5a8a8` |
| Package SHA256SUMS | `3d41dc426d84ef6c425ee4257d6854fa4c35205a28aeb9945398f77f72a30f75`; 25/25 exact non-self coverage |
| Source archive | SHA-256 `8178350c8c9a602b0d9ea5a9a2254138039ab24c6f28a6cd8c2222a73ba720e8`; PAX commit equals source |
| Source inventory | 1,727 regular files plus three gitlinks; all 1,730 non-tree Git entries exactly matched by path/mode/blob; sorted TSV SHA-256 `34df040f7aec89aaa1ecf81a9e1657bd11c538c8a67ad2ba4c757b2b98f2592d`; 530 archived semantic files / 533 semantic Git entries |
| Compile log artifact metadata | 16354226406; mailbox digest `6763f7f84e48309bef5099957578fc62eaf2dd1cd2f400b2f32aa64fd01aacdc`; build log inside package checksum-verified |
| Boundary | build/preflight exits 0, five empty source statuses, authoritative GMP/GMPXX generated link command, GMP ON, PRE_TEST, runtimeExecution=false; test_benchmark skipped |
| Cache | durable fixed key; 120/145 hits, 25 misses |

All three compiled binaries archived with mode 0755:

| Binary | SHA-256 |
|---|---|
| directional_compiled_api_tests | `38bd5c82facdc5ac0c8966333db4ae0df9ebe85714f04022eeb59de5f5f79d0d` |
| directional_surface_cell_completion_tests | `5a82af291bf2f6aa8fa65baf9cc01d730093278ec5cb3fa9c0f861d3a4226638` |
| directional_surface_cell_producer_tests | `3ba5d59aae954d842b1d23f284f887b0ba5e16aa430a198fcea24b3ba4db1cb6` |

Static ELF DT_NEEDED confirms GMP in all three and GMPXX in API/producer; completion has GMP only, while the authoritative generated link command includes both. Nine dependency revisions verified including all three pinned gitlinks. No local build, discovery, Directional executable, CLI or benchmark run. The original immutable package was used instead of a new source snapshot; no clone or workflow modification. CI package evidence and actual TB251 source inventory independently agree with exactly the three prescribed semantic changes.

## TB252 immutable execution authority

[Harness](tools/a5_a4_cell_owner_artifact_harness.sh), mode 100755, executor commit `c261f48f82a2ecf2a6d8690ecc74a65f86761ebe`, Git blob `1e37125f5a26845a919f19f791ec962f30bb0913`, 32,731 bytes, SHA-256 `2c79c16d73f5902ddc48b6d4c9e8e3ae81ca06846dc88c19a66f00f2452e885e`. Mechanical TB251 adaptation only: pin actual package/source, prior artifact, frozen manifest/selector/patch, all three postimages, new case names and exact counts. Shell and embedded Python syntax pass. AST comparison verifies all function bodies unchanged except preflight's frozen identities/counts and execute_case's prediction label. Normalizer, resource accounting, fresh-process runner, inventory/dependency checks and failure classification preserved. Offline static preflight used checksum-verified original ZIP bytes instead of authenticated CI download and readelf instead of host ldd; 122/122 namespace-aware static compiled test bodies found. This is not a CI runtime preflight or a new runtime result.

122-case TSV 26,656 bytes, SHA-256 `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`; exact prior header+117 rows (25,827 bytes, SHA-256 `3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c`), 122 unique filters, 66 API/10 completion/46 producer, unregistered. Actual TB251 result `16343474438` (run 48421613650), 823,970 bytes SHA-256 `d810d2ef54f2df6d19931ee1a90208a2e87e77d63a0a1b71971012405ca91c2f`; SHA256SUMS `4bbc32b395d4c24176c14c8e03781f844f993c807b815022c2d58fbb3ac3dba1`, 355/355 exact non-self coverage, equal pre/post inventory bytes. All 117 exact prior PASS identities, raw and normalized hashes and zero process/resource exits rederived; 113 previously predicted and four formerly unpredicted now become actual inherited predictions. Ordered row-tab-normalized-SHA256-newline digest `ab959f8257eeeccc02371c1f5d2ed656cf129683fc46537e58c94bff607bf11e`.

Row82 raw `d3b6636b3fa4abae229e062bd3df6946266970df2ecf5eb35e7bfe57dea54a96`, normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`; receipt exactly `ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. Rows118–122 have no prior prediction.

## Disposition and preserved state

Only M6-CP3-TB-EXEC-252 next via the durable dispatcher and payload writer with pinned executor/source/package/harness. All 122 exact filters, 117 actual inherited normalized matches and five prospective falsifiers; retain all failure evidence, resources and immutable inventories. Missing premises or changed inherited findings go to review, no rebuild/relink/repair or assertion change. Separate TB-REV-252 adjudicates BF-1. BF-2, BG-1, BE-3/4/5, HF-2/ISO-2 and M7 remain separate. BE-1/BE-2a/BE-2b/BD-1 scoped; ISO-1 early refusal only. Membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable 67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false. No full gate, registration, activation or promotion.

## Closeout checks

No temporary repository state or workflow mutation; dispatcher slot retained and mailbox isolated. Source/package/run and harness pinned, all checksums and archive/tree identity verified, exact source delta, no runtime evidence or acceptance. Handoff and TODO advance together; ORIENTATION currency and tracker synchronized; ROADMAP and frozen selector/index unchanged because no checkpoint/registration change. Candidate-tree read-only document drift audit: 0 errors, two existing heuristic navigation-budget warnings (handoff and ROADMAP); no automatic trimming. Protected policies and all existing durable headings retained, no semantic changes in closeout. No cleanup workflow needed because no temporary repository state exists.
