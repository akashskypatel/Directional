# M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION — definition (2026-12-04 UTC)

## Situation

This definition covers one gap: quads of the same region that share no vertex are not checked against each other in the emitted geometry. It defines the owner of that check, the contact rule, the typed refusal, the exact predicate, the bounded work and the witnesses, and freezes two diff slices, two TSVs and a manifest.

**The turn was runtime-free.**
- Nothing was built or run.
- `-fsyntax-only` is not compile evidence.
- The diffs are stored, never applied.

**Authority.**
- The handoff's mandatory next turn.
- The TB-REV-220 independent review, including its "Review continuation — sequencing" section.
- The region lift certificate DEFN, C6 slice 2.
- TB-REV-214 adversarial review, BG1–BG6.
- DESIGN §4.9, §5 and §9.
- TB220 result `15811638805`: rows 1083, 1085, 1086, 1112 and 1116.

**D7 records a STOP and its resolution.** No chain-level reaching negative exists. Review accepted row 1128 as the predicate-level reaching negative, subject to C1, which requires a row that fails if the chain's wiring is missing or wrong. Row 1134 meets C1 (D7 addendum). The diffs are frozen without condition.

## Background

**Lift certificate (C1, CB-256).**
- Every emitted quad of a product region is strictly convex and counter-clockwise about its source support normal.
- It does not certify that two quads of one region are disjoint.
- C6 deferred that check to "slice 2", with QuadSupports as its owner, sorted-axis pruning, and witnesses from the 7270-quad mesh.

**Two independent checks see pairs today, and the producer sees none.**
- **The mesh validator** (`MeshValidator::validate_face_to_face_intersections`):
  - fans each quad from corner 0;
  - uses absolute tolerance 1e-9;
  - skips pairs that share a vertex id (`faces_share_vertex`, `MeshValidator.h:407`).
- **The production gate** (`validate_source_authoritative_surface_mesh`, `SourceAuthoritativeMeshValidator.cpp:1346–1400`):
  - fans from the reflex corner;
  - uses tolerance `max(geomTol, 1e-12)·scale·32`;
  - skips pairs adjacent at an output vertex (`:1374–1386`).
- **Rows 1083 and 1112** run the validator-side census on the product sphere.

**DESIGN §9** says: "reusing the producer's decision procedure as the validator is not independent evidence". BG4 bars the producer from reusing the MeshValidator or SourceAuthoritative decision procedures.

## Assessment

### D1 Owner: the Mesh stage, on the emitted mesh (C6's QuadSupports owner is refuted)

**Why not QuadSupports.**
- Assembly identifies region-local boundary vertices through walk nodes and seam pairings (`CertifiedQuadComplexAssembly.h:104–118`).
- `audit_assembled_vertex_origins` does not forbid two local vertices of one region from becoming one emitted vertex.
- So local adjacency is not emitted adjacency. A pair that shares no local vertex can share an emitted vertex, and every reader then treats it as adjacent.
- A QuadSupports owner would test such pairs, and under a closed contact rule it would refuse their legal touch at the shared vertex.
- Whether a region self-identifies is unknown at QuadSupports, which runs before seams and assembly.
- Ownership at QuadSupports is therefore ambiguous. The STOP condition "ambiguous ownership" applies to C6's choice, not to this one.

**Owner.** `build_region_quad_mesh`, Stage::Mesh, runs `certify_region_quad_separation(mesh, complex, supports)` immediately after `assembled_quad_mesh` and before the products are returned.
- **Typed refusal per region.** The failure is `{reason, region, quad, otherQuad}`. The chain returns `RegionQuadChainFailure{Mesh, reason, region}`, and the classifier, unchanged, maps it to Rejected.
- DESIGN §5 gives a Rejected region to the declared degraded producer (D2) for that region only. That disposition belongs to DEFN-P13-DISPATCH-COMPONENT-CALLER (R5), not to this definition.
- **Single writer.** No other producer stage decides intra-region pair contact.
  - The validators stay the independent checkers (rows 1083/1112, and the gate).
  - The certificate does not write their verdicts, and they do not write its verdict.

### D2 Contact rule (allowed contact)

**Point set.** A quad's point set is the union of the four closed triangles of both diagonal splits: (0,1,2), (0,2,3), (0,1,3) and (1,2,3). A non-planar quad's two splits are different surfaces; the union covers whichever split a reader triangulates.

**Contact** is any common point, including a single point, so closed sets meet when they touch. There is no tolerance.

**Allowed contact (not tested)** has two cases.

1. **The quads share an emitted vertex id.** This is the rule both validators use. It covers:
   - edge neighbours;
   - quads around a valence-3 or valence-5 hub (all share the hub id);
   - grid neighbours;
   - vertices identified at a walk node or seam: one id, so shared.
2. **The quads are in different regions.** A8 owns cross-region contact (C6 slice 3), and it is untouched.

**Refused contact.** Any other pair of the same region that meets. This includes equal positions under different ids: the edge-beside and shared-position control cases in D6.

**Not covered by anyone (carried, D11).** Whether a vertex star winds once. Two quads that share a vertex could overlap as a doubly covered fan, and both validators skip such pairs. The gate's comment (`SourceAuthoritativeMeshValidator.cpp:1379–1383`) delegates local fans to incidence, orientation, bow-tie, convexity and Jacobian tests, and none of those excludes a winding of 2.

### D3 Emitted-representation equivalence (proved by identity)

- **Positions.** The certificate reads `mesh.vertexPositions` and `mesh.quads`. These are the `PureQuadMesh` object the chain stores in `products.mesh`, and the object every gate and validator row receives.
- **Doubles.** Each double is read as the exact rational it represents (`mpq_class(double)`), and the box test compares doubles exactly. No second rounding and no re-evaluation take place.
- **Adjacency.** Adjacency is emitted id sharing, the same relation as `faces_share_vertex` and `adjacentAtOutputVertex`.
- **Binding.** Region membership is not inferred. Each emitted quad `offset + q` is checked to be local quad q of its support: every corner is a complex vertex whose origins contain `{region, local[q][c]}`. Otherwise the certificate refuses `InputMismatch`. Assembly emits quads region by region in support order (`CertifiedQuadComplexAssembly.cpp:292–311`).
- **What is deliberately not equivalent: the predicate.**
  - The certificate passing does not imply that the validators pass: a gap smaller than their tolerance passes here.
  - The validators passing does not imply that the certificate passes: an exact touch, or a contact through the split a reader's fan omits, fails here (D6, saddle).
  - This non-equivalence is what makes the evidence independent (§9, BG4).

### D4 Predicate (exact, closed, no tolerance)

For each pair (first < second) of a region, in local order:
1. **Skip if** the pair shares an id or the corner boxes are disjoint. Exact double comparisons make disjoint boxes proof of separation.
2. **Build** both quads' four split triangles. A collinear triple refuses `InputMismatch` at that quad. This is unreachable in the chain, because the lift certifies strict convexity.
3. **Refuse `QuadsIntersect(region, first, second)`** if any of the 16 triangle pairs meet.

**Triangle meeting:**
- If either triangle lies strictly on one side of the other's plane, they do not meet.
- If they are coplanar, they meet when an edge of one meets the other (projected along a coordinate whose normal component is non-zero, which is exact) or one lies inside the other.
- Otherwise they meet when one of the six edges meets the other closed triangle. This is complete, because the intersection lies on the planes' common line and has an end on an edge.

**Model check.** A Python exact model agrees with an independent separating-axis oracle on 180,000 random pairs with 0 mismatches.

**Independence.** The certificate shares no code with MeshValidator, SourceAuthoritativeMeshValidator or SurfaceMeshOptimizer.

### D5 Bounded work and exact counts

**Charge.** Each region is charged against a fresh `workLimit` (default `kRegionQuadSupportWorkLimit` = 2³⁰):
- one step per quad (binding);
- then one step per pair, before the pair is tested.
- A region of n quads costs exactly n + n(n−1)/2.

**Storage.** No storage proportional to the mesh is allocated: boxes are recomputed per pair, and the exact values are temporaries.

**Accepted trade (supersedes C6's sorted-axis plan, carried to BG1).** A one-axis sweep would charge each candidate deterministically and exactly at runtime. But it needs O(quads) sort storage, which means a resource-admission change, and its charge depends on the geometry, so it cannot be derived statically from the construction. All-pairs with a per-pair charge needs no storage, no admission change and no admission row ripple, and its charge n + C(n,2) is derivable from the quad count alone. The cost is quadratic work per region and the 46,340-quad cliff below. This trade is accepted here and carried to DEFN-P13-REGION-MAP-SCALING-CENSUS (BG1), which may reopen the sweep with an admission.

**Sphere counts.** The vertex-sharing counts are derived from the construction as ΣC(d,2) − E_int.

| Regions | Quads n | Charge n + C(n,2) | Vertex-sharing pairs | Pairs not sharing a vertex |
|---|---|---|---|---|
| 0, 1, 3, 5, 6, 7 (discs) | 985 | 485,605 | 3,745 = 5,649 − 1,904 | 480,875 |
| 2, 4 (grids) | 32 | 528 | 31 = 62 − 31 | 465 |
| Sphere total | 5,974 | 2,914,686 | 22,532 | 2,886,180 |

**Cross-check against row 1083.**
- The 23,890 vertex-sharing pairs of the whole mesh are 22,532 intra-region plus 1,358 cross-region.
- 1,358 = (444·4 + 8·3 + 4·5) − 462 seam edges.
- Globally, Σ_v C(d_v,2) − E = 35,838 − 11,948 = 23,890.
- Also 23,890 + 17,817,267 + 194 = C(5974,2).

**Exact-box candidates.** The number of exact-box intra-region candidates is runtime-only. It is at most 194, because row 1083 tests every non-sharing pair whose margin-widened boxes overlap (`SurfaceCellTracingDisplayTests.cpp:5358–5377`). Row 1133 prints it per region.

**Capability cliff (carried to BG1/R5).** A region passes the default limit only if n + n(n−1)/2 ≤ 2³⁰, which means n ≤ 46,340. At n = 46,340 the charge is 1,073,720,970. The work is quadratic per region, and no wall time is claimed.

### D6 Witnesses (re-derived from TB220; C6's list is stale)

**Stale.** C6's witnesses (2337/2397 … 6270/6271) index the retired 7270-quad mesh, and none of them exist in TB220.

**Current evidence.**
- **Product sphere:** row 1083 reports `pairIntersecting=0` over 194 tested pairs, and row 1112 passes.
- **Uniform-weight map (row 1085):**
  - implicated faces 5907, 5933, 5934 and 5935, all in region 7 (locals 918, 944, 945, 946);
  - quadHits=1, pairHits=2;
  - face 5934 has area3d 3.1e-5 and a diagonal line distance of 4.8e-16.
- **Row 1116:** the lift refuses region 0 at quad 70 first. Region 7 quad 945 (face 5934) is `lifted-quad-self-intersecting`.

**Positive witness.** Row 1133: the product sphere is separated at exactly 485,605 steps, and refused one step short at region 0, pair (983, 984).

**Wiring witness.** Row 1134: the chain built with the limit one step short stops at Mesh with the certificate's reason and region (D7 addendum).

**Negative witnesses** (slice A; each is asserted exactly and derived with the model):
- **Row 1128.** An 8×1 strip with integer face-point positions on a flat source triangle.
  - Every quad is strictly convex and counter-clockwise, and `certify_region_quad_lift` passes (asserted premise).
  - The rungs turn more than 360°, so quad 7 overlaps quad 0 without sharing a vertex.
  - The certificate refuses exactly `QuadsIntersect(region 0, 0, 7)`.
  - This is the reaching negative: it passes the preceding certificate and reaches the predicate through `assembled_quad_mesh` and a complex with origins.
- **Row 1129.** Closedness, exactness and both splits:
  - a sloping quad with overlapping boxes is apart at +2⁻³⁰, touching at 0 and crossing at −2⁻³⁰;
  - a one-point touch is refused;
  - a coplanar edge-beside square under other ids is refused;
  - a crossing quad is refused;
  - a saddle meets an upright quad only through splits (0,1,3) and (1,2,3), and is refused in both corner rotations.
- **Row 1130.** Scope:
  - a shared-id kite is not tested;
  - the same geometry under a second id is refused;
  - a crossing pair in two regions is not tested;
  - the same pair in one region is refused.
- **Row 1131.** Work: a charge of 6 passes, and limits 5, 3 and 2 stop at (1,2), (0,1) and quad 2. Two regions each pass at 6, so the budget is fresh per region.
- **Row 1132.** Input: a missing quad, an unbound corner, an infinite position and a collinear tested quad each refuse `InputMismatch` at the stated place.

**Non-vacuity.** Each negative fails if the requirement is violated:
- if the lift is trusted;
- if local adjacency is read instead of positions;
- if a tolerance, an open rule, a box-only test or one split is used;
- if ids or regions are confused;
- if a step is skipped or added.

### D7 STOP: no chain-level reaching negative exists

The reviewer asked for "a reaching negative that passes every earlier refusal, or STOP and say why none exists". **None exists at chain level.**
- **The product sphere** is the chain's only product input, and it has zero hits (D6).
- **The uniform-weight map** is refused by the lift at region 0, quad 70, before Mesh. Its pair hits sit in region 7, which the lift also refuses, at quad 945. Reaching Mesh with them would require weakening the lift, which is out of scope.
- **Hand-built chain inputs** need a schedule, corner sides, fragments, triangulation and a map for a custom source. They fail location or assembly before Mesh, and building one is a new fixture family, outside "no fixture change".
- **Chain products embed each disc at vertex level.** An intra-region contact on a product would need chord-against-surface effects of the lifted quads, which the sphere does not produce.

**Offered substitute.** Row 1128 reaches the predicate through the chain's own mesh evaluator and binding, after passing the certificate that precedes it.

**Addendum (Review decision and C1).** Review accepted row 1128 as the predicate-level reaching negative, subject to C1: at least one row must fail when `build_region_quad_mesh` does not run the certificate on its mesh, or does not map its refusal to `RegionQuadChainFailure{Stage::Mesh, <reason name>, <region>}`.

C1 is met as follows.
- **Mechanism.** `build_region_quad_mesh` gains a last parameter `separationWorkLimit`. Its default is `kRegionQuadSupportWorkLimit`, the certificate's own default, so product behaviour and defaults are unchanged and the certificate is the only reader. No check is weakened and no fixture is added.
- **Row 1134** (`SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort`):
  - It first runs the certificate directly on the default chain's mesh at 485,604 steps. As a premise, it asserts that the certificate refuses region 0 with `work-limit-exceeded`.
  - It then builds the sphere chain with `separationWorkLimit = 485,604`.
  - It asserts the chain failure `{Mesh, no admission, "work-limit-exceeded", the same region}`, with completed stages Schedules … Assembly and the outcome Rejected.
- **Rows that fail if the wiring is wrong:**
  - row 1134 fails if the call is deleted, if the limit is not forwarded (the chain would complete), or if the failure's stage, reason or region is wrong;
  - rows 1103 and 1133 cannot see the wiring.
- **Cost.** One additional sphere chain build, under the 600 s cap.
- **Residual gap.** There is no chain-level QuadsIntersect witness (see above), so the chain is only checked with the work-limit reason. A mapping that hard-codes that one reason name would not be caught. The wiring takes the name from `region_quad_separation_failure_reason_name`, whose three names row 1103 pins.

### D8 Row classes (D6 style)

- **(a) New rows 1128–1134.** These assert exact derived values.
  - Row 1133 prints 8 receipt lines. The box counts are receipt-only, and their sum must be ≤ 194; a larger sum is a derivation error routed to Review.
  - Row 1134 is the wiring row (D7 addendum). A red row 1134 means the wiring is missing or wrong: STOP to Review.
- **(b) Edited row 1103.** It gains the `Stage::Mesh` reason list. It is expected to PASS and to be byte-equal under N1/N2.
- **(c) Behaviour-risk rows** that build the sphere chain: 1096–1098, 1101, 1102, 1105, 1106, 1108, 1110–1112 and 1119–1125.
  - **H0** (the runtime premise): the product sphere has no exact two-split contact between quads of one region that share no vertex. The evidence is rows 1083 and 1112, which show zero hits over a superset of candidates under the tolerance fan test. H0 is not proved: exact touches below 1e-9 and contacts through the non-fan split are unseen by them.
  - These rows run the chain at the default limit, so they only show that H0 holds. They do not show that the certificate is wired in; row 1134 shows that.
  - If H0 is true, these rows are byte-equal to TB220.
  - If H0 is false, they go red: STOP, routed to Review, and the certificate is not weakened.
- **(d) Every other row.** Byte-equal to TB220 under N1/N2.
- **Slice window.** Between the slices the tree is green: slice A adds an uncalled function and tests, and row 1103's old table is still complete for slice A.

### D9 Cost STOPs (D8 style)

These apply to the full gate:
- the total above 1.10 × 4692.81 s (TB220 total) = 5162.09 s;
- any row above 600 s, exit 124, or the job ending before a verdict;
- an inherited row above 2 × its TB220 time, with a 30 s floor;
- new rows on the 600 s cap only;
- no rerun.

The slice ceilings are in the manifest.

### D10 Untouchables (checked against the diff)

The following are unchanged:
- A8 and cross-region contact;
- thresholds, the calibrated gate and quality limits;
- the construction, the map, the optimizer and the validators;
- the tier and the classifier;
- resource admission and budgets.

The work limit reuses `kRegionQuadSupportWorkLimit`. The diff touches only:
- `AssembledQuadMeshGeometry.{h,cpp}` (additions);
- `RegionQuadMeshChain.{h,cpp}` (one refusal, its doc, and the defaulted `separationWorkLimit` parameter, which only the certificate reads);
- the tests.

### D11 Carried obligations

- Vertex-star winding (D2).
- The 46,340-quad per-region cliff and the quadratic work, carried to DEFN-P13-REGION-MAP-SCALING-CENSUS (BG1) and R5.
- Cross-region disposition (slice 3): owned by A8 and the dispatch caller DEFN.
- The region-only degraded disposition of a separation refusal: DEFN-P13-DISPATCH-COMPONENT-CALLER.
- H0 holds per input. General inputs need their own evidence (D11 general-input regression, DEFN-P13-DEGRADED-REGION-PRODUCER).

### D12 Conflict flagged: "reuse the existing predicates" vs DESIGN §9 and BG4

Reviewer concern 3 asked to reuse the existing predicates unless that is proven impossible, and calls a second writer a defect.
- Reuse is technically possible: `triangles_intersect`, `quad_fan_corner` and `triangulate_faces` are public in `SourceAuthoritativeMeshValidator.h:284–292`.
- But reuse is **prohibited by authority**. DESIGN §9 says reusing the validator's decision procedure is not independent evidence, and BG4 bars it explicitly.
- The certificate is not a second writer of any validator verdict (D1). It is the producer's own refusal. The validators remain independent and unduplicated, and rows 1083/1112 are unchanged.
- Review accepted this: DESIGN §9 and BG4 prevail, and the validator predicates are not reused. Requiring reuse would need DESIGN authority.

## Recommendation

Freeze the following.

| Artifact | SHA-256 | Bytes | ± lines / rows |
|---|---|---|---|
| `Architecture_M6_CP3_CB262_P13_Region_Quad_Separation_Certificate_Exact.diff` (slice A) | `9350fbe954ec36e8f89efb97ecd1869c8a0ed82a3a5d96480144c4e94aa2c9c1` | 34,376 | +655/−0 |
| `Architecture_M6_CP3_CB262B_P13_Region_Quad_Separation_Chain_Exact.diff` (slice B) | `c0b325d28647500d234cebd159dd419925226cf5623bea7b828ec252e18c7585` | 10,951 | +138/−3 |
| `gates/Architecture_M6_CP3_CB262_TB221_Region_Quad_Separation_Certificate_Slice_Case_Manifest.tsv` | `d638f0637aa612789511caa6107ac401ad5840c1ad4a0c28370926cf2159fde9` | 2,162 | 10 rows, membership 10 |
| `gates/Architecture_M6_CP3_CB262B_TB221_Region_Pair_Intersection_Full_Gate_Case_Manifest.tsv` | `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296` | 176,498 | 1134 rows, membership 1215 |
| `gates/Architecture_M6_CP3_CB262_CB262B_TB221_Region_Pair_Intersection_Exact_Manifest.md` | given in the handback | | |

The manifest and this file do not cite each other's hash. The blobs per path are listed in the manifest.

### Turn sequence

1. `M6-CP3-CB-262-P13-REGION-PAIR-INTERSECTION`: slice A diff. Code + Build only, then commit exactly the diff.
2. `M6-CP3-TB-EXEC-221-SEPARATION-SLICE`: the slice TSV (10 rows). No Review on PASS.
3. `M6-CP3-CB-262B-P13-REGION-PAIR-INTERSECTION-CHAIN`: slice B diff. Code + Build only, then commit exactly the diff.
4. `M6-CP3-TB-EXEC-221`: the full TSV (1134 rows, membership 1215), then `M6-CP3-TB-REV-221`.

```text
NEXT_TURN: M6-CP3-CB-262-P13-REGION-PAIR-INTERSECTION
Owner: implementation agent; Code + Build only.
Authority: Architecture_M6_CP3_DEFN_P13_Region_Pair_Intersection_20261204.md (D1-D12, D7 addendum: Review accepted row 1128 with C1, met by row 1134); gates/Architecture_M6_CP3_CB262_CB262B_TB221_Region_Pair_Intersection_Exact_Manifest.md.
Do: verify diff Architecture_M6_CP3_CB262_P13_Region_Quad_Separation_Certificate_Exact.diff SHA-256 9350fbe954ec36e8f89efb97ecd1869c8a0ed82a3a5d96480144c4e94aa2c9c1 (34,376 B, +655/-0) and pre blobs include/directional/geometry/AssembledQuadMeshGeometry.h 6b7c5ae777478ae3caee30b9926e0ffe4f7074ec, src/geometry/AssembledQuadMeshGeometry.cpp 9f406eaf168b86a718c96eeeaae0756ec9a99e36, tests/SurfaceCellTracingDisplayTests.cpp a0e9fae27359b38f3134b0c42224fe6fdf636cce; apply; compile the CB-258 target set under CI flags (GMP/GMPXX, runtimeExecution=false); confirm post blobs 7fd8eaed542f0c05aa913ba9107f90149a8f51ab, aa5192630b1e57cde8130c52ec7d45a011452590, aa5c760ec078a5e79d36fadf427a285904f2aa6a; commit exactly the diff.
STOP: any hash, path, pre/post blob or patch mismatch; any compile or link error. Never edit the diff; do not adapt.
Then: M6-CP3-TB-EXEC-221-SEPARATION-SLICE (TSV gates/Architecture_M6_CP3_CB262_TB221_Region_Quad_Separation_Certificate_Slice_Case_Manifest.tsv SHA-256 d638f0637aa612789511caa6107ac401ad5840c1ad4a0c28370926cf2159fde9, 10 rows, membership 10; all PASS, slice rows 1-5 byte-equal to TB220 15811638805 under N1/N2; STOP on a red row, an inherited byte difference, or the manifest's cost STOPs; no Review on PASS) -> M6-CP3-CB-262B-P13-REGION-PAIR-INTERSECTION-CHAIN (diff Architecture_M6_CP3_CB262B_P13_Region_Quad_Separation_Chain_Exact.diff SHA-256 c0b325d28647500d234cebd159dd419925226cf5623bea7b828ec252e18c7585, 10,951 B, +138/-3; include/directional/geometry/RegionQuadMeshChain.h 852f8974384f89bc5d4db0876f6fc75bf5151957 -> f67684898740baa9383b61f25abd69d14facffac, src/geometry/RegionQuadMeshChain.cpp 0c738709959ec290313e2e4f0d4a6a8f7c68f1fe -> 3afc6b30133d6ad660174af6240e5e2e3d44cc66, tests/SurfaceCellTracingDisplayTests.cpp aa5c760ec078a5e79d36fadf427a285904f2aa6a -> 8f91ad712ec9dbba3206037b7a84e7c23c0eb677; Code + Build, commit exactly the diff, same STOPs) -> M6-CP3-TB-EXEC-221 (TSV gates/Architecture_M6_CP3_CB262B_TB221_Region_Pair_Intersection_Full_Gate_Case_Manifest.tsv SHA-256 080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296, 1134 rows, membership 1215; row classes DEFN D8, cost STOPs DEFN D9) -> M6-CP3-TB-REV-221 -> owner route-B decision if still pending (option 1: residual-quality census DEFN; options 2/3 need DESIGN/policy or Certified-vs-D1 authority) -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-263 -> TB-EXEC-222 -> TB-REV-222 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate the D11 general-input regression) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: apply the CB-262B diff in CB-262; run tests or gates in a CB turn; edit diffs, tests or TSVs; decide route B, QR5 or Certified-vs-D1; define a residual-quality or quality-stage investigation; change construction, map, optimizer, validators, A8, tier, thresholds, the calibrated gate or quality limits; start 65D; promote CP3/497/D0/H4/V5.
```

## Carried

- D11 obligations.
- R5(a)–(e), DR3, BG1, owner Certified-vs-D1 with the AF4 confirmation.
- The owner route-B decision, still pending in parallel.
- Naming: CB-262B and TB-EXEC-221-SEPARATION-SLICE follow the CB-260/TB-EXEC-219-DISC-SLICE slice pattern without consuming CB-263 (accepted by Review).
