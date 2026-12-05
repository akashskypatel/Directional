# M6-CP3-TB-REV-218 — adversarial review of the four-sided disc embedding shape census review (2026-12-03 UTC)

## Situation

This review checks the [TB-REV-218 independent review](Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md) against the raw TB218 receipts and the construction source.

Verdict:
- The acceptance of 1125/1125, and of P1, P2 and P3 as stated, stands.
- The successor name stands.
- The successor's scope was under-specified in four ways that would have produced a wrong or unverifiable fix (AR2–AR6). They are corrected here.
- The balanced-embedding work is split into two independently testable code slices (AR8).
- No product, test, selector, threshold or harness change was made, and nothing was built or run.

## Evidence read

- **Result artifact:** 15780961441. ZIP sha256 `54681eb8e7d77eeb898b4e60e4646f01cfde366b0ea061c3c9e1d30c6dc4d5ab` matched.
- **Raw logs** (copied outside the repo):

  | Log | Bytes | sha256 |
  |---|---|---|
  | `raw/1124.log` | 86,268 | `c6e06e0a…27f9` |
  | `raw/1125.log` | 82,574 | `0de5a74d…b0e8` |
  | `raw/1121.log` | 113,913 | `6c0a2af8…bd17` |

- **Source:**
  - `src/geometry/FourSidedDiscQuadrangulation.cpp:1-53` (family and bound), `:228-338` (`pentagon_triangle`);
  - `src/geometry/QuadAssemblyResourceAdmission.cpp:36-64` (`pentagon_triangle_quads`);
  - tests `tests/SurfaceCellTracingDisplayTests.cpp:3795`, `:8825`, `:8866`.

## Findings

### AR1 — the acceptance holds (verified, no change)

**Layouts.** All six unequal-side layouts read `g=31,1,1,29,1`, `30,1,1,30,1` or `29,1,1,31,1`, with `hg=3 hu=30 hv=30` and `quads=1201`. Regions 2 and 4 are `1x32` grids.

**P1.** All 14 pairs lie in pentagon blocks of dims `1x<h>`, at ring5 ∈ {0,1}. Their own square aspect is 13.25–17.81.

**P2.** The hub-adjacent single quad, `pentagon-2-3` (dims `1x1`), has a square minimum angle of 6.12° in all six discs.

Region-local indices differ per region because the rotations differ, so local 29 in region 0 is not a P1 quad. Every claim was checked per region.

### AR2 — the bulk defect is one block, and its cause is the hub3 geometry, not thin blocks

TB-REV-218 reports P3 only as a pooled "bulk" P5 (21.99°). Per block, the raw logs put the whole bulk defect in `triangle-u-v`.

| Block | Quads per disc | Square min angle (P5 / min) | Square max angle | Square aspect (max) |
|---|---|---|---|---|
| `triangle-u-v` (30×30) | 900 | 20.22° / 5.66° | 176.18° | 1.41 |
| `triangle-g-u` (3×30) | 90 | 46.25° / 45.00° | — | 1.65 |
| `triangle-v-g` (30×3) | 90 | 46.25° / 45.00° | — | 1.65 |

The u-v block values are identical in all six discs. The 176.18° maximum is the `region=0 blocks=all maximumAngleDegrees` line. The logs do not print per-block maximum angles. Placing this maximum at hub3 is the reviewer's derivation from the source below, not a logged fact.

The two 3-thick strips are well shaped. Thin count is therefore not the defect.

**Mechanism** (source `:266-296`):
1. With x = A−1 and y = B−1, the pentagon corners X1 and X5 sit at the far ends of sides D and C, so the glued chord runs close to the square's diagonal.
2. The three triangle spoke ends (`onGlued` at the chord midpoint, `onU` and `onV` near its ends) are then almost collinear.
3. hub3, placed at their centroid, lies almost on the segment `onU`–`onV`.
4. The 900-quad u-v block degenerates toward a triangle with a corner near 180°.

The fix must therefore set the triangle geometry (the chord position and the hub3 placement), not only thicken the pentagon spoke blocks.

### AR3 — the field attribution in TB-REV-218 (and in the D6 wording) overreaches

TB-REV-218's P3 row says to "attribute interior angle/field failure to construction". P3 measures square-space angles only. No cross-field quantity exists in square space, so P3 cannot attribute the field error (TB217 interior median 25.20°).

The same overreach is in definition D6 ("P3 decides whether the interior angle and field failure is construction or lift"). That was Review wording, and it is corrected here.

Field attribution is now the hypothesis **H-field-construction**:
- The region sides are field-traced, so the field is roughly parallel to the square's axes along the boundary.
- In the near-degenerate u-v block, grid lines turn from parallel to a side toward the diagonal near hub3.
- That predicts an interior median error of the observed order, independent of the lift.

**Falsifier:** after the correction, the row 1121 interior field median must fall by the amount the successor definition pre-registers. If it does not, the map or lift (H-map) is reinstated for the field family.

### AR4 — the resource admission is a second copy of the parameter choice

`pentagon_triangle_quads` (`QuadAssemblyResourceAdmission.cpp:36-64`) re-derives the exact quad count from the same hard-coded spokes `(A−1, 1, 1, B−1, 1)`: "hold 2 (A + B) − 3 quads". It reproduces 1201 exactly (121 + 1080).

It is an exact count of the current choice, not an independent bound. TB-REV-218's "retain … resource bound" misses this. A construction change without this function in lockstep would make admission accounting wrong for every unequal-side disc.

**Required:** one shared spoke-parameter selection, consumed by both the construction and the admission (root cause at the shared source). The admission tests are registered, and the existing overflow and fit checks stay in place.

### AR5 — the family's freedom, and the limit of what balancing can do

Header `:31-38` gives three free integers:
- x = g1 (g3 = A − x);
- y = g4 (g2 = B − y);
- g5 (hg = S − g5, where S = (C + D − A − B)/2).

hv and hu are affine in x and y. Every parameter's positivity is an interval condition on x, y or g5. Those intervals are non-empty exactly on the stated domain, so any rule that picks inside them keeps the theorem domain unchanged.

The successor must prove that its rule picks inside the intervals for every in-domain input, not only for the sphere counts.

**Limit:** S = 4 on all six sphere discs, so g5 + hg = 4. Bands of count 1–3 (g5, hg) remain in any member of this family. The definition must make them geometrically narrow (quads near-square), not promise to remove them. Changing the family, or adding irregular vertices, is out of scope and would need a new DEFN.

### AR6 — registered row changes were left unscoped

Changing x, y and g5 changes the per-disc quad count. For example, a balanced choice for `(32,30,35,35)` gives a total different from 1201. It is derivable exactly from the block formula.

The successor must list, by exact search, every inherited expectation that depends on the parameter choice, with an exact derivation for each new value:
- `FourSidedDiscQuadrangulationTests.cpp` (42 construction references);
- the resource admission tests;
- `SurfaceCellTracingDisplayTests.cpp:3795` (7270 faces);
- the 1201/32 premises at `:8825` and `:8866`;
- the layout and premise logic of rows 1124 and 1125.

Row 1125's local-quad join is tied to the TB217 local indices. It is retired or rewritten as a block-level census, not edited to new indices. Rows 1124 and 1125 must keep square and lifted metrics side by side, so that one execution splits the residual between construction and lift.

### AR7 — the lift is measured, and near-neutral on the worst families

| Population | Square | Lifted |
|---|---|---|
| 14 P1 quads, aspect | 13.25–17.81 | 14.64–16.81 |
| 14 P1 quads, longest edge | ratio 12.45–13.64 | size ratio 14.58–15.08 |
| P2 hub quads, minimum angle | 6.12° | 5.46–5.95° |
| All 7270 quads, minimum angle P5 | 23.50° | 18.80° |
| All 7270 quads, minimum angle min | 5.66° | 4.20° |

The lift therefore adds little to the binding defect families, but costs about 4.7° at the global P5. That is the residual candidate TB-REV-220 must re-attribute.

### AR8 — split the work into narrow, independently testable turns

A single "CB-260" would change the construction, the admission and about 80 test references at once, and an exact-certificate failure would surface only in a full 1100-row gate. The work is split as follows:

1. **DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING** (runtime-free). It freezes:
   - the selection rule and the triangle geometry rule;
   - an exact derivation table for all eight sphere discs;
   - two exact diffs;
   - a narrow slice TSV and a full-gate TSV with manifest;
   - numeric predictions.
2. **CB-260:** slice 1 only. The shared parameter selection, construction and admission, plus the disc and admission unit rows, including an exhaustive small-count domain sweep under the exact certificate. Compile-only.
3. **TB-EXEC-219-DISC-SLICE:** only the registered disc and admission rows. STOP on a certificate, count or domain mismatch. No review turn on a PASS.
4. **CB-261:** slice 2 only. The registered sphere chain and census row updates. Compile-only.
5. **TB-EXEC-220:** the full gate.
6. **TB-REV-220:** re-attributes the residual and rebuilds the QR5 owner packet only for the residual.

Later turns are renumbered.

### AR9 — what the successor must pre-register

- Per sphere disc: (x, y, g5), quads and block dims, derived exactly.
- Square-space predictions per block: minimum angle P5, maximum angle, aspect, and the hub-quad angle.
- A lifted prediction for gate rows 1119–1123: direction, plus a numeric bound where derivable.
- The H-field-construction falsifier (AR3).
- That production `accepted=false` may persist. That outcome is recorded, not a STOP.
- No acceptance thresholds, tiers or optimizer changes.

## Carried

- All TB-REV-218 obligations, the owner items and the stable accounting (67/17/50; debt1/deferred81; CP2 491/491) are unchanged.
- CH3 B stays, and QR5 option (i) stays withdrawn.
- 65D stays held. No CP3/497/D0/H4/V5 promotion.

## Turn sequence

1. CB-259 / TB-EXEC-218 / TB-REV-218 — COMPLETE, with adversarial AR1–AR9.
2. **NEXT** `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING`.
3. `M6-CP3-CB-260-P13-FOUR-SIDED-DISC-BALANCED-PARAMETERS` → `M6-CP3-TB-EXEC-219-DISC-SLICE`.
4. `M6-CP3-CB-261-P13-SPHERE-CHAIN-BALANCED-ROW-REGISTRATION` → `M6-CP3-TB-EXEC-220` → `M6-CP3-TB-REV-220` (residual only).
5. Owner route-B decision, if a residual remains.
6. `DEFN-P13-REGION-PAIR-INTERSECTION` → CB-262 → TB-EXEC-221 → TB-REV-221.
7. `DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-263 → TB-EXEC-222 → TB-REV-222.
8. `DEFN-P13-QUAD-LINEAGE` (R5d).
9. `DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; TR5).
10. Hard-feature scope DEFN.
11. Isolation-seam sheet authority.
12. `DEFN-P13-DEGRADED-REGION-PRODUCER` slices.
13. Owner Certified-vs-D1, then the 65D flip DEFN.
14. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
