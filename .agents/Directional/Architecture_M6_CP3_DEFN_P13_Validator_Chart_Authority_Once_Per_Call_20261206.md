# M6-CP3 DEFN-P13-VALIDATOR-CHART-AUTHORITY-ONCE-PER-CALL (2026-12-06 UTC)

Runtime-free definition. Base `d56cb7267`. This is CA-6c slice B, per [TB-REV-232](Architecture_M6_CP3_TB_REV_232_Chart_Authority_Tally_Scope_Independent_Review_20261206.md) AD-2 and TB-REV-231 AC-4. TB232 result: 15985305987.

**Outcome:** one test-only diff is frozen ([manifest](gates/Architecture_M6_CP3_CB274_TB233_Validator_Chart_Authority_Once_Per_Call_Exact_Manifest.md)). It adds `RegionQuadMeshChain.SphereChainValidatorPreparesAuthorityOnceWithScopedTally` and leaves row 1110 untouched.

## A The test

- It builds the inputs exactly as row 1110 does (`build_sphere_chain_final_validation_inputs`, `sphere_chain_final_validation_options`).
- **Premise asserts:** 5974 quads; 5976 vertex positions, provenance points and chart records; the options point at those same provenance and record vectors.
- It makes one call to `validate_source_authoritative_surface_mesh` inside a `ScopedChartAuthorityResolutionTally` window, and only that call is inside the window.
- After the call it repeats row 1110's assertions verbatim (`tests/…:7284-7298`), then asserts `authorityPasses == 1` and `authorityRecords == 5976`.

## B Derivation of the counts

1. **5976.** The chain mesh has V = 5976 vertices:
   - accepted `CertifiedQuadComplexAssembly.SphereComplexHasThePredictedCountsAndValences` (V = F + 2 = 5974 + 2);
   - TB229 accepted 5976 vertices;
   - TB230 row 3 accepted the 5976 records.

   The builder makes provenance and lineage one per vertex (`:7174-7177`) and requires `vertexChartAuthority.size() == vertexCount` (`:7201-7202`). The test asserts all three sizes explicitly (AD-2).
2. **Prepared branch taken.** The cardinality check (`SourceAuthoritativeMeshValidator.cpp:1229-1231`) holds because records equal vertices. `vertexChartAuthority` is non-null (`:7226`). So the prepare step at `:1296-1300` runs.
3. **Exactly 1 pass.** The authority tally is charged only inside `prepare_chart_authority` (TB232-accepted mechanical proof: `.cpp` `:791` and `:808`). In the validator, the only call to it is `:1298`:
   - the face loop (`:1324`) and the AABB edge checks (`:1486`) call the prepared overloads, which never prepare;
   - the per-call wrapper (`:938-949`) is reachable only from `SurfaceMeshOptimizer` (`.cpp:1102`, `:1170`, `:2608`; `.h:685`), and the validator `.cpp` includes only its own header and never calls the optimizer;
   - the label support's constructor (`:1219`) builds a chart graph, which charges the *build* tally, not the authority tally.

   So exactly one pass occurs, independent of the AABB hit count H.
4. **5976 records.** The pass visits every record when its loop completes. It completes because the prepared set is accepted: a refused set would make every face's chart invalid, and then `localSheetCompatibilityPassed` would be false. That contradicts row 1110's TB220 PASS, which this test re-asserts. So the record count is `count` = 5976.

**Build tally: not scoped.** One validator call constructs the label support's graph and possibly other graphs in callees outside this file (strict topology and helpers), and I have not traced every callee for graph construction. An exact build count is therefore not derived, and the build tally is left out (allowed by the scope).

## C Controls

- **Authority-off path:** 0 passes, so `== 1` fails.
- **Repeated pass** (per face or per edge): passes ≥ 2 and records a multiple of 5976, so both asserts fail.
- **Pass refused mid-set:** records < 5976, and the result is not accepted.

The premise asserts make "1 / 5976" mean one pass over the complete set.

## D Predictions

- Rows 1–7 are TB232's observed normalized hashes (the diff does not touch them).
- Row 8 comes from the TB232 `raw/7.log` template; the controls reproduce rows 3 and 5 (see the manifest).
- Membership goes from 1246 to 1247.

## E Adversarial self-review

- **Vacuity.** The counts are exact and non-zero. The result assertions match row 1110, so a call that failed early (for example on a premise) cannot pass. The window contains only the validator call.
- **Discrimination.** As §C shows, off, repeated and partial passes each break at least one count assertion.
- **Derivation gaps.**
  - "Only `:1298` prepares" rests on a source grep over `src/` and `include/`; no runtime trace confirms it, beyond the count itself.
  - The completion of the pass relies on the accepted row 1110 history and is re-asserted in the same test.
  - The build tally is left out because its count is not derived.
- **Residuals for TB-REV.**
  - Rows 1–7 stay byte-equal.
  - Confirm the new log's silence (no validator output).
  - Confirm that row 1110 is unchanged in the post blob.

## F Carried

- CA-4 (shared owner graph).
- CA-6b (hard-feature scope).
- B1, B3 wiring and B4–B10.

TB213 RED and the accepted selector are preserved. No product change.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-274-P13-VALIDATOR-CHART-AUTHORITY-ONCE-PER-CALL
Owner: compile-only CB; apply the frozen test-only diff exactly (one validator once-per-call witness).
Authority: Architecture_M6_CP3_DEFN_P13_Validator_Chart_Authority_Once_Per_Call_20261206.md; gates/Architecture_M6_CP3_CB274_TB233_Validator_Chart_Authority_Once_Per_Call_Exact_Manifest.md (sha256 81a8822b012b432dabb5d03727ed7b691be5fe690a1d96bc6faefbc906792f98); diff 80c62d329a1c29bd36b5f193856fcd0a9632113b20ef8209a705135672285fc7.
Do: verify diff sha and pre blob 568ec82d; apply; verify post blob 60148947 and that only the test file changed; compile directional_compiled_api_tests; no runtime.
STOP: any blob/sha mismatch, edit beyond the diff, compile failure (report, do not fix), product change, gate hiding TB213 RED, tier decision.
Then: TB-EXEC-233 -> TB-REV-233 -> DEFN SHARED-CHART-GRAPH-OWNER (CA-4) -> CB/TB/REV -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Independent verification (Haiku verifier)

The following result was reported by an independent Haiku verifier. The closing agent did not run the verifier.

- All 4 shas match. The diff changes only the test file (+43/−0), pre blob `568ec82d` → post blob `60148947`. The row 1110 body is unchanged. TSV rows 1–7 are byte-equal to TB232.
- The new test's premise, window, count and row 1110 assertions are present. There is one minor deviation: it omits row 1110's `ASSERT_GT(quads>0)`, which `ASSERT_EQ(5974)` subsumes, so this is not a weakening.
- `prepare_chart_authority` is reached only at validator `.cpp:1298`. The face loop (`:1324`) and the AABB checks (`:1486`) use the prepared overloads. The wrappers are reached only from `SurfaceMeshOptimizer` (`:1102`, `:1170`, `:2608`; `.h:685`), which is outside the validator. Label-support construction (`:1219`) charges only the build tally.
- The row 8 hash was recomputed from TB232 `raw/7.log`, and rows 3 and 5 were reproduced.
- Residuals for TB-REV-233:
  - The silence check did not cover the helpers the validator calls in other directories (`summarize_topology`, `triangulate_faces`, and so on). TB-REV must confirm silence against the retained TB220 row 1110 raw log, which is the same validator call on the same fixture.
  - Rows 1–7 are byte-equal to TB232, as above.
  - The "only at `:1298`" claim rests on static analysis.

Closing-agent recheck (repository artifacts, not the verifier's run): the diff sha `80c62d32…` and manifest sha `81a8822b…` match this DEFN. The diff applied to a temporary index changes 1 file (+43/−0), with pre blob `568ec82d` and post blob `60148947`. TSV lines 1–8 (header and rows 1–7) equal the TB232 TSV.
