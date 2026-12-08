# M6-CP3-CB-283 / TB-EXEC-242: chain vertex identity, exact manifest (2026-12-08 UTC)

Base `476bc6b7e`. After the unchanged typed-authority closure, `assembled_mesh_source_provenance` gives every chain vertex two identities:
- **Stitch identity**, from its canonical origin: the least `(region index, localVertex)` among `complex.vertices[v].origins`.
  - Kind is `ArrangementBoundaryNode` when the vertex has more than one origin, and `GeneratedPatchInterior` otherwise.
  - Values are `{region index, localVertex}`.
  - It carries the lineage's topology regions and isolation sheets.
- **Authoritative identity:** `pure_quad_detail::canonical_authoritative_identity` with no hard-feature edges, through one shared chart graph.

A vertex whose identity cannot be certified is refused with the new writer reason `UncertifiedVertexIdentity = 4`, at that vertex, and nothing is published.

**Unchanged:**
- the closure and `UnclosedSourceAuthority`;
- quad lineage and face cycle hashes, which stay unset;
- gates, digests, the shared cycle encoding, `RemeshPipeline.cpp` and pipeline insertion.

Contract, AT-2 finding and decisions: [DEFN](../Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Identity_20261208.md).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB283_P13_Chain_Vertex_Identity_Exact.diff` | `357f47e8b391e21e8e81ad012fe05d70e9608fee873d2f54ec9279dbdc491678` | 37191 |
| Slice TSV `gates/Architecture_M6_CP3_CB283_TB242_Chain_Vertex_Identity_Slice_Case_Manifest.tsv` | `f673b33da4a68eb1c4013fea7b6576175c12b65f07f47bb6f67024916d46ffd6` | 13388 |

The TSV header and rows 1–50 are byte-equal to the accepted TB241 TSV (`27882bd1…21e2`); this was checked with `cmp` on its leading 11504 bytes. Rows 51–58 are appended. No carried TSV line changes. Carried test bodies that change are listed under Predictions.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | Lines | +/− |
|---|---|---|---|---|---|---|---|
| `include/directional/geometry/AssembledQuadMeshGeometry.h` | `f08a18e9805aae4acb65fad9c5779325bc51cb6c` | `99ab7ccb1d4d281a84a549d01e64c42405083e27` | `ec414ba6…67e1` | `4f457516…9643` | 13164 → 14137 | 272 → 286 | +20/−6 |
| `src/geometry/AssembledQuadMeshGeometry.cpp` | `aab928694f85b3dc549db1dd734a96e4e10737c2` | `0fe1d38a0221ab1299e56b859b2e680d38981cc3` | `5484e1e2…9b1b` | `b86710dd…7f36` | 27935 → 30742 | 633 → 685 | +52/−0 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `36752adbfcdb06d64fdc7d9fcfdc8f22f74e35fe` | `61a0e6131b6f1b83ad35c77347c556a337c39eeb` | `d52c1ac4…bc24` | `895b73bd…99b9` | 607121 → 632184 | 12128 → 12625 | +508/−11 |

Total: +580/−17. This supersedes the first freeze (diff `f479fd2a…7a12f`, post blobs `0ba50699`, `7bd20c0b`). The refreeze adds a shared non-vacuity helper and rewords the kind comment; see DEFN §E and §D6.
- The pre blobs are the CB-281 header and source post blobs and the CB-282 test post blob.
- On a clean scratch worktree at the base, `git apply --check` and `git diff --check` pass. Applying the diff reproduced all three post blobs.
- No other path changes, including build files.
- Added lines are at most 100 columns. There are no plan IDs in the code.
- No added test name matches a `directional_require_default_packaged_test_contract` identity.

**Syntax check.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`, `/opt/homebrew/include`) gave 0 errors on these TUs:
- `AssembledQuadMeshGeometry.cpp`;
- `RegionQuadMeshChain.cpp`, `RegionQuadSupport.cpp` and `RegionSquareMap.cpp`, which include the changed header;
- `SurfaceCellTracingDisplayTests.cpp`.

The only warnings come from existing headers (GMP literal operators, `PCFaceTangentBundle.h` override).

**Targets.** `AssembledQuadMeshGeometry.cpp` is in `directional_core`, which every test executable links.
- `directional_compiled_api_tests` compiles the changed test file and runs rows 1–17, 19–23, 29–49 and 51–58.
- `directional_surface_cell_producer_tests` runs rows 18, 27, 28 and 50.
- `directional_surface_cell_completion_tests` runs rows 24–26.

All three are compile-only in CB-283.

## Predictions

Normalization uses script `dac283ac…b819`. Templates were downloaded fresh:
- the TB241 result `16135647899`, ZIP `b124f9bc…4596`. Its `raw/14.log`, renamed to itself, reproduces row 14's observed `845ce34d…a4d6`.
- the TB221 result `15834833236`, ZIP `3e8a91b3…dfca`. Its `raw/1078.log` is `CertifiedQuadComplexAssembly.SourceFaceRowPermutationLeavesTheComplexUnchanged`, which runs the sphere twice: original, then rows reversed and rotated.
  - That log's 668 body lines are two identical 334-line blocks.
  - Each block is byte-equal to the 334-line block in TB241 `raw/14.log`, so the current code prints the same block on both row orders.

**Rows 1–50** keep their TB241 observed normalized hashes. No print site is added. Three carried test bodies change:
- **Row 41:** its unset-identity pin becomes `lineage.stitchIdentity.valid() && lineage.authoritativeIdentity.valid()`, and its comment is updated. This is the flip; the output lines are the same.
- **Rows 43–46:** the shared `point_complex` fixture gives point i one origin, `(region 0, local vertex i)`. A real assembled vertex always has at least one origin, so without this the positive controls would be refused as `UncertifiedVertexIdentity`. The refusals these rows pin happen before the identity step, at the same vertex and with the same reason. The controls are accepted when the owner check accepts the closure's lists, which holds by construction (DEFN §A4). The output lines are the same.
- **Rows using the permuted sphere** (TB221 rows 1078 and 1114, not in this TSV): `run_fixture_with_permuted_face_rows` now goes through `run_fixture_with_face_row_order` with the same row map, so the permuted runs are identical.

The row-14 zero-hash pins (`tests/…:7187-7188`) are untouched.

**Rows 51–58:**
- Rows 51–53 use TB221 `raw/1078.log`, renamed. They run the original sphere and one shuffled sphere, and their chains are silent.
- Rows 54–58 use TB241 `raw/14.log`, renamed. They run one sphere, and the chain and the writer are silent.

The refreeze changed rows 51–53 and 56 only by adding assertions. It adds no print site, so these predictions are the same as in the first freeze.

| Row | Test | Predicted normalized SHA-256 |
|---|---|---|
| 51 | `GlobalTopologyPlanRowOrder.RegionIdsFollowTheirSourceFacesUnderARowShuffle` | `eb214edf8f96e315a04b8a8277acd71cd93ee41a9cc09b6c8263acf978de6280` |
| 52 | `RegionQuadMeshChain.DiscLocalVerticesKeepTheirSourcePointsUnderARowShuffle` | `4d88551fbd2952eb70006966d30c7aa2ecc36da9c8236945e8b634ce806d7882` |
| 53 | `AssembledQuadMeshProvenance.ChainVertexIdentitiesSurviveASourceFaceRowShuffle` | `35d8cd9057c4fd75c66aa8e3797459a7a24b03910e8ba3addd2f48638ed7749b` |
| 54 | `AssembledQuadMeshProvenance.SphereChainVerticesCarryValidDistinctMinimumOriginIdentities` | `d05341f01420cff15793c19868e42884a838304b99a7e55a3e95ace76428c103` |
| 55 | `AssembledQuadMeshProvenance.ChainVertexIdentitiesIgnoreOriginOrder` | `109c8f98b5ab96b941ce44c7651adf3fa0ac6a4e76d026c1e49cc8ec75e0ee54` |
| 56 | `AssembledQuadMeshProvenance.ChainVertexIdentitiesFollowTheirVertexUnderAnOutputRowShuffle` | `2324a935f63e15c684e578d8ba095e21149c1c2a38724cd673f9eb598234b1af` |
| 57 | `AssembledQuadMeshProvenance.FirstOriginRowAndSourcePatchKeysFailWhereTheMinimumOriginHolds` | `8ae626a2da123e6a16b36a2d6aa9c3d73853a00f38ee1abdc202bb68861f05a2` |
| 58 | `AssembledQuadMeshProvenance.RefusesAVertexWithoutAnOriginAsAnUncertifiedIdentity` | `66e77c6d7efdf5dcb85f9668759b20546f9a1c6590a877e4df4a6bf63c2e51ad` |

**Risks and routing.**
- **Rows 51–53 are the AT-2 witnesses.** They use a seeded Fisher–Yates shuffle (seed `20261208`, `std::mt19937`). Each asserts `shuffled_rows_premise`, which runs `moving_permutation_premise` (nonempty, a permutation, more than half the rows move, row 0 moves) and checks that the run's rows are the original rows in that order. Each also asserts a one-to-one pairing with nonzero counts. Row 56 asserts `moving_permutation_premise` on its output-row order. The exact lines for each row are in DEFN §E.
  - A RED on row 51 (plan) or row 52 (disc) is a producer row-order defect, routed to a separate producer DEFN before S3a-2b-ii. The key is never patched.
  - A RED only on row 53 is a defect of this slice.
  - If one of these rows passes with a hash other than predicted, the shuffled run printed differently from the original: a row-dependent diagnostic, which is evidence for review. Report the raw log.
- **Rows 51–52:** if two regions share sorted source faces and boundary length, the pairing helper refuses and the row fails at its premise. That is a fixture limit, recorded as such and not as a defect.
- **Cost:** every sphere-chain row now derives 5976 authoritative identities through one shared graph. This adds no extra graph build per vertex. The tally windows in rows 3–11 open after the chain is built, so their counts are unchanged.
- **Any FAIL is a STOP.**

**Time.** No wall-clock prediction is made. More than 600 s on a row is a cost STOP, with no rerun.

**Membership.** `directional_compiled_api_tests` is projected to go from 1275 to 1283. Nothing is registered in this turn.
