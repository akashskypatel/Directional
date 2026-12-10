# M6-CP3-CB-295 — actual A4 canonical-corner support binding build record

2026-12-10 UTC. **COMPLETE on exact Code + Build scope only.** BF-2b-1 is compiled, not executed or accepted. No Directional runtime/discovery or benchmark.

## Exact source and patch

Authority: [definition](Architecture_M6_CP3_DEFN_P13_A5_Cell_Interior_Fan_Verification_20261210.md) and [manifest](gates/Architecture_M6_CP3_CB295_TB254_A5_A4_Corner_Support_Binding_Exact_Manifest.md). CB294 preimage 7a646b59a8535d291a41be10082ccbb7683916bd; CB295 source `86bf042a463bf03cdcb504885002d5a6a19eaf98`, tree `78c5a810265ee83719924db07d40e334822c6670`. Entry beacon 46e271c675f3819340f921084089b90eb3451c7c. Exact 19,326-byte patch SHA256 `a5c3148f6811efd2b8747c23445deaf78f0bb5e588c92415e06a07d321375753`. Connector SHA256 self-test, pre/post byte/hash verification, forward/reverse replay and exact commit delta passed; independently reverse/forward replayed packaged postimages with git apply --whitespace=error in isolated scratch. Both preimages and complete old 688,225-byte test prefix match the freeze; semantic archive inventory against actual TB253 pre/post records differs only at the two authorized paths (530 regular semantic files plus three gitlinks).

| Path | Frozen preimage blob | Frozen postimage blob | Delta |
|---|---|---|---|
| src/pipeline/RemeshPipeline.cpp | 4556b2e95fd052af2a21638f4a1f64cf3b0e9f9d | 713d88cd7ebd7dc591307844648500a20e574a32 | +27/-0 |
| tests/SurfaceCellTransitionQuotientTests.cpp | fbe3ba85136484615ba87e386130f546d96530d6 | 2d172c2416dffe3bf7bc6e917c637e8535cf442e | +346/-0 |

## Immutable compile/package receipt

| Field | Verified value |
|---|---|
| Dispatcher event | 49130687b8b0e8b1c732b2bc7c174f8a76d90e8d |
| Run/job | [48609143085](https://github.com/akashskypatel/Directional/actions/runs/48609143085) / 149376757068, attempt 1 SUCCESS; test_benchmark skipped |
| Mailbox | workflow-mailbox / m6-cp3-cb-295-compile, latest and immutable attempt agree on event/source/run/result |
| Package | 16434282969; 42,654,976 bytes; ZIP SHA256 `4cb4e5c1be86533cbc0bdcfc77dbf3e0d87f390882a5ac336a97f2d4b2e8b005` |
| Package SHA256SUMS | `36a516d86df6a3e9dfce524fc67220cec46399f55be10b8bd865187074f3bb51`; 25/25 unique complete non-self checksums |
| Source tar | SHA256 `9a030a5f54d37e9b6ec837dc8d3dca5157d29d138ec2a61eba27bbfffdc4cee4`; PAX comment equals source; 1,746 regular files plus three gitlinks reconstruct exact Git tree; sorted path/mode/blob TSV SHA256 `b88f3a2ba752b24e57230b06344fd5ee47f85f7551cccce531f83bcf9a863dc8` |
| Compile log | 16434377878; actual ZIP SHA256 `93ae58d409d1ce6cb7187f69d4af0d872dddb2990d92d643d89b3566e0939d43`; activity log confirms completed targets, fixed cache, clean source and runtimeExecution=false |
| Build boundary | preflight/build exits 0; five empty source statuses; GMP ON, generated preflight link command contains both GMP/GMPXX, PRE_TEST; exact three selected targets, no Directional runtime |
| Dependency receipt | nine exact revisions, three gitlinks; SHA256 `89562a1955c06b30388f30b4e518cfb55f426c512a5a8d14b9a67e09546ef613` equals CB294 receipt |
| Cache | fixed durable schema, 143/145 hits, two misses |

| Binary (archive mode 0755) | SHA256 | Unique static selected bodies |
|---|---|---:|
| directional_compiled_api_tests | 682bc624cc1783b37b8ef738f1a68aa2f4320c66111d828f2b667ae721445a07 | 66 |
| directional_surface_cell_completion_tests | 4fee123171438edba66c978717c89aeca7a5757596eeba0147be82b2462ba18e | 10 |
| directional_surface_cell_producer_tests | c9f289cb0931305f52d41efc67bccabb87060a90d7351cd39964cd3cb3478208 | 56 |

Namespace-aware nm finds exactly one static TestBody per filter, 132/132. ELF DT_NEEDED contains GMP in all three and GMPXX in API/producer; completion does not retain a GMPXX DT_NEEDED entry. The generated preflight link command proves both libraries; individual selected-target link commands are not separately retained in the package. No local compile or executable launch.

## Immutable TB254 authority

[Harness](tools/a5_a4_corner_support_artifact_harness.sh), executor `21d78683304c724f4c0c8685ddb41b2073b32857`, blob `ffe363b3e9e218738f4a4cc587dcd573a0911177`, mode 100755, 33,950 bytes, SHA256 `41bf333e5d6474bee6708ffd4d0cc7f21a93a36fac7be31b58d108a85be39a51`. Mechanical adaptation of authenticated TB253 harness (blob 0c5ef7e9a647e7f390caf63237c1897c187b7d5d, SHA256 e7ab78edf16b3eb809552d328cfe2ec70b0082e63d267697c5b5ae6f9b0cef04) per DEFN §6.1. Shell/Python syntax pass; AST comparison changes only preflight and execute_case (prediction label); normalizer, classifier, extraction, dependency checks, execution loop, resource collection, evidence checkpoints and inventory comparison preserved. Actual executor tree differs from source only at lifecycle/docs/request and harness; six frozen authorities identical. Offline static preflight passed with local verified ZIP readers in place of authenticated network retrieval, readelf in place of runner ldd, and a source-equivalent local workspace; this is not CI runtime preflight or test evidence.

Selector 28,591 bytes SHA256 `bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370`, exact original 27,614-byte TB253 header+127-row prefix SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`; 132 unique contiguous GUARD/PASS filters, 66/10/56. Original TB253 result 16371350957/run 48480620560, 844,695 bytes, ZIP SHA256 `bc01bc053c08830e8024dc523950c094120405bf7f9098e5d7b50140615472a4`, SHA256SUMS `e262b84ee2e1bd7a726c51763a03670cb53d6c6e27608de2c6d25213b0c08060`; 384/384 complete checksums, equal pre/post inventories. Actual 127 raw logs independently normalized with unchanged CRLF/GTest timing normalizer; exact PASS/identity/raw/normalized tuples matched all 127 frozen entries. Historical rows1–122 match prior prediction bytes, rows123–127 were unpredicted; all127 now raw-derived predictions, not synthetic. Inheritance JSON SHA256 `3adc8148ae89d34ce5c70184c37ec33e31f49917911903278bd47cd0be862332`; ordered row-tab-normalized-SHA256-newline digest `26e00d8f4ba712e1d4986153a5c599498ed324aebbfa3c0b6a38ab87b4f430e4`. Row82 raw `eeb3f382fd285ab4f8c938b63b31fdecfefe2e01b6b6cfde3503fccdac40643b`, normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`, unchanged exact isolation receipt; no mesh-stage claim. Rows128–132 remain unpredicted.

## Disposition

Only M6-CP3-TB-EXEC-254 next, immutable package and exact executor/harness above, empty environment. Require 132 exact fresh processes, 127 actual inherited normalized matches, five new complete assertions, unique complete checksums and equal immutable inventories. Preserve any RED/invalid evidence; no rebuild, repair, registration, activation, full gate or semantic promotion. Separate TB-REV-254 adjudicates only actual A4 canonical-corner typed entity binding, not point/coordinate coincidence, side anchors, fan, seam inventory, BG-1, BE-3/4/5, HF-2/ISO-2, M7 or other carried owners. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false.

No temporary repository state, durable dispatcher retained and mailbox isolated. No successor dispatch in CB295.
