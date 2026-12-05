# M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS — definition (2026-12-04 UTC)

## Situation

`map_region_to_unit_square` (`src/geometry/RegionSquareMap.cpp:154`) solves the free vertices of a triangulated region by exact rational elimination. It charges one `WorkBudget` unit per rational operation against `kRegionSquareMapWorkLimit = 2^30` (`RegionSquareMap.h:76`). Admission (`region_square_map_resources`) bounds storage. Nothing bounds the bit size of the numbers (TB-REV-214 BG1). TB-REV-221 AR3 found that no fixture can grow the input: sphere regions have at most 21 free vertices, and no other fixture reaches the map. This DEFN therefore defines a census that calls the map directly on a synthetic disc family whose free-vertex count n grows.

Base: `origin/agent/surface_cell_quad/p5-recover-bridge-healing` at `59e986734892ceb553806e752a822600076c83a3`. The local HEAD `2cce1448c` differs only in `STATUS`. The tests blob is `8f91ad712ec9dbba3206037b7a84e7c23c0eb677` at both commits.

The DEFN is runtime-free. No build, test or gate was run. The predictions come from an exact Python mirror of the map (see Frozen identities). The diff was syntax-checked only, with `-fsyntax-only`; that is not compile evidence.

## Background

- **TB-REV-221 AR1.** Row 1134 calls `sphere_chain_products()` → `prescribed_sphere_run()`, which prints 334 existing lines. Before predicting a row's output, trace every fixture accessor the row calls.
- **AR2.** A test-only CB needs a narrow slice TB, not a full gate.
- **AR3.** The solve is n×n exact elimination with work counted per rational operation. AR3 estimated dense refusal near n ≈ 1,470. Bits are untracked.
- **AR4.** TR5 is excluded.
- **AR5.** Production n is unknown (Vase has 1,274 source vertices; bunny_1k_random has 502). The decision rule must not depend on it.
- **BG1.** CB-255 raised the sphere map denominators to 761/413/136/636/49/790/747/391 bits. The work ledger does not bound bit-size cost.
- **TB221 result `15834833236`** (zip SHA-256 `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`): 1134/1134 PASS, membership 1215.
  - Rows 1128–1132 each log 12 GoogleTest lines.
  - Row 1133 logs 354 lines (46.35 s); row 1134 logs 346 lines (83.68 s).
  - Row 1045 (`SquareMapReceiptIsPublished`) prints `freeVertices` and `maxDenominatorBits` per sphere region. It prints no work count.
- **LESSONS RA-271.** Copy the whole frozen comparison rule set for each scope.
- **Memory note RA-206.** Count the invariant, not wall clock.

## Assessment

### D1 Synthetic family (item 1)

The census family is a grid disc of side m: vertices (i, j) with 0 ≤ i, j ≤ m, giving n = (m − 1)² free vertices and 2m² triangles.

- **Positions.** The source position is x = 8i + jx, y = 8j + jy, z = ((2i − m)² + (2j − m)²) / 4, where:
  - jx = (7i + 13j + ij) mod 5 − 2;
  - jy = (11i + 5j + 3ij) mod 5 − 2.

  All values are exact integers held in `double`.
- **Diagonals.** Each cell takes one of two diagonals, chosen by (3i + 5j + ij) mod 2.
- **Boundary.** Each of the four sides is one span of m edges. Its m − 1 interior grid vertices are breakpoints with ordinals 1..m − 1.
- **Weights.** The weights are irregular and positive (every triangle is non-degenerate), rounded by the map's own 32-bit rule.
  - At the admitted sizes m = 4, 6 and 9 there are 110, 302 and 768 weights, of which 104, 295 and 753 are distinct. At m = 6 they range over 0.0078–0.370.
  - Weight numerator and denominator lengths are 40–41 bits at the admitted sizes, and up to 44 bits at m = 18.
- **Two vertex orders.** These are bracketing controls for the elimination fill. Neither is an order the product produces (D2b):
  - *row-ordered*: the id is j(m + 1) + i;
  - *hash-ordered*: the id is the rank of the row-major index k under the key (uint32(k · 2654435761), k).

**Why the inputs are built in the test.** Every producer of a `RegionBoundarySchedule` or `RegionFillTriangulation` needs a full conformity plan from a fixture. The census therefore builds the map's real input types in the test, through their public aggregates and `SemanticId::from_index`, and calls the real map with the default resource budget and an explicit work limit. No product change is needed, so the "map not reachable" STOP does not fire.

**Limitations.**
- There is one region with one span per side.
- Grid connectivity gives valences 4–8.
- Real regions have several spans per side and other valences.

### D2 Exact charge (item 2)

From the source (`RegionSquareMap.cpp`), with T = 2m² triangles:

W = 4(m + 1) + 4m + n² + T + E + n(n + 1)/2 + n + T

The terms are, in order:
- 4(m + 1): breakpoint index, one per ordinal 0..m on four sides (:191);
- 4m: boundary walk (:219);
- n²: system (:267);
- T: weights, one per triangle (:279);
- E: elimination (:330), where each row below column c that is non-zero when c is eliminated costs n − c + 2. The map pivots only on an exact zero, and the model asserts that no pivot swap occurs;
- n(n + 1)/2 + n: back substitution, n − r + 1 per row (:342);
- T: certificate, one per triangle (:361).

**Row-ordered: E in closed form.** Every row's non-zeros below the diagonal form a contiguous band from its first column. Hence E = Σ_r [d_r(n + 2 − r) + d_r(d_r + 1)/2], where row r = (j − 1)(m − 1) + (i − 1) has band d_r:
- d_r = 0 at (1, 1);
- d_r = 1 when j = 1 and i ≥ 2;
- d_r = m when i ≥ 2 and both i and j are odd;
- d_r = m − 1 otherwise.

This gives:
- even m ≥ 4: W(m) = (4m⁵ − 11m⁴ + 34m³ − 62m² + 192m − 48)/8;
- odd m ≥ 3: W(m) = (4m⁵ − 11m⁴ + 33m³ − 59m² + 179m − 18)/8.

Four computations were checked against each other:
- the band formula against the per-row band profile, for m = 3..39, 74 and 75;
- the profile against symbolic elimination, for m = 3, 4, 5, 6, 8, 9, 12, 13, 16, 18 and 20;
- the polynomials against the band formula, for m = 3..59, 74 and 75;
- the charge against the exact mirror's spend count, for m = 3, 4, 5, 6, 8, 9, 12, 13, 16, 18, 19 and 20.

The work grows as about n^2.5.

**Hash-ordered.** No polynomial exists, because the fill depends on the permutation. E is computed exactly by symbolic elimination (structural fill, no cancellation). The mirror confirms it for m = 5, 6, 9, 12, 13, 14, 16, 18 and 20.

**Dense bound.** E_dense = (n³ + 3n² − 4n)/3.

**Refusals at 2^30 = 1,073,741,824.** The work limit always refuses before admission, which refuses near n ≈ 8,190 (2^26 exact numbers).

| Family | First refused | Charge there | Previous size's charge |
|---|---|---|---|
| Row-ordered | m = 75, n = 5,476 | 1,144,718,004 | m = 74: 1,069,953,303 |
| Hash-ordered | m = 56, n = 3,025 | 1,084,808,923 | m = 55: 384,119,655 (charge is non-monotone in m) |
| Dense, grid terms | m = 40, n = 1,521 | — | — |
| Dense, solve terms only | n = 1,475 | — | — |

The dense solve-only figure agrees with AR3's estimate of about 1,470.

### D2b Elimination order and permutation (finding, owned by the exact-solve DEFN)

**The map eliminates in input order.** The map gives free vertex v its row by a loop over v = 0..vertexCount − 1 (`RegionSquareMap.cpp:256–262`). Its pivot search only skips an exact zero. So the fill, the charge E and the work-limit refusal boundary depend on the order of `triangulation.vertices`. The map itself is not permutation-invariant in its charge. Its positions are, because the solution is unique: `SourceFaceRowPermutationLeavesTheMapPositionsUnchanged` (tests :7301) compares positions only.

**The product's order is canonical but numbering-dependent.** `triangulate_region` numbers vertices by first appearance while it ear-clips fragments (`RegionFillTriangulation.cpp:224–240`). The fragments come in the iteration order of `std::map<SourceFaceTopologyKey, …>` (`RegionFillFragments.cpp:351`, `EmbeddedGraphTopology.h:38`). A face key is the sorted source-vertex triple (`AuthorityKernel.cpp:34`), compared lexicographically (`AuthorityIds.h`, defaulted `<=>`). The product order is therefore a function of semantic keys and is invariant under source-face row permutation (DESIGN §10.1). It is not invariant under renumbering the source vertices, which changes the keys, and §10.1 does not list renumbering as an invariant.

**Consequence.** The same geometry can be charged differently, and refused at a different n, depending on its source numbering. On this family the first refused n is 5,476 for row order and 3,025 for hash order. This is recorded as a finding for the exact-solve DEFN. It is not fixed here, and no product code changes.

**Which orders are producible.** Neither census order is exactly what the product produces, because the census calls the map directly. Feeding the grid with these source ids through the product would number the vertices in face-key first-appearance order:
- row-major ids give a banded order close to row order;
- randomly permuted ids, as in `bunny_1k_random`, give a scattered order close to hash order.

The two orders are therefore kept as bracketing controls for coherent and random source numbering. Not traced: whether `face_fragments` and `clip_ears` are themselves order-canonical. `RegionFillFragments.cpp` sorts at :170 and :224.

**Sphere cross-check.** No sphere work receipt exists, so the charge cannot be checked against the sphere. The sphere's bits per free vertex (BG1 over row 1045's freeVertices) are 16–45. The census gives 37.5–38.2.

### D3 Bits (item 3)

- **What the test measures.** Each census row prints the numerator and denominator bit lengths of the free positions x and y, counted with `mpz_sizeinbase(·, 2)`:
  - the largest numerator;
  - the largest and the smallest denominator;
  - the total over both.
- **Intermediates.** These cannot be reached without a product change. The mirror's largest pivot-row entry tracks the solution's largest denominator within 0.2%: 930/944, 2,390/2,402, 5,434/5,442 and 11,032/11,041 bits.
- **No receipt hook.** A digest-neutral hook would still be a product change, needing a full gate and a neutrality proof. Its only gain over solution bits plus the mirror would be a direct intermediate count. I judge it unjustified.
- **Recorded limitation.** Intermediate bits are model-only. They are trusted only as far as the measured work and solution bits match the mirror exactly (D6 step 1).

### D4 Per-row predictions (item 4)

The work is exact and asserted. The bit values are the mirror's exact values, with tolerance 0. They are printed, not asserted. Each row's single receipt line is:

`RegionSquareMapScaling order=<row|hash> side=<m> freeVertices=<n> triangles=<2m²> work=<W> maxNumeratorBits=<a> maxDenominatorBits=<b> minDenominatorBits=<c> totalBits=<d>`

| Slice row | Order | m | n | Triangles | Work W | Max num | Max den | Min den | Total bits | Pessimistic seconds (D5) | Margin to 600 s |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 8 | row | 4 | 9 | 32 | 398 | 339 | 340 | 334 | 12,079 | 0.064 | 9,380 |
| 9 | row | 6 | 25 | 72 | 2,883 | 943 | 944 | 935 | 93,943 | 1.278 | 469 |
| 10 | row | 9 | 64 | 162 | 23,112 | 2,401 | 2,402 | 2,392 | 613,538 | 29.6 | 20.3 |
| 11 | hash | 4 | 9 | 32 | 434 | 339 | 340 | 334 | 12,079 | 0.066 | 9,085 |
| 12 | hash | 6 | 25 | 72 | 3,416 | 943 | 944 | 935 | 93,943 | 1.465 | 409 |
| 13 | hash | 9 | 64 | 162 | 27,429 | 2,401 | 2,402 | 2,392 | 613,538 | 52.2 | 11.5 |

The solution is unique, so the bit values are equal across the two orders. The solution grows by about 38 bits per free vertex.

### D5 Cost cap (item 5)

**Harness cap.** The harness kills a row at 600 s (`HARNESS_TIMEOUT 600s`, `.agents/Directional/tools/m6_cp3_local_gate_driver.py:146–153`). A killed census row fails D6's preconditions, so no decision is made and a CB+TB cycle is lost. The admission rule therefore requires every census row to stay at least 10× below 600 s, i.e. at most 60 s, under a deliberately pessimistic rate.

**Cost model.** The model counts limb multiplications. A value occupies k = ⌈max(numerator bits, denominator bits)/64⌉ limbs. One GMP rational operation whose operands hold at most k limbs costs C(k) = 64k². For a difference a − f·p, k also counts the product: k = max(limbs a, limbs f + limbs p).

C(k) bounds what GMP does, with the gcd normalization made explicit:
- **`mpq_mul` and `mpq_div`.** Two cross gcds, gcd(a, d) and gcd(c, b), then exact divisions and two products.
- **`mpq_add` and `mpq_sub`.** gcd(b, d). When that gcd is not 1, exact divisions, a second gcd gcd(t, g) and the products follow.

So an operation is at most 2 gcds, 4 exact divisions and 3 products.
- **gcd cost.** The operands here stay far below GMP's subquadratic gcd threshold (several hundred limbs; the admitted rows reach at most 38 limbs). GMP therefore uses Lehmer's algorithm (`hgcd2`). Each step removes about one limb by applying a 2×2 single-limb matrix to both operands, about 4k limb multiplications. A k-limb gcd is thus about 4k²; the model allows 16k², 4× that.
- **Exact divisions and products.** Each is allowed 4k², against k² for schoolbook.
- **Total.** 2·16k² + 4·4k² + 3·4k² = 60k², rounded up to 64k².

**What is counted.**
- The elimination factor: C(max(a, pivot)).
- Each non-zero pivot-row update: C(max(limbs f, limbs p)) for the product and C(max(limbs entry, limbs f + limbs p)) for the difference.
- The two right-hand-side updates.
- Back substitution: both coordinates and the division.
- The certificate: 8·C(2·k_solution) per triangle.

**Rate and overhead.** The rate is 10⁸ limb multiplications per second. GMP's schoolbook kernel runs at roughly 1 limb multiplication per 1–3 cycles, about 10⁹ per second or more on a 2–3 GHz CI core, so 10⁸ is 10–30× pessimistic. On top of that, each rational operation is charged a fixed 1 µs for allocation and wrapper overhead, at 2 operations per work unit.

**Row time.** A row solves twice: at its charge, and at its charge − 1, which refuses only at the last certificate unit. Its pessimistic time is therefore

t = 2·cost/10⁸ + 4·W·10⁻⁶ s.

**Admitted sizes.** The rule admits a size if 10·t ≤ 600 s. The table lists every size the model evaluated:

| Order | m = 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
|---|---|---|---|---|---|---|---|---|---|---|
| Row, t (s) | 0.064 | 0.32 | 1.28 | 4.26 | 12.0 | 29.6 | 69.4 | 148 | 296 | 553 |
| Row, margin | 9,380 | 1,861 | 469 | 141 | 50.2 | **20.3** | 8.6 | 4.1 | 2.0 | 1.1 |
| Hash, t (s) | 0.066 | 0.29 | 1.47 | 4.44 | 11.5 | 52.2 | 111 | 424 | 829 | — |
| Hash, margin | 9,085 | 2,068 | 409 | 135 | 52.4 | **11.5** | 5.4 | 1.4 | 0.7 | — |

The largest admitted size is m = 9 (n = 64) for both orders. The census uses three sizes per order, m = 4, 6 and 9 (n = 9, 25, 64), which span n by a factor of 7.1. The whole census, six rows, is pessimistically about 85 s.

**Inherited rows.** Slice rows 6 and 7 are not census rows. They took 46.35 s and 83.68 s in TB221, margins of 12.9 and 7.2 to 600 s. The handoff requires both, and this diff does not change them.

**Runtime STOP.** The cost model bounds the census rows and cannot be observed at runtime. The runtime STOP is any row ABNORMAL (timeout) or RED. Elapsed times are recorded for information only, never as a criterion (RA-206).

### D6 TB-REV-222 decision rule (item 6, stated before runtime)

0. **Preconditions.**
   - All 13 slice rows PASS.
   - Rows 1–7 are N1/N2-equal to TB221 (D7).
   - Each census log is 12 GoogleTest lines plus exactly its D4 receipt line, under N1/N2.

   If any of these fails, STOP; no decision is made.
1. **Model agreement.** Each receipt line must equal D4 byte for byte. If one differs, the mirror is falsified for intermediates: record the divergence and take branch EXACT-SOLVE.
2. **Exponents.** For each order o:
   - β_o is the least-squares slope of ln maxDenominatorBits on ln n over o's census rows;
   - α_o is ln(W_top/W_prev)/ln(n_top/n_prev), taken from the asserted charges.
3. **Projection.**
   - q_o = n_ref,o / n_top,o, with n_ref = 5,476 (row) or 3,025 (hash), the first refused n from D2.
   - G_o = q_o^(2β_o) is the growth in cost per work unit.
   - R_o = q_o^(α_o + 2β_o) is the growth in row cost.
4. **Branches.**
   - **PROCEED** to DEFN-P13-QUAD-LINEAGE iff β_o ≤ 0.10 for both orders. Then G_o ≤ 2.44 (row, q = 85.6) and ≤ 2.16 (hash, q = 47.3): the work limit bounds cost to within a factor of 2.5 of its operation count.
   - **EXACT-SOLVE** otherwise: an exact-solve DEFN comes before DEFN-P13-QUAD-LINEAGE and must name the owner of bit-size cost, framed by the measured G_o, R_o and the bits at n_ref.

**Predicted outcome: EXACT-SOLVE.**

| Order | β | α | G | R | Bits at n_ref |
|---|---|---|---|---|---|
| Row | 0.9967 | 2.2144 | 7,109 | 1.35 × 10⁸ | ≈ 202,529 |
| Hash | 0.9967 | 2.2161 | 2,178 | 1.12 × 10⁷ | ≈ 112,098 |

Here α is fitted over n = 25 → 64. At larger n the mirror gives α ≈ 2.4–2.6 (n = 144 → 289), so these R values understate the growth. The work limit admits solves whose numbers are about 10⁵ bits, and whose cost is about 10⁷–10⁸ times the census's largest row.

### D7 Slice TSV and comparison (item 7)

The file is `gates/Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Slice_Case_Manifest.tsv`: 13 rows plus a header, with the same header as TB221.

**Rows 1–7.** These are TB221 rows 1128–1134. Columns 2–7 are byte-equal to the TB221 full TSV (`080bc2f4…`); only the row number is renumbered.

**Rows 8–13.** These are `GUARD`, identity `defn-region-map-scaling-census:<lower-case test>`, binary `directional_compiled_api_tests`, `PASS`, `-`. None of these tests is in the TB221 TSV or the deferred ledger v5.

**Comparison.** The frozen N1/N2 rules apply, and only these:
- N1 removes only GoogleTest elapsed fields (`(N ms)`, `(N ms total)`);
- N2 maps CRLF to LF;
- N3 and any other normalization are not allowed.

Rows 1–7 compare against TB221 `15834833236`. Row 7's complete log (346 lines) must equal TB221 row 1134 under N1/N2. The SHA-256 values of the N1/N2-normalized TB221 logs are in the manifest.

**Fixture trace (AR1).** Each row's predicted output follows from the accessors it calls:
- **Rows 1–5:** local stubs. TB221 logged 12 lines each.
- **Rows 6–7:** `sphere_chain_products()` → `prescribed_sphere_run()`. These predict the 354- and 346-line TB221 logs, unchanged.
- **Rows 8–13:** call only:
  - `grid_disc_inputs`;
  - `source_vertex` (`SemanticId::from_index`);
  - `SourceFaceTopologyKey::make`;
  - `map_region_to_unit_square`, which prints nothing (no stream use in `RegionSquareMap.cpp` or in admission);
  - `expect_square_map_certified` and `square_map_failure_text`, which have no fixture reference and no output.

  No sphere fixture is started, so each row logs 13 lines.

### D8 CB-263 diff (item 8)

The diff is test-only. It appends 164 lines (+164/−0) to `tests/SurfaceCellTracingDisplayTests.cpp`, after its last line.

**Contents.**
- `GridDiscInputs` and `grid_disc_inputs`.
- `expect_map_scaling_row`. Each row asserts that:
  - the map is built at limit W;
  - freeVertices = (m − 1)²;
  - the certificate holds (the existing helper);
  - the map is refused with `WorkLimitExceeded` at W − 1.
- Six `RegionSquareMapScaling` tests: row and hash order at sides 4, 6 and 9.

**Checks.**
- No existing test or helper changes, and no assertion is weakened.
- Names are semantic; a grep of the added lines for plan identifiers is empty.
- Added lines are ≤ 100 columns; `git diff --check` is clean.
- The diff applies to HEAD and reverses.
- clang and g++-16 `-fsyntax-only`: 0 errors; warning multisets equal to base. A negative control (a malformed corner aggregate) errors at the census code.

**Failure modes.** A changed charge makes the row RED, at one of two points:
- the first call, if the charge rises;
- the W − 1 call, if it falls.

A changed vertex count or certificate also turns the row RED.

### D9 Untouched (item 9)

The diff touches only the tests file. The following are unchanged:
- the map and its weights;
- `kRegionSquareMapWorkLimit`;
- admission and the budget;
- construction and the optimizer;
- validators and thresholds;
- A8 and TR5.

The census passes the work limit as an argument; it does not change the default.

## Recommendation

Freeze CB-263 as given here. Then run the 13-row slice, and apply D6 in TB-REV-222.

**STOPs.** None fired. The map is reachable without a product change. The resource owners are unambiguous: work limit for operations, admission for storage, and nobody for bits, which is the subject of D6. All predictions were derived before runtime.

### Carried obligations

1. **Register the census rows in the next full gate.** The 6 new `RegionSquareMapScaling` tests are registered in neither the full-gate manifest nor the deferred ledger v5. The next full gate must register all 6 (membership 1215 → 1221). That gate is due whenever a later CB changes product code. This DEFN edits neither file.
2. **Order dependence (D2b).** The map's charge and refusal boundary depend on its input vertex order, and in the product on source-vertex numbering. This finding is owned by the exact-solve DEFN and is not fixed here.
3. **Intermediate bits are model-only (D3).**

### Turn sequence

M6-CP3-CB-263-P13-REGION-MAP-SCALING-CENSUS → M6-CP3-TB-EXEC-222-MAP-SCALING-SLICE → M6-CP3-TB-REV-222 → (EXACT-SOLVE: exact-solve DEFN) → DEFN-P13-QUAD-LINEAGE … (handoff chain).

```text
NEXT_TURN: M6-CP3-CB-263-P13-REGION-MAP-SCALING-CENSUS
Owner: implementation; compile only; test-only diff.
Authority: Architecture_M6_CP3_DEFN_P13_Region_Map_Scaling_Census_20261204.md; gates/Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Exact_Manifest.md (all later-turn hashes).
Do: verify Architecture_M6_CP3_CB263_P13_Region_Map_Scaling_Census_Exact.diff sha256 536595594a5993275fbf3c9a7f061831e4940f6fa8e321679ccb03dd8f4f8f74 and pre-blob tests/SurfaceCellTracingDisplayTests.cpp 8f91ad712ec9dbba3206037b7a84e7c23c0eb677; git apply; confirm post-blob 953cfcdfcd8e9c1aa3300aab008197d582465998 (+164/-0); compile the CB-258 target set under CI flags (GMP/GMPXX, runtimeExecution=false); commit exactly the diff.
STOP: any hash, blob, apply or compile mismatch; any change beyond the diff.
Do not: run tests or gates; edit the diff, tests, TSV or manifest; touch map, weights, work limit, admission, construction, optimizer, validators, thresholds, A8 or TR5.
Then: M6-CP3-TB-EXEC-222-MAP-SCALING-SLICE (13-row slice TSV; rows 1-7 N1/N2 vs TB221 15834833236, full row 7 log) -> M6-CP3-TB-REV-222 (DEFN D6 decision rule; exact-solve DEFN if required) -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner route-B decision pending in parallel.
```

## Frozen identities

| Item | Path (repo-relative) | SHA-256 | Pre → post blob |
|---|---|---|---|
| CB-263 diff | `.agents/Directional/Architecture_M6_CP3_CB263_P13_Region_Map_Scaling_Census_Exact.diff` | `536595594a5993275fbf3c9a7f061831e4940f6fa8e321679ccb03dd8f4f8f74` (9,449 B) | — |
| Tests file | `tests/SurfaceCellTracingDisplayTests.cpp` | pre `9967f3df9571fd111c7c3bc7019886fee30ae127b497c1b6fdc939c2bfd9fa0f` → post `334f373d0b6a62fcf9d26d2f62326d9bea9fae16b038b6de6e10aedc72b3eae7` | `8f91ad712ec9dbba3206037b7a84e7c23c0eb677` → `953cfcdfcd8e9c1aa3300aab008197d582465998` |
| Slice TSV | `.agents/Directional/gates/Architecture_M6_CP3_CB263_TB222_Region_Map_Scaling_Census_Slice_Case_Manifest.tsv` | `54a050789aed4d1dea71a81ac3ce1342ce42fc63812408d92e2dfec36fe7d365` (2,563 B, 13 rows) | — |
| TB221 full TSV (source of rows 1–7) | `.agents/Directional/gates/Architecture_M6_CP3_CB262B_TB221_Region_Pair_Intersection_Full_Gate_Case_Manifest.tsv` | `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296` | — |
| TB221 result | artifact `15834833236` | zip `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca` | — |
| Exact mirror and models | manifest (not for commit) | manifest | — |
