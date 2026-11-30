# M6-CP3-TB-REV-203 — adversarial review (2026-11-30 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md) accepted TB203 at 1082/1082 except one row. **SS1:** the row-1080 overflow witness is vacuous, because the checked boundary sum of four `1 << 62` sides overflows before the side product is ever reached. TB-REV-203 froze `M6-CP3-CB-237-P13-RESOURCE-OVERFLOW-WITNESS` as prose.

Everything else in TB203 holds:
- The inherited rows show 583 exact, 485 N1 and 4 N3.
- Rows 1016–1019 and 1042–1072 are unchanged, and all five receipts are byte-identical.
- OO3 is unchanged.
- The row-1078 permutation passes.

SS1 and the acceptance are **upheld**.

This review freezes CB-237 as an exact diff, because the implementation agent receives exact diffs only. It also adds two scope notes. It is runtime-free.

## Findings

**TT1 — CB-237 frozen as an exact diff.** It is tests-only and confined to row 1080's body.

- **The new direct case.** It calls the size-only function with equal sides k = 2^(digits/2) (`four_sided_disc_resources({k,k,k,k}, true)`). The test asserts its own preconditions:
  - k > 0;
  - 4k + 2 is representable;
  - 4k is even;
  - k > max/k, so the product does not fit.

  It then asserts `CountOverflow`.
- **Why this discriminates the multiply guard** (`QuadAssemblyResourceAdmission.cpp`):
  - The checked add succeeds (`:79–85`), and equal sides take the grid branch, which calls `multiply(k, k)` (`:87–88`).
  - With the guard, the product refuses at `:89`.
  - Without it, the product wraps to 0. The later counts then fit: vertices 2k + 1 (`:100`), exact numbers 4k + 2 (`:101`). So the function would return a demand (`:26–29`), and the test would fail.
- **The kept cases.** The boundary-addition, aggregate and conversion cases stay. They now use the derived `maximum/4 + 1` instead of a hard-coded shift, with corrected comments.
- **Verification:** see §Frozen successor.

**TT2 — Scope note on reachability.** Through the quadrangulation entry, the per-side cap of 2^16 makes k·k at most 2^32. So on 64-bit platforms the product guard is reachable only by calling the size-only function directly, or on narrower widths. The witness exercises exactly that function, which is the intended unit. It does not claim reachability from `quadrangulate_four_sided_disc`.

**TT3 — Two obligations carried to 65D.**
- **The aggregate admission has no pipeline caller.** Its test admits records that already exist, so it does not yet demonstrate a production-wide admission before allocation. The first 65D caller must run the aggregate admission before any dependent allocation (HH2 is not yet discharged).
- **TB203's wall-time sum rose by 62%** on runners whose timing is uncontrolled. No regression is attributed. 65D will add the new path to 27 sphere rows, so its TB should record per-row timing for those rows.

**Upheld from TB-REV-203:**
- HR1 and HR2 are accepted for the pinned witnesses.
- HR3 is accepted except SS1, which CB-237 closes pending its gate.
- RR4 identity uniqueness is verified.
- OO4/RR3 is open: the census is next, then the owner's Certified-vs-D1 question.
- Carried items: the GG3 latent chained-span conflict, O53, HH1, O50, O52, O51, D7, B1, B2, J6.
- Stable 67/17/50, debt1/deferred81, CP2 491/491.

## Frozen successor

- **CB-237:** [`Architecture_M6_CP3_CB237_P13_Resource_Overflow_Witness_Exact.diff`](Architecture_M6_CP3_CB237_P13_Resource_Overflow_Witness_Exact.diff).
  - SHA-256 `bf9f92857d518223eb339baf3f2eb5be6f606d33f44b2210d32eb97dad499701`, 4,103 B, +35/−6.
  - Test file `0039db92…fbfc9` → `b583f605…1559`.
  - [Exact manifest](gates/Architecture_M6_CP3_CB237_TB203R_Resource_Overflow_Witness_Exact_Manifest.md).
- **TB-EXEC-203R:**
  - the unchanged 1082-row TSV (`4ee8019f…c455`) and membership 1163;
  - every row other than 1080 N1–N3-equal to TB203;
  - the receipts byte-identical;
  - row 1080 PASS.
- **Verification** (independent Haiku pass, syntax only; this is not compile evidence):
  - The diff applies on `b5cdeb2db` and reverse-applies exactly. Its hash, size and line counts match, and so do the test pre- and postimages.
  - There is one hunk, confined to row 1080's test, and the test name is unchanged.
  - `-fsyntax-only` gives 0 errors, and the 24 warnings are identical before and after.
  - The verifier re-derived the discrimination argument independently and confirmed it: grid branch `:88`, guard `:20`, refusal `:89`, and without the guard 4k = 2^34, vertices 2^33 + 1 and 2^34 + 2 all fit (`:79–101`).
  - The only shift is `digits/2`, and the test asserts all four preconditions.

## Turn sequence

1. `M6-CP3-CB-237-P13-RESOURCE-OVERFLOW-WITNESS` (NEXT). Compile only.
2. TB-EXEC-203R, then TB-REV-203R.
3. DEFN sphere quality census (OO4/RR3), then a diagnostic CB, TB and review.
   - It finds the offending face pairs and regions, and whether the intra-face or the inter-face check reported them.
   - It classifies them under §2.1 item 10.
   - It asks the owner the Certified-vs-D1 question.
4. DEFN 65D per-disc dispatch, built option-off first, then a separate flip.
   - It must run the aggregate admission before allocation (TT3).
   - It must record per-row timing on the 27 sphere rows.
5. DEFN four-sided domain completion (O53, HH1), then CB, TB and review.
6. GG3 (rail/cut corners, chained seams, chained-span consumption) → Vase → O50 → O41 and the switch.

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, changing dispatch or the veto outside step 4, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | None new. My HR3 brief asked for "side counts near the cap" without excluding a sum overflow. TT1 corrects the witness. |
| Tracker | SS1 → CB-237. TT2 scope note. TT3 adds the aggregate admission caller and timing obligation to 65D. No new stable event. |
| Boundary | Runtime-free. The diff and manifest are frozen; no product, test, selector or gate change on the branch. |
