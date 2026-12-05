# M6-CP3-TB-REV-196 — adversarial review (2026-11-28 UTC)

## Situation

The [independent review](Architecture_M6_CP3_TB_REV_196_Four_Sided_Disc_Independent_Review_20261128.md) accepted the 1019-row test gate and the isolated UC4 construction on its stated domain. It opened HH1 (row 1016 checks only aggregate counts) and HH2 (no allocation bound at the 2^16 side cap), and froze `M6-CP3-DEFN-P13-A4-DISC-EMBEDDING`.

The acceptance, HH1 and HH2 are **upheld**. This review finds four further issues:
- the UC4 domain rejects inputs that can be filled at the UC2 minimum (my error);
- the embedding definition has no source-side domain to embed into;
- which stage owns interior vertex placement is unresolved;
- 65B is out of sequence (my error).

The successor is kept, but narrowed, and the turn sequence is realigned. This review is runtime-free.

## Evidence

- Source HEAD `df1fe2190`. Two Haiku agents worked read-only, using scratch Python under `python3 -I` in a `CLAUDE_` scratch directory that has since been deleted. Nothing was built or run.
- Domain census:
  - The predicate is `fits()` at `src/geometry/FourSidedDiscQuadrangulation.cpp:146–151`, with rotations at `:268–273`. The census reproduced 5000 / 100 / 2200 / 2700.
  - An independent structural checker rejected all four tamper cases (flipped quad, dropped quad, duplicated vertex, wrong side lengths).
- Code census:
  - `ConformityBreakpointLocation` (`GlobalConformityPlan.h:66`) and `breakpoint_locations` (`GlobalConformityBaseline.h:254–258`) publish exact rational breakpoint positions per span.
  - `GlobalTopologyRegion` (`GlobalTopologyPlan.h:75–84`) holds only the boundary walk and `(SourceFaceTopologyKey, orbit)` fragment keys.
  - No code finds the surface point at a given arc parameter.
  - No Tutte or convex-combination embedding code exists.
  - `RegionCellComplex` and `DegradationCertificate` do not exist in code.

## Findings

**II1 — The UC4 domain rejects inputs that can be filled at the UC2 minimum (my error in the unequal-side DEFN UC4).**
- **Witness.** (2,2,3,3) has a six-quad disc with boundary c0,b1,c1,r1,c2,t1,t2,c3,l1,l2, interior p (valence 5) and q (valence 3), and quads (l2,c0,b1,p), (b1,c1,r1,p), (r1,c2,t1,p), (t2,c3,l1,q), (p,t1,t2,q), (l1,l2,p,q). The independent checker passes it: V12/E17/F6, χ = 1, corners valence 2, sides valence 3.
- **No rotation of (2,2,3,3) satisfies UC4.**
- **Padding.** Adding a strip along one side grows its two neighbours by 1. All 8 rotations and reflections of the witness, padded with sides ≤ 10, reach **256 outside-domain tuples**. All 896 padded meshes pass the checker.
- **Cause.** The layout needs both blocks between the two interior hubs to be at least one quad wide (`g5 ≥ 1`, `hg ≥ 1`, so `S ≥ 2`). That excludes the edge-adjacent dipole, which is the smallest valence-3/valence-5 pair. The DEFN's "requires |a−c| + |b−d| ≥ 4" was recorded as a property of the family, but it was never checked against UC2's own fillable set.
- **Holonomy.** One dipole whose hubs are separated by the lattice vector (x, y) shifts the boundary by (x+y, y−x), up to orientation. So any even-total difference can be produced by two irregular vertices as far as holonomy goes. Only whether the pair fits inside the region can block it. This condition is necessary, not sufficient.
- **Size of the gap.** The outside histogram by |Δ| = |c−a| + |d−b| is:

  | \|Δ\| | 2 | 4 | 6 | 8 | 10 | 12 | 14 | 16 | 18 |
  |---|---|---|---|---|---|---|---|---|---|
  | Tuples | 644 | 328 | 452 | 496 | 404 | 228 | 108 | 36 | 4 |

  Of the 2700:
  - 244 are proven impossible by UC3;
  - 256 are proven fillable here;
  - **2200 are undecided**, for example (1,2,2,3) and (1,2,3,4), most with a unit side.
- **Consequence.**
  - |Δ| = 2 is the difference A3's minimum parity correction most plausibly produces.
  - A refused region is `Rejected`. No D2 degraded producer exists, so it goes to D3, which omits the region and turns its rails into boundary loops.
  - The sphere is unaffected: all eight regions are in the domain.
  - The domain must be completed before any non-sphere or production caller.
- **Remedy.** A domain-completion DEFN that decides every tuple in a box: a constructive witness, or an impossibility proof under the UC3 boundary rule. The UC2 minimum then applies per tuple. HH1's per-tuple oracle must be that independent classification, never the producer's predicate.

**II2 — The embedding definition has no source-side domain.**
- A4D2 (DEFN-65C §2) freezes three parts. Part 3 is the fill domain: the disc's A2a′ fragments as exact source-attached polygons. It is unbuilt.
- A surface embedding needs a map from the region's own surface patch, cut along its arcs, with A3 breakpoints inserted, onto the same target polygon as the quad disc. It also needs point location back to an `ExactSourcePoint`. Neither exists.
- TB-REV-196's successor asks for "a local injective embedding contract on its certified region" plus a bounded CB. A single CB cannot honestly cover all of that.
- **Split:**
  1. disc-in-polygon embedding: pure, with no surface;
  2. the fill-domain product;
  3. composition into per-vertex source support.

**II3 — Placement ownership is unresolved.**
- DESIGN §3 has A4 publish `RegionCellComplex`, cells that conform to the plan, and A7 publish geometry, exact source support for every vertex, from A0 and A6.
- §4.9 and §16.2 put the injective barycentric route in A4.
- The embedding DEFN must state:
  - which product carries interior vertex support;
  - what A7 recomputes, if anything.

  That rules out a second writer (RA-209).

**II4 — The embedding theorem's premises and arithmetic must be explicit.**
- **Which theorem.** Tutte/Floater injectivity holds for the *exact* solution of a convex-combination system with a convex boundary. Floater (2003) covers triangulations. Gortler–Gotsman–Thurston (2006) cover polygonal meshes.
- **Boundary.** It is only weakly convex, because side vertices lie on straight segments. The premises must therefore be checked, not assumed:
  - the four corners are strictly convex;
  - every interior vertex is a strict convex combination of its neighbours;
  - no interior edge joins two vertices of the same side.
- **The last premise is not implied by the boundary rule.** A same-side chord encloses a sub-disc with two convex corners, which interior valence-3 vertices can balance.
- **Arithmetic.** An exact rational solve on the sphere regions (~1,100 interior vertices) risks unbounded bit growth. A floating-point solve keeps no guarantee unless an exact orientation check follows it, with a typed refusal routed per §5.2.
- The DEFN must choose one and justify it.

**II5 — 65B is out of sequence (my error).**
- DEFN-65C §1: 65B (A2b reciprocal trace intervals) is "needed before any produced disc can be accepted" on the sphere.
- My TB-REV-195 sequence put it after the Vase row.
- It now precedes sphere region construction.

**Upheld from TB-REV-196:**
- the gate (1019/1019), the 1015 N1-equal comparisons and the guard non-vacuity;
- the pentagon–triangle derivation, as necessary and sufficient for that layout only;
- HH1 and HH2;
- stable 67/17/50, debt1/deferred81, CP2 491/491.

## Turn sequence (realigned)

| # | Turn | Scope |
|---|---|---|
| 1 | `M6-CP3-DEFN-P13-A4-DISC-EMBEDDING` (NEXT, narrowed) | Definition only. Settle II3 against the DESIGN table. Choose the route and arithmetic under II4, and pin the premises as typed checks. Freeze **only** slice 1: a pure function that embeds an accepted `FourSidedDiscQuadrangulation` into a caller-given convex polygon, with exact injectivity verification and typed refusal. No surface. Freeze its exact diff and gate manifest. |
| 2 | CB-222 → TB-EXEC-197 → TB-REV-197 | Disc-in-polygon embedding: compile, then the gate, then review. |
| 3 | DEFN A4 fill domain (A4D2 part 3), then CB → TB → REV | The region's fragments as exact polygons, bound to A3 breakpoint locations. |
| 4 | DEFN region composition, then CB → TB → REV | Per-vertex source support in the II3 owner product. |
| 5 | DEFN 65B, then CB → TB → REV | Reciprocal trace intervals, before any produced disc is accepted (II5). |
| 6 | DEFN four-sided domain completion, then CB → TB → REV | II1 classification; HH1 per-tuple oracle; HH2 checked size and budget refusal. Before any production caller. |
| 7 | DEFN sphere region construction | First production caller: per-disc dispatch on the sphere. |
| 8 | Rail/cut corners (GG3) → Vase row → 65D (O50) → O41 and the switch | — |

Not allowed in any of these: changing A3 counts to fit A4, deleting slivers, B1 or fallback repair, changing dispatch or the veto, or promoting CP3/497/D0/H4.

## Closeout

| Duty | Answer |
|---|---|
| Own errors | UC4 domain completeness claim (II1); 65B placement (II5). |
| Tracker | O53 opened: four-sided domain gap, non-stable, with the II1 falsifier "an undecided tuple shown fillable but refused". HH1 and HH2 carried. |
| Boundary | Runtime-free. No product, test, selector or gate change. |
