# M6-CP3-CB-296 — actual A4 side-anchor verification build record

2026-12-10 UTC. **COMPLETE on exact Code + Build scope only.** BF-2b-2 compiled, not executed or accepted. No Directional runtime, generated discovery or benchmark.

## Exact source and patch

Authority: [definition](Architecture_M6_CP3_DEFN_P13_A5_Side_Anchor_Verification_20261210.md) and [exact manifest](gates/Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Exact_Manifest.md). CB295 source 86bf042a463bf03cdcb504885002d5a6a19eaf98; CB296 source `a7eebf76e7e521243995682e2ded826f46fe86c5`, tree `0303c591a4dd2f74b36e75bef90824d1079c52b9`. Entry beacon 7686b79c7545bafa637a016836142358370ac20f. Exact patch26,514 bytes, SHA256 `699cc638f5b691918ee33b2017ca98f5f78911b656696cb007e611b9829b68e0`. Connector SHA256 self-test and exact-context forward/reverse replay passed; independently reversed and reapplied the archived postimages in scratch with git apply --check --whitespace=error. Both preimages match, complete original705,176-byte test prefix remains, both postimages match byte/hash/blob freeze. Original TB254 source inventory versus archived CB296 semantic inventory:530 regular semantic paths, changed only these two; three exact Gitlinks.

| Path | Frozen preimage blob | Frozen postimage blob | Delta |
|---|---|---|---|
| src/pipeline/RemeshPipeline.cpp | 713d88cd7ebd7dc591307844648500a20e574a32 | c2a300eb570b588fb65b589e7c23f3d517bcc29c | +145/-0 |
| tests/SurfaceCellTransitionQuotientTests.cpp | 2d172c2416dffe3bf7bc6e917c637e8535cf442e | af5c24f41e74d81994dfa9fe989d0b7f2f8584d5 | +365/-0 |

## Immutable compile/package receipt

| Field | Verified value |
|---|---|
| Dispatcher event | 8e779ee72226fd11139f2bdc0d8ef17563b2991e |
| Run/job | [48638773811](https://github.com/akashskypatel/Directional/actions/runs/48638773811) / 149482649042, attempt1 SUCCESS; test_benchmark skipped |
| Mailbox | workflow-mailbox / m6-cp3-cb-296-compile; latest and immutable attempt identical |
| Package | 16453056272;42,809,082 bytes; ZIP SHA256 `13eb1e68789915a10a9aa9e8bc90931e4de3388f4795fe5ce42df0d82a264b08` |
| Package SHA256SUMS | `478477ad6520ae1eaaa954a071afa21675963bd4772739cfa05448769dae96b1`;25/25 unique complete non-self checksums |
| Source tar | SHA256 `13d876c0801ddd525d0ec9bc80609dbb666ed2bc726e667c5445d60e93b4178b`; PAX comment exact source;1,757 regular files plus3 gitlinks reconstruct exact Git tree; sorted path/mode/blob TSV SHA256 `3d8f1582add949e29a0109b312d6abfa7545586120329eb2b0224f406e589364` |
| Compile log | 16452354009; ZIP SHA256 `6218d547fadbaf64936fb6adbfe3052cb1929ad3f612779cc5a2bd50c217ee6c` |
| Build boundary | build/preflight exit0;5 empty source statuses; GMP ON, preflight generated link command GMP/GMPXX, PRE_TEST; exact three selected targets; runtimeExecution=false |
| Dependency receipt | nine exact revisions; SHA256 `89562a1955c06b30388f30b4e518cfb55f426c512a5a8d14b9a67e09546ef613` equals CB295;3 exact gitlinks |
| Cache | durable GCC13.3.0 release-static-gmp-pretest-v2;143/145 hits;2 misses |

| Binary (archived mode0755) | SHA256 | Unique static bodies |
|---|---|---:|
| directional_compiled_api_tests | e35dfe4ac899cf4712355d617d641f24c17e5c7a08624c68d32b9b73b9ee086f |66|
| directional_surface_cell_completion_tests | 93e2db4429b57d786997faae7d0effed63103488d6cdcf37dcb811ac900c68db |10|
| directional_surface_cell_producer_tests | 0a9e4b7820926079862fdce48c169cf56b72aec1f3051bf5632ebce6400e5bc7 |64|

Namespace-aware nm counts exactly one static TestBody per filter,140/140. ELF DT_NEEDED includes GMP for all three and GMPXX for API/producer; completion does not retain GMPXX DT_NEEDED. Generated preflight link command includes both; individual selected target link commands are not separately retained. No local compile or executable launch.

## Immutable TB255 authority

[Harness](tools/a5_side_anchor_artifact_harness.sh), executor `efabbe65dbdc558796ff74169ffdfe80fccb8767`, tree e4f37ef2fe361818c96d89362e5859881ca01b9c, blob `f74376d8b629fd015fe387d9b5477e6f3fc766a2`, mode100755,34,202 bytes, SHA256 `2ebb44873e830f5869e7ba240c484cc63dae981ccd1e71607e33510d91b65084`. Mechanically adapted authenticated TB254 harness (blob ffe363b3e9e218738f4a4cc587dcd573a0911177, SHA256 41bf333e5d6474bee6708ffd4d0cc7f21a93a36fac7be31b58d108a85be39a51). Shell/Python syntax pass. AST comparison changes only preflight and execute_case (prediction label); normalizer, classifier, resource, execution loop, archive modes and inventory policy unchanged; complete PASS coverage explicitly420 non-self files. Executor differs from source only in lifecycle/docs/request and new harness; all six frozen authority blobs and bytes identical. Offline static preflight passed using authenticated local ZIPs in place of network retrieval, readelf in place of runner ldd, source-equivalent workspace; this is not CI preflight or execution evidence.

Selector30,043 bytes SHA256 `ca965ed83123e5b28c6f279ef60751342d6e598c380d8dc85a6c38cc8c6f1771`; exact original28,591-byte TB254 header+132-row prefix SHA256 `bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370`; 140 unique contiguous GUARD/PASS filters66/10/64. Original TB254 run48622658290/result16445198323,855,381 bytes, ZIP SHA256 `2cc5b3d600cfbc07104a9396130d9c72b2d0410f61ecb62dacafb3228687ead8`; SHA256SUMS `3c485be4d9ba09cb99736f0431022d9e3744bd812c283c6a37fde2d86874b1c2`;399/399 complete unique hashes. Equal pre/post inventories SHA256 `08abd9b9ff1b47a811ca3e7ec4ac647ef6ad78d812f5377ec61bc7c6e42ef2de`. All132 actual logs and resource exits checked, raw/normalized identity tuples matched frozen JSON `287f4893cf1a3a990b3e7fbc5a52f96aa24a994fa617607ff890d30648f249d5`; historical127 prediction files equal normalized raw bytes and last5 unpredicted. All132 now raw-derived predictions; ordered digest `6b104393fa1f05fbdac59a0872f24184686607a7b85ea09129951261f1cbe9a5`. Row82 raw `eeb3f382fd285ab4f8c938b63b31fdecfefe2e01b6b6cfde3503fccdac40643b`, normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`, exact isolation receipt; no later consumer or mesh-stage claim. Rows133–140 remain unpredicted. No predecessor output changed in the evidence; current outputs remain unmeasured.

## Disposition

Only M6-CP3-TB-EXEC-255 next, immutable package/executor/harness above with environment {}. Require140 fresh exact processes,132 actual normalized matches,8 complete new bodies,420 complete non-self checksums and equal immutable inventories. Preserve RED/invalid evidence; no rebuild, relink, repair, registration, discovery, activation or promotion. TB-REV-255 independently adjudicates BF-2b-2 only. Complete fan, wedge seams, BH-1a/b, BG-1a/b/c, BE-3/4/5, HF-2/ISO-2 and other named obligations remain separate. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false.

No temporary repository state, durable dispatcher retained, isolated mailbox; no successor dispatch. Initial source verification used connector bytes rather than a separate source-snapshot workflow; authenticated compile tar then independently reproduced the exact Git tree and both patch directions. The startup checklist was not fully certified before the original mutation; technical freeze and compile/package gates are independently verified. No workflow permission, policy, frozen authority or test membership changes.
