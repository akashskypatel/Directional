# TB210 — Seam and mesh demand admission execution report

## Situation

M6-CP3-TB-EXEC-210 finished its original immutable execution. 1102/1102 PASS and 1102/1102 expected logs equal (645 exact, 457 N1-only, 0 additional N1/N2, 0 unequal). Execution gate PASS; independent review pending. No successor work started. Entry 2026-12-01T20:46:41Z, latest resume 2026-12-01T21:37:20Z.

## Background — frozen authority

- Branch: `agent/surface_cell_quad/p5-recover-bridge-healing`; PR #8 remains open, draft and unmerged.
- Exact candidate source and executor: `2bf74c9139ccca589064e4a23d0cab408d951800`.
- Candidate artifact 15537711600, ZIP SHA-256 `1678d91725263f34499d45fc5765b694df45bfb27c05f512f5fe0297be14f963`; root manifest `2b3bfa74590dc14594f486535d64139fda42a04f2a84cd7c9db6dad7a320aa50`; source archive `8acba897d6abbbcbfcf40d994f4a95fca93660f1a3ce7936f21989480fd4e1e5`.
- Reference TB209R artifact 15512851985, ZIP SHA-256 `90249c87bc127ab1f72533928fedbaa6847aba84e6d7e0a8f83038f347d5dcdb`; root manifest `c540dce9e6e84cb7dc801aded90320765f8155c2278865b1d0c4b64d5de28825`.
- Gate authority: [exact manifest](gates/Architecture_M6_CP3_CB251_TB210_Seam_Mesh_Demand_Admission_Exact_Manifest.md), SHA-256 `534613263cb0d855b3b1951b6850e2114f1321180005480cf5ec5a9bcf7a04e1`.
- Gate TSV SHA-256 `09a116ae7701d84432c7a120380eb50adf8087b01851a841659b47b1d956ff76`. Harness SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Deferred ledger SHA-256 `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`.

## Assessment — verified preflight and execution state

- Candidate: 28/28 checksum entries, exact inventory, source archive commit identity, packaged executable modes, clean source records, compile/preflight exit 0, GMP/GMPXX and runtimeExecution=false verified.
- Reference: 2204/2204 checksum entries, exact inventory, 1098/1098 reference row identity/raw hash/RUN/OK/PASS/exit and resource command/exit records verified; 1179 membership entries.
- Current gate: 1102 unique rows; first 1099 lines (header and 1098 cases) byte-identical to preceding gate; 81 deferred rows disjoint; planned membership 1183. All 1102 expected PASS. Terminal verification is recorded below.
- Entry beacon commit `5ec02d0a089cbaaee1fad8e2f004b7e31abcd34f`.
- Exact request/event commit `7852fc19866ac015e33f927d380466ae7981f5ca`, request SHA-256 `dee4f31f4a01022bc7bb16d3c70d4e27fecf507cabe22064daeb80ee51985544`, request blob `91966f2fcf8efed95b45b5c851646a58ab214caf`. Durable request slot: `.agents/Directional/agent-dispatch-request.json`.
- Original [run 46742003861](https://github.com/akashskypatel/Directional/actions/runs/46742003861), attempt 1, runtime job 142982037762. Both schema validations and request parsing succeeded. Runtime succeeded. Compile, drive_apply and noop skipped.
- Mailbox key `m6-cp3-tb210-seam-mesh-demand-admission`; read `.workflow-mailbox/m6-cp3-tb210-seam-mesh-demand-admission/latest.json` on branch `workflow-mailbox` only, then verify original event and run identity. The terminal mailbox identifies the same run, event and candidate source.
- Source snapshot run 46742265098, job 142982418297, source `d368ffdf3181fe781891f45511d6be97d5a78dbd`, artifact 15538472219; ZIP `9dfca61ee1f804fa3f1f40b63f30e0b0eb0f42641e253cff87bce507615a886d`, archive `dfafd826a0516b78bb4d82d03cfdb6cd2910c82c2f942d1ba6b103c31a3c5cd6`, 6091/6091 checks. Snapshot request matches dispatched bytes.
- Cleanup run 46742597361 succeeded, source `e8acc36bd4f1fc5db4a678ef816a10c7558a6136`, receipt artifact 15539415081. Complete tree census confirmed no temporary trigger files; durable request and ten workflow files remain.
- No implementation, test, gate, harness, fixture, selector or build changes. No rebuild or local runtime execution. Initial direct authority reads preceded exact snapshot acquisition; snapshot later independently verified the request and repository authority. A local request-construction syntax error was corrected before remote dispatch. Only one execution was dispatched.

## Resume attempt — 2026-12-01 UTC

- Resume beacon `a9e33d11f0af95f3cd3a58bce3ee6dc2b992d9d5` at 21:10:43Z; original runtime job `142982037762` was active at the 21:22 UTC observation. No terminal mailbox, result or test verdict was available at that observation. No duplicate execution.
- Exact resume snapshot `d134d817e779cfa73aac957b5455d9b7fa5d172e`, run 46746095478, artifact 15541695129, ZIP `80bd2617c4b35452667d07194d8ed36aacd7e9956eb8bf73c139e181b77e28af`, source archive `3dbd66da9e36564c452f886c2ff472fe49a450f43cddc5db70988151df2f3a3d`, 6092/6092 checks. Request SHA-256 matches original request. Documentation baseline audit: zero errors, zero warnings.
- Cleanup run 46746430940, result 15541495517, source `a50cf48b3c0b2f92972729219df68cfa398df3dc`. Complete tree census: no temporary controls, ten durable workflows and original dispatcher request retained. All five intended documentation preimages match the snapshot.
- Library continuation archive `Directional/TB210-resume-verification-prepared.zip`, SHA-256 `ac0698d198aa5096a71dceecf78be49a20a6034b055f9537255f734e3a3b905c`. Contains read-only terminal verifier, conditional documentation preparation script, snapshot receipts and expected logs. Reference parser checks pass on 1098 rows. At that observation the scripts were prepared but not yet run against the terminal artifacts.

## Terminal evidence

- Terminal resume beacon `b39098f0cedd1f953c4695ae8edd40e789a82953`; snapshot run 46751135651, job 143014443741, artifact 15542446890, source `2c629ca8c6fbd7798dde0672d21b45958ad04bb1`, ZIP `d7ececa7ccd8de49fb120a379024a1f8e171727d269197808b1537d5167e6055`, archive `fbf078b39d1e989d3905ae63f7a3f17e176f07846ac09647a07e6dc4bb4c5ee2`, 6092/6092 checks. The initial local checksum command ran before archive extraction and failed on absent paths; after extraction all checks passed.
- Original run `46742003861`, runtime job `142982037762`, attempt 1, event `7852fc19866ac015e33f927d380466ae7981f5ca`. Job success. Runtime start/end: 2026-12-01T20:50:30Z / 2026-12-01T21:24:53Z. Mailbox publication: 2026-12-01T21:25:19Z.
- Result artifact `15541791880`, ZIP `f1f89fff722c86539977fca39250f9d4d825cba27c4fbd2289ace90e88f3146a`, root manifest `accf4c1c532be77c973bec2187e58cbcf0a4491947848c0487c9c8b3a1778788`. 2212/2212 checksum entries and exact file inventory verified.
- Harness diagnostic artifact `15542285403`, ZIP `c6f6927475d257b6975a85ffe880b0be624a6dc6ce135a6a6974d6ec2fac6488`, extracted log `23b01731c8eed44d2a7752fa2567d05c36d8dbdd7add411efd752c4eaeab1c3b`. Wrapper diagnostic artifact `15542270564`, ZIP `000281eda399e47aa74af36360d0ecfa49e9ddd58a4b10a06702baa25b074813`, extracted log `bddf27bad3a206f1c3ede8a235e9a7b7fe7019aefa75a55b3d25e7da87af0cbc`. 1102 CASE records match the ledger.
- Ledger SHA-256 `9638877ed511de0517a1237fc067be39ccc221ce3dc7078e8ddcd125ad8ec820`. Membership SHA-256 `6311940fd33658e06e1a2a5df41ec5b49da5b66eb8c778e1e71ce2dc3b191e0b`. Exact membership 1183: 1102 gated, 81 deferred. The membership delta is exactly the four new gated tests. All inherited non-log-hash ledger fields equal TB209R. All 1102 raw log hashes, test names, RUN/OK/PASS records, resource command/exit records and expected outcomes verified.
- Execution boundary: `{"artifact":15537711600,"source":"2bf74c9139ccca589064e4a23d0cab408d951800","state":{"planned":1102,"executed":1102,"passed":1102,"red":0,"abnormal":0,"missing":0,"skipped":0,"duplicate":0,"control_bad":0,"unexpected_pass":0,"later_positive_red":0,"red_site_bad":0,"membership":1183,"postflight":true},"error":"","compile":false,"relink":false,"configure":false,"benchmark":false,"exit":0}`.
- Raw logs: 645 exact, 457 N1-only, 0 additional N1/N2, 0 unequal. N1 removes only GoogleTest elapsed-time suffixes. N2 maps CRLF to LF. No N3, strip, reorder or tolerance. Rows 1–1098 compare to their TB209R counterparts. Rows 1099–1100 compare to reference row 1094 with the exact name substitution. Rows 1101–1102 compare to reference row 1097 with the exact name substitution. All other bytes remain equal after N1/N2. Inherited rows: 645 exact and 453 N1-only; the four new rows are N1-only. Per-row raw/normalized SHA-256 comparison ledger `f2d64b85fe277d1f981dc9cd897cb57e4ff5585bbaadc0270bf1996a14862c9b`.
- Resume snapshot: run 46746095478, job 142996320978, artifact 15541695129, source `d134d817e779cfa73aac957b5455d9b7fa5d172e`, ZIP `80bd2617c4b35452667d07194d8ed36aacd7e9956eb8bf73c139e181b77e28af`, source archive `3dbd66da9e36564c452f886c2ff472fe49a450f43cddc5db70988151df2f3a3d`, 6092/6092 checks. Cleanup run 46746430940, result 15541495517, commit `a50cf48b3c0b2f92972729219df68cfa398df3dc`; no temporary paths remain. Five documentation preimages matched that post-cleanup tree. The terminal snapshot subsequently captures the updated report.

### Four new witnesses

| Row | Test scope | Raw log SHA-256 | Equality |
|---:|---|---|---|
| 1099 | Pinned sphere lower-bound witness only | `b592f0b42be2f74813ea2b9a1a4eee677821016f24746f5d9746d2bc5e154dd4` | N1 |
| 1100 | Refusal total/count invariance and order guard | `5e955cc99a05860e7ef53492426e71b92ab8811d007a19a5d3c07648e5885dbd` | N1 |
| 1101 | Refusal at Seams before completion | `4333fa333df4b8d69c6fea08aac895fe94e96c102cc9d52119a67d9ea04beaa6` | N1 |
| 1102 | Exact four-stage budget and composition equality | `f57169aea34de31c894587f464819a98992909686191efa55cf7fcad64567901` | N1 |

No new observed regression candidate or accepted-green loss. The gate supports the four witness scopes only. Row 1099 does not prove the general allocation bound. Admission ordering is a static-review obligation. The 334-line fixture diagnostics remain. The execution does not establish the production caller, tier, or activation readiness. CP2 491/491; stable 67/17/50, debt1/deferred81. TB209 STOP and historical CE4 RED retained. No production or CP3/497/D0/H4/V5 promotion. Owner Certified-vs-D1 remains pending.

## Recommendation

Next `M6-CP3-TB-REV-210` only. Independently verify candidate `15537711600`, result `15541791880`, reference `15512851985`, all exact manifests, row verdicts and N1/N2 log comparisons. Re-derive the four witness expectations from the reference. Assess the static seam/mesh resource bound and pre-admission order against AB2–AB3. Do not grant production credit or decide the tier. No runtime, compile, source, test or gate change. Preserve previous acceptance boundaries. No successor work started.
