# M6-CP3 DEFN-P13-SHARED-CHART-GRAPH-OWNER (2026-12-06 UTC)

Runtime-free definition. Base `e06aefccb` (`8c485d109` plus STATUS). This is CA-4 slice A, per [TB-REV-233](Architecture_M6_CP3_TB_REV_233_Validator_Chart_Authority_Once_Per_Call_Independent_Review_20261206.md) AE-2 and AE-4. TB233 result: 15996706533.

**Outcome:** one wrapper + test diff is frozen ([manifest](gates/Architecture_M6_CP3_CB275_TB234_Shared_Chart_Graph_Owner_Exact_Manifest.md)). It adds an optional borrowed graph to `pure_quad_detail::canonical_authoritative_identity` and three tests. No RemeshPipeline call site changes.

## A Contract

- **Signature.** `canonical_authoritative_identity(lineage, sourceFaces, sourceAuthority, sourceHardFeatureEdges, const SourceChartTransitionGraph *callerGraph = nullptr)` (header `PureQuadCompletion.h:773` post). The defaulted fifth parameter leaves every existing call (`RemeshPipeline.cpp:17307`, `:17396`, tests) source-identical and behaviourally identical: a null graph builds one local graph per call, exactly as the pre-image did at `:3269`.
- **Binding.** The hard-feature reference is resolved as in `close_lineage_source_authority_with_graph` (`PureQuadCompletion.cpp:933-935`): the given set, else `empty_hard_feature_edges()`. The caller graph is used only when `callerGraph != nullptr && callerGraph->source_bound() && callerGraph->borrows(&sourceFaces, &sourceAuthority, hardFeatureEdges)` (post `:3273-3275`); otherwise a local graph is built (post `:3277-3278`). This is the existing AE-2 mechanism; no new binding or lifetime contract is introduced. `borrows()` (`SourceChartTransitions.h:272-280`) compares pointer identity of faces, authority and hard-feature set and the tolerance (default 1e-8, the same default the local build uses). Lifetime is the existing one: the caller keeps the borrowed immutable inputs alive and unchanged (header comment; `SourceChartTransitions.h:266-270`).
- **Ignored, not refused.** A graph that does not borrow the inputs is ignored, per AE-2's corrected falsifier.
- **Deviation from the close function, stated.** There a borrowed but not source-bound graph refuses directly (`:942`). Here `source_bound()` is folded into the reuse condition, so such a graph is ignored and a local graph is built. The outcome is the same refusal: `owner_validated_typed_authority_certificate` (`:2687-2697`) still checks `matches_source_faces` and `available()` (which includes `sourceBound_`), so the identity is `{}` either way.
- **Owner checks preserved.** The certificate function is unchanged; every check (source-face match, availability, incidence, canonical chart equality, region/sheet membership, normalized region/sheet sets) runs on whichever graph is selected.

## B Tests and derived counts

Build counts come from `SourceChartTransitionGraph::build()`: the scoped tally is charged only after `sourceBound_ = true` (`SourceChartTransitions.h:668-674`, edges `:708`), once per bound build; faceRows += 192 and distinctEdges += 288 on the sphere (TB230/231 row 4, accepted). TB233 row 4 accepted 5976 builds for 5976 owner calls, so the owner path builds exactly one graph per call and nothing else in it builds. The helper `sphere_chain_vertex_chart_set_lineages` (test `:10805`) builds its own graph before any tally window opens.

1. **`SphereChainOwnerCheckWithASharedChartGraphMatchesThePerCallCheck`** (`:10828`). Per-call identities for all lineages are computed outside the window. In the window: one shared graph on `empty_hard_feature_edges()` (the exact set a null-hard-edge call resolves to), then 5976 calls with `&shared`. Asserts: 5976 lineages; accepted == 5976; per-vertex `identity == perCall[row]` for 5976; boundBuilds == 1, faceRows == 192, distinctEdges == 288. Derivation: 1 shared build + 0 per call (reuse holds: same `F`/authority pointers as the shared graph, same static set).
2. **`SphereChainSharedChartGraphOwnerCheckRefusesANonIncidentChart`** (`:10864`). With `&shared`: vertex 0 accepted; after adding the canonical chart of the first non-containing face, refused with `&shared` and refused per call.
3. **`SphereChainOwnerCheckIgnoresAWrongBindingChartGraph`** (`:10897`). Graph on `kNoHardFeatureEdges` (equal empty set, different address; asserted `!=`). In the window: that graph's build plus 5976 calls with it; per-call comparison runs with the window closed. Asserts: per-vertex valid and equal 5976; boundBuilds == 5977, faceRows == 5977*192, distinctEdges == 5977*288. Derivation: 1 (ignored graph) + 5976 local builds.

Per-call baseline 5976 is TB233 row 4 (unchanged, re-run as row 4).

## C Falsifiers (each breaks a frozen assertion)

- Wrapper ignores a correctly borrowed graph: test 1 tally 5977 ≠ 1.
- Wrapper uses a wrong-binding graph: test 3 tally 1 ≠ 5977. Identity equality alone cannot catch this (the wrong set is also empty), so the tally is the discriminator, stated.
- Shared path changes any identity or acceptance: test 1 equality/accepted < 5976.
- Shared path accepts a nonincident chart: test 2.
- Four-argument semantics drift: rows 1, 2, 4 (re-run on the post blobs).

## D Predictions

Rows 1–8 are TB233's observed normalized hashes; rows 9–11 are template-derived from TB233 `raw/8.log` with controls reproducing rows 3, 4, 5 and 8 (manifest). Membership 1247 → 1250.

## E STOP conditions (CB-275 / TB-EXEC-234)

Any blob/sha mismatch; edit beyond the diff; compile failure (report, do not fix); RemeshPipeline call-site change; weakened check; timing claim; tier/selector promotion; hidden TB213 RED; any row >600 s.

## F Residuals (carried, not addressed)

- CA-5a/CA-6a/CA-6b (hard-feature scope, incl. CA-6b) remain open.
- H (AABB hit count) not derivable; production V has no witness row.
- Aggregate-path reachability: the two production callers sit in `rebuild_aggregate_output_identity_caches`, reached only when `parallelizeComponents` is true (default false, `RemeshPipeline.h:251`); no product entry enables it (AE-3). Their call count is not established.
- The pipeline hoist (one graph per aggregate rebuild at `:17307`/`:17396`) is the next DEFN; this slice wires nothing.
- A source/authority-pointer mismatch control (different `F` object) is not frozen; it exercises the same `borrows()` comparison as the hard-feature control. Unknown: none of the frozen counts.

## G Adversarial self-review

- **Vacuity.** All counts are exact and non-zero; equality is per vertex, not aggregate, and requires validity in test 3.
- **Tally isolation.** Per-call reference calls run with the window closed (tests 1, 3); the lineage helper runs before any window. Graph construction inside `chain_vertex_chart_set_lineage` is not in any window.
- **Static-set identity.** `empty_hard_feature_edges()` is an inline function with a function-local static, one object program-wide, so the test's shared graph and the owner's null-resolved set share an address. If that failed, test 1 would show 5977 and fail loudly, not pass silently.
- **Gaps.** Counts rest on the accepted row 4 premise (one build per owner call) and static reading of `build()`. No runtime in this turn.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-275-P13-SHARED-CHART-GRAPH-OWNER
Owner: compile-only CB; apply the frozen wrapper + test diff exactly (optional borrowed chart graph for canonical_authoritative_identity, three tests).
Authority: Architecture_M6_CP3_DEFN_P13_Shared_Chart_Graph_Owner_20261206.md; gates/Architecture_M6_CP3_CB275_TB234_Shared_Chart_Graph_Owner_Exact_Manifest.md (sha256 78bbac02d5a3496445cd4d407fa1936b635f340168db95d8a9069386d403ee8e); diff 263e68edd32f950d21baa9a73dcb956e050a756216833c453d77a3f88bc19f20.
Do: verify diff sha and pre blobs 0f10a7a1 (PureQuadCompletion.h), 85187c83 (PureQuadCompletion.cpp), 60148947 (test file); apply; verify post blobs ffcb099c, 358817e8, d70e0370 and that only those three files changed; compile directional_compiled_api_tests; no runtime.
STOP: any blob/sha mismatch, edit beyond the diff, compile failure (report, do not fix), RemeshPipeline call-site change, gate hiding TB213 RED, tier decision.
Then: TB-EXEC-234 -> TB-REV-234 -> DEFN pipeline aggregate-identity graph hoist (RemeshPipeline:17307/17396) -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
