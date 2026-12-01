# M6-CP3-DEFN-P13-SUMMED-ADMISSION-WITNESS-CORRECTION — definition (DRAFT, 2026-12-01 UTC)

## Authority

- TB-REV-209 adversarial review ZZ1–ZZ6 and its Realignment.
- The TB-REV-209 independent review.
- The TB209 execution report.
- The summed admission DEFN and its manifest.

Base `3a3275b90`. Runtime-free. The TB209 STOP stands. No credit is given retrospectively.

## Frozen

**WC1 — CB-250 (test-only, `tests/SurfaceCellTracingDisplayTests.cpp`).**
- **Row 1095:** on every refusal path, `admitted()` and `admitted_stages()` are asserted equal to independent values immediately before and immediately after the refusing call. The independent values are the test's own stage demands or the empty total.
- **Row 1098:** only its comment changes. It is narrowed to removal detection and the typed stage refusal. Ordering before allocation is a static-review property (`RegionQuadMeshChain.cpp:84/88, 97/101, 116/120`).
- **Row 1097:** no change. It is composition equality only.
- Test names, the TSV (`2753917885…7d7c`, 1098 rows, membership 1179), selectors, the harness and the product are all unchanged. Nothing new is printed.

**WC2 — TB-EXEC-209R.**
- All rows PASS.
- Every raw log equals TB209 artifact `15501335286` under N1/N2 only, with zero tolerance.
- No N3 and no strip-rule count. The rationale is ZZ1/ZZ2: the 334 shared fixture `std::clog` lines (YY5) are part of every sphere row's bytes.

## Mutations each new assertion catches (and the TB209 test did not)

| Path | New assertion | Product mutation now caught |
|---|---|---|
| Fragments budget | count and total before the call (empty, 0) | A constructor that pre-seeds `admitted_` or the count |
| Triangulation budget | `admitted_stages()==1` after the refusal | A refusal that resets the count to 0 while keeping the total. The later out-of-order aggregate is still refused (0 ≠ 2), so the old test passed |
| Out-of-order aggregate | total `==` fragments demand and count `==1` after the refusal | The order check runs after `admitted_` is updated, or an out-of-order refusal increments the count. The old test checked only the reason |
| Aggregate budget | total `==` fragments + triangulation after the refusal | On a refusal the demand is added to `admitted_` but the count is not incremented. The old test checked only the count |
| Fresh out-of-order triangulation | total empty and count 0 after the refusal | An out-of-order call that adds its demand or advances the count before refusing |

## Limitations and what is not covered

- **Ordering before allocation is not tested.** A check moved after a stage's allocation but before `complete()` passes row 1098. Static review is the only evidence (ZZ4); no allocation probe is added.
- **Sphere only.**
- **No new demand terms.** Seam and mesh demand bounds are not added; they are carried to the flip.
- **The 334 unguarded `std::clog` fixture lines (YY5) remain.** The pass rule compares whole logs instead of counting lines.
- **No pipeline caller.** That is the next slice, DISPATCH-OPTION-OFF-CALLER.
- **Tier.** Not decided.

## Review and verification

The Review read the diff in full. On review, the row-1098 comment's line-number citation was replaced with a function reference. The file:line citations stay in the records.

**Independent Haiku verification, syntax only (not compile evidence); all checks reported as PASS:**
- Hashes, sizes and +30/−9 line counts match the frozen diff.
- Only the test file is touched. Blobs `0516e2ac` → `bcbf4c32`.
- Apply and reverse-apply on `58c5c358c`.
- The 9 removed lines are all comments. No assertion is removed or changed, and no name changes. No stream output.
- Every new `EXPECT` compares against independent values: empty, the fragment demand, fragments plus triangulation, and literals. Each of the four refusal paths has total and count checks after the refusal.
- `-fsyntax-only` gives 0 errors, with an unchanged warning set of 24.
- The manifest keeps TSV `27539178…7d7c` unchanged, with 1,098 rows and membership 1,179. The equality rule is N1/N2 only, against TB209 `15501335286`. The TB209 STOP is preserved, with no stale identities.
- No plan identifiers.

**What the Review checked directly:** the diff and manifest SHA-256 values and sizes after copying; the +30/−9 line counts; the blob change `0516e2ac` → `bcbf4c32` and the post-apply SHA-256 `ac824255…ff88`, from a scratch apply on `58c5c358c`.

**Carried items:**
- Ordering before allocation is established by static review only.
- The witnesses cover the sphere only.
- The seam/mesh demand bound is carried to the 65D flip.
- YY5's 334 unguarded clog lines remain.
- The tier is pending.
