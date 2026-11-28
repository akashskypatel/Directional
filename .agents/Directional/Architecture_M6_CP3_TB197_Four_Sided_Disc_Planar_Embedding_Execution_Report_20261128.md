# TB-EXEC-197 — Four-sided disc planar embedding execution record

## Situation

M6-CP3-TB-EXEC-197 is in progress. The immutable CB-222 test request is committed. The terminal mailbox record was not available at the last observation on 2026-11-28 UTC. No TB197 runtime result, regression classification, or acceptance is claimed. Do not dispatch a duplicate request or start TB-REV-197.

## Background

- Frozen authority: [CB-222 record](Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Code_Build_Record_20261128.md) and [TB197 manifest](gates/Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Exact_Manifest.md).
- Candidate artifact: 15271934635; compile run: 46167842465.
- Source and executor: `44b6367b1a293ae367e5369798dcb002a184dda2`.
- ZIP SHA-256: `244683d7e161bf83275dc5d26be37c85ae14b953725a8c743e11d3c19e0cfd07`.
- Harness SHA-256: `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`.
- Exact case manifest SHA-256: `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`.

## Assessment

Package preflight: 28/28 internal checks passed; outer ZIP, source archive, source identity, executable modes, clean source status, GNU Multiple Precision (GMP) linkage and frozen gate inputs verified. The inherited 1019-row selector prefix matches TB196. Four new rows are 1020 EveryInDomainBoxInputEmbedsInTheUnitSquare, 1021 SphereRegionSchedulesEmbedInEverySymmetry, 1022 PlanarQuadDiscVerifierRejectsEachTamper and 1023 RepeatedEmbeddingsGiveExactlyEqualPositions.

TB196 comparator artifact 15265246492 (run 46148326661, ZIP SHA-256 `ed16ec508923a3edd8448a040cc2b48cd5e5eaf7f8fd43ace40c775f23749a14`): 2046/2046 internal checks, 1019/1019 recorded PASS identities and 1100 membership records verified. This is prior evidence only.

| Execution identity | Value |
|---|---|
| Dispatcher request and mailbox key | `m6-cp3-tb197-exec` |
| Dispatch event commit | `a287f509edb9633a91ccf3d67079445f4750b093` |
| Request blob | `9844dde95f602e94ed8fef620685caac088d43ee` |
| Request bytes SHA-256 | `61bfea01bc2e75b65565e4a9f9abd77a0e02851dbffba13dac94e991b2673d77` |
| Request path | `.agents/Directional/agent-dispatch-request.json` |
| Terminal mailbox | `.workflow-mailbox/m6-cp3-tb197-exec/latest.json` on ref `workflow-mailbox` |
| Runtime run ID and results | Not yet observed |

Source snapshot run 46169579489, artifact 15273112323, verified 5929/5929 checks. Temporary snapshot marker cleanup succeeded in run 46169771665, receipt artifact 15273371913, cleanup commit `740dc8787f1a6f90ed7e155e7e2f6a7eef156f2f`. Marker and cleanup manifest are absent. The active request slot is unchanged. No product, test, fixture, selector, harness or build changes; no local execution, configure, compile or relink.

Accepted state is unchanged: TB-REV-196 1019/1019; CP2 491/491; stable 67/17/50, debt 1, deferred 81. No CP3/497/D0/H4 promotion.

## Recommendation — resume this turn

1. Read the terminal mailbox at the exact path and ref above. Match event commit and executor/source. A missing mailbox alone does not establish failure. Do not issue a duplicate dispatch.
2. Fetch terminal job status and result artifact. Verify outer digest, internal checks, source authority, execution receipts, exact identities and membership (1104 = 1023 executed + 81 deferred).
3. Require all 1023 rows to PASS. Compare rows 1–1019, including 858, with TB196 under the frozen N1–N3 normalization rules only. Require the four new guards to PASS. Stop on any mismatch and record the exact check; do not repair in this turn.
4. Complete the execution record and required durable documentation only when terminal evidence is available. Preserve current acceptance and carried obligations. Close this turn before any successor work; independent review remains separate.

The existing handoff and TODO remain authoritative and still name TB-EXEC-197. This record adds the dispatch identity and resume action without changing the frozen plan.
