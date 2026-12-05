# M6-CP3-TB-REV-208R — successor determination after the owner-decision stop (2026-12-01 UTC)

## Situation

The [TB-REV-208R immutable replay review](Architecture_M6_CP3_TB_REV_208R_Immutable_Replay_Independent_Review_20261201.md) closed COMPLETE with the successor `UNKNOWN — STOP`. The owner's Certified-vs-D1 decision is still pending, and no exact canonical 65D successor ID was frozen.

The owner has asked the Review Agent to determine the next steps. This record amends only the TB-REV-208R successor field. It does not change the review's acceptance, and it does not record a tier decision.

## Determination

**The successor is `M6-CP3-DEFN-P13-SUMMED-RESOURCE-ADMISSION`. It is tier-neutral and runtime-free.** It is a definition, exact diffs and a manifest only.

**Why this is not pre-emption.**
- The resource bound is independent of the quality tier. It holds under either answer.
- It changes no dispatch, no veto and no φ.
- TB-REV-204 already ordered it before the 65D dispatch DEFN, as its own tier-neutral definition. TB-REV-207 XX4 confirms that the summed admission is still test-only, with no product caller.

**What the DEFN must freeze (AC2, SA3, UU1, HH2).**
- A product-side checked summed admission for the whole component and aggregate path. It covers fill, triangulation, assembly and the admission's own scratch.
- Each admission is computed from plan data in exact integers, before the first dependent allocation.
- A typed refusal, never a partial allocation.
- The actual `embeds` flag.
- Typed-refusal witness tests that fail when the check is removed or moved after an allocation.
- Non-vacuity: every currently green sphere row is admitted, and its outputs are equal to the reference under the zero-tolerance rule of TB-EXEC-209.
- Narrow, compile-only CBs, each independently testable. For example: one CB for the admission computation with unit witnesses, and one for wiring before allocation with ordering and refusal witnesses.
- One TB-EXEC-209 manifest, with RR4 uniqueness asserted, and a zero-tolerance comparison to the TB208 and TB208R reference, except for the new rows.

**Stop conditions.** Stop on any missing bound; on an allocation that cannot be ordered after admission without a dispatch change; on an unexplained comparison change; or on any need to decide the tier.

**Carried items.** YY4 (per-stream capture) is adopted only if that turn makes an authorized harness change; otherwise it stays carried. YY5 (library diagnostics) is carried until after 65D.

**Branch verification.** The TB-REV-208R closeout required final branch verification before COMPLETE. It is verified now: HEAD `deace2b00` equals origin, the working tree is clean, and the stash is intact.

## Turn sequence

1. **`M6-CP3-DEFN-P13-SUMMED-RESOURCE-ADMISSION` (NEXT).** Definition, exact diffs and the TB-EXEC-209 manifest.
2. Its compile-only CBs, then TB-EXEC-209, then TB-REV-209.
3. **The owner's Certified-vs-D1 decision,** at any time. It is required before 65D.
4. **DEFN 65D per-disc dispatch.** Option-off first, then 27-row timing. The flip happens only after independent acceptance.
5. **YY5 library-diagnostics DEFN,** after 65D.
6. **O53/HH1 → GG3 → Vase → O50 → O41 and the switch.**

Not allowed in any of these: deciding the tier; changing dispatch, the veto, or φ weights or solver; granting historical CE4 credit; changing product, test or harness code in this DEFN turn; weakening tests or the validator; changing A3 counts, breakpoints or corner ownership; deleting slivers; repairing B1 or the fallback; or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Owner decision | Pending. Not decided here. |
| Boundary | Documentation only. Successor determination; no product, test, selector, gate or DESIGN change. |
