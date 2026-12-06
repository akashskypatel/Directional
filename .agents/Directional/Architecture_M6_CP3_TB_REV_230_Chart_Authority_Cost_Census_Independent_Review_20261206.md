# M6-CP3-TB-REV-230 — independent chart authority cost census review (2026-12-06 UTC)

## Verdict and scope

4/4 pinned census rows accepted; both inertness controls and both new templates match. The authority-on face replay visits 35,700,624 records; the owner wrapper binds 5,976 chart graphs. The one-build control checks chart lookup, not full owner equivalence. CA-1/CA-2 satisfied for the measured scope; CA-4/CA-5/CA-6 open. Membership 1215; projected 1243 (28 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion.

Accept the frozen four-row slice, not the full gate, production route, cost dominance, or shared-owner semantic equivalence. No binary was executed in this review. CA-1 (count only) and CA-2 (authority-dependent work only) are satisfied; CA-3 sequence was honored. All counts below are derived from frozen source and retained assertions, not newly measured runtime results.

## 1. Immutable authority and independent evidence

- Semantic source `33801598dea09b09822c2f49ffa7821fa4a2f84a`; candidate `15968977621`, ZIP SHA-256 `2cbe49998c8cd1751d39eb72de47905dae78fefe6bb84e1ceaba255788dd5d0e`. Candidate manifest 23/23 checks, archived executable mode 755, clean source-status files; compile-only build log links `directional_compiled_api_tests`. GMP and GMPXX are present in runtime dependency receipt. The compile GMP link-command excerpt is for a different target, so do not claim that excerpt proves the API target's link command. Candidate source archive SHA-256 `16b202e6d77662293a6d49e886260d2621b43a0ea8013673288a3b40b670e3d4`.
- Fresh source snapshot `eeddffc051fc0d1b4bd54bd3f1bc9a47f7bfe0a6`, run `47609086305`, artifact `15970093703`, 6246/6246 file checks. All 447 inspected product/test/fixture/build paths equal candidate source bytes. Four frozen authority file SHA-256 values match the execution pins; reverse application of the exact diff recovers all four pre-blobs and SHA-256 values, and all four post-blobs match both source trees. Exact +156/-0 diff: no deleted product lines; only three product tally files and two tests in one test file. No product logic or output branch reads either tally.
- Runtime run `47607718582`, job `145950137923`, event `a609fdf5225612189124b2a33a215434f3d7bcc2`, executor `bd0f8ccbc7c1df9ac02c127a6a54bcc0cdc42916`. Runtime and schema/parse jobs succeeded; compile/drive_apply/noop skipped. Mailbox artifact IDs and ZIP hashes match the preserved bytes: result `15969494940` / `7d5de5bfabfff0232f5dcca1162823c083770f680f1a519c3d2b8a847807da5a` (15/15 file checks); harness log `15970190975` / `1f74bdce5ccefaad4d1951bdb8c458379108364d7a7c1db0525e7c0072954bb5`; wrapper `15969996664` / `0dfa0a5f9b7d42feb3b2b7c0f036f3441ea050fcadd8d9df413ab568303416c2`. Pre/postflight pass; no configure, compile, relink, repair or benchmark; four rows executed, no unexecuted rows.
- Comparator TB229 `15963562544` ZIP `fd29345ead1ec41bd0bd9f1bf85fa5093398568450b484b96a075ab1b19c9789`, 9/9 internal checks. All row identities, exact binary/filter, raw hashes, exit zero, one RUN/OK and one passed receipt per log independently checked. Recomputed the narrow normalizer (CRLF, GoogleTest elapsed milliseconds only) and constructed expected new logs from raw TB229 row 1 by exact name substitution. Every 346-line normalized result equals the independent prediction and stored prediction. No unexpected helper diagnostic appears on these rows.

| Row | Evidence | Recomputed normalized SHA-256 | Wall s (STOP only) |
|---|---|---|---:|
| 1 | Positive owner, normalized equal to TB229/1 | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` | 20.36 |
| 2 | Nonincident chart refusal, normalized equal to TB229/2 | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` | 17.60 |
| 3 | Complete authority pass count, template equal | `1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65` | 67.26 |
| 4 | Graph construction count, template equal | `f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e` | 20.04 |

All four are below the frozen 600 s STOP. No timing attribution: the test windows differ in work and the tally adds cost.

## 2. Count derivations and non-vacuity

Recounted the pinned source sphere OBJ: 98 vertices, 192 distinct-vertex triangles, 288 distinct unoriented edges, two incident faces per edge, all vertices used, Euler characteristic 2. The accepted assembly count contract (`SurfaceCellTracingDisplayTests.cpp:3938–3960`) gives six discs of 958+27 quads and two of 32: Q = 6 × 985 + 64 = 5974. Closed pure-quad sphere E = 2Q = 11948; V = E − Q + 2 = 5976. This is an independent arithmetic derivation from retained topology premises, not a new runtime mesh census.

**Row 3.** `SourceAuthoritativeMeshValidator.cpp:806–824` uses only the call's own points when authorities are empty. With authorities, the complete input checks precede the increment at 832; increment per record at 841 is inside the complete-record loop. Caller face points enter the later compatibility check at 959ff. Validator face loop at 1260–1288 calls the same resolver. The test at `SurfaceCellTracingDisplayTests.cpp:10700–10743` creates the same four points per face and changes the authority list. The off test still supplies the complete record pointer (unlike the off validator call), but the empty-authority branch does not read it, so the count comparison is valid. The test asserts 5974 quads, 5976 records, matching provenance cardinality, available labels, exact counter differences, and all 5974 resolutions in each half.

| Count | Authority on | Authority off |
|---|---:|---:|
| Complete passes | 5974 | 0 |
| Records visited | 5974 × 5976 = 35,700,624 | 0 |
| Resolved quads | 5974 | 5974 |

An early refusal cannot satisfy the resolved total; a per-face-only loop would produce 23,896 record visits, not 35,700,624. The log contains no printed count receipt: the evidence is the exact pinned assertions and successful result. The count excludes unconditional resolver calls and all other validator, AABB-pair, optimizer and projection-cache calls. A total for the entire gate is unknown. The repeated work is proportional to Q × V on this path; it does not prove a dominant fraction of total execution cost.

**Row 4.** `PureQuadCompletion.cpp:3265–3281` constructs a graph each wrapper call; `:2687–2752` checks source binding, availability, support incidence, chart, owner region/sheet, and claimed sets before canonical identity. `SourceChartTransitions.h:630–674` charges a bound build and all face rows after binding, then distinct edge keys after indexing. A bound build alone is not a successful completed graph on arbitrary input. The test at `SurfaceCellTracingDisplayTests.cpp:10754–10814` builds lineages before the windows, requires 5976 accepted owners, checks exact build/row/edge differences, then constructs one graph for chart queries.

| Count | Owner wrapper | Shared lookup control |
|---|---:|---:|
| Bound builds | 5976 | 1 |
| Face-row charge | 5976 × 192 = 1,147,392 | 192 |
| Distinct indexed edge keys | 5976 × 288 = 1,721,088 | 288 |
| Successful queries | 5976 complete owners | chart answers > 0 |

The test would fail if the wrapper stopped constructing per vertex or any owner refused; the one-build control would fail if zero charts answered or graph count differed. It does **not** require every requested chart to answer, nor compare complete owner identities or refusal reasons. The claim that only construction count differs is false; correct the frozen narrative in place while preserving the exact original bytes at the package source. Do not infer a replacement is safe, or that source binding checks (including `matches_source_faces`) cease to repeat when a graph is shared.

## 3. New non-stable review obligations and carried state

- **CA-4 — shared owner equivalence.** Owner: S1 shared-graph definition. Define immutable face/authority/hard-feature binding and lifetime; preserve all canonical identity, support, region/sheet and stitch checks. Compare full results for all vertices and tampered nonincident chart, source/authority mismatch and invalid hard-feature binding. Require all requested queries, exact counts, exact full identity/refusal equality; any mismatch falsifies. No replacement or production flip on lookup-only evidence.
- **CA-5 — tally lifetime.** Both tallies are process-global atomics with relaxed increments. No product reader or semantic branch; positive/negative controls match. That is semantic/diagnostic inertness on the slice, not performance inertness. The per-record atomic adds 35.7M increments to the pinned replay; concurrent production callers can contaminate windows and incur contention. Retain temporarily for an explicitly scoped follow-up count witness only; owner S1 definition and authorized CB must gate or remove the tallies before production/full-gate promotion. Falsifier: uncontrolled window, production hot-path counter activity after retirement, or a semantic dependency. Do not edit product in this review.
- **CA-6 — separate repeated authority preparation.** Owner: separate bounded definition before B9/production flip. Graph sharing does not remove the complete-record loop in the validator; nor does it automatically eliminate repeated source-binding checks. Require an equivalent complete-authority validation and preserved invalid-input refusal before any optimization. Falsifier: claimed work elimination without exact equivalent validation. No total gate count or wall-clock attribution.

DC-1/DC-2 and AA-1/AA-2 retained on pinned scope; AA-3 structural repetition and AA-4 census discharged, shared graph decision remains. CA-1/CA-2 are standing constraints, CA-3 satisfied. B1 owner, B3/R5d production wiring, B4–B7, B8/D5b and AT-4 sizes, B9/HH2 aggregate admission and overflow witness, B10 R5(a) verifier, B7 independent validation, D7 numeric oracle, D11 general input, QR5/route B, bounded precision, hard-feature and isolation-seam scope, degraded producers, Certified-vs-D1/65D, YY5, O53/HH1, GG3, Vase, O50, O41/switch remain carried under existing owners. No new stable event and no runtime regression candidate. No checkpoint exit conjunct satisfied by these counts.

## 4. Selector and acceptance accounting

Rehashed exact TB220 case manifest 1127 rows `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`, byte prefix of TB221 1134 rows `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`; first 491 rows plus header `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`. Independently unioned (binary, filter) identities: TB228 +24, TB229 +2, TB230 +2 relative to TB221. 1215 = 1134 + 81 deferred; projected 1243, not registered. TB220 is last strict accepted gate; TB221 row 1134 silence prediction false, prospective only; CP2 491/491; 67 events / 17 categories / 50 recurrences, debt1, deferred81. TB213 RED retained, production `accepted=false`; no CP3/497/D0/H4/V5 promotion.

## 5. Single successor

```text
NEXT_TURN: M6-CP3-DEFN-P13-SHARED-CHART-GRAPH-OWNER
Owner: runtime-free definition only; S1 shared-graph decision per the frozen sequence.
Authority: Architecture_M6_CP3_TB_REV_230_Chart_Authority_Cost_Census_Independent_Review_20261206.md; TB230 result 15969494940; TB229 AA-3/AA-4; dispatch-component-caller DEFN CA-1/CA-2/CA-3.
Do: define the minimum shared-owner graph contract, input binding/lifetime, full identity and refusal equivalence, and exact structural counts; preserve all owner checks. Decide the temporary tally retirement/gating condition and carry the separate repeated validator preparation cost to its own definition. Freeze one bounded successor with a complete witness, not implementation here.
Falsifiers: any full owner identity/refusal mismatch, acceptance of a nonincident chart or mismatched graph binding, missing required lookup, or graph count differing from the frozen prediction. A successful lookup alone is insufficient.
STOP: missing source binding proof, weakened owner/validator checks, timing attribution, production wiring, selector/gate promotion, hidden TB213 RED, resource/tier decision, unrelated insertion-line work.
Then: S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB220 byte prefix, TB221 and CP2 hashes in §4; no registration. |
| Decisive claims independently re-derived | §1–2: four raw/normalized predictions, package/source and pre/post blobs, fixture topology, exact structural counts and union. |
| Non-vacuity checked | §2: per-face off and all-resolved checks; all owner accepts; shared lookup partial coverage limitation. |
| Prior obligations discharged/carried | §3, CA-1/2/3 and AA-4 census scoped; all remaining owners explicit. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491, TB220 strict 1127/1127, membership 1215. |
| New candidates/obligations recorded | CA-4/5/6 non-stable, tracker updated. No runtime regression or accepted-green loss. |
| ORIENTATION currency line | TB-REV-230, 2026-12-06 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3/§7 updated, §4 no representative witness change, §8 no new recurring stable defect pattern. |
| CHANGELOG | Review entry added. |
| ROADMAP | Review/status updated, no checkpoint transition. |
| Selector manifest | n/a: no selector addition or acceptance. |
| LESSONS | n/a: existing evidence and review duties apply; lesson 170 separation of variables. |
| Consolidation under CLEAN_UP_POLICY | CB270 superseded compile record preserved verbatim in D3, index and live links repaired; retain TB229 comparator and immutable pins. |
| Successor frozen | Only M6-CP3-DEFN-P13-SHARED-CHART-GRAPH-OWNER; falsifiers and STOP in §5. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/benchmark/build edits. |
| review_check.py boundary | Product/test/fixture/build and selector checks PASS; all checked selector hashes equal scratch HEAD. Overall FAIL: historical durable rewrite baseline `8b7299b43` and Git ancestry unavailable in snapshot. Independent comparison with exact snapshot preserves all durable headings and protected policy bytes; append-only ledgers do not shrink. No overall PASS claim. |
| STATUS lifecycle maintained | Entry IN_PROGRESS 2026-12-06T04:36:01Z, first repository-recorded review entry; final beacon only after verified push and cleanup. |
| Pushed to origin, branch in sync | Remote workflow must verify exact changed-path set and push; local scratch is not a remote tracking checkout. Verify remote branch before COMPLETE. |

## Adversarial review (Review Agent)

Verified read-only by a Haiku verifier at HEAD `20a22f5ed`. The closing agent spot-checked the cited line numbers at HEAD `2f2a93f68`.

- **AB-1 (accuracy).** The acceptance of the four pinned rows stands, and so do CA-4 and CA-5. The DEFN errata correction is present (DEFN line 3 and line 60).
- **AB-2 (design; material).**
  - The per-record loop in `resolve_compatible_chart` (`src/validation/SourceAuthoritativeMeshValidator.cpp:839–957`, plus the cross-record `relationOwners` check at `:952–957`) reads only `completePoints`, the authority records and the member `transitionGraph` (header `:345`). It never reads the calling face. Every refusal inside it is therefore a whole-call refusal, identical for any face.
  - The first face-dependent step is `:959–965`, followed by `commonComponents` at `:980` and after.
  - So preparing the authority set once per validator is exactly equivalent, including every refusal. CA-6 is not merely "a separate bounded definition before B9"; this is a concrete exact-equivalence candidate.
- **AB-3 (trajectory and realignment).**
  - The face loop (`:1282`, Q calls) and the AABB pairs (`:1445` via `have_compatible_chart`, header `:508–514`, once per tree hit) each repeat the full loop. That costs at least Q×V per validation, quadratic in output size.
  - The owner-graph rebuild (CA-4) is V_chain × O(F_source log F_source). It grows with source size, not quadratically in output size.
  - Order CA-6 before CA-4. A shared-graph owner removes the smaller term, and only on a test-only path, since the owner wrapper is not production-wired (the chain is switched off). The validator loop runs in production today.
- **AB-4 (tally lifetime; refines CA-5).** The tallies are live in `directional_core` at HEAD (`SourceChartTransitions.h:186–193` and `:640`; `SourceAuthoritativeMeshValidator.h:113–119` and `.cpp:831–841`). Only tests read them (tests `:10718`, `:10768`).
  - Keep them through the CA-6 witness only. The record-visit count is the CA-6 falsifier: the expected value is Q×V before and V after preparation (the derivation belongs to the DEFN).
  - Then a dedicated retirement CB removes or gates both tallies, before the CA-4 work or any promotion.
- **AB-5 (accuracy).** The handoff was 17,302 B, over the 16,000 B limit. It is condensed in this review.
- **Verdict.** TB-REV-230 accepted on pinned scope. Successor realigned to CA-6.

## Realigned NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-AUTHORITY-SET-PREPARATION
Owner: runtime-free definition only; CA-6, realigned ahead of CA-4 by TB-REV-230 AB-2/AB-3.
Authority: Architecture_M6_CP3_TB_REV_230_Chart_Authority_Cost_Census_Independent_Review_20261206.md (incl. AB-1..AB-5); Architecture_M6_CP3_DEFN_P13_Chart_Authority_Cost_Census_20261206.md; TB230 result 15969494940.
Do: define a once-per-validator preparation of the face-independent per-record authority work (SourceAuthoritativeMeshValidator.cpp:839–957) with exact equivalence: identical resolved chart and identical refusal for every call, including tampered/incomplete authority records and relationOwners conflicts. Freeze one exact diff, test-witness, manifest/TSV: (i) full-result equality old-vs-prepared on all 5974 pinned face calls plus refusal controls; (ii) record-visit count from the existing tally drops from the derived Q×V to the derived V on the pinned replay.
Falsifiers: any resolved-chart or refusal mismatch; record-visit count differing from the frozen prediction; any face-dependent check moved into preparation.
STOP: weakened validation, changed refusal semantics, timing attribution, selector/gate promotion, hidden TB213 RED, resource/tier decision, shared-owner-graph work (CA-4), tally retirement in this turn.
Then: CA-6 CB/TB-EXEC/TB-REV -> tally retirement CB (CA-5) + TB/REV -> DEFN SHARED-CHART-GRAPH-OWNER (CA-4) -> CB/TB/REV -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

