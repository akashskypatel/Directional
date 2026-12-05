# M6-CP3-TB-REV-202 — adversarial review (2026-11-29 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md) accepted TB202R (1072/1072). Its OO3 result is exact:

| Quantity | Measured |
|---|---|
| V | 7272 |
| E | 14540 |
| F | 7270 |
| χ | 2 |
| Components | 1 |
| Valences | 3:14, 4:7252, 5:6 |
| Origins per vertex | 1:6816, 2:444, 3:12 |

**The prediction made at TB-REV-200 adv. is confirmed by measurement.** The whole A2a→A4 chain is globally consistent on the sphere.

TB-REV-202 also carried several items:
- **OO4:** 3 self-intersecting-face issues and 1 quad whose normal opposes the source;
- an exact-once origin inventory;
- HH2 and PP1;
- two missing refusal witnesses.

It froze `M6-CP3-DEFN-P13-A4-PRODUCTION-READINESS-HARDENING`.

The acceptance is **upheld**. This review:
- adds one Certified requirement that nothing on the new path has tested;
- classifies OO4 against DESIGN;
- splits the hardening into three narrow CBs.

It is runtime-free.

## Findings

**RR1 — DESIGN §2.1 item 8 (determinism under source-face row enumeration) is untested on the new path.**
- Row 1066 repeats the same input only.
- RA-205 records the lesson: run a source-face row permutation before calling a result deterministic.
- Every new stage keys its data by face. That covers the fragments (`SourceFaceTopologyKey`, orbit), the triangulation, φ, the supports and the assembly.
- **Requirement.** A test-only witness re-runs the sphere pipeline on a permuted F row order and requires the assembled complex to be identical up to canonical identity: same exact vertex points, same quad set, same seam classes.
- A failure is a product defect. It is recorded, not adapted to.

**RR2 — The hardening, mapped to the DESIGN §2.1 items it serves.**
- **Item 5, exactly-once consumption:**
  - **PP1:** the seam inventory is derived independently from the A2b plan's region walks. Witnesses: both schedules omitted, a wrong owner, under-consumption.
  - **Exact-once origin inventory:** every region-local vertex belongs to exactly one global class. Row 1064's totals cannot rule out a duplicate cancelling an omission.
  - **`InconsistentOrientation` witness.**
- **Item 8, determinism:** the RR1 witness.
- **Item 9, global auditable budget (HH2).** One checked admission covers the aggregate size and memory of quadrangulation, embedding, map, support and assembly, checked *before* allocation. Witnesses for `WorkLimitExceeded`, including one that exhausts mid-assembly.

These are three independent concerns, so each gets its own CB (see the turn sequence).

**RR3 — OO4 classified against DESIGN §2.1.**
- Items 1–9 are combinatorial and support conditions.
  - Item 6's "manifoldness" is computed from the materialized incidence, and rows 1063 and 1071 assert it.
  - Geometric self-intersection and normal opposition fall under item 10: "element quality, source-surface approximation … calibrated acceptance criteria".
- **So the sphere witness is structurally sound and expected at tier D1, `QualityRelaxed`, not Certified.**
- The quality census still has to:
  - identify the actual face pairs, separating the projected intra-quad test from the inter-face triangle test (`MeshValidator.h:150–153` and `:421–448`);
  - find which region they lie in;
  - say whether uniform weights cause them. Edge lengths span 54×, from 0.0121 to 0.653, and quad areas about 2100×.
- **A likely architectural follow-up.** A separate quality mechanism that runs under the existing exact injectivity certificate (DESIGN §4.9). Candidates are positive geometric weights in φ, or the existing surface optimizer constrained to keep the certificate. Whether the sphere must reach Certified before 65D is an **owner decision**, to be asked at the census with the evidence in hand.

**RR4 — My closeout slip, and one design note.**
- I approved the TB202 gate's short identity names without checking they were unique. Row 1063 duplicated an identity, which forced CB-233R and TB202R. Every future gate preparation must assert identity uniqueness.
- The design note: N3 rows have grown to 164, 174, 176 and 179. Each is accepted under the existing complete-record rule, but row 179 is new to N3. RR1's witness is the place to test whether the new path is order-sensitive. The legacy N3 rows are pre-existing and carried.

**Upheld from TB-REV-202:**
- the gate (647 exact, 410 N1, 4 N3 across 1061 inherited rows);
- QQ2 and QQ3 discharged for the pinned sphere;
- OO3 accepted;
- every carried item (O53, HH1, GG3, O50, O52, O51, B1, B2, J6, D7);
- stable 67/17/50, debt1/deferred81, CP2 491/491.

## Turn sequence (realigned)

| # | Turn | Scope |
|---|---|---|
| 1 | `M6-CP3-DEFN-P13-A4-PRODUCTION-READINESS-HARDENING` (NEXT, narrowed by RR1–RR2) | Freeze three narrow compile-only CBs and one TB-EXEC-203 manifest. **CB-234:** exactly-once consumption (PP1 inventory, exact-once origins, `InconsistentOrientation` witness). **CB-235:** a test-only source-face row-permutation determinism witness (RR1). **CB-236:** checked aggregate resource admission before allocation, with mid-run `WorkLimitExceeded` witnesses (HH2). Gate identities must be asserted unique. |
| 2 | CB-234 → CB-235 → CB-236 → TB-EXEC-203 → TB-REV-203 | — |
| 3 | DEFN sphere quality census (OO4, RR3) → diagnostic CB → TB → REV | Name the offending face pairs and regions, and the intra- versus inter-face path. Classify under item 10. Ask the owner the Certified-vs-D1 question, with evidence. |
| 4 | DEFN 65D per-disc dispatch → option-off CB → TB → REV → flip | First production caller. |
| 5 | DEFN four-sided domain completion (O53, HH1) → CB → TB → REV | — |
| 6 | Rail/cut corners and chained seams (GG3) → Vase → O50 → O41 and the switch | — |

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, changing dispatch or the veto outside step 4, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | The unchecked uniqueness of gate identities (RR4). |
| Tracker | OO3 confirmed. RR1 adds a determinism obligation, under §2.1 item 8. RR2 maps the hardening onto items 5, 8 and 9. RR3 classifies OO4 under item 10 and adds the owner question at the census. No new stable event. |
| Boundary | Runtime-free. No product, test, selector or gate change. |
