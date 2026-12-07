# CB-280 — Chain quad lineage writer (Code + Build)

## Situation

The exact frozen five-file change is committed on `agent/surface_cell_quad/p5-recover-bridge-healing`. Entry 2026-12-07T22:45:09Z. The predecessor was COMPLETE at entry; CB-280 was the authorized next turn. No successor execution, local build, tests or benchmarks occurred.

## Background

Repository `akashskypatel/Directional`; PR #8 open, draft, unmerged. Authority: [definition](Architecture_M6_CP3_DEFN_P13_Chain_Quad_Lineage_Writer_20261207.md), [exact manifest](gates/Architecture_M6_CP3_CB280_TB239_Chain_Quad_Lineage_Writer_Exact_Manifest.md) SHA-256 `8b322457bb089ed25ac6119635cc9df2075610bfbf80922fef7ec2b1026574cd`, [slice TSV](gates/Architecture_M6_CP3_CB280_TB239_Chain_Quad_Lineage_Writer_Slice_Case_Manifest.tsv) SHA-256 `03286eebe1822d8accf5b8e9c2f2b56280754b7767e45ea1bbf94fdafad235bf`, frozen diff SHA-256 `f779dc40558967a159e1095e40973e450d86bf13b8b1ad0a626899fa5610052b`. All three verified.

- Snapshot source `753b652828f1b8bb9813c8dded35f1d6f0c6132b`, run `47937500677`, job `147042072688`, artifact `16112881546`, ZIP SHA-256 `aba7dabbdb51cf55f20ab27a8c355eabcf583388a423d19b29c366b5914d0712`; archive SHA-256 `44da790b24d50eb8ebf2823e80f55fbbdeff36b8a71565f752b09db170e6565b`; 6309/6309 internal hashes verified. All five pre and post blobs matched. Local `git apply --check` and `git diff --check` passed.
- Preservation patch `Directional__M6-CP3-CB-280-P13-CHAIN-QUAD-LINEAGE-WRITER__base-753b652828f1__work-preservation.patch`, 30311 B, SHA-256 `da8ba4ee970946b4d3ca7d69dccaaadabec64592b7f2b0a4c7d0364685452e27`, diff body `24877baf3d55a2c18e2c78ac84c2f5c86143fd39a7daf5c553585df9ff814e35`, Library `libfile_8322a67c5ad48191a643bc94aa5f8107`. Only Git blob abbreviations in diff headers were expanded for transport.
- Apply run `47938070122`, job `147044239349`, event `3ace89fd687e50a06f523705f53b94234fa52120`, result `16114045035` ZIP SHA-256 `ed7a9961c3452b8eec383d496a1f46677f3e1d316d6d21293054a6c56bb38fd8`, log `16113461502` ZIP SHA-256 `f1890177c26eb2d2e485dc78bd6f7c7f5626139620f0b86f0915f5588c7ec476`. Both verified. Push exit 0; semantic source `a1d497b194e48fc7ce99352ef713dbddc0139c73`. Remote compare against event confirms exactly five paths, +419/-19. Independently fetched all five post blob IDs at semantic source; every ID matched manifest. Owner connector moved the exact consumed Drive file `1l63P9M5faZtdwPaCFPtxYBZyEEO2KvvU` to Trash after successful push.
- Compile event `364b6402eaba4964beb6647db79527770e131b0a`, run `47938724359`, job `147046505113`, mailbox `m6-cp3-cb280-compile` on `workflow-mailbox`. Exact semantic source above. Targets `directional_compiled_api_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`.

## Assessment

The Mesh stage calls `assembled_mesh_quad_lineage(mesh, complex, supports)` after separation and before the vertex writer. It writes one certified-region quad-lineage record per supported quad, binds each corner to its exact origin and sets sourcePatch 0. It refuses invalid input with a typed reason before publishing records. No other code change; no gate, enum, digest, RemeshPipeline, registered selector or fixture membership change. The frozen tests retarget rows 13/14 and add seven synthetic writer cases; five sphere guards are in the 40-row slice. The 5974 quad records on the sphere are a prediction, not observed runtime evidence. The sphere oracle shares the origin predicate; synthetic cases and the separation check are the frozen falsifiers. Cycle hashes remain 0 until S3a/S3b. A valid gate does not establish complete lineage. P1 moves to S3b; reuse-path witness at PatchDescriptor.cpp:2898 and CA-4b remain open. No integrated production acceptance, full gate or promotion. Stable 67/17/50, debt1/deferred81, membership 1215; projected compiled API 1268, not registered. TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; TB213 RED retained; production `accepted=false`; route B open.

Procedural limitations: direct policy/document reads preceded snapshot selection; the verified exact snapshot then supplied the local source authority. Full initial start-checklist compliance and exact cumulative tool-call count cannot be attested. Baseline document drift audit: 0 errors, one existing orientation budget warning (24157 bytes > 24000). No protected policy/workflow changes and no changes outside frozen implementation scope.

### Cleanup

Cleanup run `47938854926`, job `147046770551`, event `d5d2cd290f2fbd784195fb1a631d01a33798172a`, cleanup commit `0a7986fd05adf8d38f648b7ff17688fad46fa364`. Result `16113510760`, ZIP SHA-256 `4c82883adb8488f8f1c7e8afb4d1269f8ee676b7fc41429203b33f262c10cd6d`; log `16112667177`, ZIP SHA-256 `7b7d3b78784d3f63b8da2ea3522a663c44f135feea77d2033b4a1c6b351e25a5`. Both verified. Snapshot trigger and cleanup manifest removed; durable workflow set verified. Zero PR conversation or inline review comments existed or were deleted. Compare from semantic source to cleanup head: only dispatcher request and removal of snapshot trigger. No change to source or authority documents. Mailbox retained on `workflow-mailbox`.

### Compile verification

candidate=16112373691

[Compile run 47938724359](https://github.com/akashskypatel/Directional/actions/runs/47938724359), job `147046505113`, mailbox success at 2026-12-07T22:56:06Z. The run and job succeeded. Result `16112373691` (41317605 B), ZIP SHA-256 `99ef873a4cb06f73ac3ca82c5c7bcda4edd14f4caf598bbb061febf09e087be1`; log `16111664791` (4233 B), ZIP SHA-256 `9a591f00f76903cebe1a02855298032a35cfd6d3706e3c859f471db948faf4fd`. Both verified; expiry 2026-12-14. Internal manifest SHA-256 `5cd07d9833f0e1bc6e56723fbdfec7cd5e5c135047985702223ffe1adea7d124`; 25/25 file hashes and exact membership verified. Source archive SHA-256 `2180214cdf87256e640c538555a315797d2a5045fb9d390d18b32f883060c958`; Git archive comment matches semantic source. All 400 regular source files under include/src/tests match the exact snapshot plus verified five postimages byte for byte; frozen diff and both manifest hashes match. Five source-status files are empty. No extra executables.

| Target | Bytes | SHA-256 |
|---|---:|---|
| `directional_compiled_api_tests` | 14996496 | `ce31dbb610151b1f936b2c88075ca244150313a64acd499b8d283e84c1892324` |
| `directional_surface_cell_completion_tests` | 13739344 | `2776881dbff0c25726191faf776a7ace75f34653ff36c841cd5be372b8cee2b7` |
| `directional_surface_cell_producer_tests` | 24298080 | `b7a3a8fb231a876bb91b540bce8c9cf2aefe261b5a7182a826d6298b4c9fc7b6` |

All three ZIP entries have mode 100755. Preflight and build exit 0. `DIRECTIONAL_ENABLE_GMP=ON`, exactArithmeticBackend=GMP, Release static PRE_TEST; generated authority-kernel link command includes `libgmpxx.so` and `libgmp.so`. Cache 140/145 hits (96.55%), fixed key `directional-ccache-Linux-gcc-13.3.0-release-static-gmp-pretest-v2`, cache refresh ready. Runtime execution false. No local build, test, benchmark or discovery execution.

Documentation audit on the prepared closeout: initial doc-only scratch tree lacked 16 source link targets; restored those paths from the verified snapshot, without repository changes. Recheck: 0 errors, two warnings: the unchanged orientation size warning and the protected handoff change (normal successor update authorized by the user and durable handoff policy). All durable headings preserved.

## Recommendation

After formal CB-280 closeout, execute only `M6-CP3-TB-EXEC-239` against candidate `16112373691` and the frozen 40-row manifest. Compare the expected outcomes and normalized hashes; preserve raw logs. Do not rebuild, repair, expand the slice or promote. Any FAIL or cost STOP requires reporting, not rerun. Rows 1–28 inherited; 13/14 retargeted; 29–35 synthetic writer cases; 36–40 sphere guards. Runtime proof and independent TB-REV-239 remain pending. S3a and S3b then follow the definition. No other turn started.
