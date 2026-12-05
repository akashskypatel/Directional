# CB-237 exact manifest and TB-EXEC-203R contract (2026-11-30 UTC)

Authority:
- [TB-REV-203 adversarial review](../Architecture_M6_CP3_TB_REV_203_Adversarial_Review_20261130.md) TT1–TT3 and SS1 (row-1080 witness is vacuous; CB-237 frozen as an exact diff);
- [TB-REV-203 independent review](../Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md) (accepted TB203 1082/1082 except row 1080);
- [TB203 execution report](../Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md) (result `15337362463`);
- [DEFN A4 production readiness hardening](../Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md) HR3.

CB-237 is Code + Build only, test-only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-237-P13-RESOURCE-OVERFLOW-WITNESS` — row 1080 direct size-only overflow witness, test only

Diff [`Architecture_M6_CP3_CB237_P13_Resource_Overflow_Witness_Exact.diff`](../Architecture_M6_CP3_CB237_P13_Resource_Overflow_Witness_Exact.diff): SHA-256 `bf9f92857d518223eb339baf3f2eb5be6f606d33f44b2210d32eb97dad499701`, 4,103 B, +35/−6. It applies on the CB-236 state (HEAD `b5cdeb2db`, test file `0039db92…fbfc9`).

| Path | Preimage SHA-256 (CB-236 postimage) | Postimage SHA-256 |
|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `0039db92a4d5c3c035337b73f9ce5e8f1aedf30eda991b8de9f1f40e929fbfc9` | `b583f60563b39663a4dd467622a4826e9103c1022741c62900e9a1630d6a1559` |

Content: the body of row 1080 (`QuadAssemblyResourceAdmission.RefusesAnOverflowingSizeProductBeforeAllocating`) changes.
- **New direct case (TT1, TB203-SS1).** It calls `four_sided_disc_resources({k,k,k,k}, true)` with equal sides `k = 2^(digits/2)`. Its preconditions are asserted by the test: `k > 0`, `4k + 2` is representable, `4k` is even, and `k > maximum / k`. It then asserts `CountOverflow`. Only the multiply guard can refuse this case. Without it, the product wraps to 0, the later counts fit, and a demand would be returned.
- **Kept cases.** The boundary-addition case (four sides of `maximum / 4 + 1`), the aggregate case and the conversion case stay. They now use derived operands rather than a hard-coded shift, and their comments are corrected.
- **Scope (TT2).** Through `quadrangulate_four_sided_disc`, the per-side cap of 2^16 keeps `k * k` at most 2^32. On 64-bit platforms the product guard is reachable only by calling the size-only function directly. The witness exercises that unit and does not claim reachability from the quadrangulation entry.

No product, test other than row 1080's body, fixture, CMake or selector change.

Pre- and postimage hashes were computed by applying the diff in a temporary detached worktree at HEAD `b5cdeb2db`, which was then removed. The diff passed `git apply --check` before it was applied. The diff changes 35 lines and deletes 6 (`git diff --numstat`).

## `M6-CP3-TB-EXEC-203R` — artifact-only gate on the CB-237 package

**Inputs:**
- the CB-237 package (CB-236 state beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the **UNCHANGED 1082-row manifest** `gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Full_Gate_Case_Manifest.tsv`, full SHA-256 `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455` (header plus 1082 rows; 1083 lines). Row 1080 identity: `defn-a4-production-readiness:quadassemblyresourceadmission.refusesanoverflowingsizeproductbeforeallocating`, expect `PASS`;
- deferred `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81), so membership is 1163;
- TB-EXEC-203 comparator: result artifact `15337362463` (ZIP sha256 `374a324c971f3277bb207fba82d4650e7e9d0c4a8ab83d2fdeee0031b319a9e3`), from the [TB203 execution report](../Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md).

**Comparisons:**
- All 1082 rows must PASS.
- The 1081 rows other than 1080 must be N1–N3-equal to TB-EXEC-203 result `15337362463`.
- Receipts at rows 1045, 1050, 1056, 1067 and 1072 must be byte-identical.
- Row 1080 must PASS.

**Falsifiers.**
- A failed precondition in the row-1080 witness (`k > 0`, `4k + 2` representable, `4k` even, `k > maximum / k`) means the premise is wrong. STOP.
- A row-1080 refusal that is not `CountOverflow`, or a witness that passes without the multiply guard, means the witness is vacuous. STOP.
- Any other row change means the CB changed behaviour outside its scope. STOP.
- Any non-zero process exit.

**Not allowed.** Any product change; production wiring; changes to A3 counts or breakpoints, corner ownership, sliver deletion, B1 or fallback repair, validator weakening, or dispatch or the veto; CP3/497/D0/H4/V5 promotion; gate credit before TB-REV-203R.

**Verification** (independent Haiku pass, syntax only; this is not compile evidence; TB-REV-203 adv. frozen-successor bullets):
- The diff applies on `b5cdeb2db` and reverse-applies exactly. Its hash, size and line counts match this manifest, and so do the test pre- and postimages.
- There is one hunk, confined to row 1080's test, and the test name is unchanged.
- `-fsyntax-only` gives 0 errors, and the 24 warnings are identical before and after.
- The discrimination argument was re-derived independently: grid branch `:88`, guard `:20`, refusal `:89`. Without the guard, 4k = 2^34, vertices 2^33 + 1 and 2^34 + 2 all fit (`:79–101`).
- The only shift is `digits/2`, and the test asserts all four preconditions.
