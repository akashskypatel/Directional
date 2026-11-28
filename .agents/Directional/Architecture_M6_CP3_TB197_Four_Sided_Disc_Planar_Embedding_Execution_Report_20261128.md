# M6-CP3-TB-EXEC-197 — four-sided disc planar embedding (2026-11-28 UTC)

## Situation

The immutable CB-222 gate executed once. All 1023 tests pass. All 1019 inherited results match TB196 under the frozen rules. Independent acceptance remains with M6-CP3-TB-REV-197. Root STATUS governs formal closeout. No rebuild, repair, repeat dispatch, V5 or production activation.

## Background — authority

- [Exact manifest](gates/Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Exact_Manifest.md), [CB-222 record](Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Code_Build_Record_20261128.md), [embedding DEFN](Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md), ED1–ED6.
- Candidate `15271934635`, compile run `46167842465`, source and executor `44b6367b1a293ae367e5369798dcb002a184dda2`, ZIP `244683d7e161bf83275dc5d26be37c85ae14b953725a8c743e11d3c19e0cfd07`, root manifest `207a6ca9a7c19e4ff3ea7eed61acdb51b703b5b3c4338c37e0f7a6fbc73f85de`, source archive `7f52c16d5f4f47698d70ccf4fd64cd71440172b9b273823c69e23c68c74d002d`. Package preflight 28/28 checks, source identity, clean source status, executable modes and GNU Multiple Precision (GMP/GMPXX) linkage verified. The harness verified the package and execution view at preflight and postflight.
- Harness `tools/m6_cp3_targeted_artifact_harness.sh`, SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. [1023-row manifest](gates/Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Full_Gate_Case_Manifest.tsv), SHA-256 `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`. Header and first 1019 rows equal the TB196 manifest byte for byte (`6c8be9c29548a346d97bcd2fb82f1b30cdc6c72f18e4da1806c02865cb29833b`). [Deferred ledger](gates/Architecture_M6_CP3_RP01_Off_Gate_Deferred_Ledger_v5.tsv), SHA-256 `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 rows.
- Dispatcher commit `a287f509edb9633a91ccf3d67079445f4750b093`, request blob `9844dde95f602e94ed8fef620685caac088d43ee`, request SHA-256 `61bfea01bc2e75b65565e4a9f9abd77a0e02851dbffba13dac94e991b2673d77`; path `.agents/Directional/agent-dispatch-request.json`. Mailbox `.workflow-mailbox/m6-cp3-tb197-exec/latest.json` on ref `workflow-mailbox`. [Run 46169698911](https://github.com/akashskypatel/Directional/actions/runs/46169698911), attempt 1. Both schema validation jobs `141055091910` / `141055092121`, parse `141055153773`, runtime `141055221604`, mailbox `141060037902` complete with success. Compile, drive_apply and noop skipped. Source and event match. Publication 2026-11-28T17:35:44Z; wrapper 17:18:14Z–17:35:15Z, harness exit 0.

## Assessment — immutable execution evidence

| Artifact | ID | ZIP SHA-256 |
|---|---|---|
| TB197 result | 15273792349 | `ec69e6fc861137ddaa460a1e394bcb270587107bc01fb1caa4019fde41f38ee0` |
| Harness log | 15273359687 | `9dff1051fa3f47499410b6718ab90bf3157228b9c2b131af632ff80295259cf7` |
| Wrapper log | 15273569173 | `5e7ec0f2ab1004b8aa2fbff681976e2dd125ede031d56551cbad345b855a74ff` |
| TB196 comparator (run 46148326661) | 15265246492 | `ed16ec508923a3edd8448a040cc2b48cd5e5eaf7f8fd43ace40c775f23749a14` |

All outer ZIP hashes match. TB197 result 1872968 B, expiry 2026-12-12T17:35:15Z. TB197 2054/2054, TB196 2046/2046 internal checksum checks pass. No extra or uncovered files. TB197 root SHA256SUMS `a53af2990e1fca451bfdabc457fad3fc372333603259b88d28feaf9c84f2846d`, ledger `812593e2b7dfe286855c4f3e8b13f65121b7961a028b2b6db5329c0ee2b95378`, membership `a5f6f7fdd457fe8205a6e507f82f307055aee2c85d469dbf7c58baca7b6b5b44`, boundary `2f6a550fa9b293b56cf8e7a9cf5f0adbbe70de616bd79adc3ba95951f8ed7f1a`.

- Ordered manifest and ledger identity, exact binary/test filters, one RUN/OK/PASSED per row, raw log hashes and resource command/exit receipts match both artifacts. 1013 GUARD + 10 POSITIVE = 1023 PASS; 1023 GATED + 81 DEFERRED = 1104 members. Deferred binary/test pairs match the frozen ledger. No duplicate or missing records.
- Planned/executed/passed 1023; all failure counters zero; postflight true; exit 0. Boundary records configure, compile, relink and benchmark false. Candidate and source match. All inherited non-log-hash ledger fields equal.
- Rows 1–1019: 762 byte-identical, 257 N1 (GoogleTest elapsed-time fields only), zero N2 (line endings), zero N3 (complete fragment record reordering), zero material differences. Row858 N1-only: TB196 `e3d26a46a095a64f34b93f1d7129d61e0b61c8c4df434b6c10a08b4df082d7bf`, TB197 `24a5b99d2b72a66e09ec4baac3a766ce773211dcf25fd7543f3d16437ae4d01e`. No semantic difference in rows 1016–1019.
- Sum of process wall receipts 1009.08 s (TB196 1002.36 s), peak resident memory 91108 KiB (TB196 91304 KiB), both row899. Four additional tests ran. This is not a controlled performance comparison. V5 did not run.

### New guards

| Row | Frozen test | Verdict | Raw SHA-256 | Wall s |
|---|---|---|---|---|
| 1020 | EveryInDomainBoxInputEmbedsInTheUnitSquare | PASS | `91f9b1ef2571c4a0c6d6d46950f526d1b3f0cf677d4f2a6abf5fe423dd5c7a1d` | 0.83 |
| 1021 | SphereRegionSchedulesEmbedInEverySymmetry | PASS | `b56a6ba2201dfe4ca95573221f73f4bf85a47c1870b3658599b51c540d9e3430` | 0.17 |
| 1022 | PlanarQuadDiscVerifierRejectsEachTamper | PASS | `1da7ad29d7e5403ddf83a64cd544c95782c3ed114f132e4c206adcdcc84e3268` | 0.02 |
| 1023 | RepeatedEmbeddingsGiveExactlyEqualPositions | PASS | `cfad35b30297001d2880c1bcaf4898696b5269811bc2af8bf2c804fbac5cdf16` | 0.01 |

The four tests ran in `directional_surface_cell_completion_tests`. The frozen assertions check all side counts 1–10 (10000 tuples, 2300 embeddings and matching refusals for the rest), three sphere schedule classes in eight symmetries, five verifier tamper cases (reflected interior vertex, changed boundary position, reversed quad, invalid index, removed quad), and repeated exact positions. These are executed test assertions, not independent re-derivation of the geometry theorem or of the per-tuple domain. No ED6 falsifier fired. The isolated unit-square embedding has no production caller. Region support/composition, DD5, O53, HH1/HH2 and reciprocal trace intervals remain open. No accepted-green loss or new regression candidate. CP2 491/491; last independently accepted gate TB-REV-196 1019/1019; stable 67/17/50, debt1/deferred81. O51 pinned, D7 numeric oracle carried, O52 quality, O50 open, B1 held, B2 unmeasured. No CP3/497/D0/H4 promotion. PR #8 draft/open/unmerged.

### Control provenance

Started 2026-11-28T17:15:31Z; resumed 2026-11-28T17:38:44Z. Resume beacon commit `7bae95e3acccdad70d0275bf8e53497418968b94`. Source snapshot `03734ed8a47c41170cad870111b667b350112a36`, run `46169579489`, job `141054785376`, artifact `15273112323`, ZIP `546f271b61591778b9dddc0dfb78e922c171ee6bc9f79254bbe5cab0a46e35d2`, 5929/5929 checks. Snapshot marker cleanup run `46169771665`, receipt `15273371913`, ZIP `20e1d6b7316c875ff2cd589465bdaa5cc11a9ee00a365b6aab6ff0ed52790264`, cleanup commit `740dc8787f1a6f90ed7e155e7e2f6a7eef156f2f`; marker and cleanup manifest absent. The initial response used direct policy and document reads before the required snapshot and did not attest full reading of the mandatory checklist. Standalone turn-based skill fetch returned 404. Resume reused the verified source snapshot; comparison to resume head identified only the request slot, snapshot marker, STATUS and new in-progress report as changed. The report, request and STATUS preimage blob hashes match. No product, test, fixture, selector, harness, build or workflow mutation. No local Directional execution. Documentation audit: zero errors before and after edits. The existing orientation and roadmap size warnings remain; three protected navigation changes are required by the authorized closeout and preserve durable sections. The resume does not independently attest a full read of every start-checklist document. The closeout changes only required navigation and evidence; preserve all durable sections. No gate acceptance claim derives from the procedure.

## Recommendation

Next `M6-CP3-TB-REV-197`. Independently reopen candidate, result, TB196 comparator and frozen authority. Check all 1023 outcomes and 1019 inherited comparisons, the four new guard assertions and ED1–ED6, especially exact positions, boundary invariants, strict convexity, area, injectivity premises and typed refusals. Verify HH1/HH2 and O53 remain carried. Keep UC2 subject to owner override. No runtime or production wiring in review. Do not change A3 counts/breakpoints, corner ownership, sliver deletion, B1/fallback, dispatch/veto or CP3/497/D0/H4 status. Only the review may accept the isolated embedding gate and authorize the next definition.
