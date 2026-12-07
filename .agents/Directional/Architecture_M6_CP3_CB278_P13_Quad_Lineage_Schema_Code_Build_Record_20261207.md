# CB-278 — Quad lineage schema (Code + Build)

## Situation

The exact frozen six-file schema patch is committed. Both required targets compiled and linked successfully. No test, benchmark or product execution occurred. Original entry 2026-12-07T16:57:40Z; resumed 2026-12-07T17:23:40Z. No successor work started.

## Background

Repository `akashskypatel/Directional`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`, PR #8 open/draft. Definition `Architecture_M6_CP3_DEFN_P13_Quad_Lineage_Schema_20261207.md`; exact manifest `gates/Architecture_M6_CP3_CB278_TB237_Quad_Lineage_Schema_Exact_Manifest.md` SHA-256 `3280eb381e162443b2e5f6a93dbe367c4415298ba3ca3eb733876863f4cbb075`; slice TSV `ecab2f826be131687c969d680c8092f9efc84a9656cc33ea8f3d9760aec339ef`.

- Snapshot `1e2879450f25748111a45d188d30f7ea7fc77994`, run `47872959595`, job `146817204367`, result `16084521289`, ZIP SHA-256 `3324bd1f79809ab31b270f38c715cd1837b2b1da6d6aa2997aa52cbeb235bdc2`; source archive `4ad295d9977b9afce9905a02d67fb5cf03fe268129528d316f9c002d7511c57b`, 6294/6294 file checks; log `16083373351`, ZIP SHA-256 `aa1aed7ea47804572ed5c5d247875222955d32df52d559aa2ebf4f200169f91e`. Both verified.
- Frozen diff `2e2a465a63e0941e695d547abe42a2cce76c91233058b787419cadcf43af546f` (10330 B). All six pre/post Git blobs and SHA-256 identities match the manifest; local apply and whitespace checks passed. Remote source `20987919f41efe0ad2ce9ad28b3ee4a140141dfb`, exactly six paths, +128/-0; all six post Git blobs independently verified through GitHub.
- Corrected preservation patch `Directional__M6-CP3-CB-278-P13-QUAD-LINEAGE-SCHEMA__base-1e2879450f25__corrected-work-preservation.patch`, 11642 B, SHA-256 `0b083c9ab0d15e49756f6be97027f7a863e183d9d0fb9a78623f812a8fec14f6`, body `3fa78b0597e1be67926975a2b332087792a771477e377151a3f7f261f0b1ff11`; Library `libfile_30a449b40ac4819182703b97b7414a2b`. Apply request `b0b2f90c20a3e86a9d3247faf81ffb9c2288f44e`, run `47873971463`, job `146820918558`, result `16084612632` SHA-256 `b8f502f4745bbfdc08be57b50d026a1b5524f1b8dcf880601690066e17a1b343`, log `16084368098` SHA-256 `ffbb8a56642dc7b046c7d16fb47ee022b4563defe84a26171b4b4c8dfa73d9e8`. Both verified. Push exit 0; Drive transport retired by owner connector; runtimeExecution=false.
- Initial application failed on missing intended_paths in preservation header (run `47873671984`, result `16084645769`, log `16083247682`); no source commit. Corrected header only; same diff body. Both Drive transport files moved to trash after success.
- Compile event `6aed713c88bad6a43739a60e15b57cc679d44a71`, run `47874703167`, job `146823653051`, mailbox `m6-cp3-cb278-compile` on `workflow-mailbox`, exact semantic source `20987919f41efe0ad2ce9ad28b3ee4a140141dfb`, targets `directional_compiled_api_tests` and `directional_surface_cell_producer_tests`. No local compile, no test or benchmark execution. Compile result verified on continuation.

## Assessment

Schema appends `CertifiedRegionAssembly = 6` with name and `region = -1` as the final member. Region enters the completion digest and benchmark face record only when nonnegative. Four frozen witnesses compiled, not executed. No chain writer, sourcePatch, merge, selector, or existing test assertion change. Membership 1215; projected compiled API 1256 and one added producer test (not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production accepted=false; route B open. No promotion.

Procedural limitations: initial document reads preceded the snapshot gate; full start-checklist and cumulative tool-call ledger cannot be attested. Timer initiated after entry on the first attempt. On continuation, timer started at entry and STATUS was updated before repository mutations. The compile mailbox was read before the required full policy reread; the policy was then reread and the verified snapshot and compile archive were reused. The cumulative tool-call ledger remains partial; full initial checklist compliance cannot be attested. Baseline, prepared continuation-document and final closeout drift audits: zero errors, one pre-existing ORIENTATION size warning (26066 B vs 24000 B). The closeout audit uses the final planned successor beacon locally; the real beacon remains in progress until the documentation push is verified. No unrelated correction. Initial patch header omission corrected and independently verified.

### Compile verification

candidate=16085846467

[Compile run 47874703167](https://github.com/akashskypatel/Directional/actions/runs/47874703167), job `146823653051`; mailbox success at `2026-12-07T17:16:04Z`, exact source `20987919f41efe0ad2ce9ad28b3ee4a140141dfb`, event `6aed713c88bad6a43739a60e15b57cc679d44a71`. Result artifact `16085846467` (`cb278-quad-lineage-schema-result-47874703167`, 35451124 B), ZIP SHA-256 `6ece66397562277ddd753da2e35f21ce74047d5026771be3c00c74fe1c4823c4`; log `16084857760` (4131 B), ZIP SHA-256 `931c835239e3bdb772027ed47dcd34b2695277a107c0a1e0ee76890048e74805`. Both verified. Expiry 2026-12-14. Internal manifest SHA-256 `6cc7388ede00683ed6d8a4d8a74e988d704c03ecea0b8e97687859019feb5688`; 24/24 checks pass, exact membership plus SHA256SUMS. Source archive SHA-256 `ecb7c09d99312a73bd3c561cfc38a695dc8afac71a3ec3fb01f619fa1db16aad`; Git archive comment matches the exact semantic source. Of 1612 regular files, 1605 match the inspection snapshot; the six changed source files match the frozen post blobs and SHA-256 values; the remaining changed file is the verified apply dispatcher request. Five source-status files are empty. No extra executables.

| Target | Bytes | SHA-256 |
|---|---:|---|
| `directional_compiled_api_tests` | 14905200 | `6c0fef3aed208ec743029cc6849a19263eb285f764cedd8e16f658c98a867b48` |
| `directional_surface_cell_producer_tests` | 24297808 | `25a21d8b97b6d974f32facacc391e57cc496563d6af8d925518e7eaab97b73ea` |

Both archived executable modes are 100755. Preflight and build exit 0. Release static, `DIRECTIONAL_ENABLE_GMP=ON`, `exactArithmeticBackend=GMP`; packaged generated link command lists GMPXX and GMP. Static ELF inspection confirms both executable dependencies `libgmpxx.so.4` and `libgmp.so.10`. Compiler cache 108/139 hits (77.70%), fixed-key refresh ready. `runtimeExecution=false`; no binary, discovery, benchmark, or local compile executed.

### Cleanup

Snapshot trigger cleanup event `4dbf9f26677e22d831ef68d1d237833a160db26a`, run `47875256456`, commit `8759aee00ebc4be5cc5b94d3554561c15606bc7c`; result `16084793058` SHA-256 `e6987f7ae752d72489cc8dba7a751afaeeaa8ef3d5846df019b7049a08267f5f`, log `16084962705` SHA-256 `42ee6f6fcd1db4b1fb1f9b32d789f77c2d50bd1da1b7a36b38b66bed2fe68664`. Both verified. Trigger and cleanup manifest removed; durable dispatcher preserved. Compile source to resumed branch `2395b76bb92e04e922246dc44a17eab5d69dc587` comparison shows only dispatcher request, removed snapshot trigger and STATUS changes. The prior pending documentation patch (Drive `13rm-Y-kgi3yXCbnF-D9FQFM0jYU4WqCc`, SHA-256 `bc2b663451ab56e6f6944ba57d1c22cecbf29e847fafda621cf0e04f5f9322c9`) is superseded, not applied. The final documentation batch uses the same unchanged owning paths plus CHANGELOG. No policy, workflow, selector, source or test changes in closeout.

## Recommendation

Only after formal closeout: `M6-CP3-TB-EXEC-237` on candidate `16085846467` at source `20987919f41efe0ad2ce9ad28b3ee4a140141dfb`. Verify immutable package, preserve executable modes, provide GMP runtime libraries without repair or relink. Execute exactly 18 frozen TSV rows, one fresh process per identity: rows 1–17 on compiled API; row 18 on producer. Compare rows 1–14 inherited normalized log hashes and rows 15–18 predicted hashes. STOP for a nonzero exit, row cost >600 s, or mismatch; row 18 PASS with a different hash alone is a framing-premise miss, not product evidence. No rerun, rebuild, repair, full gate, source/test/fixture/selector mutation or promotion. Independent TB-REV-237 follows. S2 and S3 remain deferred; no runtime acceptance from CB-278.
