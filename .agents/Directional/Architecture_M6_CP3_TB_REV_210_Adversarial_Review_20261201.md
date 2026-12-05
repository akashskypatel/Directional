# M6-CP3-TB-REV-210 — adversarial review (2026-12-01 UTC)

Reviews the [TB-REV-210 independent review](Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md). Runtime-free. No product, test, selector or TSV bytes change.

## AC1 — Gate acceptance: concur
- CB-251 is commit `2bf74c913`. It contains exactly the five frozen files: `QuadAssemblyResourceAdmission.h` `d040f79b`, `RegionQuadMeshChain.h` `cc528e00`, `QuadAssemblyResourceAdmission.cpp` `edd5f5d0`, `RegionQuadMeshChain.cpp` `c5247958`, and the tests at `9eaeed46`. All eight compile targets pass (run `46739656991`).
- TB210 (`15541791880`): all 1102 rows PASS. The inherited rows 1–1098 match TB209R `15512851985` with the same split as before (645 exact, 453 equal after N1 only). Rows 1099–1102 equal the logs of rows 1094 and 1097 after N1, with only the test name changed. That confirms the DEFN's output prediction, including one 334-line fixture block per row. Membership is 1183.
- No other product, test, TSV, policy or DESIGN change was made.

## AC2 — TB-REV-210's correction to the demand derivation: concur, with a caveat
- CB-251 says the mesh conversion holds "5 transient rationals per evaluation". TB-REV-210 shows that is not a peak: up to 16 values can be live during one evaluation.
- It still accepts the unchanged demand, by a lifetime argument:
  - the admission is cumulative and never released;
  - the seam scratch is freed before the mesh is evaluated;
  - any successful assembly has C ≥ 4 and O ≥ 4, which leaves at least 33 spare exact-number slots.
- I agree. The caveat: the bound now rests on a cross-stage lifetime argument that no test witnesses. The product comment at `QuadAssemblyResourceAdmission.cpp` (`seam_mesh_resources`, "5 rationals") is now wrong. TB-REV-210 deferred fixing it to "the next authorized CB", which would mix it into caller work. **Ruling:** fix that comment as a separately listed comment-only hunk in the first CB of the caller DEFN (the option/outcome type CB), and point it at the TB-REV-210 lifetime derivation. No arithmetic or budget change.
- The AB3 correction is accepted: the fragment-shape scratch is up to 3P records and 2P exact numbers, allocated before the first check but linear in the plan already in memory. HH2's production-wide preflight obligation remains open.

## AC3 — Realignment: the caller DEFN must resolve dispatch granularity and outcome typing against DESIGN §5.2/§6.5
- DESIGN §6.5 (`DESIGN.md:364–370`) defines a producer as having three outcomes:
  - NotApplicable: the next declared producer may be tried;
  - Produced: commit this result;
  - Rejected: stop; generic substitution is forbidden.
- Degradation is a disposition-stage decision. §5.2 (`:251–252`) applies it **to that region only**: D2 uses a separately declared degraded producer, and D3 omits the region and turns its rails into boundary loops. TODO `:625` defines 65D as *per-disc* dispatch with typed declines. The source-region producers and the veto remain until that dispatch exists.
- `build_region_quad_mesh` is all-or-nothing per component. Any stage failure carries a `region`, but no product of any other region survives. A component-level "decline → existing traced route" would therefore do one of two things, both forbidden:
  - substitute a generic producer for a strict `Rejected`;
  - degrade regions that did not fail.
- The frozen NEXT_TURN ("component-path caller with typed declines", "option-on replacement versus parallel record") leaves this open. If the DEFN does not answer it, the 65D flip becomes a semantic change rather than a change of default.
- **Required of the caller DEFN, before it freezes any CB:**
  1. **An outcome table**, with citations. Map every `RegionQuadChainFailure` stage and reason, and every admission refusal, to NotApplicable or Rejected under §6.5. For each, give the §5.2 disposition (D2 or D3) at region granularity, and name the declared degraded producer for D2. Budget exhaustion is an input to disposition (DESIGN `:847`), not a silent fallback.
  2. **Option-on output:** it replaces the component's output under the declared dispatch. It is not a parallel record. This keeps the flip a change of default only.
  3. **If region-only disposition cannot be met by the current all-or-nothing chain,** freeze a separate preceding CB in which the chain reports per-region outcomes. Keep the three products and the four admission stages unchanged, and keep every existing row equal under N1/N2. If even that is impossible without a new seam or assembly authority, STOP and return to Review.
- **CB split (refines AB4):**
  - (i) the default-off option, the typed outcome/decline type, and the AC2 comment hunk. No caller.
  - (ii) per-region outcome reporting from the chain, only if item 3 requires it.
  - (iii) the component-path caller.
  Each CB compiles alone and has its own TB rows or equality evidence.

## AC4 — Carried
- Admission ordering is established by static review only.
- Witnesses cover the pinned sphere only.
- YY4 and YY5 (the 334 diagnostics) remain open, as do WW2, OO4/RR3, O50, O53/HH1, GG3, Vase and O41/switch.
- The owner's Certified-vs-D1 decision is needed before the flip.
- Still awaiting the owner: confirmation of the ORIENTATION move and the REVIEW_TURN_POLICY §3.1 wording.
- No tier decision, and no CP3/497/D0/H4/V5 promotion.

## Turn sequence
1. `M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER` — **NEXT**. Runtime-free. Covers the AC3 outcome table and the CB split, and freezes the exact diffs and the TB manifest.
2. CB (i), option and outcome type, compile-only. Then its TB if new rows are added, otherwise covered by the next TB.
3. CB (ii), per-region outcomes, only if required. Compile-only.
4. CB (iii), the caller, compile-only. Then TB-EXEC: option-off equal on every row, plus option-on product-path witnesses. Then TB-REV.
5. The owner's Certified-vs-D1 decision, then the 65D flip DEFN (27-row timing, O50 retirement, Amendment-19 flags, tier quality acceptance), then its CB, TB and REV.
6. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
