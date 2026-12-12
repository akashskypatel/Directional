# M6-CP3 DEFN-P13-SHARED-QUAD-CYCLE-ENCODING (2026-12-08 UTC)

Runtime-free definition of slice S3a-2a.

**Authority:**
- TB-REV-240 adversarial review AS-1 to AS-4 and its NEXT_TURN;
- TB-REV-239 AQ-1(c);
- the [chain vertex typed-authority DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Typed_Authority_20261208.md) (format);
- DESIGN single typed authority.

**Frozen:**
- diff `Architecture_M6_CP3_CB282_P13_Shared_Quad_Cycle_Encoding_Exact.diff` (`db389930…7baa`, +278/−50);
- the [manifest](gates/Architecture_M6_CP3_CB282_TB241_Shared_Quad_Cycle_Encoding_Exact_Manifest.md) (`a5d5ad30…6ee6`);
- the TSV, 50 rows (`27882bd1…21e2`).

No build or runtime was run. `-fsyntax-only` gave 0 errors.

**Outcome.** One declared encoding, `pure_quad_detail::canonical_stitch_cycle_hash`, writes every stored quad cycle hash. The RemeshPipeline duplicate is deleted. Stored values and the completion digest are bit-identical by the proof in §B.

## A Census (origin `89e071a41`)

1. **The file-local encoding.** It lives in `namespace directional::geometry::pure_quad_detail` (not anonymous) in `src/geometry/PureQuadCompletion.cpp`:
   - `CanonicalQuadCycle<T>` (`:141-145`) holds `values` and `sourceIndices`.
   - `canonical_quad_cycle(cycle, reversed)` (`:147-167`) tries each start in 0..3, using index `(start + offset) % 4` (forward) or `(start - offset + 8) % 4` (reversed). It replaces `best` only when `candidate.values < best.values`.
   - `stitch_cycle_hash` (`:169-179`) starts the seed at `1469598103934665603`. For each corner, the seed is XORed with `kind`, multiplied by `1099511628211`, XORed with `canonical.hash()`, and multiplied again.
   - No header declares any of them.
2. **Stored-hash writers.** All of them canonicalize forward:
   - per-patch: `:1777-1783`;
   - stitch: `:3802-3806`;
   - aggregate patch quads: `RemeshPipeline.cpp:17357-17362`;
   - aggregate output quads: `:17437-17440`.

   The reversed calls at `:2993-2994` (`same_unoriented_cycle` input) and `:3021-3023` (diagnostic) compare cycles and store nothing.
3. **The duplicate.** It sits in the anonymous namespace of `RemeshPipeline.cpp`:
   - `canonical_aggregate_quad_cycle` (`:17194-17211`) returns the smallest forward rotation as `std::array`, with the same loop and the same strict `<`.
   - `aggregate_stitch_cycle_hash` (`:17213-17223`) has a body character-identical to `stitch_cycle_hash`.
4. **Readers.** Only the completion digest (`RemeshPipeline.cpp:2848-2849`) and the benchmark face record (`src/bench/BenchmarkQuality.cpp:1338-1340`) read the stored hashes (AS-3). Tests read them at:
   - row 15 (digest reference);
   - row 42 (field-for-field equality);
   - row 28 and Phase10 `:6788`/`:6838` (non-zero);
   - the serial/parallel equality test;
   - the zero pins of row 14 and of `M6CP1.ThinAdapterOutputIsPureProjectionOfStageProducts`.

   No gate or validator reads them.
5. **Offset constant.** `1469598103934665603` is the standard FNV-1a 64 offset basis with its last digit dropped. It is the stored encoding and must not be "corrected" (§E).

## B Equivalence proof (bit-identical stored values)

For any `std::array<PureQuadStitchIdentity, 4> c`, `aggregate_stitch_cycle_hash(canonical_aggregate_quad_cycle(c)) == stitch_cycle_hash(canonical_quad_cycle(c, false).values)`:

1. **Candidates.** With `reversed = false`, both build, for start s = 0..3, the array `c[(s + k) % 4]` for k = 0..3. The arrays are identical and come in the same order.
2. **Comparison.**
   - Both compare two `std::array<PureQuadStitchIdentity, 4>` values with `<`: `candidate.values < best.values` against `candidate < best`.
   - The same operator template is instantiated in both TUs, under the same `cxx_std_20` (`CMakeLists.txt:265`, `:302`). In C++20 that is the array's synthesized three-way lexicographic comparison over `PureQuadStitchIdentity::operator<`. That operator orders by `kind`, then by `SurfaceCellCanonicalIdentity::operator<`, a `std::tie` order over all typed fields (`SurfaceCellOwnership.h:439-445`, `:104-116`).
   - The result is a function of the two arrays only, so it is the same in both.
3. **Tie-breaking.** Both start with `initialized = false`, so start 0 is always taken. Both replace only on strict `<`, so the first minimal rotation is kept. When rotations tie, their arrays are equal, so either choice yields the same `values`. `sourceIndices` is not hashed.
4. **Hash.** Both hashes read only the chosen `values`, in index order, with the same constants and step order (point A1). The new function is defined as exactly the composition on the right-hand side.
5. **Writers in `PureQuadCompletion.cpp`.** `stitch_cycle_hash(canonical_quad_cycle(x, false).values)` is replaced by `canonical_stitch_cycle_hash(x)`, which is that expression. The per-patch writer drops two named temporaries.
6. **Digest.** The completion digest reads the stored fields only, so it is unchanged. Its code (`:2848-2849`) is untouched.

No STOP fired: equivalence is proven, not assumed.

## C Contract

- `std::uint64_t pure_quad_detail::canonical_stitch_cycle_hash(const std::array<PureQuadStitchIdentity, 4> &)` is declared in `PureQuadCompletion.h` with its encoding documented. It is defined in `PureQuadCompletion.cpp` next to the template.
- It is the only stored-hash entry point. All four writers (A2) call it, and the RemeshPipeline duplicate is deleted.
- The template `canonical_quad_cycle`, `CanonicalQuadCycle`, `stitch_cycle_hash` and `same_unoriented_cycle` stay file-local and unchanged. The reversed comparison and diagnostic uses are untouched.
- No gate, enum, digest format, chain, identity or stored value changes.

## D Decisions (owner delegation)

1. **A narrow forward entry point**, not the template.
   - Stored-hash writers need only "hash of the forward canonical cycle". S3a-2b and S3b also need only the hash, the latter to recompute from corner identities and compare (AS-3).
   - Exposing `canonical_quad_cycle` with its `reversed` flag would put the reversed rule within reach of a stored-hash writer, the falsifier AS-1 names. It would also publish `CanonicalQuadCycle::sourceIndices`, which no external caller needs.
   - Rejected: exposing the template plus `stitch_cycle_hash`, for the reasons above.
   - Rejected: also exposing `stitch_cycle_hash` for the literal test. The test reaches the hash through an already-canonical cycle.
   - Rejected: moving the template into the header, which widens every includer's compile.
2. **Route the two `PureQuadCompletion.cpp` writers through it as well.** Then every stored value has one writer expression.
   - Rejected: leaving them on the inline composition, which keeps two spellings of the same encoding.
3. **Keep `stitch_cycle_hash` as a separate file-local function.** This is the smallest diff.
   - Rejected: inlining it into the new function, which is churn with no gain.
4. **Keep the truncated offset constant** (A5). Changing it would change every stored hash and the digest.
5. **Use an independent oracle in the tests.**
   - Rows 47–49 recompute by hand-unrolled FNV and compare with literals derived offline.
   - Row 50 uses a test-local `std::rotate` + `std::lexicographical_compare` + FNV reference. It never calls product encoding code.
   - Rejected: comparing the writers with `canonical_stitch_cycle_hash` itself, which would be circular.

## E Witnesses (rows 47–50; predictions in the manifest)

| Row | Claim | Fails if |
|---|---|---|
| 47 | Cycle (2,7)(1,5)(4,9)(2,3) as (kind, value); hand-unrolled FNV over its smallest forward rotation (1,5)(4,9)(2,3)(2,7) equals `0x0d7e0cf525b8285e` and `canonical_stitch_cycle_hash` | the offset, prime, step order or chosen rotation changes |
| 48 | All four rotations hash to that literal | the encoding depends on the first corner |
| 49 | The reversal hashes as its own smallest forward rotation (1,5)(2,7)(2,3)(4,9) = `0x42d339d97d5ff7b6`, which differs from row 47 | a stored hash treats a cycle and its reversal as one |
| 50 | Row 28's disconnected-aggregation fixture: every snapshot patch quad hash (aggregate patch writer), every output quad hash (aggregate output writer) and every hash from restitching the snapshot patches (stitch writer) equals the independent reference over that writer's corner identities, for both the stitch and authoritative cycles | any of these writers stores another encoding |

**Carried guards** (TSV rows 1–46 unchanged):
- row 15 is the completion digest pin;
- row 42 checks quad records field for field;
- rows 24–26 run the per-patch writer through completion;
- row 27 runs the production producer boundary;
- row 28 runs aggregation with non-zero cycle hashes and a restitch.

**Gap (reported, not covered).** No row compares a per-patch writer value (`:1777`) with an independent reference before aggregation overwrites it. That writer is covered by B5, a textual identity, together with row 47's pin of the function it now calls.

## F Falsifiers

- Any stored hash or completion digest changes.
- The RemeshPipeline duplicate is kept, or a third copy appears.
- The reversed rule reaches a stored-hash writer.
- The template or `sourceIndices` is exposed.
- The offset constant is corrected.
- A weakened or lost guard.
- Chain or identity work.

## G STOP conditions and residuals

**STOP:** none fired. Equivalence is proven (§B). There is no gate, enum, digest-format, chain, identity or stored-value change.

**Residuals:**
- **Row 50 premise:** the published faces, lineage and snapshot patches are those the writers hashed (manifest Risks).
- **Per-patch writer:** covered statically only (§E Gap).
- **Carried unchanged:**
  - AS-2 (min-origin key) to S3a-2b;
  - AS-3 (S3b recompute-and-compare consumer);
  - AS-4;
  - AQ-2 and AQ-3 (row-14 and row-41 pins flip only in S3a-2b);
  - P1 to S3b;
  - the `:2898` reuse witness;
  - CA-4b;
  - hard-feature scope.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-282-P13-SHARED-QUAD-CYCLE-ENCODING
Owner: compile-only CB; apply the frozen diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Shared_Quad_Cycle_Encoding_20261208.md; gates/Architecture_M6_CP3_CB282_TB241_Shared_Quad_Cycle_Encoding_Exact_Manifest.md (sha256 a5d5ad308211908fbd345ad19f708af999f604f9134b9b3bd30794eb792e6ee6); diff db389930619af11bc2b870a7ea47cdcad7eb5bbffc6e2a0cae149728df1c7baa.
Do: verify diff sha and pre blobs 1c07b56f, deb653af, bf9d6d1a, 9e50b882, f0daa986; apply; verify post blobs 775835fa, bcd1f569, 649343f5, 36752adb, e3ad8c72, only those five files; compile directional_compiled_api_tests, directional_surface_cell_producer_tests, directional_surface_cell_completion_tests; no runtime.
STOP: blob/sha mismatch, edit beyond diff, compile failure (report, do not fix), gate/enum/digest/chain/identity change.
Then: TB-EXEC-241 (TSV rows 1-50)/TB-REV-241 -> DEFN-P13-CHAIN-VERTEX-IDENTITY-AND-CYCLE-HASH (S3a-2b, AS-2 min-origin key) -> CB/TB/REV -> S3b completeness gate (incl. P1) -> CB/TB/REV -> default-path cycle hash -> CB/TB/REV -> hard-feature scope (CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review verification

Independent Haiku check: PASS.
- Diff `db389930…7baa` (+278/−50) applies cleanly; five pre and five post blobs match; only the five listed files change. Manifest `a5d5ad30…6ee6`; TSV header and rows 1–46 are byte-identical to TB240; 50 rows.
- Every stored cycle-hash assignment goes through `pure_quad_detail::canonical_stitch_cycle_hash` (`PureQuadCompletion.cpp:1782–1784, 3803–3806`; `RemeshPipeline.cpp:17326–17329, 17405–17408`). The aggregate duplicate is removed from src, include and tests. The reversed comparison and diagnostic calls are unchanged (`:2994–2995, :3022–3024`). No gate, enum, digest, chain or identity change.
- Oracles: row 47 hand-unrolled FNV pinned to `0x0d7e0cf525b8285e`. Row 49 pins the reversed literal `0x42d339d97d5ff7b6`; its `EXPECT_NE` compares production values, acceptable given both literal pins. Row 50 uses a test-local `std::rotate`, `lexicographical_compare` and FNV reference and checks the stored per-patch and aggregate output hashes; the restitched output is not checked.
- Residual: no independent witness of the per-patch writer value (`:1782`) before aggregation overwrites it.
