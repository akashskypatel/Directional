# M6-CP3 DEFN-P13-CERTIFIED-LINEAGE-HASH-GATE (2026-12-08 UTC)

Runtime-free definition of slice S3b-1.

**Status: frozen (runtime-free).** Base `07c8610c4`. Nothing was built or run. AV-1 static census: the chain output passes every existing check (§A6), so no STOP.

**What this changes.** Both lineage gates run new checks after all of their existing checks, only for a `CertifiedRegionAssembly` output mesh:
- each vertex must have a valid stitch identity and a valid authoritative identity;
- each quad must have nonzero cycle hashes;
- each stored hash must equal the recomputation from its stored corner identities.

Each check refuses with a new string reason. Other backends behave byte-identically.

**Syntax.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`) was run on 65 TUs: the 2 changed TUs and all 63 transitive includers of `PureQuadCompletion.h`.
- **54 are clean:** the 2 changed TUs and 52 includers.
- **11 fail, but none because of this diff.** Each failure was recompiled on a clean base worktree, and the error signatures are identical:
  - 7 are historical or legacy test sources that the three CB targets do not build (MilestoneB/F/FP19/GP26/GP27, SurfaceCellPipelinePhase20, SurfaceCellProductOracle). They fail on stale member names.
  - 3 GUI sources fail on missing local GUI headers.
  - `python/src/bindings.cpp` fails because pybind11 is not installed.
- The header diff changes comments only.

| Item | SHA-256 | Bytes |
|---|---|---|
| Exact diff `Architecture_M6_CP3_CB285_P13_Certified_Lineage_Hash_Gate_Exact.diff` | `9d1760f53e616d34c995887024c5ae266fd663bcde55ad08f208add1a89b03c2` | 32338 |
| Exact manifest `gates/Architecture_M6_CP3_CB285_TB244_Certified_Lineage_Hash_Gate_Exact_Manifest.md` | `6310868146519ea5ee6835d02ee2509743138365ba543c15f3069c156997dcf9` | 7031 |
| Slice TSV `gates/Architecture_M6_CP3_CB285_TB244_Certified_Lineage_Hash_Gate_Slice_Case_Manifest.tsv` (72 rows; rows 1–62 byte-equal to TB243 `832e0b42…663b`) | `0a8fadec4153193a04c357418cccc847e77992598187b931f51db63e6557c56b` | 16446 |

| Path | Pre blob | Post blob | +/− |
|---|---|---|---|
| `include/directional/geometry/PureQuadCompletion.h` | `775835fa217c3407b6e7196ef9bbc6e97f9cb0a1` | `766d27c56d61a53099bff0fc6ffccb4890134f93` | +15/−3 |
| `src/geometry/PureQuadCompletion.cpp` | `bcd1f5692141396e3895543fd4899a23fce21f24` | `6ebd34d89d544f1ac54c37d324c6b5055b5f1f49` | +73/−2 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `b074bb26c12b38f35afcfb36b89d0b4b49d5bb39` | `01a7d302f488bb24a62fb0276ea9917b6b17bad8` | +420/−0 |

**Authority:**
- the handoff, section "Mandatory next turn";
- TB-REV-243 adversarial review AV-0 to AV-7;
- TB-REV-238, including AP-1/AP-2, the coverage carry P1 (record line 25) and AP-4;
- the [chain face-hash DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Face_Cycle_Hash_20261208.md);
- DESIGN: A8 independent verification (`:235`) and verification layer 5, "complete lineage" (`:1015` ff.).

## A Census (origin `07c8610c4`; the coordinator's facts, each re-read)

1. **The two gates.**
   - `validate_pure_quad_output_lineage` is defined at `PureQuadCompletion.cpp:4392` and declared at `h:882`.
   - `validate_completed_output_lineage` is defined at `:4356-4390` and declared at `h:893-898`.
   - Both return `PureQuadOutputLineageValidation` (`h:331`) with a `std::string failure`.
   - Confirmed.
2. **The gates' only callers.**
   - `PatchDescriptor.cpp:2898` calls `validate_pure_quad_output_lineage(reused, F, true)`.
   - `RemeshPipeline.cpp:14488` calls `validate_completed_output_lineage(completedVertexLineage, completedVertices.rows(), completedQuadLineage, completedQuads.rows(), aggregateLineageMesh, meshWhole.F)`.
   - The chain calls neither gate.
   - Confirmed.
3. **Order before this change.** The gates check, in order:
   1. vertex: count and `valid()`;
   2. quad: count and `valid()`; the patch gate also requires `sourcePatch` equality;
   3. paired: always in the completed gate; in the patch gate only with `rejectPaired`;
   4. record checks in `quad_lineage_record_failure` (`:4330-4353`): first every row, then region/backend coupling, then duplicates.

   Confirmed.
4. **Who produces `CertifiedRegionAssembly` as a mesh backend.** Only the chain, at `AssembledQuadMeshGeometry.cpp:680`. A census of every `backend =` assignment in `src/` found these mesh backends set:
   - `ClosedForm`: `RemeshPipeline.cpp:9139`, `:9274`; `PureQuadCompletion.cpp:2064`;
   - `SourceGridRecovery`: `:11739`;
   - `TransitionTemplate`: `:2087`;
   - `PoleTemplate`: `:2303`;
   - `Pattern`: `:2325`;
   - `BoundedCombinatorial`: `:2348`.

   No caller ever passes a `CertifiedRegionAssembly` mesh to either gate, so the new checks cannot change any default-path verdict.
5. **Phase-front records.** They are `ClosedForm`, with zero hashes (`RemeshPipeline.cpp:9216-9229`), and the mesh backend is `ClosedForm` (`:9139`, `:9274`). Confirmed.
6. **AV-1 static census: does the chain output pass the existing checks?** Yes, every one. Each is pinned by an accepted row:
   - **vertex:** 5976 records, all `valid()` (row 14);
   - **quad:** 5974 records, all `valid()`, `sourcePatch` 0 equal to the mesh's 0 (row 14);
   - **paired:** `solelyPairedSourceTriangleBoundaries` is false (row 14, through the same function);
   - **records:** row-aligned, every region set, no duplicate `(region, q)` (row 14 runs `validate_completed_output_lineage` on the product mesh and expects it valid).

   The patch gate's extra `sourcePatch` equality holds (0 = 0), and the patch gate shares the same paired and record code.

   No existing check rejects the chain output, so there is no STOP. Row 63 is the runtime witness.

   The new checks also pass on the chain output: identities are valid (row 54), and the hashes are nonzero and equal to an independent fold (row 59). Corners resolve, because `mesh.vertices[v] = v` and `mesh.quads` rows index the vertex rows.

## B AV-4 definitions (decision: the working reading is confirmed, with two refinements)

TB-REV-238 (record line 25) states the gap: there is no direct witness for:
- a negative sentinel other than -1 on another backend;
- pairwise precedence among the record checks;
- a simultaneous vertex/paired error together with a record error.

TB-REV-238 also states the carry **TB-REV-238-P1**: "require conflicting invalid fields and exact reason order (row, coupling, duplicate) plus prior vertex/count/paired precedence and region -2 refusal". AP-1 routes it here.

1. **"P1 competing failure precedence"** means: when one input violates more than one check, every gate reports the earliest violated check in the order of §C.
   - **Refinement 1.** The working reading names only the order. TB-REV-238 also requires *pairwise conflicting* witnesses among the record checks: row+coupling, coupling+duplicate and row+duplicate. These are pinned too (row 70).
   - The existing-before-certified part is pinned by row 68.
   - The order among the certified checks is pinned by row 69.
2. **"Region -2"** means: a `region` value that is negative but not the -1 sentinel. It is refused as `QuadLineageRegionBackendMismatch` under both branches of the coupling check (`:4337-4342`):
   - on a non-certified record, because it must be exactly -1;
   - on a certified record, because it must be nonnegative.
   - **Refinement 2.** TB-REV-238's gap names the other-backend branch specifically ("other-backend negative sentinel other than -1"). The certified branch is pinned as well, on the fixture and on chain output (row 71).

## C Precedence (frozen; both gates, first unmet condition wins)

1. `MissingOutputVertexLineage`
2. `MissingOutputQuadLineage`
3. `PairedSourceTriangleBoundaryOutput`. The completed gate always checks it; the patch gate only when `rejectPaired`.
4. `OutputQuadLineageRowMismatch`. Every record is checked for this before any record is checked for step 5.
5. `QuadLineageRegionBackendMismatch`
6. `DuplicateCertifiedRegionQuadLineage`
7. **Only when the output mesh's `backend` is `CertifiedRegionAssembly`.** The completed gate uses its `vertexLineage`/`quadLineage` arguments; the patch gate uses the mesh's own.
   - a. **Vertex pass:** vertex records in row order. At each vertex:
      1. `MissingCertifiedStitchIdentity`
      2. `MissingCertifiedAuthoritativeIdentity`
   - b. **Quad pass:** quads in row order. At each quad:
      1. `UnresolvedCertifiedQuadCorner`. This covers: the output mesh does not have one quad per record (checked once, before quad 0); the quad does not have 4 corners; or a corner is not exactly one output vertex id with a lineage record.
      2. `UnsetCertifiedQuadCycleHash`: either hash is 0.
      3. `CertifiedQuadCycleHashMismatch`: either hash differs from `canonical_stitch_cycle_hash` of the corners' stored identities, in emitted order.

The validity flags keep their meaning: `valid` is set exactly when the failure is empty, and `allVerticesMapped`, `allQuadsMapped` and `solelyPaired…` are unchanged by step 7.

## D Decisions (standing rule)

1. **Backend scope comes from the mesh, not the record.** Step 7 runs when `outputMesh.backend` (or `mesh.backend`) is `CertifiedRegionAssembly`, as AV-2 specifies.
   - Rejected: scoping on each record's `operation`. Rows 19–23 use certified records on a `ClosedForm` mesh with no vertices, and record scoping would require changing those accepted rows. It would also put the scope on a field that the region/backend coupling check already constrains.
2. **One shared helper** implements the certified checks and the recomputation: `certified_region_lineage_failure`, called by both gates through `completed_lineage_record_failure`.
   - The writer `assembled_mesh_face_cycle_hashes` is deliberately not routed through it. The gate must independently recompute what the writer stored. A shared corner-assembly path would let a corner-order defect pass both the writer and the gate. It would also touch an accepted contract for no behavioural gain.
   - The only shared code is the encoding `pure_quad_detail::canonical_stitch_cycle_hash`, as the S3a-2a DEFN requires.
3. **Five reasons, not four.** `UnresolvedCertifiedQuadCorner` is added so that a corner the gate cannot read is refused by name rather than hashed or skipped. Separate stitch and authoritative identity reasons let each tamper be told apart.
4. **No signature, enum or encoding change.** No new caller in `src/`, no pipeline insertion and no writer change (AV-3, AV-5). The header changes only in documentation.
5. **No existing test assertion changes.** All new rows are appended. Row 14 now also runs the certified checks through the completed gate, and its assertions stand as they were.
6. **"Other backends unchanged" coverage.** Existing rows already cover it:
   - rows 19–23: certified records on a `ClosedForm` mesh with no vertex lineage and zero hashes, which still pass or fail with the same reasons;
   - rows 24–26: the default-path patch gate;
   - rows 27–28: the phase-front and disconnected aggregation regressions.

   Row 72 is added as well. It shows the scope directly: the same chain output with all identities cleared and all hashes zero is refused under its own backend and passes all three gate calls under each of the six other backends.

## E Witnesses (TSV rows 63–72, all `directional_compiled_api_tests`, suite `CertifiedLineageGates`)

The gate calls in every row use the callers' real arguments, through `lineage_gates` (`:12934`):
- the completed gate, with vertex lineage, `vertexPositions.rows()`, quad lineage, `quads.size()`, the mesh and the source faces, as at `RemeshPipeline.cpp:14488`;
- the patch gate with `rejectPaired` true, as at `PatchDescriptor.cpp:2898`;
- the patch gate with `rejectPaired` false.

`gates_reporting` (`:12947`) only counts how many of the three results report exactly the expected failure with matching validity; each row asserts that count. Line numbers below are in post blob `01a7d302`.

| Row | Test | Claim | Non-vacuity, asserted in the row's own body |
|---|---|---|---|
| 63 | `SphereChainOutputPassesBothLineageGates` | The actual `build_region_quad_mesh` output passes all three gate calls: mapped, not paired, no failure. | backend is certified `:13014`; counts are 5976/5976/5976/5974/5974 `:13015-13019`; all 5976 identities are valid `:13024`; all 5974 hashes are nonzero `:13030`; per gate `:13033-13037`; 3 of 3 pass `:13039` |
| 64 | `RejectAnInvalidStitchOrAuthoritativeIdentityOnSphereChainOutput` | Vertex 1234 with its stitch identity cleared gives `MissingCertifiedStitchIdentity`; with its authoritative identity cleared, `MissingCertifiedAuthoritativeIdentity`; all 3 gates. | the untampered mesh passes `:13050`; both identities were valid `:13052`; 3 of 3 `:13055`, `:13059` |
| 65 | `RejectAnUnsetCycleHashOnSphereChainOutput` | Quad 100 with its stitch hash at 0, then its authoritative hash at 0, gives `UnsetCertifiedQuadCycleHash`. | control `:13070`; both hashes were nonzero `:13071-13072`; 3 of 3 `:13075`, `:13079` |
| 66 | `RejectAMismatchedCycleHashOnSphereChainOutput` | Stitch hash +1, authoritative hash +1, and a still-valid corner identity whose values changed after hashing each give `CertifiedQuadCycleHashMismatch`. | control `:13092`; the tampered hash is still nonzero `:13095`, `:13100`; the identity has 2 values and is still valid `:13108`, `:13110`; 3 of 3 `:13096`, `:13101`, `:13111` |
| 67 | `RejectAnUnresolvedCornerOnSphereChainOutput` | A corner id that is not an output vertex gives `UnresolvedCertifiedQuadCorner`. | control `:13121`; -5 is not an output vertex `:13122`; 3 of 3 `:13124` |
| 68 | `ExistingChecksPrecedeTheCertifiedChecks` | P1, existing before certified. A base input with a vertex-10 stitch violation plus a quad-0 unset hash gives `MissingCertifiedStitchIdentity`. Adding one existing violation each time gives, in turn: vertex, quad, row, coupling, duplicate. On the paired certified quad, the rejecting gates report paired and the diagnosing gate reports the certified reason. | base reason 3 of 3 `:13147`; each case 3 of 3 `:13152-13169`; paired fixture flags `:13175-13178`; reasons `:13180-13182` |
| 69 | `CertifiedChecksReportInTheirDefinedOrder` | Six conflicting pairs follow §C7. | control `:13201`; each pair 3 of 3 `:13204`; the tampered hashes are still nonzero `:13222`, `:13227` |
| 70 | `RecordChecksKeepTheirOrderUnderConflictingFields` | P1 among record checks: row+coupling gives row; coupling+duplicate gives coupling; row+duplicate gives row. Checked on the four-record fixture (both gates) and on chain output (3 gates). | fixture through `expect_region_quad_lineage_rejected`: validity and exact reason per gate; chain control `:13260`; 3 of 3 `:13265`, `:13272`, `:13280` |
| 71 | `RejectRegionMinusTwoUnderBothBranches` | Region -2 on a Pattern record and on a certified record (fixture), and on a chain record, gives `QuadLineageRegionBackendMismatch`. | operations asserted `:13293`, `:13297`, `:13304`; chain control `:13303`; 3 of 3 `:13306` |
| 72 | `OtherBackendsSkipTheCertifiedChecks` | Chain output with all identities cleared and all hashes zero is refused under certified and accepted under the 6 other backends. | counts `:13319-13320`; certified refusal 3 of 3 `:13330`; per backend 3 of 3 `:13339`; 18 accepted `:13342` |

## F Residuals

1. **AU-4 / exact typed-identity equality** (AV-3) moved to 65D. The cycle hash folds only the sizes of the typed collections, so step 7 cannot detect typed-authority corruption that keeps those sizes.
2. **AU-3, default-path hashing of invalid identities**, and enforcement on other backends go to the default-path hash turn. Until then, default-path meshes are not checked for hashes.
3. **AU-5, orientation convention across producers**, goes to Certified-vs-D1.
4. **Collision dependence.** Row 66's identity-mutation case and row 69's mismatch cases assume no 64-bit collision. A RED there is checked for a true collision first.
5. **The gate trusts the stored corner identities.** It checks that the stored hashes agree with the stored identities, not that the identities are correct. Correctness of the identities is established by the writer witnesses (rows 53–58), and AU-4 covers re-derivation at 65D.
6. **Sphere only.** Multi-component chain output is still unexercised (isolation-seam residual).
7. **Cost.** A certified gate call builds one vertex-id map and recomputes 2 × 5974 cycle hashes. There is no wall-clock prediction; a row over 600 s is a cost STOP.

## G STOP

CB-285 applies the exact diff and compiles the three targets only. Any apply, blob or compile mismatch is a STOP. CB-285 does not run anything and does no gate, registration, promotion or docs closeout.

## H NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-285-P13-CERTIFIED-LINEAGE-HASH-GATE
Owner: compile-only CB; apply frozen diff exactly.
Authority: Architecture_M6_CP3_DEFN_P13_Certified_Lineage_Hash_Gate_20261208.md; manifest 63108681; diff 9d1760f5.
Do: verify diff sha, pre blobs 775835fa bcd1f569 b074bb26; apply; post blobs 766d27c5 6ebd34d8 01a7d302, only those three; compile directional_compiled_api_tests, directional_surface_cell_producer_tests, directional_surface_cell_completion_tests; no runtime.
STOP: blob/sha mismatch, edit beyond diff, compile failure (report, do not fix).
Then (each step CB/TB/REV): TB-244 -> default-path hash -> CA-6b -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```

## Review verification

Independent Haiku check: PASS (verifier result, attributed).
- Shas: diff `9d1760f5…`, manifest `63108681…`, TSV `0a8fadec…` (72 rows). The three pre blobs and three post blobs match, and only those files changed.
- TSV header and rows 1–62 are cmp-identical to TB243. C++20 `-fsyntax-only` passed with 0 errors on both changed TUs. The header change is comment-only.
- The certified checks run only when the mesh backend is `CertifiedRegionAssembly` and all existing checks pass, so other backends are unchanged. The recomputation uses the emitted corner order through `canonical_stitch_cycle_hash`.
- No signature, caller, enum or writer change. The test diff is +420/−0; no existing assertion changed. Rows 63–72 assert non-vacuity in their own bodies.
- The only src producer of a `CertifiedRegionAssembly` mesh is `AssembledQuadMeshGeometry.cpp:680`. No src gate caller receives one yet, so the gate becomes live only at 65D.
- Correction to AV-1 (the Review agent's error): the chain output had already passed `validate_completed_output_lineage` in test row 14 (`tests/SurfaceCellTracingDisplayTests.cpp:7223-7224`). AV-1's "never checked by either gate" is accurate only for src callers and the patch gate. Row 63 now covers both gates.
- AV-4 definitions as recorded in §B: P1 precedence, including the pairwise record conflicts; and region -2 under both branches.
- Decisions: scope by mesh backend, not per-record operation; one shared gate helper, deliberately not shared with the writer, so the check stays independent; the added reason `UnresolvedCertifiedQuadCorner`; the one existing over-100-column line is kept in its style.
- Residuals: AU-3/AU-4/AU-5 owners as before; the gate checks consistency, not correctness; the 64-bit collision assumption in rows 66 and 69; multi-component output is unexercised; a 600 s cost STOP.
- 11 TUs fail syntax on base and patched alike (legacy tests, GUI, pybind); none is in the CB targets.
- Runtime-free.
- The §H NEXT_TURN section held the author's draft; it is replaced by the final block in §H, byte-identical to the handoff and TODO copies.
- No new CLP pair, the same rule as before; the DEFN is reachable through the NEXT_TURN Authority line.
