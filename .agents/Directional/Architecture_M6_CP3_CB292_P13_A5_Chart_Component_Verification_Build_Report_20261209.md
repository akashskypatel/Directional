# M6-CP3-CB-292 — A5 chart-component verification build report

2026-12-09 UTC. **COMPLETE, exact Code + Build scope only; no Directional runtime. BE-2b remains unaccepted until TB-EXEC-251 and TB-REV-251.**

## Exact implementation

- [Frozen manifest](gates/Architecture_M6_CP3_CB292_TB251_A5_Chart_Component_Verification_Exact_Manifest.md); source `07ceb5695e6e805e33e50ee5700c614da8065b49`, patch 17,563 bytes SHA-256 `3b05d2facafae0226094c711b40986c7963d74e2d51f46f8a1c7da6ea92a835b`. One exact two-file commit: +27/-0 product, +295/-0 test. Both archived postimages and reverse patch preimages independently verified.
- RemeshPipeline.cpp: `aa674874a98ab92a6a6e872510b51037c640eb21` -> `141e748c32155c808df033a9a620c1e5d5765fdb`; SurfaceCellTransitionQuotientTests.cpp: `3aaf4a6eed269acd372e1012db324aa306200ee8` -> `2923c2774c1568c88140df6941c0d9094e2f5911`. Entire old test prefix 626,708 bytes unchanged, 15,495 bytes appended. No repair, producer/API, fixture or workflow changes.
- Separate A5 component partition after the complete old source-incidence refusal boundary; exact full typed identity once per occurrence and graph-local membership for every binding. Failure A5 / SourceIncidenceMismatch / a5:wedge-chart-component, exact cell/occurrence only. Four new tests are compiled, not executed; mixed-component later-binding negative remains explicitly unproved.
- 1,716 regular archive files plus three gitlinks exactly match all 1,719 non-tree Git entries (path/mode/blob sorted TSV SHA-256 `070c5282fa4b8cf758be4295f3cb55b3ad0632ee2b3ba528ca374f82d6825dd9`). 530 archived semantic files and 533 semantic Git entries; actual TB250 semantic inventory comparison differs at precisely the two authorized files.

## Compile/package receipt

| Field | Verified value |
|---|---|
| Dispatcher event | `28d3f656757f01893ce10eb42d35df32f8e45f74` |
| Run/job | [48406287799](https://github.com/akashskypatel/Directional/actions/runs/48406287799) / 148669717096; attempt 1 SUCCESS |
| Mailbox | workflow-mailbox, m6-cp3-cb-292-compile; exact event/source/run and success |
| Package | [16334468548](https://github.com/akashskypatel/Directional/actions/runs/48406287799/artifacts/16334468548), 42,329,388 bytes |
| ZIP SHA-256 | `c96987227856ffed4ce99ad62184b71470a21152b4583ff15577f47a05df89d1` |
| Package SHA256SUMS | `8341496bd307bdef011a3c6aef7cf1ef4f92360c12dde8b039d5e90a97b2a24c`; 25/25 exact coverage |
| Source archive | SHA-256 `d0b56b40ef145af36b421ed782a997de7b3eee793a17533287aa1dee79f531b1`; PAX commit equals source |
| Compile log artifact | 16334248791, mailbox digest `bc570a3dbcae57208b5ad2d98fb0e47c059df0c5a0ec8d792bb0df458488a7bb` |
| Build boundary | build/preflight exit 0; five clean source statuses; GMP/GMPXX link command, GMP ON, PRE_TEST, runtimeExecution=false; test_benchmark skipped |
| Cache | durable fixed key; 143/145 hits, 2 misses |

All three archived binaries mode 0755; SHA-256:

| Binary | Digest |
|---|---|
| directional_compiled_api_tests | `a26fd5a6378c5936f6fb2651946ad8395eaacfe0c2633b5a81286276fd85cca2` |
| directional_surface_cell_completion_tests | `d9518f7366217f244c5109a27c5cc6e05fb7a4fa50a19ae28981ad98f844f077` |
| directional_surface_cell_producer_tests | `72861ea269737e5d7b561c4e1b56c7b051eff1d60c3c017df4c7fb933466fc9f` |

Static ELF DT_NEEDED confirms GMP in all three, GMPXX in API/producer (completion has GMP only; authoritative generated link command includes both). No local compile, generated discovery, Directional executable, benchmark or CLI executed.

## TB251 immutable execution authority

[Harness](tools/a5_chart_component_artifact_harness.sh), mode 100755; executor commit `ead357cc135bd4a024e818a3154ba4b3edb06cc1`; blob `c8136a6e18a4432db9a20718e6b5a53808492894`; SHA-256 `fa4fff5ee7fc08f5dae852fbb57c088e627bc213b50cc2795bcdc51b66f9813c`. Mechanical TB250 adaptation only, preserving runner, normalizer, resource parser, exact test identity checks, immutable inventories and failure classification. Shell and embedded Python syntax pass; offline static preflight used actual ZIP bytes instead of authenticated CI download and static readelf instead of host ldd; 117/117 namespace-aware static test bodies found. This is not CI runtime preflight.

117-case TSV 25,827 bytes SHA-256 `3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c`; first 25,003 bytes identical to all 113 TB250 rows, SHA-256 `f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f`; 66 API / 10 completion / 41 producer. Actual TB250 result `16320565125` (run 48370421588), 811,901 bytes SHA-256 `48a0ff6ddb6e5c296841ca58767de22fd6563786a90f5e8279dac6b7fc94b7ba`; manifest `4e8120490b2f9ef7db706bf33fd6bb5464e07b58a72df15fd72787b4350ed76d`; 339/339 exact non-self coverage, equal pre/post inventories. All 113 exact prior PASS raw logs, exit and normalized identities rederived: 105 prior predicted, eight previously unpredicted. Row82 raw `68c982d7b6e31380d965ede389daf6f8310dee2aef728618fb73f3160ecdfecf`, normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`; exact early-refusal receipt. Rows114–117 have no prior prediction.

## Disposition

Next solely M6-CP3-TB-EXEC-251 via the durable dispatcher and payload writer with the pinned executor/source/package/harness above. All 117 exact selections in fresh processes, all 113 actual inherited normalized logs must match. Preserve every RED and immutable inventories; no rebuild, repair, relink, registration, activation or promotion. TB-REV-251 adjudicates BE-2b on its stated scope only. BF-1/BF-2, BE-3/4/5, HF-2/ISO-2, M7, full gate and production remain separate. BE-1/BE-2a/BD-1 scoped acceptance and ISO-1 early refusal retained; membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50, debt1/deferred81; TB213 RED; route B open; production accepted=false.

## Closeout checks

No temporary repository state or workflow mutation; dispatcher slot retained and mailbox isolated. Static archive/tree, exact source delta, checksum and harness verification complete; no runtime evidence or acceptance claimed. Handoff and TODO advance together. Candidate-tree document drift audit: 0 errors, 2 existing heuristic navigation-budget warnings (handoff and ROADMAP). Exact candidate navigation/history document bytes matched Git blobs; protected policies and durable sections preserved. No automatic trimming.
