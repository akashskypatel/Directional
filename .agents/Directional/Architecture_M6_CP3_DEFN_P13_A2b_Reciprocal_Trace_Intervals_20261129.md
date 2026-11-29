# M6-CP3-DEFN-P13-A2B-RECIPROCAL-TRACE-INTERVALS — seam reciprocity and quad support hardening (2026-11-29 UTC)

## Situation

Step 65B, re-scoped by [TB-REV-200 adv.](Architecture_M6_CP3_TB_REV_200_Adversarial_Review_20261129.md) OO1–OO2. A2b already publishes `Trace` arcs, so no new A2b edge kind is needed. What remains is a certificate over existing products, which A5 consumes.

This turn freezes two compile-only CBs and one shared gate, on the sphere only:
- **CB-230:** the seam reciprocity certificate.
- **CB-231:** quad support hardening for NN3a and NN4a.

Runtime-free: nothing was built or run, and no product, test or selector byte changes on the branch. The Opus author hit a rate limit after CB-230 and was resumed. CB-230 was rechecked as final against unchanged origin `7e25c8ae8`.

## RT1 — CB-230: seam reciprocity certificate

A pure function in `SeamReciprocityCertificate.{h,cpp}`. It reads the A2b plan, the A3 `RegionBoundarySchedule`s, `RegionCornerSides` and the CB-229 supports. It writes no earlier-stage object (DESIGN §3).

**What it certifies**, for every span shared by two regions:
- exactly two occurrences, in opposite orientations;
- equal counts;
- identical boundary source points in reversed order, with ordinal j against n−j and endpoints included;
- each span consumed exactly as often as the walks use its arc.

**Review qualification (TB-REV-201):** [PP1](Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md) limits accepted evidence to the pinned sphere. The exact-consumption requirement above remains mandatory; the current implementation does not independently establish expected occurrence completeness for malformed schedules. Prove the premise or harden the certificate before production; no contract weakening.

**Output:** the certified seam pairs.

**Typed refusals:**
- `MissingReciprocalOccurrence`;
- `DuplicateOccurrence`;
- `OrientationNotOpposite`;
- `CountMismatch`;
- `SeamPointMismatch` (with span and ordinal);
- `InputMismatch`.

**Chained spans** use CB-229's side-index convention. A span whose ordinals do not fit inside one logical side is refused with `InputMismatch`. No chain reaches the certificate on the sphere, because regions with rails have no corner sides. Chain support is carried to the rail/cut corner work before Vase.

**Tests:**
- **Every shared sphere span is certified.**
- **The certified seams are exactly the trace arcs that two regions share.** The expected count is computed independently from the A2b plan in test code.
- **Seam points are the span's breakpoints in reversed walk order.** The test calls `breakpoint_source_point` itself.
- **Determinism:** repeated certificates are equal.
- **Receipt:** printed.
- **Each tamper is refused for its own reason:**
  - **Dropped occurrence.**
  - **Flipped orientation.** This flips `alongSpan`, which leaves the arc, count and region total unchanged. The earlier check that "still accepts" it is the accepted supports, passed in unchanged.
  - **Moved seam point.** This edits a support's output and bypasses its own NN2 check. The test asserts the quads are unchanged and exactly one point differs.

## RT2 — CB-231: quad support hardening

Changes are confined to `RegionQuadSupport.{h,cpp}`, plus new tests.

- **NN3a.** A quad vertex lying strictly inside two or more image triangles is refused with a typed reason, even when the canonical points are identical. A position on a shared edge or vertex stays valid.
- **NN4a.** The schedule's `spanCount` and ordinal ranges are validated against the side counts before anything is enumerated. Every enumeration and search step is charged to the budget, and the accounting is documented in the header.

**Tests:**
- **NN3a:** a duplicated positive triangle containing an interior quad vertex is refused, and a position on a shared edge is accepted.
- **NN4a, validation:** an inflated `spanCount` is refused before enumeration.
- **NN4a, budget:** the budget is computed from the charged-step accounting, as walk sides per logical side, plus triangles, plus ⌊Q/2⌋·triangles. The test asserts the refusal happens at quad vertex ⌊Q/2⌋, and that the default limit succeeds.
- **Valid outputs unchanged:** no pre-hardening build exists in this binary. Instead the hardened sphere supports are compared exactly with `quadrangulate_four_sided_disc`'s disc and with an independent location done in test code at every quad vertex. Rows 1047–1051 must also stay N1–N3-equal in TB-EXEC-201.

## RT3 — Frozen successors

The exact identities are in the [exact manifest](gates/Architecture_M6_CP3_CB230_CB231_TB201_Seam_Reciprocity_Exact_Manifest.md).

| CB | Diff | SHA-256 | Size | New gate rows |
|---|---|---|---|---|
| CB-230 | [`…CB230_P13_Seam_Reciprocity_Certificate_Exact.diff`](Architecture_M6_CP3_CB230_P13_Seam_Reciprocity_Certificate_Exact.diff) | `9f4439a78ce3adb2be7481e4352e78bbaf040f57105c4ffef264a14dcee8e412` | 25,271 B, +516/−0 | 1052–1057 |
| CB-231 (on CB-230) | [`…CB231_P13_Quad_Support_Hardening_Exact.diff`](Architecture_M6_CP3_CB231_P13_Quad_Support_Hardening_Exact.diff) | `eb2507364cb2d7b8372d9607635d22b96309c6698203926b7a768cb4be5c0f83` | 15,358 B, +208/−3 | 1058–1061 |

**TB-EXEC-201:**
- All 1061 rows must pass.
- Rows 1–1051 must be N1–N3-equal to TB200, including rows 1047–1051.
- The row 1056 receipt is recorded verbatim.

**Falsifiers:**

| Failing row | What it falsifies |
|---|---|
| 1052–1054 | Seam reciprocity. Record the span. |
| 1057–1060 | A negative witness is vacuous. |
| 1061, or a change in rows 1047–1051 | The hardening changed valid outputs. |

**Authoring and review.** An Opus sub-agent wrote both diffs against RT1 and RT2 with no stop. I reviewed the certificate's independence from A2b, the test-side expected count and breakpoint calls, the tamper witnesses and their stated limits, and the confinement of CB-231.

**Verification** (independent Haiku pass, syntax only; this is not compile evidence):
- Both diffs apply in order on `7e25c8ae8` and reverse-apply in order exactly. Their hashes, sizes and line counts match.
- Every pre- and postimage hash matches the manifest.
- The test hunks only append.
- CB-231's three deleted lines are:
  - one header comment line, expanded into the documentation of charging order and the strict-interior rule;
  - a `find_if` over the indexed entries, replaced by an explicit loop that charges every comparison.

  Both sit at the NN3a site (`InsideSeveralImages`) or the NN4a site (`ScheduleInconsistent` before enumeration, and charged steps).
- `-fsyntax-only` gives 0 errors at every step, and the warning lists of existing files are unchanged.
- `SeamReciprocityCertificate.cpp` has 19 warnings, all from existing headers.
- CMake adds one file. There are no plan identifiers, no production caller, and no double or float.
- The tests:
  - The expected seam count is computed in test code from the A2b `globalTopologyPlan`. The verifier reported this as a mismatch, but the snapshot *is* the A2b plan, so I don't accept it as one.
  - The seam-point test calls `breakpoint_source_point` itself (`:3309`).
  - Every tamper asserts its specific reason (`:3376`, `:3391`, `:3432`, `:3515`, `:3530`, `:3556`).

**Gate manifest:** 1061 rows, SHA-256 `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`. Its header plus rows 1–1051 equal TB200's `3e9630c9…0c39`, and membership is 1142. The comparator is TB200 result `15300512488`.

## Turn sequence

1. CB-230 — NEXT. Compile only.
2. CB-231. Compile only.
3. TB-EXEC-201, then TB-REV-201.
4. DEFN four-sided domain completion (O53, HH1, HH2), then CB, TB and review.
5. DEFN sphere region construction. Falsifiers are the OO3 predictions: V7272, E14540, F7270, 14 valence-3 and 6 valence-5 vertices, χ = 2.
6. Sphere quality census (OO4).
7. Rail/cut corners (GG3, which now includes chained seams) → Vase → 65D → O41 and the switch.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | OO1 is frozen in RT1, and NN3a/NN4a (OO2) in RT2. OO3, OO4, O53, HH1, HH2, GG3 and O50 are carried. Chained seams are added to GG3. |
| Owner questions | None. |
| Boundary | Runtime-free. Definition, frozen diffs and manifest only. |
