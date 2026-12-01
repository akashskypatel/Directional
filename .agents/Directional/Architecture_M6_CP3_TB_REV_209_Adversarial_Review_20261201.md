# M6-CP3-TB-REV-209 — adversarial review (2026-12-01 UTC)

## Situation

The [TB-REV-209 independent review](Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md) is upheld on facts. TB209 ran 1098/1098 PASS. Rows 1–1093 were N1/N2-equal to TB208 (766 exact, 327 N1, zero N2, zero N3) and to TB208R (784 exact, 309 N1, zero N2, zero N3). The STOP is retained, and no gate credit is granted.

The [TB209 execution report](Architecture_M6_CP3_TB209_Summed_Resource_Admission_Execution_Report_20261201.md) is the source for these counts.

## Findings

**ZZ1 — The STOP cause is a manifest prediction error (a Review error), not a product output.**
- Independent analysis of artifacts 15501335286 and 15462494323 shows that the 334 extra lines in rows 1094–1098 are the shared field-aligned pipeline fixture block (SHA `45fde381…ce7a`).
- The same block is the byte-identical 334-line prefix of existing rows 1083, 1085, 1086 and 1087. It also appears contiguously in 94 TB208 rows, for example 380, 393, 644, 669 and 1090.
- The emitters are all unconditional `std::clog` (YY5):
  - `src/authority/FieldTransportAtlas.cpp:643, 789, 799, 813, 908, 917`;
  - `src/geometry/SurfaceCellTracing.cpp:3773, 4697, 4738, 4771, 5173`.
- `RegionQuadMeshChain.cpp` and `QuadAssemblyResourceAdmission.cpp` have no stream output.
- The DEFN predicted "no output beyond GoogleTest records" without accounting for the fixture. The DEFN author drafted that prediction and the Review accepted it. This is a Review error.

**ZZ2 — Precision correction.** The count of 334 holds only under an unstated strip rule. Dropping just the lines that start with `[` leaves 337 lines (SHA `6bd4411a…`), because the "Running main() from" line, the "Note: Google Test filter" line and a blank line also remain. Any output contract must freeze the exact strip rule, or must compare whole logs under N1/N2 instead.

**ZZ3 — Row 1095 defect, confirmed by reading the test** (`tests/SurfaceCellTracingDisplayTests.cpp:5747–5790`).
- The aggregate-budget refusal checks only `admitted_stages()==2`. It does not check `admitted()`.
- The triangulation-budget refusal checks `admitted()` but not `admitted_stages()`.
- The out-of-order aggregate refusal and the out-of-order triangulation refusal check neither.
- So the contract "a refusal leaves the admitted total and count unchanged" is witnessed on only one of the four refusal paths. I agree with TB-REV-209.

**ZZ4 — Row 1098: the DEFN claim that the witness "fails if a check is moved after its stage's allocation" is false.** This is a Review acceptance error. A mutation that calls admit after the stage's allocation but before `complete()` still yields the same refusal and the same `completed` list. The test does detect removal of a check, because the chain then runs on: the stages' own entry checks use the default budget. Ordering is a static property, established by code review at `RegionQuadMeshChain.cpp:84/88`, `97/101` and `116/120`. The claim is downgraded, and no allocation probe is added.

**ZZ5 — Row 1097 is a composition-equality witness.** It shows that the chain composes the same product stages as the test helpers, bit for bit. It is not a correctness, production or pipeline claim. The manifest's broader wording must be narrowed. No test change is needed for this.

**ZZ6 — Trajectory.** CB-248 and CB-249 are structurally sound, and the evidence shows no product defect. The correction is test- and manifest-only, and it is kept separate from the option-off caller, so a red in the corrected gate cannot be confused with a pipeline change. YY5 is reinforced: every sphere-fixture row carries the 334 unguarded clog lines, so every manifest must account for them. YY5 stays after 65D, because gating them rebases every sphere reference. Carried: the seam/mesh demand bound must be in place before the flip; the tier is pending; YY4.

## Realignment

- **Reference.** TB209 result `15501335286` becomes the merged-log reference for rows 1–1098. Its bytes were independently verified, and its STOP came only from the prediction error. No credit is granted retrospectively.
- **Corrected gate (TB-EXEC-209R).** It re-executes all 1098 rows. Membership stays at 1179, with the same TSV identities. Every row's raw log must equal TB209 `15501335286` under N1/N2 only, with zero tolerance. That includes rows 1095 and 1098, because the added assertions print nothing. There is no separate line-count contract. If a strip-rule receipt is reported, it must state the exact rule.
- **CB-250 (test-only, one frozen diff).**
  - Row 1095: every refusal asserts the full `admitted()` value and `admitted_stages()`, equal to their values before the refusal. That covers all four refusal paths.
  - Row 1098: comment and claims are limited to removal detection and typed stage refusal. Test names are kept, because a rename changes the TSV identity; if a rename is ever chosen, the identity change must be frozen explicitly.
  - Manifest wording is corrected for rows 1097 and 1098.
  - No product change.

## Turn sequence

1. **`M6-CP3-DEFN-P13-SUMMED-ADMISSION-WITNESS-CORRECTION` (NEXT).** Freeze CB-250 and the corrected manifest.
2. **CB-250** (test-only, compile-only).
3. **TB-EXEC-209R**, the corrected re-execution against reference `15501335286`.
4. **TB-REV-209R.**
5. **DEFN-P13-DISPATCH-OPTION-OFF-CALLER,** then its CB, TB and REV.
6. **Owner Certified-vs-D1 decision** (before the flip).
7. **65D flip DEFN** (27-row timing, O50 retirement, Amendment-19 flags, tier quality acceptance, seam/mesh demand bound), then CB, TB and REV.
8. **YY5** library-diagnostics DEFN.
9. **O53/HH1 → GG3 → Vase → O50 → O41 and the switch.**

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | TB-REV-209 facts are upheld. The STOP stands, with no gate credit. ZZ1–ZZ6 are recorded; ZZ1 and ZZ4 are Review errors, and ZZ3 is a confirmed test defect. |
| Owner | Certified-vs-D1 pending; not decided here. |
| Boundary | Runtime-free static review. Documentation only: no build, run, product, test, selector or gate change. |
