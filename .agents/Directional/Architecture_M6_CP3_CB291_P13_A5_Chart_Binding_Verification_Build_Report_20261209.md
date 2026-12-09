# M6-CP3-CB-291 — A5 chart-binding verification: build report

2026-12-09 UTC. Code + Build only; [completed definition](Architecture_M6_CP3_DEFN_P13_A5_Chart_Owner_Verification_20261209.md), [exact manifest](gates/Architecture_M6_CP3_CB291_TB250_A5_Chart_Binding_Verification_Exact_Manifest.md). **Compile/package verified. BE-2a runtime and independent acceptance remain prospective.**

## Exact implementation and scope

- Entry `ef88c463e9da11aa16d58c799c73c738a4e99075`; semantic source `7b444d8b3283d7fd9bcd78432930584012ffc295`; exact 18,873-byte patch SHA-256 `e2a241d6f4355e030584536fb496e72be1bda333f2ee5394e495285a340a959a`. Two exact content commits; compare +18/-5 product and +281/-3 test. Archived postimages `aa674874a98ab92a6a6e872510b51037c640eb21` and `3aaf4a6eed269acd372e1012db324aa306200ee8`; reverse application independently reproduced preimages `fea148efe09777edc070e3fb8742b4b5449b43f7` and `ca2da5a71ba1cd4eb9d2050db2f246b72bdeb000`. The old test helper's feature argument intentionally changes +2/-3; all other old test bytes and all fixtures remain unchanged, with five appended tests (279 lines).
- One bound graph per verifier call, full typed chart comparison for each wedge binding reaching chart checks, earlier per-occurrence refusal priority and actual PhaseFront feature forwarding as frozen. No component, actual A4 cell, fan, lineage, identity or eligibility repair.
- Recomputed actual TB249 immutable source inventory: 1,701 prior files, 1,709 CB291 archived files; 530 non-agent/non-lifecycle files in both archives have exactly the two prescribed content deltas. Live Git trees agree on 533 semantic entries including the three unchanged gitlinks; no unrelated product, fixture, build or workflow changes. Executor harness commit `b339e209ddfdba9ac50a722feca6a5bec13e29d0` preserves that semantic tree.

## Compile/package receipt

| Field | Verified value |
|---|---|
| Dispatcher event | `b4290cbace2f526ad0b939d7f322982ce933dab3` |
| Run/job | [48356611338](https://github.com/akashskypatel/Directional/actions/runs/48356611338) / 148492078846, attempt 1 SUCCESS |
| Mailbox | workflow-mailbox, m6-cp3-cb-291-compile; exact event/source/run and success matched |
| Package | [16309123562](https://github.com/akashskypatel/Directional/actions/runs/48356611338/artifacts/16309123562), 42,226,538 bytes |
| Package ZIP SHA-256 | `fdf097a808eef8ee2665c5814dc74bb5dffbb442bcac7888ad3455fc3f853a89` |
| Package SHA256SUMS | `adeed7508847c00c3c195ee924fe5d3e87d9382cd8a2fb8a9faeb5bae6fd233d`, 25/25 independently verified, exact coverage |
| Source tar.gz SHA-256 | `1be1bdf28f041fc8afc76d44f8108b0c939ea2a874f1c7fde5c8f04a6370b90f`; PAX commit equals semantic source |
| Compile log artifact | 16309208448, metadata SHA-256 `4134afd06a6c0e1c13151d9f53a05a61e4e440dbbf5f46e7f83aa3d04e0fecfd` |
| Compile boundary | build/preflight exit 0; five clean source statuses; GMP/GMPXX generated link evidence; GMP ON and PRE_TEST; `runtimeExecution=false` |
| Cache | durable fixed key, 142/145 hits, 3 misses |

All three archived binaries have mode 0755. Exact SHA-256:

| Binary | SHA-256 |
|---|---|
| directional_compiled_api_tests | `f17dffcba053a81475def73ac7c1e69ea68731e038faf47939cf494dbdc57cc8` |
| directional_surface_cell_completion_tests | `f0a8942d8bb96f434df3c30a202e053bcd060ae318c29bdf7e46a166c7374460` |
| directional_surface_cell_producer_tests | `280d74e92b72d7293e30e4d0970c90ca66bfdb68a9a460b48af637247f4dbf70` |

Static ELF inspection confirms GMP in all targets, GMPXX DT_NEEDED in API and producer; inherited completion target has GMP only in DT_NEEDED. The authoritative generated link command includes both libgmpxx and libgmp. No local compile, Directional executable, generated discovery, benchmark or CLI ran in CB.

## TB250 immutable execution authority

[Harness](tools/a5_chart_binding_artifact_harness.sh) mode 100755, Git blob `ff589689a42528d0eed28a097fb9c9ee84f16bae`, SHA-256 `d06c7bb5dcba5d8f8e9ce6bc911d48bbae12c322010212cd9ba75d4903030894`. Mechanical adaptation of verified TB249 harness; exact artifact/source, selector, prior and receipt bindings; prior/executor source comparison checks complete semantic inventory, including workflow inputs and root build files. Existing normalization, single-process runner, resource handling and classification unchanged (only prediction label changes in execute_case). Shell and embedded Python syntax checked; offline static preflight using the actual downloaded artifacts, static ELF readelf in place of host ldd and local bytes in place of authenticated CI artifact fetching, passed. It does not claim CI runtime preflight has executed. Namespace-aware nm check passed 113/113 selected test bodies.

113-case TSV 25,003 bytes SHA-256 `f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f`; 105-row TB249 prefix 23,465 bytes SHA-256 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6`; 66 API / 10 completion / 37 producer. Actual TB249 result 16241733867 (run 48213697563), 779,600 bytes SHA-256 `2a7feff1a6b23fede7b752d041ca6ef73dfa816d5623fc2e2107aea7f4287b8d`, manifest `fb976b2b47ed4f1957220f0b47801d4e1a7c7c03d9d71f57a9b093ebcd8ab47c`; 304/304 internal hashes and exact coverage, equal pre/post inventories. Recomputed all 105 actual raw/normalized log identities, exact PASS and exits; 86 match prior prediction bytes, 19 had no prior prediction. Row82 raw `7ec769b5fa95f4189d3dc50615da746938b1ce7a6867b30d787af9d55191ffde`, normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`; receipt exact. No prediction for rows106–113.

## Disposition

Next solely `M6-CP3-TB-EXEC-250`, artifact-only via durable dispatcher and payload writer, pinned executor commit containing exact harness, semantic source and package above. Execute all 113 exact selections in fresh processes, require all 105 actual inherited logs, preserve every RED and immutable inventories; no compile, relink, repair, activation, registration or promotion. Missing premises or semantic RED return to Review per frozen manifest; no semantic rerun or weakened assertion. TB-REV-250 adjudicates BE-2a only. BE-2b, BF-1/BF-2, BE-3/4/5 and all carried owners remain open. Membership 1215, CP2 491/491, TB220 strict 1127/1127, TB221 prospective, stable 67/17/50, debt1/deferred81, TB213 RED, route B open, production accepted=false unchanged.

## Closeout checks

No temporary repository state: dispatcher request is durable, mailbox records isolated on workflow-mailbox, source tree free of legacy triggers/observations/payloads. Source retrieval for implementation used direct connector reads; package archive supplied complete frozen source for final byte/inventory verification. No policy or workflow mutation, no runtime acceptance. Handoff and TODO name one successor; final beacon follows durable documentation. Candidate-tree document drift audit: 0 errors, 2 pre-existing heuristic navigation-budget warnings (handoff and ROADMAP); no automatic trimming or weakening. Durable headings and current links preserved. Static checks used archive plus exact candidate document bytes, not a local repository clone.
