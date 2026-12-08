# CB-284 — Chain face cycle hash (Code + Build)

## Situation

Exact frozen implementation committed and compile verification PASS. Root STATUS governs formal completion. No successor work started. STATUS showed predecessor COMPLETE at entry; Started at 2026-12-08T09:47:08Z. Branch `agent/surface_cell_quad/p5-recover-bridge-healing`; PR #8 open, draft, unmerged.

## Background

- [DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Face_Cycle_Hash_20261208.md), [exact manifest](gates/Architecture_M6_CP3_CB284_TB243_Chain_Face_Cycle_Hash_Exact_Manifest.md) SHA-256 `80cd5e8f779e9a985a92e87377f54b0b516c9176fa84379a3023f281a77c3d01`, [62-row TSV](gates/Architecture_M6_CP3_CB284_TB243_Chain_Face_Cycle_Hash_Slice_Case_Manifest.tsv) SHA-256 `832e0b422a873dee214737c2f8dced1b16101a3d36cba4cfc0e4772f1eb7663b`. Frozen diff SHA-256 `b8c4a377e597d826a448e37dd9bc31e82bcf2d9120c87b1140a57c9cb53c928f`, +417/-19. All five pre and post blobs match the manifest. No other product paths changed.
- Snapshot `7ff9c15fcf97e42a15efb0f771359641ff664b05`, [run 48033142772](https://github.com/akashskypatel/Directional/actions/runs/48033142772), job `147363149826`, artifact `16155077182`, ZIP SHA-256 `339c7c0f3571b791983b91def0c38d50ba4b39b96d5afe6716af05bf952dc6e2`, archive `809ef358608d90438f56f59aac7b3d6e995f414d17b2d24529392b99d7982f02`. All 6337 checksums verified.
- Transport patch full SHA-256 `ca5926ea0a52f77c0be3b31360d88b7aeb7dc9c4c4d96e462e7bb2c7240d5a86`, body `5616b20e7e47bca27f93bbbc034e07bf84f1f9389175cd193e44181e2d853ded`. Full-index expansion only; `git apply --check`, `git diff --check`, reverse/reapply and all pre/post blobs PASS. Drive metadata checksum matched. Apply event `b567373630f6b3762dc29dad33a8256298dcc356`, [run 48033775202](https://github.com/akashskypatel/Directional/actions/runs/48033775202), job `147365510926`, result `16154983366` ZIP SHA-256 `118e8e07f71bcc9a56eba25793f42cb21934c0a1d17013b190efbecfd0aaeb45`, log `16154554237` ZIP SHA-256 `b0aaf51e25ff020f2ff02b05fdcb5d01fe8eecf5a2ecbcec7c475281decc2431`. Both verified. Applied commit `4ce15643286d40c20bad9bbe7a80471ab0032fb4`; all five remote post blobs match. Owner-side Drive deletion succeeded.
- Compile event `5fd5ffed0b2397a8079d6db39fc30a98d39a7161`, [run 48034158599](https://github.com/akashskypatel/Directional/actions/runs/48034158599), job `147366842285`, exact source `4ce15643286d40c20bad9bbe7a80471ab0032fb4`. Candidate `16155931880` (41604953 B), ZIP SHA-256 `58f14425e0d691715fb24ebd05b6d209b2859a78d589c96d72bf952ece5703e6`; log `16155344577` ZIP SHA-256 `d9cf7f050e13b35eab0cad2d5e06a71cd3f8249da0cf8d8ff789817c32b573f9`. Both verified. Manifest SHA-256 `417598bd4c6d28cfae8d7e5ce270cf80a5174abf582bad32beb6c05a565d557b`, exact membership and 25/25 hashes match. Source archive SHA-256 `22e342c7464f36aaecd9d4040506d2d31faa52c743dc281cebe8579f79d7ba6c`; Git commit comment matches, 443 source/build/fixture files compared to snapshot with frozen diff applied. Five clean status files; preflight/build exits 0; GNU multiple precision (GMP) configured with GMPXX link evidence; three targets only, mode 755. Compiler cache 140/145 hits. runtimeExecution=false. Apply and compile mailbox success on orphan ref verified.
- Cleanup event `edc12e21e0034553384282cf7c7146d9a7172489`, run `48034521813`, job `147367945569`, commit `5a1ed95706c1a8e55a7f8c1fb017bfbce4789d29`; result `16154094721` ZIP SHA-256 `cf736b9f965acf9c1fbfdd6db3d079f2ea4b6ffd2ef4c68e3ee0fdcd76e090f3`, log `16154952753` ZIP SHA-256 `c7f38e36e18b0b6f073800eb7423b5708fa458e96c514957b062e687ed5f4fa1`. Both verified. Snapshot trigger and cleanup manifest removed, ten durable workflows retained, zero PR comments deleted.

| Target | Bytes | SHA-256 |
|---|---:|---|
| directional_compiled_api_tests | 15233720 | `ed3d8784f34db6487b967beae466cd63106e9bc70a1b5022795439c8dc463946` |
| directional_surface_cell_completion_tests | 13735112 | `4e5339269b752a5fc53d38ab8e51882dba729a32f21b3c01b3fd1761edcc5e0c` |
| directional_surface_cell_producer_tests | 24309624 | `86fb1e4d1db323b790083829c7dc99e1081e8011214b1e82ab48931b6f4090e3` |

## Assessment

Dedicated post-provenance writer calculates both forward cycle hashes; invalid corner identities or input mismatch cause typed refusal without partial publication. Rows 14 and 42 change exactly as frozen; row 29 remains unchanged. Rows 59–62 compiled, not executed. Runtime correctness remains unproved. AU-3 default-path invalid hashing, AU-4 typed-authority corruption, AU-5 cross-producer orientation, hash collision assumption, sphere-only coverage and cost STOP remain open. Membership 1215; projected compiled API 1287, unregistered; stable 67/17/50, debt1/deferred81; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; TB213 RED; production accepted=false; route B open. No local build, runtime, gate, registration, promotion or successor work. Some document reads preceded snapshot verification; full start-checklist compliance not attested. Library skills checked. Local Git safe.directory corrected; unsupported workflow query replaced by exact commit lookup. Cumulative tool-call count not retained.

## Recommendation

After formal completion, execute only `M6-CP3-TB-EXEC-243` against candidate `16155931880` and the frozen 62-row manifest. Verify immutable package/source/manifest/TSV and executable modes before execution. Run one identity per fresh process in row order; preserve raw logs and compare predicted normalized hashes; verify immutable postflight. Any FAIL, hash mismatch, invalid selection or row over 600 s is a STOP; route by frozen manifest. Do not rebuild, repair, register, expand or promote. No successor work started.

### Closeout scope

DEFN §G prohibits semantic documentation closeout. Mandatory end checklist and durable handoff policy require lifecycle transition. As in CB-283, change only the build record, handoff, task index and changelog. Rejected: advancing without consistent handoff/TODO or closing runtime obligations with compile evidence. Baseline documentation audit 0 errors, 0 warnings. No protected policy change.
