# CB293 / TB252 exact prospective manifest

Authority: [definition](../Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_20261210.md). [Independent definition review](../Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_Adversarial_Review_20261210.md) approves these unchanged bytes and aligns the frozen M6 input contract. Only CB293 is authorized next; TB-EXEC-252 and independent TB-REV-252 are separate later turns.

## Immutable preimage
Source 07ceb5695e6e805e33e50ee5700c614da8065b49; CB292 package 16334468548 (42329388 bytes, SHA256 c96987227856ffed4ce99ad62184b71470a21152b4583ff15577f47a05df89d1); source archive SHA256 d0b56b40ef145af36b421ed782a997de7b3eee793a17533287aa1dee79f531b1, 1716 regular files; TB251 run 48421613650/result 16343474438 (823970 bytes, SHA256 d810d2ef54f2df6d19931ee1a90208a2e87e77d63a0a1b71971012405ca91c2f). Actual checksums 25/25 and 355/355; TB251 non-self manifest SHA256 4bbc32b395d4c24176c14c8e03781f844f993c807b815022c2d58fbb3ac3dba1.

[Exact unapplied diff](../Architecture_M6_CP3_CB293_P13_A5_A4_Cell_Owner_Binding_Exact.diff): 39160 bytes, SHA256 bcf91bf1a0ea1e4ee92af1c0defedb294ee8ec1dfef0c4a744a7f440e7822463, Git blob a9ec21a305c12dfdbf9754c66e0ada66071fcd02. Apply only against these three exact preimages; verify postimages:

| Path | Preimage | Postimage | Delta |
|---|---|---|---|
| include/directional/pipeline/RemeshPipeline.h | ae207321e45ffb32ed346c0fac3a29bc690285fb | ef5bf099ae77d15cd9237454ce63e926910ec8c0 | +14/-4 |
| src/pipeline/RemeshPipeline.cpp | 141e748c32155c808df033a9a620c1e5d5765fdb | 2838a37efe31430550e30abda348b6594f8303f9 | +93/-8 |
| tests/SurfaceCellTransitionQuotientTests.cpp | 2923c2774c1568c88140df6941c0d9094e2f5911 | cba653d25145928b672dcf7bb76de399209fff4b | +468/-15 |

Total +575/-27. Test changes include 447 appended lines, 21 additions/15 deletions for API migration; no weakened inherited runtime assertion. Scratch git diff --check, git apply --check, forward and reverse byte-exact replay passed. No compilation or runtime in DEFN.

## CB293
Compile-only using existing GMP-backed workflow, GMP ON, GMP/GMPXX verified, PRE_TEST. Targets: directional_compiled_api_tests, directional_surface_cell_completion_tests, directional_surface_cell_producer_tests (same exact CB292 configuration). No execution of tests/discovery/Directional/benchmarks. Record actual source/archive/executor/package identities, compile exit, checksums and immutable inventory; require only three prescribed semantic files differ from CB292 pin, excluding documentation/control bookkeeping (.agents, CHANGELOG, STATUS, TODO). Adapt a5_chart_component_artifact_harness.sh mechanically for TB252; preserve normalizer, symbols, resources, immutable artifact and dependency/inventory checks; no infrastructure changes. Do not fix a compile error silently; return to definition/review. Do not wait for long CI in chat.

## TB252
[Prospective selector](./Architecture_M6_CP3_CB293_TB252_A5_A4_Cell_Owner_Binding_Slice_Case_Manifest.tsv): 26656 bytes, SHA256 e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e, Git blob dad0c74218d2f1d9235b4d21d0098f8979bcc18a. 122 rows (66 API, 10 completion, 46 producer), all GUARD/PASS; prefix first 25827 bytes SHA256 3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c exactly TB251, Git blob 617bc3fb64eaaa27763c5ccc8465352d58ee1c5e. Header+117 rows byte-identical; not registered.

118 M6CP3.VerifierRejectsAuthenticA4ForeignRegionTuple
119 M6CP3.VerifierRejectsForeignA4CellId
120 M6CP3.VerifierRejectsWholeA4ComponentOmission
121 M6CP3.VerifierRejectsEmptyA5CellDomain
122 M6CP3.VerifierRejectsSplitA4SourceAuthority

Derive all 117 expected inherited normalized logs from actual TB251 result raw logs, verify original raw and normalized hashes against its manifest using the unchanged timing normalization. TB251 had 113 prior predictions and four unpredicted rows, all 117 now become inherited actual predictions. No synthetic expected output. Row82 raw d3b6636b3fa4abae229e062bd3df6946266970df2ecf5eb35e7bfe57dea54a96 normalized bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5; literal receipt ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable. Execute exact filters fresh process each from verified immutable CB293 package, no global cutoff, collect all outputs; no rebuild, relink, repair or test edits. Verify all 117 normalized matches, 122/122 exact outcomes, complete checksums/non-self manifest, unchanged pre/post inventories. Five new rows have unpredicted raw logs; exact finding assertions and all producer premises mandatory. Any missing premise, changed inherited semantic finding/log, failed case or drift must be retained and returned to review, not repaired within TB. TB-REV-252 independently reopens originals, assesses nonvacuity and scopes acceptance. No full gate, promotion or selector registration.