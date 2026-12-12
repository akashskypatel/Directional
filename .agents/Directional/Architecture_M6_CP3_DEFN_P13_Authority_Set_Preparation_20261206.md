# M6-CP3 DEFN-P13-AUTHORITY-SET-PREPARATION (2026-12-06 UTC)

Runtime-free definition. Base `ad6dbff22`. This is CA-6, realigned by [TB-REV-230](Architecture_M6_CP3_TB_REV_230_Chart_Authority_Cost_Census_Independent_Review_20261206.md) AB-2..AB-4. Authority: the [census DEFN](Architecture_M6_CP3_DEFN_P13_Chart_Authority_Cost_Census_20261206.md) and TB230 result 15969494940.

**Outcome:** one exact diff is frozen ([manifest](gates/Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Exact_Manifest.md)). Line numbers are base lines unless marked "post".

## A Design

- **`PreparedChartAuthority`** (header). It records the borrowed `completePoints` and `completeAuthorities` addresses, `accepted`, `authorityIndices`, and one `ChartAuthorityRecordGraph` per record. `ChartAuthorityRecordGraph` is the former function-local `AuthorityGraph`, with the same five fields.
- **`SourcePointLabelSupport::prepare_chart_authority(completePoints, completeAuthorities)`.** This is the base authority pass (`.cpp:826-957`) verbatim:
  - the input check, the tally pass, the per-record loop with its tally, and the `relationOwners` check at `:952-957`;
  - the three relation lambdas move with it;
  - every `return {}` in it yields `accepted == false`;
  - an `available()` guard is added to its input check, so preparation never runs on an unbound support. The per-call path checked `available()` before ever reaching this code, so this adds no refusal there.
- **`scalar_chart_state`.** This is the former `initialize_scalar_state` lambda, now a const member function. Its body is token-identical and it captured only members. Both the authority-off path and preparation use it.
- **`resolve_compatible_chart(points, authorities, prepared)`.** This is the base function with its else-branch replaced:
  - if `!prepared.accepted`, it refuses;
  - otherwise it runs the face loop (`:959-974`) against `prepared`'s indices, graphs and `completePoints`.
  - The precondition (`:668-671`), the off path (`:806-824`) and the tail (`:977` onward) are unchanged.
- **The per-call overload** `resolve_compatible_chart(points, authorities, completePoints, completeAuthorities)` is kept as a thin wrapper:
  - when `authorities` is empty or the precondition fails, it delegates with an empty `PreparedChartAuthority`;
  - otherwise it calls `prepare_chart_authority(...)` and then the prepared overload.
  - **Why it stays:** it is the single implementation path, not a copy. It serves the optimizer's three call sites (`SurfaceMeshOptimizer.cpp:1102`, `:1170`, `:2608`, plus `.h:685`), which are out of this turn's scope, and TB230 row 3's per-call census. If those callers later move to prepared sets, the wrapper can be deleted then; this turn does not decide that.
- **The validator** (`validate_source_authoritative_surface_mesh`) prepares once, after `chartAuthorityCardinalityValid` (post `:1272`), when `vertexChartAuthority != nullptr` and the cardinality is valid. These are exactly the conditions under which the face loop and the edge checks pass non-empty authorities. The face loop and the AABB edge check use the prepared overloads.

**Verified mechanically.** After whitespace normalization and the two renames (`AuthorityGraph` → `ChartAuthorityRecordGraph`, `initialize_scalar_state` → `scalar_chart_state`), plus the `!available()` term, the moved preparation code is token-equal to base `:686-761` + `:826-957`, and `scalar_chart_state` is token-equal to the lambda body.

## B Equivalence (read from the code)

Let W(P, A) be the base per-call result with complete inputs P and A.

1. **Same refusals before the pass.** The base refuses at `:668-671` before the pass, and both new overloads check the same condition first. With authorities empty, both take the same off path.
2. **The pass reads no face.** The base else-branch (`:826-957`) reads only P, A, members (`transitionGraph`, `sourceSupport`, `sourceFaceRows`, `sourceEdgeFaces`, `hardFeatureTopologies`, `sourceFaces`) and the tallies. It never reads `points` or `authorities` (AB-2). Its outcome, refusal or the pair (`authorityIndices`, `graphs`), is therefore a function of (P, A, *this) alone. Preparation computes exactly that, once.
3. **The face loop is unchanged.** The face loop (`:959-974`, which includes the face-dependent identity refusal `points[i] != &(*P)[found]`) and the tail run per call against identical data. `completePoints` there is `prepared.completePoints`, which is P.
4. **All refusals are the same value.** Every refusal is a default-constructed `SourceChartCompatibility`, so identical refusal means equal values.
5. **The validator passes the same inputs.** The base validator passed P = `&provenance` (= `options.vertexProvenance`) and A = `options.vertexChartAuthority` to every face and edge call. The prepared set uses the same P and A under the same non-null and cardinality conditions.

**Lifetime and invalidation.**
- `PreparedChartAuthority` holds addresses and derived data. It is valid only while P, A and the preparing support are alive and unmodified.
- The validator's instance is a local of one validation call. It is built after `options` is fixed and used only within that call, and `options` refers to const data.
- A caller that changes P, A or the support must prepare again. Using a prepared set with a different P is not detected; the contract states this in the header comment.
- ~~`transitionGraph` is a const member, fixed at construction.~~ **TB-REV-231 erratum:** the header declares a non-const public member; the validator constructs a const local `SourcePointLabelSupport` and consumes a const local prepared record. The same alive, unchanged support and inputs remain required. See [independent review](Architecture_M6_CP3_TB_REV_231_Authority_Set_Preparation_Independent_Review_20261206.md) §3. Original frozen text and SHA remain in the CB-272 source package; no witness or refusal contract changes.

**Thread safety.** The prepared set is immutable after construction and read through const references, and the tallies are atomic. Concurrent validations each own their own prepared set.

## C Record-visit counts (existing tally; exact)

| Measured | Before | After | Derivation |
|---|---|---|---|
| Pinned replay: 5974 calls (row 5) | **35700624** (5974 × 5976; TB230 row 3, accepted) | **5976**, with 1 pass | one preparation visits each of V = 5976 records once (the loop completes because the TB230 calls all resolved); prepared calls visit none |
| Row 5's own per-call window | 35700624 | — | the wrapper prepares per call (§A), the same as TB230 row 3 |
| One production validation on the pinned mesh | (Q + H) × V with Q = 5974 face calls and H = the AABB-pair calls | **5976** (V), with 1 pass | one preparation per validation when authority is present |

**BLOCKED:** H, and so the production "before" total, is geometric. It is not pinned by any retained evidence and is not predicted (census DEFN §B). The production "after" value V is exact by code reading, but no row in this slice witnesses it; that is a residual. The optimizer's per-call sites are unchanged and outside these numbers.

## D Witness and controls

- **Row 5, `SphereChainPreparedChartAuthorityResolvesEveryQuadAsThePerCallPass`.** All 5974 quads: per-call against prepared. It compares the full result (component, semantic side, chart faces, point faces) and expects 5974 equal, 5974 resolved, 35700624 records per-call, and 1 pass and 5976 records prepared.
- **Row 6, `SphereChainPreparedChartAuthorityRefusesAsThePerCallPass`.** It uses the first quad that does not touch the last record. The baseline must resolve. Each control must be refused by the per-call path, refused by the prepared path, equal between the two, and refused in preparation where expected.

| Control | Refusal site (base) | Refused in preparation |
|---|---|---|
| unretained record | `:845` `!authority.retained` | yes |
| duplicated chart | `:848-850` `adjacent_find` | yes |
| default hard-rail equivalence | `:917-921` `relation_components` (`firstFrontEdge < 0`) | yes |
| set one record short | `:827` size mismatch | yes |
| face record outside the set | `:961-964` identity (face-dependent) | no (accepted) |

**BLOCKED:** the `relationOwners` owner-count refusal (`:952-957`) has no runtime witness on the pinned sphere. The sphere has no hard rails, so any added equivalence fails `relation_components` (`:719-750`) first, and no relation can have one owner. Its equivalence rests on §B (the check is moved verbatim into preparation and stays whole-set).

## E Adversarial self-review

- **Vacuity.**
  - Row 5 asserts exact equality counts and the resolved total, so an all-refusing prepared path would fail.
  - Every row 6 control asserts that the per-call refusal happens, so it is not vacuous, and the baseline is asserted valid.
- **Discrimination.**
  - The tamper controls differ from the baseline in exactly one record field or size.
  - The outsider control proves the face-dependent identity check still runs per call: preparation accepts, and the call refuses.
  - A preparation that skipped a record check would accept a tampered set, and its `prepared.accepted` assertion would fail.
- **Equivalence gaps.**
  - The `relationOwners` count branch is unwitnessed at runtime (BLOCKED above).
  - Equality is witnessed on one mesh only; the general proof is §B.
  - The edge-check call sites are covered by §B only; no row compares them.
  - Using a prepared set after P or A changes is a caller contract and is not checked.
- **Performance.** The claims are counts only, from the existing tally. No timing is claimed.
- **Residuals for TB-REV.**
  - Rows 1–4 stay normalized-equal.
  - Re-derive the token equality of the moved code.
  - Confirm that the validator's prepare condition matches the old per-call argument conditions exactly.
  - Witness the production after-value V and the accepted validator test at the next full gate.
  - The tallies remain live; their retirement is CA-5.

## F Carried

- B1 (owner).
- B3 wiring.
- B4–B10.
- CA-4 (shared owner graph).
- CA-5 (tally retirement).

TB213 RED and the accepted selector are preserved. There is no refusal-semantics change, selector change or tier decision.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-272-P13-AUTHORITY-SET-PREPARATION
Owner: compile-only CB; apply the frozen diff exactly (prepared vertex chart authority pass + two witness tests).
Authority: Architecture_M6_CP3_DEFN_P13_Authority_Set_Preparation_20261206.md; gates/Architecture_M6_CP3_CB272_TB231_Authority_Set_Preparation_Exact_Manifest.md (sha256 30b29f386c7c8f9e7670111417613d1a2775a7804042bb235ccabe81925aa9c0); diff 4f7afb37f8c9e582697385120dce7c3b9b76d2261cf8c85b8c8477041fb3554b.
Do: verify diff sha and the three pre blobs; apply; verify the three post blobs and that no other path changed; compile directional_compiled_api_tests; no runtime.
STOP: any blob/sha mismatch, any edit beyond the diff, compile failure (report, do not fix), refusal-semantics change, production wiring, gate hiding TB213 RED, tier decision.
Then: TB-EXEC-231 -> TB-REV-231 -> tally retirement CB (CA-5) + TB/REV -> DEFN SHARED-CHART-GRAPH-OWNER (CA-4) -> CB/TB/REV -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Independent verification (Haiku verifier)

The following result was reported by an independent Haiku verifier. The closing agent did not run the verifier.

- All 4 shas match. The diff applies and changes exactly 3 files; the post blobs match; the pre blobs equal the CB-271 post blobs.
- The moved block is token-equal to the base apart from the two renames and the `PreparedChartAuthority` assembly.
- Preconditions are kept. A refused prepared set refuses every call (post `:946–947`). Face-dependent checks stay per call (post `:984`). No divergent path was found.
- The validator prepares under the base conditions (`:1283–1288`) and uses the prepared set at `:1311` and `:1473`. The optimizer's call sites `:1102` and `:1170` use the unchanged wrapper.
- The wrapper keeps TB230 row 3 at 35,700,624. The prepared replay gives 1 pass and 5976 records.
- The row 6 controls trigger the cited refusals.
- Hashes for rows 5 and 6 were recomputed from TB230 `raw/3.log`, and rows 1 and 4 were reproduced.
- Erratum: the DEFN's `:827` and `:961–964` citations are base-file lines; the post-image lines are `:784` and `:984`. This is noted here; the frozen artifacts are not edited.

Residuals carried to TB-REV-231:

- The `relationOwners` branch has no runtime witness (BLOCKED 2).
- The production "before" count is BLOCKED because the AABB hit count H is unknown.
- The production V witness is still unobserved.
- Prepared-set lifetime is a caller contract and is not detected.

Closing-agent recheck (repository artifacts, not the verifier's run): diff sha256 `4f7afb37…`, manifest `30b29f38…`, TSV `11cc2682…` match. Applying the diff to a temporary index changes 3 files, +445/−194 measured by the closing agent (the figure in the earlier CB-270 and CB-271 sections is a different measurement). Post blobs `aaea7724` (header), `f36e9169` (validator .cpp), `d81e4632` (test) are in the manifest; pre blobs `a4bd83c8`, `80aa8741`, `a547dcab` equal the CB-271 post blobs.

