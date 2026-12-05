# TB-EXEC-201 — seam reciprocity and quad-support hardening (artifact-only execution)

## Situation

2026-11-29 UTC. All 1061 required cases pass. Membership 1142 (81 deferred). All 1051 inherited cases match TB200 under N1–N3. All ten new guards pass. Independent review is pending. Last accepted gate TB-REV-200 1051/1051; CP2 491/491. Stable 67/17/50, debt1/deferred81 unchanged. No production or V5/CP3/497/D0/H4 promotion. No successor work started.

## Background

Authority: [CB-231 record](Architecture_M6_CP3_CB231_P13_Quad_Support_Hardening_Code_Build_Record_20261129.md), [CB-230 record](Architecture_M6_CP3_CB230_P13_Seam_Reciprocity_Certificate_Code_Build_Record_20261129.md), [exact manifest](gates/Architecture_M6_CP3_CB230_CB231_TB201_Seam_Reciprocity_Exact_Manifest.md), [reciprocal trace intervals DEFN](Architecture_M6_CP3_DEFN_P13_A2b_Reciprocal_Trace_Intervals_20261129.md), RT1–RT3 and NN3a/NN4a. Sphere only. No production wiring.

| Authority | Exact identity |
|---|---|
| Candidate artifact | 15307923494 |
| Source and executor | `2077cd85bd56161ce8609513bdc88aaf5ee89a00` |
| Candidate ZIP | `74e7ee45a37b239856265b533c6707535ab99b857de6a522aab925a1234fb913` |
| Root checksum manifest | `fe86e9ec38dbf7d0dd46ad175b131d36cc25646e77488664794741b701a17739` |
| Source archive | `f5b7c61a39a2e840f082f910da74e28ddd3d0e12267591a53c987ffe43697fb4` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| 1061-row manifest | `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea` |
| 81-row deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` |
| Comparator TB200 | Result 15300512488, source `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d`, ZIP `4482cd5a254c804128d5cd4de591fc11569e4570027344dd732bccecc2ae481b` |
| Dispatch request | `a460d22be68a149f987315d828f010968c8c8f4f3ccd52abfc3ce930460984bb` |
| Dispatch event commit | `f6c55e920fd921f88fdf19db18e132d338ed82d3` |
| Mailbox | `m6-cp3-tb201-exec` on ref `workflow-mailbox` |
| Execution | [Run 46258542601](https://github.com/akashskypatel/Directional/actions/runs/46258542601), attempt 1, runtime job [141332753150](https://github.com/akashskypatel/Directional/actions/runs/46258542601/job/141332753150) |

Both schema validators, parser, runtime and mailbox jobs succeeded. Compile, drive_apply and noop skipped. Wrapper start 11:42:44Z, finish 12:06:56Z, harness exit 0. Mailbox publication 12:07:25Z. The dispatcher event commit is not the tested source. No duplicate execution request.

## Assessment

| Archive | ID | ZIP SHA-256 | Internal checks |
|---|---|---|---|
| Candidate | 15307923494 | `74e7ee45a37b239856265b533c6707535ab99b857de6a522aab925a1234fb913` | 28/28 |
| TB200 | 15300512488 | `4482cd5a254c804128d5cd4de591fc11569e4570027344dd732bccecc2ae481b` | 2110/2110 |
| TB201 result | 15309579314 | `69f603c5a82aeafebfbf7731f9ea1de4aa0483a2380babc630f3a14bc9bf560e` | 2130/2130 |
| Harness log | 15309782363 | `168a0c0a9c3d89ef0c31c6174e632b02ff3767d05c1b8d270118c71125a084e8` | ZIP verified |
| Wrapper log | 15309921884 | `a0c83f9a1373a0c99e24340d8d9000d29701aee878c37696e57ba54edf817d57` | ZIP verified |

Result SHA256SUMS `38a36dc13ed8b1fbbdaa92382bc62661d32e9f449af10d9650cb52ac9ee21eb4`; ledger `87161cac7fa67093192ada4637d17d678069e7b9a89231f09ff5aed02de4caca`; membership `574025ffd738865e97880004e503c944f54597a3ba8d76b58e589c0258bd6ea2`; execution boundary `eb76c4d64d544e9348c6e0d949392a3ed536f07977515f269d8b4495978727fa`.

Candidate package hashes, six archived executable modes, five empty source-status files, source archive, and GNU Multiple Precision (GMP) compile metadata verified. Frozen gate header and first 1051 rows are byte-identical to TB200 manifest `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39`. The deferred ledger is unchanged. No configure, compile, relink, benchmark, package repair or source/test/fixture/harness change. No local Directional binary ran.

Each of 1061 rows ran once with its exact filter, exit 0, one pass and zero skipped. The offline checker matched manifest, ledger, raw log checksum, GoogleTest filter/RUN/OK/PASS and resource command/exit. It verified the full result file inventory and all membership tuples: 1061 gated + 81 deferred. Boundary and harness logs agree: no red, abnormal, missing, duplicate, skipped, bad control, unexpected pass, later-positive red or bad red site. Postflight true.

| Inherited comparison | Rows | Exact | N1 | N2 | N3 | Unexplained |
|---|---:|---:|---:|---:|---:|---:|
| TB200 to TB201 | 1051 | 783 | 267 | 0 | 1 | 0 |

N1 changes only elapsed GoogleTest time values. N2 converts CRLF to LF. N3 compares complete `M3_CP4AB_FRAGMENT_DIAG record=region_support_projection` records as a multiset with multiplicity and preserves the ordered non-record remainder. Row 164 alone requires N3 (six complete records in each log). Rows 1047–1051 each match under N1. Every inherited non-hash ledger field matches. The offline checker verifies that changes to diagnostic numbers and test names are not normalized. No accepted-green loss, unexplained semantic difference or new regression candidate.

| Row | Frozen guard | Verdict |
|---:|---|---|
| 1052 | Every shared sphere span | PASS |
| 1053 | Shared trace arcs | PASS |
| 1054 | Breakpoints in reversed walk order | PASS |
| 1055 | Repeated certificates equal | PASS |
| 1056 | Receipt | PASS |
| 1057 | Reason-specific seam tampers | PASS |
| 1058 | Duplicate strict-interior host refusal; shared edge valid | PASS |
| 1059 | Inflated span count refusal before enumeration | PASS |
| 1060 | Mid-location work-limit refusal | PASS |
| 1061 | Hardened sphere support equals independent location | PASS |

Row 1056 exact receipt:

```text
SphereSeamReciprocity certified=1 seams=18 seamPoints=480 chainedSpanArcs=0
```

No frozen falsifier fired. The receipt is an observation, not a proof of all seam configurations. No chained seam reaches the certificate on this fixture. NN3a/NN4a pass their frozen runtime guards but remain subject to independent review and the domain completion obligations HH1/HH2 before production wiring. O53 and GG3 remain open. Preserve OO3 falsifiers and OO4 quality census.

Summed per-case wall time: 1437.04 s. Peak per-case resident memory: 91128 KiB (row899). TB200: 1292.00 s and 91304 KiB. Ten rows added; no controlled performance comparison or performance regression claim.

## Recommendation

Next `M6-CP3-TB-REV-201` only, runtime-free independent review. Reopen the immutable artifacts and verify all inherited comparisons, new guard contracts, receipt, negative controls and bounded work. Do not wire production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, or promote V5/CP3/497/D0/H4. Keep the sphere-only scope. O53/HH1/HH2, OO3/OO4, GG3, O50/O52, B1/B2 and other carried obligations stay at their prior dispositions. PR #8 remains draft/open. Root STATUS governs formal closeout.

Procedure notes: The initial attempt used the verified compile source archive instead of a separate source snapshot. The continuation verified the runtime evidence before any closeout edit. Documentation snapshot `6e172974382d9cd8b8c870bc05caa2feee370984`, run `46260717719`, job `141339604503`, artifact `15310460250`, ZIP `291e293d8f4a5845f54f5fbeee4424e7e0767b553364e545d6978cf9a538d24a`, source archive `42cdde45a905c944102026dc01d5db6689b483a97d9f8a560be36aa510338a4d`, 5983/5983 file checks. The complete start checklist and cumulative tool-call count are not independently attested. No policy or test change.
