# CB-277 — Chain vertex lineage producer (Code + Build)

## Situation

The exact frozen three-file patch is committed, and compile-only verification passed. No runtime or production acceptance is claimed. Entry: 2026-12-06T23:34:29Z. Initial STATUS identified the completed DEFN predecessor; this is the first CB-277 entry.

## Background

Authority: [definition](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Lineage_Producer_20261206.md), [exact manifest](gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Exact_Manifest.md), manifest SHA-256 `89d68ed49c4b94c9d2ec6db94eaa5dfc9ade31701994c49ee1fc0e251ea3e949`; [frozen TSV](gates/Architecture_M6_CP3_CB277_TB236_Chain_Vertex_Lineage_Producer_Slice_Case_Manifest.tsv), SHA-256 `9ddbf81fcd156d855ce45910a15db7282ad151b205c187480385443e1f46182a`.

## Assessment

- Snapshot `29435d2b49617fb762dd04b9d60bec7acdefb5f5`, run `47717134687`, job `146296013972`, result `16016007440`, ZIP SHA-256 `7baf9ea7931975a7c333d979050dadcd2b392a063734034583f52d150e87a302`, source archive SHA-256 `c090f70006c5878a6b4f3026a0be3b7b3ce0d5cd7c6a64f0b4b82a2cdc8ba5a2`, 6286 file checks passed. Log `16016331443`, ZIP SHA-256 `6286bb3e00a2b8586ba8865981a5d9731b1046d0f1374d7b6cacddd3f7653fda`. Result/log verified; mailbox success.
- Frozen diff SHA-256 `bc9e87887ceb0619615b68c516a0d5d3db441c56a0ec196e3190173278302b85`, 9053 B. All three pre/post Git blob and SHA-256 identities match the manifest. Local apply and whitespace checks passed. Remote commit `235a494582e4a41b65f69acdd9b7f68a41a3f0e1` changes exactly three files (+105/-10). Remote post blobs verified: `RegionQuadMeshChain.h` `f67684898740baa9383b61f25abd69d14facffac` -> `7d73a98ba2c427f1253776b1cc56b461e2997395`; `RegionQuadMeshChain.cpp` `3afc6b30133d6ad660174af6240e5e2e3d44cc66` -> `5ad8edfeb69fa681d7d989b603698ee9590e760b`; `SurfaceCellTracingDisplayTests.cpp` `3c367a63da49c375cef61dbe2a53cbbe067f254c` -> `041d18e689f314ddf8821b1e8fb453d882b6e952`.
- The chain Mesh stage uses the existing source-provenance writer after separation certification and returns a typed Mesh failure on refusal. Row 12's subject is the pre-writer mesh per owner ruling; row 14 is a new product-path witness. No quad lineage, new writer, or RemeshPipeline wiring. Predicted 5976 vertex records, 5974 quads and `MissingOutputQuadLineage` remain unmeasured.
- Work-preservation patch: 9880 B, SHA-256 `61d6a92bd7aced8ced63c0847faaf49d0ecee6787082495b8e8eaa1688add943`, diff-body SHA-256 `c048599c5ca711134cb0bd510126114eb0fb4cb246640b51eb5a6e8e86f4e772`; library `libfile_a61cf02ab3288191b208e4b5f3fed477`; Drive `17BOCQwDhju4gYEuOF-fxpo6p2UeANDDY` verified and deleted after push. Apply event `3e648f7704ef9a4250ce09e9f6507f5fcbe5e5f9`, run `47717674267`, job `146297848093`, result `16015238526` ZIP SHA-256 `2f783a519dc8a41909d0299fd3d0161367f4b8929397d420b6e0827c911efd0b`, log `16015014349` ZIP SHA-256 `e2e7684dec250f25b311df8c15ec679c6a4bbd8cbd7a80dc112d630c040f13e3`; both verified, mailbox success.
- Membership 1215, projected 1253 (38 prospective filters, not registered); TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. CA-4b deferred, CA-5a/6a/6b, refusal counts, H, production V, owner B8/B9/B10 remain open. Row 14 is a prediction, not execution evidence.

### Compile verification

candidate=16016014126

Compile run [47717819333](https://github.com/akashskypatel/Directional/actions/runs/47717819333), job `146298292360`, mailbox success 2026-12-06T23:45:26Z; event `ce7f3c21e12e3763bd0f3dd96164ec0e606c303c`, key `m6-cp3-cb277-compile` on `workflow-mailbox`. Result `16016014126` (`cb277-chain-vertex-lineage-producer-result-47717819333`, 25742300 B), ZIP SHA-256 `0c453e97f83c837fa99d78cefc25296923e1e966fd69eab63d5139e14a2cba82`; log `16015838744` (3871 B), ZIP SHA-256 `c38d027dc7cf9bc6e1e8c82862cb5e7017fd8fa3fd712e8ef095fe6fd4f3da77`; both verified. Artifacts expire 2026-12-13. Manifest SHA-256 `9ebbbc8d3d7b79c35a81ce29302b8fdd0f0a4adc6604461d15c508b3e0a82735`; 23/23 checks pass and file membership matches the manifest plus SHA256SUMS. Source archive SHA-256 `efd1783ae507e170105454696c8d67d5d26c4b018f3d4a1cf4c381087a6d6580`; Git archive comment matches the source commit; all 1604 regular files match the verified snapshot, frozen diff and apply request. Five source-status files empty. Only executable `directional_compiled_api_tests` (14871184 B, archived mode 100755, SHA-256 `6cc70f9d94659e34cd9b8f4ba9266567e67035030bf2d32e23bb89d7f07624d7`); two static libraries. Preflight and build exit 0; GMP ON, generated link command includes GMPXX and GMP; static ELF inspection of the packaged executable confirms both dynamic dependencies (`libgmpxx.so.4`, `libgmp.so.10`). Fixed compiler cache key, 256 MiB cap; 120/122 hits (98.36%), refresh ready. `runtimeExecution=false`. No local compile or Directional runtime.

### Cleanup

Cleanup event `9fe102bc37c7ff7e2a06da934fbd61a7e6ea4f8f`, run `47718130624`, job `146299207143`, commit `6074938c626616147c05711fa2d486bbb3d182cc`; result `16016362374` ZIP SHA-256 `c273a77156d7612cfbef4130b79375611bbaf9598904b280cd54ac0216f22f73`, log `16016690081` ZIP SHA-256 `676180b1b25bc7c01d5e23aa28eccc8a9ca057559e6f082ff74c51c8cb8a2535`; both verified, mailbox success. Snapshot trigger and cleanup manifest removed. No PR comments removed. Snapshot-to-cleanup comparison: only three frozen source changes, dispatcher request and removed trigger; durable workflows unchanged.

### Procedural limitations

Some documents were inspected before the mandatory snapshot-mode gate. Full start-checklist compliance and the cumulative tool-call ledger cannot be attested. The cleanup manifest was written at cleanup initiation. Two initial connector parameter errors were corrected. Baseline document audit: zero errors, one existing ORIENTATION size warning (25310 B vs 24000 B). No unrelated repair. These limitations do not invalidate the independently verified compile package.

## Recommendation

Only after formal closeout: `M6-CP3-TB-EXEC-236` on candidate `16016014126`, source `235a494582e4a41b65f69acdd9b7f68a41a3f0e1`. Verify immutable package; preserve archived executable mode; provide GMP runtime libraries without repair or relink. Execute only the fourteen frozen TSV rows, one fresh process per identity. Compare thirteen inherited normalized logs and one new same-suite template; STOP at a mismatch, nonzero exit, or >600 s per row. No rerun, rebuild, repair, full gate, source/test/fixture/selector mutation, or promotion. Independent TB-REV-236 is necessary. No successor work started.
