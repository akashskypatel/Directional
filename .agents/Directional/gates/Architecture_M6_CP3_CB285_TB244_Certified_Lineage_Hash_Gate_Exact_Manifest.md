# M6-CP3-CB-285 / TB-EXEC-244: certified lineage hash gate, exact manifest (2026-12-08 UTC)

Base `07c8610c4`, which carries the CB-284 post blobs.

**What changes.** Both lineage gates, `validate_completed_output_lineage` and `validate_pure_quad_output_lineage`, run new checks after all of their existing checks, but only when the output mesh's backend is `CertifiedRegionAssembly`. Both gates call one shared helper, `certified_region_lineage_failure`. Each check refuses with a new string reason:
- every vertex lineage record has a valid stitch identity, then a valid authoritative identity;
- every quad's corners resolve to output vertex rows;
- both cycle hashes are nonzero;
- both hashes equal `pure_quad_detail::canonical_stitch_cycle_hash` of the stored corner identities, in emitted order.

**What does not change:**
- Every other backend runs the same checks as before, with the same results.
- No gate signature, enum, encoding or caller in `src/` changes.
- No pipeline insertion and no writer change.

Precedence, the AV-4 definitions and the decisions are in the [DEFN](../Architecture_M6_CP3_DEFN_P13_Certified_Lineage_Hash_Gate_20261208.md).

## Files

| Item | SHA-256 | Bytes |
|---|---|---|
| Diff `Architecture_M6_CP3_CB285_P13_Certified_Lineage_Hash_Gate_Exact.diff` | `9d1760f53e616d34c995887024c5ae266fd663bcde55ad08f208add1a89b03c2` | 32338 |
| Slice TSV `gates/Architecture_M6_CP3_CB285_TB244_Certified_Lineage_Hash_Gate_Slice_Case_Manifest.tsv` | `0a8fadec4153193a04c357418cccc847e77992598187b931f51db63e6557c56b` | 16446 |

The TSV header and rows 1–62 are byte-equal to the accepted TB243 TSV (`832e0b42…663b`); `cmp` on its leading 14326 bytes confirmed this. Rows 63–72 are appended, so the TSV has 72 rows.

## Blobs

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 | Bytes | Lines | +/− |
|---|---|---|---|---|---|---|---|
| `include/directional/geometry/PureQuadCompletion.h` | `775835fa217c3407b6e7196ef9bbc6e97f9cb0a1` | `766d27c56d61a53099bff0fc6ffccb4890134f93` | `b59361b4…b95d` | `cf0c25c0…7cb9` | 35309 → 36131 | 901 → 913 | +15/−3 |
| `src/geometry/PureQuadCompletion.cpp` | `bcd1f5692141396e3895543fd4899a23fce21f24` | `6ebd34d89d544f1ac54c37d324c6b5055b5f1f49` | `18662d3f…ac76` | `5cea6747…8ebd` | 183750 → 187460 | 4394 → 4465 | +73/−2 |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `b074bb26c12b38f35afcfb36b89d0b4b49d5bb39` | `01a7d302f488bb24a62fb0276ea9917b6b17bad8` | `0805e59d…b1da` | `ddd72289…52d1` | 646926 → 669250 | 12923 → 13343 | +420/−0 |

Total: +508/−5.

**Diff checks.**
- On a clean scratch worktree at the base, `git apply --check` and `git diff --check` pass, and applying the diff reproduces all three post blobs.
- No other path changes, including build files.
- No plan IDs appear in code.
- No added test name matches a `cmake/DirectionalTests.cmake` contract identity.

**Line length.** Every added line is at most 100 columns, with one exception: the existing one-line body of `validate_pure_quad_output_lineage` (`:4463`). It was already over 100 columns, and it is edited in place, with one call replaced, to keep the existing style.

**Header change.** Only comments change in `PureQuadCompletion.h`; there is no declaration change.

**Syntax check.** clang `-fsyntax-only` (`-std=c++20 -DUSE_GMP_ENABLED -DENABLE_GMP -include iterator`) was run on every TU that changed or includes the changed header: the two changed TUs and all 63 transitive includers of `PureQuadCompletion.h`. The results are in the DEFN header.

**Targets.** All three are compile-only in CB-285:

| Target | What it builds | TSV rows it runs |
|---|---|---|
| `directional_core` | `PureQuadCompletion.cpp` | linked by every test executable |
| `directional_compiled_api_tests` | the changed test file | 1–17, 19–23, 29–49, 51–72 |
| `directional_surface_cell_producer_tests` | — | 18, 27, 28, 50 |
| `directional_surface_cell_completion_tests` | — | 24–26 |

## Predictions

The normalization script is `dac283ac…b819`. The template is the TB243 result `16158925072` (ZIP `1045cf4b…b955`, downloaded fresh). Its `raw/59.log`, renamed to itself, reproduces row 59's observed `d80c34c3…71cb`. It runs one sphere chain, and the writers and gates are silent.

**Carried rows 1–62** keep their TB243 observed normalized hashes:
- No existing test assertion changes, and no print site is added.
- Row 14 already runs `validate_completed_output_lineage` on the chain output and expects it valid. It now also runs the certified checks, which pass by rows 54 and 59. This is the first time the new checks are exercised on that path.
- Rows 19–23 call the gates on a mesh with backend `ClosedForm`, so the certified checks do not run.
- Rows 24–28 are default-path rows, so the certified checks do not run there either.

**New rows 63–72** are each TB243 `raw/59.log` renamed:

| Row | Test (`CertifiedLineageGates.`) | Predicted normalized SHA-256 |
|---|---|---|
| 63 | `SphereChainOutputPassesBothLineageGates` | `48989c9ce32484d8ebe73ad858ace61b32b95751403efc1ba27dc8e1c9b83be7` |
| 64 | `RejectAnInvalidStitchOrAuthoritativeIdentityOnSphereChainOutput` | `82793bef3b1ee7d92b7f49e49f7f8ba3150792ebc8a133db93e771ab9686fb84` |
| 65 | `RejectAnUnsetCycleHashOnSphereChainOutput` | `3b377039214281250548117682b9a8d4bce14bcb13869e56ee8c68bf9ace5af9` |
| 66 | `RejectAMismatchedCycleHashOnSphereChainOutput` | `5645baa027f91ea3e5e792ea74f295aaf3079fe3bb5a8d9b32772c603f56c2d7` |
| 67 | `RejectAnUnresolvedCornerOnSphereChainOutput` | `2bc17d81c9d2aa771e1490bd041f0e0bbeae87cad5cd106d7f9c03a730bd7a29` |
| 68 | `ExistingChecksPrecedeTheCertifiedChecks` | `b30915f24d97d0df564c798ba791b01d9aae0fa77f86b2fa2e7310ca69ef562c` |
| 69 | `CertifiedChecksReportInTheirDefinedOrder` | `1ddea34726ae2627460d50bc5702fd3416fa00a2a984e99e9231c3512588c52b` |
| 70 | `RecordChecksKeepTheirOrderUnderConflictingFields` | `d18bd43b51364b1113a8b5a7e8afd2a46a9b2a4c6a353601abf65997ac2f66d2` |
| 71 | `RejectRegionMinusTwoUnderBothBranches` | `4825b7b86860251c48074feccd2bf4480ff297ea081f17185a3e7fd2f80a7986` |
| 72 | `OtherBackendsSkipTheCertifiedChecks` | `e4917e7bd1a8c037e53fc86695b8d35abf1b8c5b35e320fc9e57d6bb5efe6807` |

## Risks and routing

- **Row 63, row 14, or any untampered control (the first assertion of rows 64–71) RED:** the chain's output fails a gate. Route it to a chain-fix DEFN. Do not relax the gate. AV-1: the static census in the DEFN finds no existing check that rejects the chain output.
- **Row 66's identity-mutation case RED:** a 64-bit collision of the cycle hash. Check for a true collision before treating it as a defect.
- **Any other FAIL:** a STOP.
- **Cost:** each certified gate call builds one vertex-id map and recomputes 2 × 5974 cycle hashes. Rows 64–72 call the gates several times each. No wall-clock prediction is made; a row over 600 s is a cost STOP, with no rerun.

**Membership.** `directional_compiled_api_tests` is projected to go from 1287 to 1297. Nothing is registered.
