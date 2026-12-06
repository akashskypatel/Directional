# CB-272 — Authority set preparation (Code + Build)

## Situation

The frozen three-file CA-6 patch is committed on the working branch. The compile-only package is verified. No runtime or successor work was performed. First recorded entry: 2026-12-06T05:49:31Z.

## Background

Authority: `.agents/Directional/Architecture_M6_CP3_DEFN_P13_Authority_Set_Preparation_20261206.md`; exact manifest `gates/Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Exact_Manifest.md`, SHA-256 `30b29f386c7c8f9e7670111417613d1a2775a7804042bb235ccabe81925aa9c0`; slice TSV SHA-256 `11cc26821fb76b6d78aac3efcf470312c72d76a6607a754d1a2590ba61a60cb1`.

## Assessment

- Repository `akashskypatel/Directional`, branch `agent/surface_cell_quad/p5-recover-bridge-healing`; PR #8 open, draft, unmerged. Snapshot `b321310bee9d007b6cf0b8ce0e63fc04b189eefe`, run `47614961453`, job `145972984896`, artifact `15973086576`; ZIP SHA-256 `a0ccdf4be5b39efb68e055348140cf341c6c9467ce60d2f9f844c8aa959b02cc`, archive SHA-256 `78f81a434cc0b703e1af391a327feeb9469b2fa0dd25de01f9dae55259c459e0`; 6250/6250 file checks pass.
- Frozen diff SHA-256 `4f7afb37f8c9e582697385120dce7c3b9b76d2261cf8c85b8c8477041fb3554b`, 34548 B; local pre/post Git blobs and SHA-256, apply/reverse checks and whitespace verified. Remote comparison shows exactly 3 paths (+445/-194). Header `a4bd83c8caeeddade648c4a00d90e5208557dac0` → `aaea7724702381f75e39ab7345c0cfcc9d1f7868`; validator implementation `80aa874129dd94845517322db182e2a91ca67262` → `f36e91697e8a6911213640fa947ef46bb27b3ca5`; test source `a547dcab1fa896435512ea94cdbc513279e66206` → `d81e4632893dce27f974f60334462645f3bd873e`. All three remote post blobs match. No edits beyond the frozen diff.
- Work-preservation patch SHA-256 `5c62817395d8f146e8259519e63c3ae37f253a971ed80fc02c005041254c2872`, 35210 B, library `libfile_9533ae03007481918b4af0ea4addbff1`; frozen diff body retained exactly. Drive `1yZw7anUsex39Npqhoc77AuMevvBLNFil`, owner deletion succeeded. Apply event `a401ec95d33789dd2991fc99dbb3cf669a5383db`, run `47615235090`, job `145973860305`; result `15973196009` ZIP SHA-256 `f2a88770b1c90b11f8a89a832f4cc2c438ea557bca24e5a463cc81fef96718d4`; log `15973350525` ZIP SHA-256 `03a0323395a17044498b94b8e76f284d65638b68342fc3b156a2d3d866458a91`; both verified. Semantic source `148004c31decaf75c2487af7b5be856e894e5805`.
- Compile event `74edfb050a170cbccac11ee56fee922ced8f7f5e`, run `47615530616`, job `145974800843`, mailbox `m6-cp3-cb272-compile` on `workflow-mailbox`. Only `directional_compiled_api_tests` requested. Compile-only result verified; details below. No local build or runtime executed.
- TB220 strict 1127/1127; TB221 prospective only; TB230 4/4 accepted narrow slice. Membership 1215; projected 1245 (not registered); CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained, production `accepted=false`; route B and CA-4/CA-5/CA-6 open. No promotion.

### Compile verification

candidate=15973790617

Compile run [47615530616](https://github.com/akashskypatel/Directional/actions/runs/47615530616), job 145974800843, mailbox success at 2026-12-06T06:02:18Z. Candidate ZIP SHA-256 `d628c21ee3fca229d1f512f142d82a74704747788e1a83fd6de849c433e47ba3`; log 15972959418 ZIP SHA-256 `593da1c77c354190ad771960a93c4fd274651e2aa2198913feb4170d88cf9061`; both verified. Manifest SHA-256 `ee3fb15c20d507e078ac1c8276fa30c02f3ff0067e76e4fe0317d9942e11b5e7`; source archive SHA-256 `df84bae3971a8543212c21d6919b829f33da70a115089f541a20520d9a5d6455`. 23/23 package hashes match; 1568/1568 archived regular files match the snapshot, frozen diff and apply request. Five source-status files are empty. One executable with archived executable mode, two static libraries. Release/static/PRE_TEST, GMP ON; both GMP/GMPXX shared-library dependencies verified by static ELF inspection. Preflight and build exits 0. Fixed compiler cache hit (108/122, 88.52%); refresh ready. `runtimeExecution=false`. The two witness tests compiled, not run. No local build, runtime or re-pins.

### Cleanup verification

Cleanup event `52db3aadcc8dc94265af82b4345db4d6e19219a4`, run `47615805919`, job `145975641223`, commit `0ac93dfc1c0a122c4e4aa5e0c240de6c1e81f6f5`; result `15973706058`, ZIP SHA-256 `58aa19a20e18223cc0c95ccf9059f08f2da29472eec7a2cc08075219c8dfc64a`; log `15972999528`, ZIP SHA-256 `4afab0ed476ac3ae6f3ae2e37d3f1bdf3fbf4f1961465e0eee7df7abd67ff339`; both verified. Removed temporary snapshot trigger and cleanup manifest; no PR comments deleted. Comparison from semantic source to cleanup commit contains only the dispatcher slot and removed snapshot trigger. Cleanup started while immutable compile was active, after successful semantic apply and Drive retirement. The compile uses the earlier pinned source SHA, which is unchanged.

Procedural gaps: first handoff/policy inspection preceded the entry beacon and snapshot. Full start-checklist and separate turn-based-coding-agent skill review cannot be attested (skill lookup returned 404). Timer started after library reads; the hard deadline is measured from the request, not timer creation. The cleanup inventory was committed at cleanup initiation, not at snapshot trigger creation. Cumulative tool-call ledger unavailable. Document drift audit: 0 errors, 1 pre-existing warning (ORIENTATION.md 24886 bytes exceeds 24000-byte navigation budget); leave unchanged because the current turn does not authorize orientation restructuring.

## Recommendation

After formal CB-272 closeout only: `M6-CP3-TB-EXEC-231` on candidate `15973790617`. Verify immutable package and preserve executable modes. Run only the six frozen TSV rows, one fresh process per identity, with exact normalized hashes and the manifest STOP conditions (including >600 s per row, no rerun). No rebuild, repair, full gate, source/test/fixture/selector changes or promotion. TB-REV-231 carries the unobserved relationOwners refusal, production AABB hit count H, production V witness and prepared-set lifetime contract. No runtime in CB-272.
