# M6-CP3-DEFN-P13-A4-DISC-FILL-TRIANGULATION — partition oracles and region fill triangulation (2026-11-28 UTC)

## Situation

This turn was narrowed by [TB-REV-198 adv.](Architecture_M6_CP3_TB_REV_198_Adversarial_Review_20261128.md) LL2–LL4. It freezes two compile-only CBs and one shared test gate:
- **CB-225** repairs the KK1–KK3 oracles of the accepted CB-223/CB-224 products. It changes tests only.
- **CB-226** adds the exact region triangulation and side binding.

Square positions and the map are left to the composition DEFN (LL4). This turn is runtime-free: nothing was built or run, and no product, test or selector byte changes on the branch.

## TR1 — CB-225: partition, fraction and occurrence oracles (tests only)

The new tests are appended after the existing ones. Rows 1024–1030 are byte-unchanged.

- **KK1 — exact partition.**
  - In each face, every ring edge is split at every ring vertex that lies on it.
  - Every interior directed segment must be used exactly once in each direction across all fragments of all regions.
  - Each edge of the face triangle must be covered exactly once, in the face's orientation.
  - No two ring segments may cross properly.
  - The existing area-sum and simple-ring checks are kept.
- **KK2 — exact fractions.** Every face-piece breakpoint must equal the point computed independently from its scheduled numerator/denominator and its piece ends. At least one checked ordinal must be interior and not the midpoint.
- **KK3 — counted occurrences.**
  - The ring occurrences are compared with the planned walk as counted, directed multisets, with edge pieces included.
  - An edge piece is expected in the face whose source orientation runs along that edge in the walk's direction.
  - Each ring edge on a mesh edge is assigned to the one arc edge piece whose interval contains it. A ring edge held by two pieces fails, and so does a piece that ring edges don't tile exactly.
- **Negative witnesses.** Each runs the same oracle helpers on synthetic inputs and must fail with its specific kind:
  - two copies of a half-face ring, with equal total area, fail on interior incidence;
  - a symmetric warp t → 3t² − 2t³ fails the fraction check;
  - a duplicated occurrence fails the occurrence check.

## TR2 — CB-226: region fill triangulation and side binding (A4)

**Function.** `triangulate_region_fill_domains(plan, baseline, schedules, cornerSides, domains, workLimit)` is a pure function. Per region it returns:
- canonical `ExactSourcePoint` vertices;
- CCW triangles, each with its source face;
- a boundary cycle starting at side 0's start corner.

Each boundary vertex records its logical side, whether it is a corner, and its breakpoint (span and ordinal) if it is one.

**How it builds them.**
- **Breakpoints.** Every A3 breakpoint is inserted once, at its CB-223 point, into the fragment on the region's side of its piece. A breakpoint that coincides with an existing ring vertex is identified with it, not duplicated.
- **Counting convention.** A corner belongs to the side it starts, so side k holds count_k breakpoint vertices.
- **Triangulation.** Exact ear clipping in each face's barycentric plane. An ear must be empty and strictly positive, and fragments are never assumed to be convex.
- **Dividing edges.** Every interior edge whose two ends are boundary vertices on one logical side (a corner counts for both of its sides) is split at its exact midpoint, and the two triangles around it are re-triangulated. The midpoint is a free vertex: an edge point on a mesh edge, otherwise a face point.

**Typed refusals:**
- `NoCornerSides`;
- `InputMismatch`;
- `BreakpointNotOnRegionBoundary`;
- `FragmentNotTriangulable`;
- `BoundaryNotOneCycle`;
- `DividingEdgeOnOneSide`;
- `WorkLimitExceeded`. The work limit is 2^28 exact predicate evaluations per region, with checked size arithmetic.

No doubles, no square positions, no map, and no production caller.

**Guards:**
- **Sphere: every region is an exactly triangulated disc,** checked independently of the builder:
  - V−E+F = 1;
  - every interior edge appears twice, in opposite directions;
  - the boundary forms one cycle in walk order, and its corners and sides match `RegionCornerSides`;
  - every triangle is strictly positive, and the triangles' areas in each face sum to the fragment's area;
  - every breakpoint appears exactly once, in order;
  - no interior edge has both ends on one side.
- **genus_two: every region is refused with `NoCornerSides`.** This is a deviation I accept. The corner-sides product succeeds or fails for the whole plan, and on genus_two it fails with `unsupported-arc-kind` (GG3). A genus region that triangulates would falsify that premise.
- **Determinism:** repeated triangulations are equal.
- **Receipt**, printed and not asserted, per region: triangles, vertices, free interior vertices, splits, and interior edges with both ends on the boundary (same side and different sides).
- **Work limit:** `WorkLimitExceeded` is witnessed with a limit of 1.
- **`DividingEdgeOnOneSide` has no honest negative witness.** Each split removes one such edge and adds none, so the final check is a guard that can't fire. The sphere guard checks the same property independently. I accept this.

## TR3 — Frozen successors

The exact identities are in the [exact manifest](gates/Architecture_M6_CP3_CB225_CB226_TB199_Region_Fill_Triangulation_Exact_Manifest.md).

| CB | Diff | SHA-256 | Size | New gate rows |
|---|---|---|---|---|
| CB-225 | [`…CB225_P13_Fill_Domain_Partition_Oracles_Exact.diff`](Architecture_M6_CP3_CB225_P13_Fill_Domain_Partition_Oracles_Exact.diff) | `27f6f04c8fa2a84b8b06447d8067b4d7068d547bf1f7a0ade36c7f8582dc4d02` | 32,883 B, +669/−0 | 1031–1036 |
| CB-226 (on CB-225) | [`…CB226_P13_Region_Fill_Triangulation_Exact.diff`](Architecture_M6_CP3_CB226_P13_Region_Fill_Triangulation_Exact.diff) | `bf1647c2682e1cc7cb0c1a62828b8b0614ab56bdf97cd493ddae08ca29bc01d2` | 45,871 B, +960/−0 | 1037–1041 |

**Review correction (before freeze).** The first CB-225 draft (`b93ff3a9…847d`) had two negative witnesses that did not prove their intended reason. The warp test only checked that the point was rejected, and the occurrence test only checked that a mismatch string existed. I sent it back for revision:
- the warp witness now shows that the old FD1 checks pass and that only the fraction check rejects it;
- the occurrence oracle now returns a typed kind, and the witness asserts `Multiplicity` with the occurrence's identity and both counts;
- the half-face witness also shows that the old area, simple-ring and CCW checks pass.

CB-226 was regenerated on the revised CB-225. Its product files are byte-identical; only its test-file preimage changed.

**TB-EXEC-199:**
- All 1041 rows must pass.
- Rows 1–1030 must be N1–N3-equal to TB198 result `15281799637`.
- The row 1040 receipt is recorded verbatim.

**Falsifiers:**

| Failing row | What it falsifies |
|---|---|
| 1031 or 1035 | The CB-223/CB-224 product. Record the face, span or arc. |
| 1033 | A measured exact fraction mismatch falsifies the product; a failed witness-reach premise requires independent classification. [TB-REV-199](Architecture_M6_CP3_TB_REV_199_Region_Fill_Triangulation_Independent_Review_20261129.md) identifies genus_two as edge-only at the measured scope and rejects the extra per-fixture face-witness premise. TR1 remains unchanged; historical TB199 stays RED. |
| 1032, 1034 or 1036 | The oracle is vacuous. |
| 1037 | Names its typed refusal or the invariant that broke. |
| 1038, if any genus region triangulates | The GG3 premise. |

**Authoring and review.** An Opus sub-agent wrote both diffs against TR1 and TR2 with no stop. I reviewed the KK1–KK3 coverage, the negative witnesses, the identification of breakpoints with existing vertices, the split rule, the refusals and the two deviations.

**Verification** (independent Haiku pass on the final diffs, syntax only; this is not compile evidence):
- Both diffs apply in order on `1d5616b81` and reverse-apply in order exactly. Their hashes, sizes and line counts match.
- Every pre- and postimage hash matches. The CB-226 product files are identical to the first draft.
- CB-225 has 0 deletions and appends only, so the existing tests are unchanged.
- `-fsyntax-only` gives 0 errors at every step.
- The test file's warning list is unchanged (24 warnings). `RegionFillTriangulation.cpp` has 19 warnings, all from existing headers.
- The CMake change only adds `RegionFillTriangulation.cpp`.
- All 11 test names are as listed. There is no production caller.
- All three negative witnesses assert their intended reason (test file `:1929–1957`, `:2007–2107`, `:2126–2152`).
- The two "A3" mentions in doc comments are DESIGN stage names, which I accept.

**Gate manifest:** 1041 rows, SHA-256 `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`. Its header plus rows 1–1030 equal TB198's `af860db7…d4f2`, and membership is 1122.

**Risks:**
- Ear clipping is greedy. A fragment that defeats the greedy order is refused, not repaired.
- Row 1037 expects the boundary to hold exactly the walk's piece ends plus the interior breakpoints. Any extra boundary vertex makes it fail visibly.

## Turn sequence

1. CB-225 — NEXT. Compile only.
2. CB-226. Compile only.
3. TB-EXEC-199 (valid RED), then TB-REV-199 (test-authority defect adjudicated). Test-only correction `M6-CP3-CB-227-P13-BREAKPOINT-FRACTION-WITNESS` and independent full-gate review required before step 4.
4. DEFN region composition: boundary square positions (LL4), and an exact uniform-weight solve under a work budget (JJ4).
5. DEFN 65B.
6. DEFN four-sided domain completion (O53, HH1, HH2).
7. DEFN sphere region construction.
8. Rail/cut corners → Vase → 65D → O41 and the switch.

Steps 4 to 6 each run CB, then TB, then review.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | KK1–KK3 are owned by CB-225. The LL3 premise and LL4 binding are in CB-226. JJ4, LL4 positions, O53, HH1, HH2, II5 and GG3 are carried. |
| Owner questions | None. |
| Boundary | Runtime-free. Definition, frozen diffs and manifest only. |
