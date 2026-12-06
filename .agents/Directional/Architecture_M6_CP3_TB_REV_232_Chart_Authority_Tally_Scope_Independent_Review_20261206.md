# TB-REV-232 — Independent chart authority tally scope review

## Situation

Accept CA-5 slice A on the seven pinned tests only. No production acceptance, full gate, registration, timing attribution or tier decision. TB213 RED remains binding. First repository-recorded entry 2026-12-06T11:36:57Z; entry commit `d92882b2bcfc7669a01f049ba7a85b69c191aca1`.

## Background

Independent source snapshot `bf8767e1e2dabbc669080c0c7e8c79998ee9c3d1`, run 47644839465, job 146067329947, artifact 15986005729, ZIP `515d5d9efa10fa4a7318f5234aa13b725c438c9cc4c4f1f966a88fea75660d01`, tar `ad41b7255a6537911981923d61f0a7e0bd78326f9688efcf8f0024071151a5bb`, 6260/6260 files. PR #8 open, draft, unmerged. Reviewed [execution](Architecture_M6_CP3_TB232_Chart_Authority_Tally_Scope_Slice_Execution_Report_20261206.md), [CB273](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-233-folded-cb273-2026-12-06-utc), [definition](Architecture_M6_CP3_DEFN_P13_Chart_Authority_Tally_Scope_20261206.md) and [exact manifest](gates/Architecture_M6_CP3_CB273_TB232_Chart_Authority_Tally_Scope_Exact_Manifest.md).

## Assessment

### 1. Independent evidence

Runtime mailbox and job 146062086955, run [47643169173](https://github.com/akashskypatel/Directional/actions/runs/47643169173), both success; compile and apply jobs skipped. Exact candidate source `ed9948cf7107b922833965bb5d110e44ba490ff3`. Independent ZIP, manifest and exact file-set checks:

| Artifact | ZIP SHA-256 | Files |
|---|---|---:|
| 15977686495 candidate | `ced2067f1b636a25d63160e5a0de26cc7354100b8c262dff870ebcf56e3f8cfd` | 23/23 |
| 15974525450 comparator | `de8663018cc1b120e3e63ed4c574e86b39d245f845cbc4d02accdbd3c012d368` | 21/21 |
| 15985305987 result | `619ef468e625d70f24c1b25dba73d297976d870836f1bb683c18ce1c349cdef7` | 24/24 |

Candidate archive `06775fdbadb0b9c867bacafb0c7f25d4da2c0c63a41d995335c7184173abcfae`; 443/443 relevant archived source files byte-identical to snapshot. Four frozen post blobs and SHA-256 values match; reverse apply exact diff independently reproduces all four pre blobs and SHA-256 values. Five empty source-status files; GMP compile-only boundary. Frozen original DEFN `6f3bd1c6e9d3f530880c367d1b16a6e7f3acde49da75d2ea18057e24044be5fd`, diff `4fd3cdbc042de2a6ff380a0a3b4aaeca4a9b210c1c9022bb947035f7acce90f8`, manifest `1b5587e33907c31af16e9d29c292d7136f36f8272653b1fc310a43115e01c54b`, TSV `357bc4e17dc625d738adf2a27d247a0aeaf9abfda0d32855d0371844f8655160`, TB231 TSV `11cc26821fb76b6d78aac3efcf470312c72d76a6607a754d1a2590ba61a60cb1`, harness `e9e1559b894775c25e1189f86f3acb7562ea0242c00f58203a284722e4aaa5d2`. Header and first six TSV rows exact. Definition erratum below does not replace original execution pin.

For each row, independently verified identity, single RUN/OK/PASSED, exit 0, no fail/skip, raw hash, normalized hash and full normalized byte equality with prediction. Rows 1–6 independently match comparator raw logs after normalizing only CRLF and GoogleTest elapsed-time suffixes. Substituting row 5 identity independently reproduces controls 3 and 6 and new row 7, 346 lines each. All rows below 600 s. Result boundary: seven executed, seven passed, no unexecuted rows, pre/postflight true; compile/configure/relink/repair/benchmark false. No independent runtime rerun.

| Row | Evidence accepted | Predicted normalized hash (re-derived) |
|---|---|---|
| 1 | 5976 valid chart sets | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` |
| 2 | Nonincident chart refused | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` |
| 3 | Authority-on 5974 passes, 35700624 records; without authority 0/0; 5974 valid each | `1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65` |
| 4 | Owner 5976 builds, 1147392 face rows, 1721088 edges; shared graph 1/192/288 | `f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e` |
| 5 | 35700624 per-call visits vs 1 pass/5976 visits; 5974 equal valid results | `ecca27ff3e13df4c9541e62b9e13e4bb4eb48fb0054e0b23bf234cd8181ca42a` |
| 6 | Prepared and per-call refusals match (inherited limited witness) | `0fb8b1ade6b55a4515e1519e990635f71e4076c502039c22e7e06f07fce246f2` |
| 7 | Scoped nonzero counts, uncharged sibling and post-scope calls, equal valid results | `d8790bbc4085b6847f1598353ee7b08549d6d3d1e5e5cb449d0631a12345742a` |

### 2. Static audit and non-vacuity

- `SourceChartTransitions.h:188–225,671–709`: one thread-local pointer read after successful source binding, two null tests, three guarded field updates; no tally read/test/write inside face or edge loops. `SourceAuthoritativeMeshValidator.h:114–149` and `.cpp:789–810`: one pointer read per admitted pass, one entry test and one destructor test. No tally operation in the record loop. Search of include/src finds only the five intended guarded writes (plus unrelated faceRowsByEdge). No product decision reads the counts. This is a structural cost claim, not assembly or wall-time evidence.
- Count windows: compare exact diff and tests at 10701–10800 and 10856–10895. Optional scope is installed at old before-read and reset at old after-read; no measured operation moves across a window. 5974 × 5976 = 35700624; 5976 × 192 = 1147392; 5976 × 288 = 1721088. Row 4 requires nonzero lookups but does not establish full owner-check equality. Row 5 compares full results and requires all 5974 valid.
- `RecordVisitCharge` starts after allocations, before first iteration. For a refusal/exception during zero-based record k it adds k+1; at normal loop completion or a subsequent relation-owner refusal it adds n. The index is not incremented until the record finishes. This equals the earlier begun-record charge on these paths. Mid-pass refusal count remains untested; do not claim runtime proof.
- Row 7 (`tests/SurfaceCellTracingDisplayTests.cpp:10982–11061`) builds the inputs before activation, then checks both pointers and all five nonzero fields. The scoped graph must be available and the resolution valid; equal empty outputs cannot pass. Sibling sees null, calls real operations, joins before the parent reads its results and rechecks unchanged counters. After destruction, parent sees null and repeats both operations with equal results and unchanged counts. A global pointer or leaked active scope would fail. A per-record guard could pass the counts; the static audit is necessary for AC-3.
- Shared label support is read through const query functions (`scalar_chart_state`, both `resolve_compatible_chart` overloads, `prepare_chart_authority`); maps, vectors, rebound points and prepared result are call-local. Source graph and resolver read the fixed source faces, topology and hard edges. No shared mutable cache is used on this traced path; the caller must not mutate/rebind inputs. The sibling is joined, not a simultaneous two-query stress test. Thread-local isolation is witnessed; arbitrary concurrent clients and alias mutation are not.
- **CA-5a documentation correction:** deleted copy and suppressed move do not prevent manual out-of-order destruction (e.g. two optional scopes reset in wrong order) or another thread deleting a dynamically allocated scope. Same-thread, last-in-first-out destruction and record lifetime are mandatory preconditions, not enforced by type. Lexical and optional scopes in these tests satisfy them. Nested restoration and exception exit follow the destructor structurally, not a new runtime witness. Correct DEFN §C without changing frozen diff/manifest or contract; carry misleading header comments for next authorized edit of that surface. No accepted-green loss; no stable event.

### 3. Disposition and carried obligations

AC-1 stands; AC-2 exact-diff boundary fulfilled; AC-3 granularity verified; AC-4 slice A accepted, slice B remains separate. CA-1/CA-2 remain count-only constraints. CA-3 honored. CA-5 accepted within scope, CA-5a documentation correction and mid-pass refusal count carried; owner next legitimate tally-surface turn (falsifier incorrect partial count or mis-stated scope contract). CA-6a unchanged-input lifetime obligation remains. CA-6b relation-owner one-owner refusal and wrong-provenance-address runtime witnesses remain with hard-feature scope; valid two-owner control required. CA-6c production-validator V remains open; slice B defines the count witness. H (AABB pair hits) and total production count are not measured. CA-4 shared graph full owner identity/refusal equality and binding remain with shared-owner DEFN. B1, B3 wiring, B4–B10, R5d and all standing obligations retained. No new semantic regression or stable ID.

Strict TB220 `1127/1127` result 15811638805 remains; prospective TB221 only. Re-hashed CP2 header + 491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; strict TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` is exact prefix of TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`. Membership 1215; projected 1246, 31 prospective unregistered. CP2 491/491; CP3 open. Stable 67 events / 17 categories / 50 recurrences, debt1/deferred81. Production `accepted=false`, route B open.

## Recommendation

One bounded successor only, after formal closeout. No work on it in this review.

```text
NEXT_TURN: M6-CP3-DEFN-P13-VALIDATOR-CHART-AUTHORITY-ONCE-PER-CALL
Owner: runtime-free definition of CA-6c slice B only; no product change or runtime.
Authority: Architecture_M6_CP3_TB_REV_232_Chart_Authority_Tally_Scope_Independent_Review_20261206.md; TB232 result 15985305987, source ed9948cf7107b922833965bb5d110e44ba490ff3; TB-REV-231 AC-4, TB220 row 1110.
Do: freeze exact diff, manifest, TSV, and log predictions for one positive production-validator invocation with scoped authority tally; use existing final-validation fixture/options and independently derive complete-record count from that input. Assert valid result, one pass, one visit per complete record; preserve TB232 rows 1–7 and their hashes. Establish measured V for this call only. No production flip.
Falsifiers: invalid or unreached validator, absent or zero counts, pass count other than one, record count other than the complete input size, changed inherited outcome/count/log or unsupported log prediction.
STOP: missing evidence, weakened assertion, invented count, product wiring or semantic change, timing attribution, unrelated CA-4/CA-6b/mid-pass work, TB213 RED hidden, full gate or selector promotion. Freeze only; do not execute CB/TB.
Then: CB/TB/REV -> DEFN SHARED-CHART-GRAPH-OWNER (CA-4) -> CB/TB/REV -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | CP2/TB220/TB221 and exact TB231 prefix verified in §3 and §1. |
| Decisive claims independently re-derived | Seven raw logs and normalized bytes, template, exact artifact inventory, four forward/reverse images, 443 archived code files, count arithmetic and guard/call audit. |
| Non-vacuity checked | §2; positive valid result and nonzero counts; controls discriminate leakage, not guard granularity. |
| Prior obligations discharged/carried | §3; CA-5 slice A accepted, AC-1..4 adjudicated, remaining obligations carried. |
| Stable accounting | §3; unchanged. |
| New candidates/obligations recorded | CA-5a documentation/lifetime limitation and mid-pass count carried; no stable loss. Tracker updated. |
| ORIENTATION currency line | TB-REV-232, 2026-12-06 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 corrected; §4 witness reference updated; §8 no new recurring pattern. |
| CHANGELOG | Review entry added. |
| ROADMAP | Current scoped evidence and priority updated; no milestone transition. |
| Selector manifest | n/a: no registration or accepted gate change. |
| LESSONS | Existing rules: a test's actual assertion is its scope; production claims require production observation. No new recurring pattern. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB-272 folded verbatim into D3, live references repaired; retained TB231 comparator, current CB273, TB232 and exact pins. |
| Successor frozen | `M6-CP3-DEFN-P13-VALIDATOR-CHART-AUTHORITY-ONCE-PER-CALL`; Recommendation contains falsifiers and stop rules. Not begun. |
| Turn boundary held | Runtime-free, no product/test/fixture/selector/benchmark/build mutation. |
| review_check.py boundary | Local code/test/fixture/build and selector checks pass; overall exit 1: four history-dependent checks cannot access rewrite baseline 8b7299b43 in snapshot. Local durable-heading comparison against exact baseline passes. Historical ancestry not verified by this checker. |
| `STATUS` lifecycle maintained | Entry IN_PROGRESS; Started at 2026-12-06T11:36:57Z. Final beacon after verified patch apply/cleanup only; no successor execution. |
| Pushed to origin, branch in sync | Remote exact patch application and final branch verification required; this snapshot has no local remote or history. No push claimed by this prepared record. |

## Adversarial review (Review Agent)

The findings below were verified read-only at `914d21b09` by a Haiku verifier. The review agent did not run the verifier.

- **AD-1 (accuracy):** The seven-row acceptance, the AC-3 granularity, the concurrency trace and the CA-5a correction all stand.
- **AD-2 (premise check for slice B):** The fixture sets `vertexChartAuthority` and `vertexProvenance` (tests `:7226–7227`), and the builder requires both counts to equal `vertexCount` (`:7175`, `:7201–7202`). The validator's cardinality check (`:1229–1231`) and prepare condition (`:1296–1300`) therefore hold, so the accepted row 1110 call (`:7281–7282`) takes the prepared branch. The face loop (`:1324`) and the AABB edge checks (`:1486`) both use the single prepared set, and no validator path reaches the per-call wrapper. One call therefore gives exactly 1 pass, independent of H.
  - Caveat: the fixture has no literal 5976. It derives `vertexCount` from the chain mesh (`:7174`), and 5976 is asserted only in the census tests (`:10661`, `:10710`) and in TB220 (V5976). The slice B witness must assert the exact record count explicitly, and must assert that the validator took the prepared branch, not just that the result is valid.
- **AD-3 (trajectory):** Once slice B lands, the count track for production validation is closed. CA-4 (shared-owner graph) affects only the test-only owner path until B3 wiring at 65D. It stays in sequence, but it is not a blocker for owner decisions B8/B9/B10.
- **AD-4 (accuracy):** The handoff was 17,012 B, over the 16,000 B limit for the third time. It is condensed in the closing commit of this turn. A durable fix still needs the user's authorization.
- **Verdict:** Accepted on pinned scope. The successor is kept, amended by AD-2.
