# M6-CP3 DEFN-P13-CHART-AUTHORITY-TALLY-SCOPE (2026-12-06 UTC)

Runtime-free definition. Base `0073a606e`. This is CA-5 slice A, per [TB-REV-231](Architecture_M6_CP3_TB_REV_231_Authority_Set_Preparation_Independent_Review_20261206.md) §5 and AC-1..AC-4. CB-272 source: `148004c31decaf75c2487af7b5be856e894e5805`. TB231 result: 15974525450.

**Outcome:** one exact diff is frozen ([manifest](gates/Architecture_M6_CP3_CB273_TB232_Chart_Authority_Tally_Scope_Exact_Manifest.md)). Line numbers are post-patch unless marked "base".

## A Design

- **The tally records become plain local counter structs.** `SourceChartTransitionBuildTally{boundBuilds, faceRows, distinctEdges}` and `ChartAuthorityResolutionTally{authorityPasses, authorityRecords}` hold `uint64_t` fields. The global `static` atomic instances and their accessors are removed.
- **Each record type has one `thread_local` active pointer, null by default.** The pointers are in the detail namespaces `source_chart_tally_detail` and `chart_authority_tally_detail`. They are read through `active_source_chart_transition_build_tally()` and `active_chart_authority_resolution_tally()`.
- **Each record type has an RAII scope.** `ScopedSourceChartTransitionBuildTally` and `ScopedChartAuthorityResolutionTally` save the previous pointer, install `&tally`, and restore the previous pointer in the destructor. They can be neither copied nor moved. There is no global switch and no change to production options.
- **Build guard** (`SourceChartTransitions.h:671-675`, `:707-709`). After the source binding, a build reads the active pointer once into a local. It increments `boundBuilds` and `faceRows` if the pointer is non-null, and adds `distinctEdges` after the edge index if it is non-null.
- **Pass guard** (`SourceAuthoritativeMeshValidator.cpp:789-810`). Once per pass, after the input check, the pass reads the pointer once and increments `authorityPasses` if non-null. The per-record increment (base `:799`) is removed. Instead, a local `RecordVisitCharge` adds the visited records once, when the pass ends:
  - the loop index moves out of the `for` header (`std::size_t vertex = 0; … for (; vertex < n; ++vertex)`);
  - the charge's destructor adds `vertex + 1` if the pass left during record `vertex` (by return or exception), and `n` if the loop completed;
  - this equals the base's one-per-record-begun count on every path;
  - the charge is declared after all allocations, immediately before the loop, so an exception before the loop charges nothing.

## B Default path (count-only, structural)

| Unit | Default work added (no active scope) |
|---|---|
| per bound build | 1 thread-local pointer read, 2 null tests; 0 counter writes |
| per authority pass | 1 thread-local pointer read, 2 null tests (entry and the charge destructor); 0 counter writes |
| per authority record | **none**: the loop index already existed; it is hoisted, not added; no tally read, test or write |

Compared with base: per pass, one atomic add is removed, and per record, one atomic add is removed. Per AC-3, the guard is at pass and build granularity.

## C Thread safety and lifetime

- **No sharing between threads.** Each thread has its own active pointer, so a thread without its own scope charges nothing. A record is written only by the thread that activated it.
- **Restoration and nesting.** Scopes restore by destructor on every exit, including stack unwinding. They nest LIFO: an inner scope restores the outer one's record.
- **Excluded cases:**
  - ~~moving or ending a scope on another thread, or out of order: prevented by deleted copy and no move;~~ **[TB-REV-232 erratum](Architecture_M6_CP3_TB_REV_232_Chart_Authority_Tally_Scope_Independent_Review_20261206.md):** deleted copy and suppressed move prevent copying/moving the scope object, not manual cross-thread destruction or out-of-order destruction. Destruction on the creating thread in last-in-first-out order is a mandatory precondition. Original frozen execution definition SHA-256 `6f3bd1c6e9d3f530880c367d1b16a6e7f3acde49da75d2ea18057e24044be5fd` remains recoverable at snapshot `bf8767e1e2dabbc669080c0c7e8c79998ee9c3d1`. The exact diff, manifest and runtime pins are unchanged;
  - activating one record on several threads at once: the record is not atomic. This is excluded by contract, and the witness uses one record per thread.
  - a coroutine or fiber that resumes on another thread inside a scope: not used in this library.
- **Record lifetime.** A record must outlive its scope. Every test holds its records as locals of the test body, enclosing the scope.

## D Test windows (same work as before)

Each base window measured read-after minus read-before around a block. Now a scope covers exactly that block: `std::optional<Scoped…>` is constructed with `in_place` where the old "before" read was, and `reset()` where the old "after" read was. The counts read are the record's fields.

| Row | Window(s) | Counts kept |
|---|---|---|
| 3 | the census loop, once with authority and once without | 5974 passes / 35700624 records, and 0 / 0 |
| 4 | the owner loop, then the shared graph and its queries | 5976 / 1147392 / 1721088, and 1 / 192 / 288 |
| 5 | the per-call loop, then prepare plus the prepared loop | 35700624, and 1 / 5976 |

No other code moves into or out of a window. Rows 1, 2 and 6 never read a tally.

## E New witness (row 7, `ChartAuthorityTalliesAreInactiveOutsideScopedOptIn`)

It uses real product operations only: one `SourceChartTransitionGraph` construction plus a chart lookup on all 192 faces, and one per-call `resolve_compatible_chart` for chain quad 0.
1. **Before the scope,** both active pointers are null.
2. **Inside the scopes** for both records, the pointers equal the records. The counts are:
   - builds: 1 / 192 / 288 (one bound build; F = 192; 288 distinct edges, as derived in the census DEFN, where hard edges do not affect the edge index);
   - authority: 1 / 5976. The per-call path prepares once, and every record passes because TB231 row 5 showed 5974 valid per-call resolutions, so the loop completes.
   - The label support (and its graph) is built by the helper before the scope, so it is not charged.
3. **A sibling `std::thread`, joined inside the scope,** sees both pointers null, repeats both operations, gets equal results, and leaves the records unchanged (counts re-asserted after the join).
4. **After the scope,** both pointers are null again. Repeating the operations gives equal results, and the records are unchanged.

## F Mechanical proof: no write outside the guards

A grep for the five counter fields and the two active-pointer functions over `include/` and `src/` finds:
- **Counter writes:** only `SourceChartTransitions.h:673-674` and `:708`, inside `if (tally != nullptr)`, and `SourceAuthoritativeMeshValidator.cpp:791` and `:808`, inside `if (tally != nullptr)`.
- **Active-pointer writes:** only the two scope constructors and destructors (`SourceChartTransitions.h:215`, `:218`; `SourceAuthoritativeMeshValidator.h:140`, `:143`).
- **Other matches:** the field declarations, and an unrelated local `faceRowsByEdge` in `RemeshPipeline.cpp`.

## G Predictions

- Rows 1–6 are normalized-equal to TB231 (the tests are silent, and their windows change but not their output).
- Row 7 comes from the template. Hashes are in the [manifest](gates/Architecture_M6_CP3_CB273_TB232_Chart_Authority_Tally_Scope_Exact_Manifest.md): source TB231 `raw/5.log`; controls reproduce rows 3 and 6.
- Membership goes from 1245 to 1246.

## H Adversarial self-review

- **Vacuity.**
  - Row 7 asserts exact non-zero counts inside the scope, so an inert or no-op guard would fail.
  - It asserts that the scoped results are valid (graph available, resolution valid) before comparing them, so equal-but-empty results cannot pass.
- **Discrimination.**
  - A global toggle, or a single global record, would charge the sibling thread: the counts after the join would exceed 1/5976.
  - A leaked scope would leave a non-null pointer, or would charge the post-scope repeat; both are asserted.
  - A pass guard that still counted per record would give the same totals, so row 7 cannot discriminate it. AC-3 compliance rests on the structural §B and the mechanical §F instead.
- **Proof gaps.**
  - The `RecordVisitCharge` partial-pass arithmetic (a refusal mid-loop) is witnessed only by code reading; no row counts a refused pass.
  - Concurrent use of one record by two threads is excluded by contract, not enforced.
  - The windows in §D are equal by reading; their counts are re-asserted by rows 3–5.
- **Residuals for TB-REV.**
  - Confirm rows 1–6 are normalized-equal and keep their counts.
  - Confirm the grep in §F against the frozen post-images.
  - Confirm that `std::thread` links in `directional_compiled_api_tests`. The test binary already links gtest, and `directional_core` already uses `std::async`.
  - Slice B (the validator count witness) remains the next DEFN.

## I Carried

- B1 (owner).
- B3 wiring.
- B4–B10.
- CA-4.
- CA-6b and CA-6c (slice B).

TB213 RED and the accepted selector are preserved. There is no refusal or semantic change, production wiring, timing claim or tier decision.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-273-P13-CHART-AUTHORITY-TALLY-SCOPE
Owner: compile-only CB; apply the frozen diff exactly (thread-local scoped tallies + scoped windows + scope witness).
Authority: Architecture_M6_CP3_DEFN_P13_Chart_Authority_Tally_Scope_20261206.md; gates/Architecture_M6_CP3_CB273_TB232_Chart_Authority_Tally_Scope_Exact_Manifest.md (sha256 1b5587e33907c31af16e9d29c292d7136f36f8272653b1fc310a43115e01c54b); diff 4fd3cdbc042de2a6ff380a0a3b4aaeca4a9b210c1c9022bb947035f7acce90f8.
Do: verify diff sha and the four pre blobs; apply; verify the four post blobs and that no other path changed; compile directional_compiled_api_tests; no runtime.
STOP: any blob/sha mismatch, any edit beyond the diff, compile failure (report, do not fix), semantic/refusal change, production wiring, gate hiding TB213 RED, tier decision.
Then: TB-EXEC-232 -> TB-REV-232 -> DEFN validator once-per-call witness (CA-6c, slice B) -> CB/TB/REV -> DEFN SHARED-CHART-GRAPH-OWNER (CA-4) -> CB/TB/REV -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Independent verification (Haiku verifier)

The following result was reported by an independent Haiku verifier. The closing agent did not run the verifier.

- All 4 shas match. The diff applies and changes exactly 4 files; the post blobs match; TSV rows 1–6 are byte-equal to TB231.
- There is no off-by-one. The base increment was the first statement in the loop body (base `.cpp:797–799`), so a refusal in record k charged k+1. `RecordVisitCharge` gives k+1 on refusal and n on completion, and the post-loop `relationOwners` refusal charges n in both versions.
- All counter writes are null-guarded (`SourceChartTransitions.h:673–674`, `:708`; `.cpp:791`, `:808`). Active pointers are written only in the scope constructors and destructors. The default path does one TLS read per pass and one per build, with no per-record read.
- The scopes restore the previous pointer and are non-copyable. The `thread_local` objects are function-local statics in inline functions, so there is no ODR issue.
- The row 3–5 windows cover the same code as before. Row 7's assertions and count derivations are correct.
- The row 7 hash was recomputed from TB231 `raw/5.log`, and rows 3 and 6 were reproduced.

Residuals for TB-REV-232:

- (a) Non-movability relies on implicit suppression of the move operations, not on explicitly deleted moves. This is a minor note.
- (b) Row 7's sibling thread reads the shared label support concurrently. That is safe only if its const methods have no `mutable` or lazy state. This is unverified: TB-REV must confirm it by reading the code, and if mutable state exists, it is a test data race and needs a DEFN correction.
- (c) No row counts a pass refused mid-loop; that case rests on the static proof only.
- (d) Row 7 cannot tell a pass-level guard from a per-record guard; AC-3 rests on the mechanical proof.
- (e) `std::thread` linkage still has to be confirmed at compile.

Closing-agent recheck (repository artifacts, not the verifier's run): diff sha256 `4fd3cdbc…`, manifest `1b5587e3…` (both stated in this DEFN) and TSV `357bc4e1…` (stated in the manifest) match. Applying the diff to a temporary index changes 4 files, +226/−60 measured by the closing agent. Pre blobs equal the CB-272 post blobs. TSV lines 1–7 (header and rows 1–6) equal the TB-231 TSV; row 7 is the only new line.

