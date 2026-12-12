# TB-EXEC-202 — Sphere assembly execution report

## Disposition (2026-11-29 UTC)

INVALID orchestration attempt. The runner rejected the frozen manifest before any native test process started. This is not semantic RED or PASS. No test wall time, receipt, comparison, or product regression is measured. The last accepted runtime remains TB-REV-201 (1061/1061, membership 1142 including 81 deferred; CP2 491/491; stable 67/17/50, debt1). No production, V5, CP3/497/D0/H4 promotion.

## Authority and verification

- Candidate: artifact 15320109925, compile run 46287102525, source/executor `a5f9312bd34449958a3bc7002683d94eca65e8bd`.
- Candidate ZIP SHA-256 `e7e8701cba8416387567437a182c6cedde6c05922aebd549c0ebd8d143a21d8a`; root SHA256SUMS `4ef39b742c53f1fd90540fe8bd20c4e18117e8201a1a06b436ea493aec46c706`; source archive `54ca51cb218d0d74171ea3748e4a50f74d4a86c0d08ce01fe8cebd93a4627f97`. 28/28 package checks; six executable mode bits preserved, five empty source-status files, eight GMP/GMPXX targets. Affected source postimages verified.
- Gate SHA-256 `22e4078aa5f2b11007c5daaa982ca556493c53270201a639f79af869e3d785c4`, 1072 rows. First 1061 rows byte-identical to prior gate (`b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`). Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 deferred; intended membership 1153, not measured.
- Comparator TB201 result 15309579314: ZIP `69f603c5a82aeafebfbf7731f9ea1de4aa0483a2380babc630f3a14bc9bf560e`, 2130/2130 checksum entries verified.
- Source snapshot event `de0ec5e13ba2bd01b2787f6ea8310ff9ad735574`, run 46288632571, artifact 15320469448, 5995/5995 checks. Snapshot verified after candidate source inspection and dispatch; this is a procedure deviation, not a change in candidate authority.
- Request `m6-cp3-tb202-exec`, event `257e0b920b5ebd81929055d5342e3be8fdd13696`, request SHA-256 `21606e3c1bdea74d53ca7f6d824294700140e769fc40d676e41a59ba9eb23a0a`. Readback matched the validated request.

## Terminal evidence

Run [46288774098](https://github.com/akashskypatel/Directional/actions/runs/46288774098), attempt 1, runtime job 141427503149, terminal failure; parser and both schema validators succeeded. The reusable wrapper recorded harness exit 90 (17:18:12–17:18:16 UTC). Mailbox `.workflow-mailbox/m6-cp3-tb202-exec/latest.json` on `workflow-mailbox` confirms the exact event, source and failure.

| Artifact | ID | ZIP SHA-256 |
|---|---|---|
| Result | 15321227795 | `599e286f64b6e19f2b5df332e02e05ae3988396b6eaa27e1177388aa5f94ca92` |
| Harness log | 15320754010 | `5a037103fc402bc8d61b6a41623c9f5731cd3bee5b69ba76b815e1fdd1e85694` |
| Wrapper log | 15321525971 | `51096d42fd723fdfe7dca00167d48a37e465a9219c862346557d5853505e0ef6` |

All three ZIP hashes match. Result internal hashes 2/2 match. Ledger contains only its header. Wrapper runtimeExecution=true indicates entry into the execution stage, not execution of a native test. The boundary receipt records no configure, compile, relink or benchmark.

Exact harness output:

```text
TARGETED_HARNESS_FAILURE ValueError: row 1063: duplicate identity defn-a4-sphere-assembly:certifiedquadcomplexassembly
TARGETED_HARNESS_RESULT {"planned": 0, "executed": 0, "passed": 0, "red": 0, "abnormal": 0, "missing": 0, "skipped": 0, "duplicate": 0, "control_bad": 0, "unexpected_pass": 0, "later_positive_red": 0, "red_site_bad": 0, "membership": 0, "postflight": false} exit=90
```

## Root cause and correction boundary

The frozen manifest has 1072 distinct binary/test pairs but only 1063 distinct identities. Rows 1062–1068 share `defn-a4-sphere-assembly:certifiedquadcomplexassembly`; rows 1069–1072 share `defn-a4-sphere-assembly:assembledquadmeshgeometry`. Nine repeated identity occurrences violate the harness's unique-identity requirement. The harness correctly stops at row 1063 in read_cases. The initial preflight checked the gate hash but omitted the identity-uniqueness check. That was an execution-agent oversight. OO3 row 1063 did not run; receipts 1067 and 1072 do not exist.

Per Turn_Cadence.md rule 5: route to `M6-CP3-CB-233R-TB202-GATE-IDENTITIES` (control-plane-only, no build or runtime) then `M6-CP3-TB-EXEC-202R` with unchanged immutable CB-233 candidate, then conditional TB-REV-202. The correction owner must preserve the original manifest and failed-attempt evidence, make a separate corrected manifest with unique identities for the new rows only, preserve rows 1–1061 byte-for-byte, and verify all other fields, order and membership against the original. Validate the 1072 distinct identities with the existing parser before dispatch. No change to the harness, test assertions, binary, fixtures, expected outcomes, or inherited comparator. Record corrected manifest hash and exact executor SHA separately from candidate source. No runtime in the correction turn. Re-execution must run the full gate; row 1063 remains the OO3 hard falsifier, receipts 1067/1072 verbatim, inversion count receipt only. No repair or successor implementation in TB-EXEC-202.

All previous debt and production restrictions remain in force. No new semantic regression event.
