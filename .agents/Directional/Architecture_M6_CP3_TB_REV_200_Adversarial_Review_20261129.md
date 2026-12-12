# M6-CP3-TB-REV-200 — adversarial review (2026-11-29 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_200_Region_Composition_Independent_Review_20261129.md) accepted TB200 (1051/1051).

The sphere now has its first complete exact witness:
- all 8 regions map injectively to the square;
- 7270 quads have exact, conforming source support;
- every boundary quad vertex equals its A3 breakpoint.

It opened NN3a (no typed refusal when a quad vertex lies strictly inside two image triangles at the same point) and NN4a (enumeration steps not charged to the budget), and froze 65B, `M6-CP3-DEFN-P13-A2B-RECIPROCAL-TRACE-INTERVALS`.

The acceptance, NN3a and NN4a are **upheld**. This review:
- corrects the scope of 65B, which is stale against the current code;
- schedules NN3a and NN4a as real turns instead of a vague "before production" note;
- adds exact assembly predictions for the sphere;
- places the quality question explicitly.

It is runtime-free.

## Evidence

- **TB200 receipts** (rows 1045 and 1050, recorded verbatim):
  - 116 free vertices;
  - maximum denominator 75 bits;
  - regions 1 and 7 print `minTwiceArea=0.000000`. That is a double printed for display; the exact value is positive, as row 1042 proves;
  - quads per region: 1201 in each of six regions and 32 in each of regions 2 and 4, so **7270** in total;
  - 7740 quad vertices counted per region, of which 924 are boundary vertices.
- **A2b already has a `Trace` arc kind** (`GlobalTopologyPlan.h:30–34`).
- `RegionBoundarySchedule` (CB-214) binds every walk occurrence to its span, incidence and orientation.
- Row 1024 proves D7b reversal: ordinal j from one direction lands at the same point as n−j from the other.

## Findings

**OO1 — 65B's premise is stale. It is a certificate over existing products, not a new A2b edge kind.**
- 65B dates from 2026-11-12, when A2b had "no edge kind for a trace seam between two discs" (DEFN-65C §1).
- **What has changed since:**
  - A2b publishes `Trace` arcs;
  - CB-214 binds each occurrence to its span and orientation;
  - D7b fixes reversal;
  - CB-229 proves every boundary quad vertex equals its `breakpoint_source_point`.
- **What 65B still has to certify** is the reciprocal relation that A5 consumes (DESIGN §8: a reciprocal relation; missing, duplicate, conflicting or non-reciprocal relations fail typed). For every span shared by two regions:
  - exactly two occurrences, with opposite orientation;
  - equal counts;
  - the two regions' CB-229 boundary source points identical in reversed order, endpoints included;
  - every span consumed exactly as often as its incidences allow.
- **Where it lives.** A pure function over the A2b plan, the A3 schedule and the CB-229 output. Adding a field to A2b would change published, hashed A2b bytes across the gate and would write into an earlier stage's product (DESIGN §3). The name stays for continuity, but the product is an A4→A5 seam certificate.
- **Typed refusals:**
  - `MissingReciprocalOccurrence`;
  - `DuplicateOccurrence`;
  - `OrientationNotOpposite`;
  - `CountMismatch`;
  - `SeamPointMismatch`, with the span and ordinal.
- **Negative witnesses**, built by tampering the inputs:
  - drop an occurrence;
  - flip an orientation;
  - move one seam point.

  Each must show that the old checks pass and only the new one refuses, for its own reason.

**OO2 — NN3a and NN4a get a scheduled CB, frozen in the same DEFN as 65B.**
- **NN3a.** When a quad vertex lies strictly inside two or more image triangles, refuse it with a typed reason even if the points are identical. A shared edge or vertex stays valid. Witness: a duplicated positive triangle that contains a vertex in its interior.
- **NN4a.**
  - Validate `spanCount` and the ordinal range against the schedule before enumerating.
  - Charge every enumeration and search step to the budget.
  - Witnesses:
    - an inflated `spanCount` must be refused with a typed reason;
    - a budget that runs out mid-location, not at limit 1, must be refused with a typed reason.
- Both are local to `RegionQuadSupport`. Folding them into the seam CB would mix two independent changes, so they get their own CB in the same DEFN, following the earlier pattern of two CBs and one TB.

**OO3 — Assembly predictions for the sphere, frozen now as falsifiers for sphere region construction.**
- Once the 8 regions are assembled through A5/A6, a closed quad mesh must have E = 2F and χ = 2. So the sphere must give:

  | Quantity | Prediction |
  |---|---|
  | F | **7270** |
  | E | **14540** |
  | V | **7272** |

- **Valence census:**
  - **14** valence-3 vertices: the 8 singular cube corners, plus one per irregular pair in the six unequal regions;
  - **6** valence-5 vertices;
  - every other vertex valence 4. This includes the sliver T-node corners, whose sectors sum to four.
- The check is Σ(4 − valence) = 14 − 6 = 8 = 4χ.
- Any difference falsifies the assembly or the A2b/A3 reading.
- The per-region boundary total of 924 must collapse to globally shared seam vertices exactly as OO1 certifies.

**OO4 — Quality is not on the sequence, and it should be.**
- DESIGN §4.9 keeps quality separate from injectivity. A8 measures calibrated quality gates, and missing one gives tier D1, `QualityRelaxed` (§2.1 item 10, §5.2).
- Uniform weights ignore the metric. The tiny image areas in regions 1 and 7, the regions with the most splits (12 and 11), show strong distortion. The sphere witness is therefore expected to be structurally certified at quality tier D1.
- Before anyone claims a quality tier for the sphere row, a census turn must:
  - name the calibrated gates;
  - say whether the existing surface-optimizer stage (Amendment 33) applies after composition.

  This is not blocking for structure.

**Upheld from TB-REV-200:**
- the gate (778 exact and 263 N1 across 1041 inherited rows);
- RC1–RC4 for the pinned sphere;
- NN1 and NN2 accepted;
- NN3 accepted for certified inputs only;
- NN4 accepted for the pinned sizes;
- all carried items (O53, HH1, HH2, GG3, O50, O52, B1, B2, J6, D7, O51);
- stable 67/17/50, debt1/deferred81, CP2 491/491.

## Turn sequence (realigned)

| # | Turn | Scope |
|---|---|---|
| 1 | `M6-CP3-DEFN-P13-A2B-RECIPROCAL-TRACE-INTERVALS` (NEXT, narrowed by OO1 and OO2) | Freeze **CB-230**, the seam reciprocity certificate (OO1), and **CB-231**, the quad support hardening (NN3a and NN4a, OO2), plus one TB-EXEC-201 manifest. Sphere only. |
| 2 | CB-230 → CB-231 → TB-EXEC-201 → TB-REV-201 | — |
| 3 | DEFN four-sided domain completion → CB → TB → REV | O53, HH1, and HH2 (aggregate size and memory refusal). This is the last item before a production caller. |
| 4 | DEFN sphere region construction → CB → TB → REV | The first production caller, building `RegionCellComplex` from CB-229, then A5/A6 assembly. Frozen falsifiers: the OO3 counts (V7272, E14540, F7270), the valence census, and χ = 2. |
| 5 | Sphere quality census (OO4) | Name the A8 gates, state the expected tier, and decide on the optimizer. |
| 6 | Rail/cut corners (GG3) → Vase → 65D (O50) → O41 and the switch | — |

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, changing dispatch or the veto, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | None new. The OO1 staleness comes from the 2026-11-12 plan, which I carried forward unchecked through the TB-REV-196 to TB-REV-199R sequences. It is corrected now. |
| Tracker | 65B re-scoped (OO1). NN3a and NN4a owned by CB-231. OO3 predictions are falsifiers for sphere region construction. OO4 adds a quality census to the sequence. No new stable event. |
| Boundary | Runtime-free. No product, test, selector or gate change. |
