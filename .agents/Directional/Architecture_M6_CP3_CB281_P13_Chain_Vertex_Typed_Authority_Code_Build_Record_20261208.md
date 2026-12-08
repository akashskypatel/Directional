# CB-281 — Chain vertex typed authority (Code + Build)

## Situation

The exact frozen four-file change is committed on `agent/surface_cell_quad/p5-recover-bridge-healing`. Entry 2026-12-08T00:45:45Z. The predecessor was COMPLETE at entry; CB-281 was the authorized next turn. No successor execution, local build, tests or benchmarks occurred.

## Background

Repository `akashskypatel/Directional`; PR #8 open, draft, unmerged. Authority: [definition](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Typed_Authority_20261208.md), [exact manifest](gates/Architecture_M6_CP3_CB281_TB240_Chain_Vertex_Typed_Authority_Exact_Manifest.md) SHA-256 `06f2bdedadbfb26cf13fb6eabef9ee5a4f0e80d7b57c3960fc8b472c569391ef`, [slice TSV](gates/Architecture_M6_CP3_CB281_TB240_Chain_Vertex_Typed_Authority_Slice_Case_Manifest.tsv) SHA-256 `bf7ce044ab5091ad2d93bf279cd405aaae81cd95f395b62833bb3df7678ecd11`, frozen diff SHA-256 `107fe298906c50d51454373bd2b49ca63139d2806add6de5fc8519414295e76e`. All three verified.

- Snapshot source `82d866b4820fba35311fd56fb1b65d91011cf5c6`, run `47956786652`, job `147108821314`, artifact `16121458662`, ZIP SHA-256 `066cb7562b869e5818b23e0b79983c541c8661545aa0dac9e4e4da3b58df267c`; archive SHA-256 `df6b2669172201f7608adddc9f54e4e96bcb5dbbe7a6bbead2baa4ad4a3f9a9c`; 6316/6316 internal hashes verified. All four pre and post blobs matched. Local `git apply --check` and `git diff --check` passed.
- Preservation patch `Directional__M6-CP3-CB-281-P13-CHAIN-VERTEX-TYPED-AUTHORITY__base-82d866b4820f__work-preservation.patch`, 21435 B, SHA-256 `002ffd5f6743985c86273243fb2c9156c489cf354efb431b9c247f2e14d83a88`, diff body `ce028da0043b48e4974a2e56968830423fbb8988f0a0ae820ce378312d493f83`, Library `libfile_d63ee456c19881919d857f85b3b2fc93`. Only Git blob abbreviations in diff headers were expanded for transport.
- Apply run `47957315083`, job `147110772112`, event `e9dc1148a487c3627e593c266fb76cd7eaf5fccc`, result `16120204459` ZIP SHA-256 `21d3b16119384e5ce6141f726b9f69156b7fa21d680087e08c8406912738c123`, log `16121496970` ZIP SHA-256 `75cb611959e58d6fd00ef5aa62a33407144695edc557bc621676f3f6912b0b0a`. Both verified. Push exit 0; semantic source `e2e35588458a92ec7f4797cd66d672e1d8d0ad2e`. Remote comparison against event confirms exactly four paths, +267/-14. All four remote post blobs match. Owner connector permanently deleted the exact consumed Drive file `1BfB4cC9tXXZyWboYkLGSIBJpUWfBcu4p` after successful push. Library backup retained.
- Compile event `ccaabf682565d6b8b983b1458c3c3576e83ce85f`, run `47957841694`, job `147112479757`, mailbox `m6-cp3-cb281-compile` on `workflow-mailbox`. Exact semantic source above. Targets `directional_compiled_api_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`.

## Assessment

The chain vertex writer calls the existing materialized domain-ownership validator once after the per-vertex loop with no hard-feature edges. The call publishes typed region, sheet and chart authority or refuses with the writer-specific `UnclosedSourceAuthority` reason without publishing partial output. It does not derive vertex identities or cycle hashes. The patch strengthens row 38, adds rows 41–44, and uses existing controls in rows 45–46. Row 41 can expose a strict subset of the chart set if rebind fails; report a RED result rather than weaken the oracle. Row 43 depends on the same-direction pair being admitted by topology regions but rejected by chart graph construction. No gate, backend enum, digest, RemeshPipeline, registered selector or fixture membership change. S3a-2 identity and cycle hashes, S3b completeness, default-path hashes, hard-feature scope, reuse witness and CA-4b remain open; do not key identity by sourcePatch 0. Stable 67/17/50, debt1/deferred81, membership 1215; projected compiled API 1272, not registered. TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; TB213 RED retained; production `accepted=false`; route B open.

Procedural limitations: direct policy/document reads preceded snapshot selection; the verified exact snapshot then supplied the local source authority. The named Library skills were not located. Full initial start-checklist compliance and exact cumulative tool-call count cannot be attested. Initial application request was composed directly rather than with the digest-rendering helper; its full hash was independently verified locally, in Drive and by the workflow. No protected workflow changes or implementation changes outside the frozen scope.

### Cleanup

Cleanup run `47957887731`, job `147112515828`, event `940afd261a94e5e4bd9b1efc76f7017b39d79ab4`, cleanup commit `1d3ab21e33f9f0f17b53f83374939e81a591ec8b`. Result `16120974690`, ZIP SHA-256 `67322eb1c09a5cd6787d25584d4de99ce0ccc5cf1369ba43f76e080ca0520cde`; log `16121478241`, ZIP SHA-256 `9b21b3eb9328f55aabbaa27c4177a8be6fa30fa93c4ae2122fc9e1b746548cf5`. Both verified. Snapshot trigger and cleanup manifest removed; ten durable workflows verified. Zero PR conversation or inline review comments existed or were deleted. Compare from semantic source to cleanup head: only dispatcher request and removal of snapshot trigger. No change to source or authority documents. Mailbox retained on `workflow-mailbox`.

### Compile verification

candidate=16122880209

[Compile run 47957841694](https://github.com/akashskypatel/Directional/actions/runs/47957841694), job `147112479757`, mailbox success at 2026-12-08T00:57:01Z. Result `16122880209` (41373409 B), ZIP SHA-256 `cf0523bdd6a7e3267ede0c8ceac5cc55c8cf9d35bc2ae0de4b467b20644abd1c`; log `16121926720`, ZIP SHA-256 `d8073312697ecb8d1593047a8ad90e157580c89b26964a448ee9d6317fdaeb02`. Both verified; expiry 2026-12-15. Internal manifest SHA-256 `15efe317336699c659d5b3859cd4bf54a46ea88187b3b6260010220674f8e8c2`; 25/25 file hashes and exact membership verified. Source archive SHA-256 `4da921d5cacde5b264e0ef2694ccbf994fa7dc7a85ba7c5b777d22e68849c284`; Git archive comment matches semantic source. All 400 regular source files under include/src/tests match the exact snapshot plus four verified postimages byte for byte; frozen diff and both manifest hashes match. Five source-status files are empty. No extra executables.

| Target | Bytes | SHA-256 |
|---|---:|---|
| `directional_compiled_api_tests` | 15064064 | `95c11164f8cbc5a096bbd674c8cc60782aedadde36ae8e8e5ac433d819d81036` |
| `directional_surface_cell_completion_tests` | 13739344 | `2776881dbff0c25726191faf776a7ace75f34653ff36c841cd5be372b8cee2b7` |
| `directional_surface_cell_producer_tests` | 24298080 | `b7a3a8fb231a876bb91b540bce8c9cf2aefe261b5a7182a826d6298b4c9fc7b6` |

All three ZIP entries have mode 100755. Preflight and build exit 0. `DIRECTIONAL_ENABLE_GMP=ON`, exactArithmeticBackend=GMP; generated authority-kernel link command includes GMPXX and GMP. Compiler cache 140/145 hits (96.55%); fixed-key refresh ready. Runtime execution false. No local build, test, benchmark or discovery execution.

Documentation drift audit on the prepared closeout: Audit: 0 error(s), 1 warning(s). Existing orientation budget warning: 24317 bytes > 24000. The protected handoff successor update is authorized by the user and durable handoff policy. All durable headings preserved.

## Recommendation

After formal CB-281 closeout, execute only `M6-CP3-TB-EXEC-240` against candidate `16122880209` and the frozen 46-row manifest. Compare the expected outcomes and normalized hashes; preserve raw logs. Do not rebuild, repair, expand the slice or promote. Any FAIL or a row over 600 s is a STOP; do not rerun. Row 38 strengthened; 41–44 new; 45–46 existing positive controls. Runtime proof and independent TB-REV-240 remain pending. No other turn started.
