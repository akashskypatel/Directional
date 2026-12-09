# M6-CP3-CB-290 — A5 wedge-region owner verification: build report

2026-12-09 UTC. Code + Build only. Frozen by [definition](Architecture_M6_CP3_DEFN_P13_A5_Wedge_Region_Owner_Verification_20261209.md) and [exact manifest](gates/Architecture_M6_CP3_CB290_TB249_A5_Wedge_Region_Owner_Verification_Exact_Manifest.md). **Compile/package verified; BE-1 semantic acceptance remains prospective.**

## Exact source and scope

- Entry head `f2658bf7f7c0cd7c2142c4c68371f2c2487f5572`; semantic implementation commit `c60253ba3ead46c09b92105c20246639de80c39e`.
- Applied exact 16,984-byte diff SHA-256 `b80eef21f0b4b78b611f13a8d6a1b3331f861ed2f33941165c52355ba6f4b700`. Both pre/post blobs matched; GitHub compare +19/-0 RemeshPipeline.cpp, +301/-0 SurfaceCellTransitionQuotientTests.cpp. Source archive postimages independently rehashed: `fea148efe09777edc070e3fb8742b4b5449b43f7`, `ca2da5a71ba1cd4eb9d2050db2f246b72bdeb000`. Old test prefix 597,343 bytes SHA-256 `57ed1fd4bd7e06e28299f79d208d522296b72f01ce9c7c00667bf42ba5039565` matches TB248 inventory. Compared 443 product/build/test/fixture paths to actual TB248 immutable inventory: identical path set, exactly the two prescribed byte changes.
- Existing support/sheet precedence preserved; require region existence, nonempty wedge and every binding's actual A0 region before region dereference. Five frozen tests appended; no other semantic/fixture changes.

## Compile and package receipt

| Field | Verified value |
|---|---|
| Dispatcher event | `d13ed251ae7f823ea7b419f9a082e2e73c826c38` |
| Run / job | [48210918663](https://github.com/akashskypatel/Directional/actions/runs/48210918663) / 147986838012, attempt 1 SUCCESS |
| Mailbox | workflow-mailbox, m6-cp3-cb-290-compile; event/source/run match; success |
| Package artifact | [16240304248](https://github.com/akashskypatel/Directional/actions/runs/48210918663/artifacts/16240304248), 42,132,347 bytes |
| Package ZIP SHA-256 | `b0af5ec7fb23a3c5bd4133347cab5a0451b9f16f547196e20fab8f9aec709793` |
| Package SHA256SUMS | `fcf310b3c044060dfd7d8a16a1b0ee3140694d2588672aff0d7fa1bf3975cb7f`, 25/25 verified; exact coverage |
| Source tar.gz SHA-256 | `d2c11cd982642750518f632d91399f8c5cba3b5d9cc8df5ba592bf860e3152b6`, archive PAX commit matches semantic source |
| Compile log | 16239949952, ZIP SHA-256 `98541d384838fcf3479de1e60fd5112c07aaf0ddbce4991e4502ec893c682618` (metadata; compile job log inspected) |
| Backend / boundary | GMP/GMPXX configure and generated link evidence; build and preflight exit 0, five empty source-status snapshots, `runtimeExecution=false`, PRE_TEST |
| Cache | Durable fixed key restored, 143/145 cacheable hits, two misses |

Binary mode 0755 in package; SHA-256:

| Exact target | SHA-256 |
|---|---|
| directional_compiled_api_tests | `3b98a9a5c97039a5cac1a476bdabeae23d016ee671650d4291d98c2f54952a0c` |
| directional_surface_cell_completion_tests | `332d0dd1528f4a39f5fe1b8d3371780405728dbf832d0bf205c9f7175be27cae` |
| directional_surface_cell_producer_tests | `62c950574c876d69858d10a7a7737dcb2892aff7867cde5be39df0783c46e3d5` |

Static ELF inspection: API and producer binaries require libgmpxx.so.4 and libgmp.so.10; completion requires libgmp.so.10 (inherited harness permits lack of separate libgmpxx DT_NEEDED for that target). Packaged authoritative generated link command explicitly links both libraries. No separate per-target link-command capture claimed. No Directional executable, generated test discovery, benchmark or CLI ran during CB.

## TB249 frozen control

[Harness](tools/a5_wedge_region_owner_artifact_harness.sh) Git blob `fab304d1ba788162b9c47efab8df77cf933c4c36`; SHA-256 `ad952d1c28d13df09697f405ba391ab6268b3a797c7a5fdc4d773a3857ba2f4c`. Mechanically adapted TB248 harness: exact package/source/archive identities, 105 cases (66 API / 10 completion / 29 producer), exact appended 19 filters, 86 inherited normalized predictions from actual TB248 artifact, no prediction for rows 87–105. Added static namespace-aware nm test-body check for frozen absent-test preflight requirement; verified actual predicate against 105/105 selected bodies. Shell and embedded Python syntax validated on bytes matching blob. Rejected test-list execution because CB is runtime-free. No change to normalization, execution loop, resource-exit rules, mutation flags, receipt, stop policy or cutoff.

23,465-byte selector SHA-256 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6`; full 19,672-byte TB248 prefix SHA-256 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521` verified. Actual TB248 result `16232438478`, 751,881 bytes, ZIP SHA-256 `53c08e34adcfb753e96ace72c7d5bc4c43897142ccccbe8befa4bcb818d6aa2d`; manifest `2b2c7f76b6532914c44bdb948f6bd3d23ea60e49d3917be87b164d85ba2dbef3`, 262/262 internal checksums. All 86 raw/normalized hashes and exact PASS identities independently checked against selector; first 82 prediction bytes match predecessor result. Row 82 raw `eeb3f382fd285ab4f8c938b63b31fdecfefe2e01b6b6cfde3503fccdac40643b`, normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`; frozen receipt retained. No fabricated predictions for appended cases.

## Disposition

Next solely `M6-CP3-TB-EXEC-249` artifact-only via durable dispatcher, then `M6-CP3-TB-REV-249`. Pin exact executor commit containing harness and unchanged product tree, package semantic SHA above, and exact harness digest via orchestration payload writer. Every exact filter in fresh process; report all results/REDs, require all 86 actual inherited normalized matches, preserve pre/post immutable inventories. No build/relink/repair/registration/activation/production promotion. Full harness execution and runtime assertions unverified until TB. Stable 67/17/50, debt1/deferred81, membership1215, CP2 491/491, TB220 strict1127/1127, TB221 prospective, TB213 RED, route B open, production accepted=false unchanged. BE-1 not discharged by compile; BE-2–BE-5 and all other obligations carried.

## Closeout checks

The exact candidate landing-page handoff blob was independently reproduced on the packaged source tree; local document drift audit against the completed-successor beacon returned 0 errors and two pre-existing heuristic navigation-budget warnings (handoff and ROADMAP). Durable headings retained; all link targets present in the candidate tree. TODO/handoff share the same single next-turn block. No policy, workflow, selector, build-source or fixture mutation in the closeout. No temporary repository state was created. The initial static symbol predicate needed namespace qualification for anonymous-namespace tests; corrected before publication and rechecked on all 105 actual symbols. No Directional runtime performed; actual immutable execution and host preflight remain TB249 work.
