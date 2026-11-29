# M6-CP3-TB-EXEC-202R — sphere assembly execution (in progress)

## Situation

2026-11-29 UTC. The corrected full gate was dispatched once. Terminal runtime evidence is pending. This report is the resume record, not an acceptance record. The last accepted gate remains TB-REV-201: 1061/1061; CP2 491/491; stable 67/17/50, debt1/deferred81. No successor work or production promotion.

## Background and authority

The [CB-233R correction record](Architecture_M6_CP3_CB233R_TB202_Gate_Identity_Correction_Record_20261129.md) governs this execution. The [original invalid attempt](Architecture_M6_CP3_TB202_Sphere_Assembly_Execution_Report_20261129.md) remains immutable.

| Item | Exact authority |
|---|---|
| Candidate source | `a5f9312bd34449958a3bc7002683d94eca65e8bd` |
| Executor | `38599f5938a1469f68dfb6952c2daafb530d844d` |
| Candidate artifact | 15320109925 |
| Candidate ZIP SHA-256 | `e7e8701cba8416387567437a182c6cedde6c05922aebd549c0ebd8d143a21d8a` |
| Root checksum manifest | `4ef39b742c53f1fd90540fe8bd20c4e18117e8201a1a06b436ea493aec46c706` |
| Source archive | `54ca51cb218d0d74171ea3748e4a50f74d4a86c0d08ce01fe8cebd93a4627f97` |
| Corrected gate | `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` |
| TB201 comparator | 15309579314; ZIP `69f603c5a82aeafebfbf7731f9ea1de4aa0483a2380babc630f3a14bc9bf560e` |
| Request identity and mailbox key | `m6-cp3-tb202r-exec` |
| Dispatch event commit | `e4e769c7b1ac61131dcb808cbbdbf5cc7a16bcaa` |
| Request SHA-256 | `3c40236d7d3ce93b46b6863a696a45abd5e8501808a90d71e06ca2b22a0599f5` |

## Assessment

- Recovered the prior source snapshot 15322330801 at source `5b2409892e1c414789f2ee9f23636522afcc6679`. ZIP, source archive and 5996 file checks passed. Recovered the prior correction patch (SHA-256 `27c0861bd7d1e2caaf294e2b1ba8e7942c4e692a4db31f3857ae99a00c6de6bc`) from the File Library. Applied only its corrected gate locally for inspection. The reconstructed gate, unchanged harness and deferred ledger match the exact executor Git blobs and their frozen SHA-256 values.
- The unchanged harness returned `SELF_CHECK_PASS cases=1072 deferred=81` before dispatch. The original and corrected gate have an identical 1061-row prefix, including the header; all other fields and all test names are unchanged. The 1072 corrected identities are unique.
- Materialized the request with the repository's SHA-256 payload writer. The dispatcher slot at the event commit matches the request. No second dispatch.
- Downloaded the candidate and comparator once. ZIP digests and all internal checks passed: candidate 28/28, comparator 2130/2130. Ordinary unzip preserved six executable modes (0755). Five source-status records are empty. Exact source SHA and GMP/GMPXX link evidence match. No native binary executed locally; no build, test, fixture, harness or workflow change.
- The prior gate ran for 24 min 12 s (TB201 execution report). This exceeds the 20-minute response limit. Do not cancel or partition the full gate. The dispatch commit is confirmed; the current run ID, terminal conclusion and results are not yet confirmed. No current runtime verdict or regression claim.

Procedure disclosure: the initial authority reads preceded the recovered snapshot. The verified previous snapshot plus the exact identity-only correction was reused for preflight instead of triggering a new snapshot. The complete start and end checklists are not yet attested. The existing handoff retains this same current turn; the durable request slot and this report contain the pending execution identity. No temporary repository trigger or caller was created.

## Recommendation — resume this execution, not its successor

Do not overwrite the request slot or trigger another test run. Fetch `.workflow-mailbox/m6-cp3-tb202r-exec/latest.json` on ref `workflow-mailbox` when final publication is plausible. Require event SHA `e4e769c7b1ac61131dcb808cbbdbf5cc7a16bcaa` and source SHA `a5f9312bd34449958a3bc7002683d94eca65e8bd`. If absent, follow the documented fallback only when necessary; absence alone is not a failure. Collect exact run/job/artifact identities and verify the full result and raw logs. Check all 1072 cases, 1153 membership entries (81 deferred), each row wall time, N1–N3 inherited comparison against TB201, rows 1062–1072, OO3 hard falsifier 1063, and verbatim receipts 1067/1072. Row 1072 inversion count is a receipt only. STOP on mismatch without adaptation. Complete the regression tracker, report, handoff and TODO closeout only after evidence; TB-REV-202 remains conditional. Preserve all prior product restrictions and carried debt.
