# M6-CP3-TB-REV-204 — successor determination after the owner-decision stop (2026-11-30 UTC)

## Situation

The [TB-REV-204 independent review](Architecture_M6_CP3_TB_REV_204_Sphere_Quality_Census_Independent_Review_20261130.md) accepted TB204 at 1084/1084, for the frozen test gate only. It stopped with the successor UNKNOWN, pending the owner's decision between Certified (D0) and QualityRelaxed (D1). Its two candidate successors (a quality-mechanism DEFN, or 65D) each assume an answer to that decision.

The owner was asked and has not decided. The owner instructed the Review Agent to determine the next steps for the implementation agent.

This record amends the TB-REV-204 successor field only. It does not change the review's acceptance and it does not record a tier decision.

## Determination

**The successor is `M6-CP3-DEFN-P13-SPHERE-QUALITY-DIAGNOSIS`. It is tier-neutral.**

**Why this is not the "implementation turn" the stop forbids.**
- The stop forbids pre-empting the tier decision. This DEFN does not pre-empt it.
- It changes no product code and no dispatch.
- It gathers the evidence the owner needs to decide, and it is useful under either answer:
  - **if Certified:** it localizes what the quality mechanism must fix;
  - **if D1:** it names and measures each item-10 miss, which D1 requires.

**Evidence that motivates it** (TB204, row 1083):
- All 11 implicated faces lie in regions 1 and 7:
  - quad hits 2367 (region 1) and 6338 (region 7);
  - pair hits 2337/2397 and 2338/2397 (region 1); 6154/6269, 6264/6269, 6266/6271 and 6270/6271 (region 7);
  - the opposed normal is 6338 (region 7).
- TB200 identified regions 1 and 7 as the regions most compressed by the uniform-weight φ (RR3).
- The cause is a hypothesis, not established. This DEFN tests it with a falsifier stated in advance.

**65D is split.** Staged resource admission (UU1/HH2) is needed whatever the owner decides, so it becomes its own DEFN before the dispatch DEFN.

## Turn sequence

1. **`M6-CP3-DEFN-P13-SPHERE-QUALITY-DIAGNOSIS` (NEXT).** Tier-neutral. It freezes the tests-only diagnostic CB or CBs and one TB-EXEC-205 manifest.
2. The diagnostic CB or CBs, then TB-EXEC-205, then TB-REV-205. Then the owner's Certified-vs-D1 decision, asked with this evidence.
3. Depends on the owner's answer:
   - **if Certified:** a DEFN for a quality mechanism under the exact injectivity certificate (for example, positive shape-preserving weights in φ), then CB, TB and REV;
   - **if D1:** each item-10 miss is named, and items 1–9 are verified independently inside 65D.
4. **DEFN P13 staged resource admission (UU1/HH2, tier-neutral),** then CB, TB and REV. It needs:
   - a fill-stage admission computed from plan data, before the fill stages allocate;
   - the aggregate admission, before any downstream allocation;
   - the actual `embeds` flag;
   - typed-refusal witnesses.
5. **DEFN 65D per-disc dispatch.** Option-off first, then a TB with timing on the 27 sphere rows, then REV, then the flip. UU3's determinism under repeated processes and thread schedules must be resolved before the flip.
6. O53/HH1 domain completion, then GG3, then Vase, then O50, then O41 and the switch.

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, deciding the tier without the owner, changing dispatch or the veto outside step 5, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Owner decision | Pending. To be asked after TB-REV-205, with the diagnosis evidence. |
| Boundary | Runtime-free. Successor determination only. No product, test, selector or gate change. |
