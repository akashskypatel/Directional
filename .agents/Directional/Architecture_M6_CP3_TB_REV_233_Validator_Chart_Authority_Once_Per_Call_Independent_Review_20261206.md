# TB-REV-233 — Independent validator chart authority once-per-call review

## Situation

Accept CA-6c slice B for the pinned call only. No product, test, fixture, selector, build or runtime change. First repository-recorded entry 2026-12-06T16:42:44Z, commit `141940f96a516342512c9e041f6efdc21297cbed`. PR #8 open, draft, unmerged.

## Background

Source snapshot `795968b8811447ab8f0cc817d6e120b8b974b769`, run 47674802260, job 146162059410, artifact 15997862797, ZIP `757c912798481d33d5b52536c4713b138d8d42204d4a28257c25f03372be11ac`, tar `88d200ca65deb32b3c9e2a79af22c095e83b05fa36172f379dd47d3426795183`, 6267/6267 checksums. Reviewed [execution](Architecture_M6_CP3_TB233_Validator_Chart_Authority_Once_Per_Call_Slice_Execution_Report_20261206.md), [build](Architecture_M6_CP3_CB274_P13_Validator_Chart_Authority_Once_Per_Call_Code_Build_Record_20261206.md), [definition](Architecture_M6_CP3_DEFN_P13_Validator_Chart_Authority_Once_Per_Call_20261206.md), and [manifest](gates/Architecture_M6_CP3_CB274_TB233_Validator_Chart_Authority_Once_Per_Call_Exact_Manifest.md). Source `5990c61d123c170fbb9b8d89b6bb1d9c34b38e61`.

## Assessment

### Independent evidence

Runtime mailbox and job 146148373991 in [run 47670504585](https://github.com/akashskypatel/Directional/actions/runs/47670504585) report success; compile and apply jobs skipped. Result digest matches mailbox. Exact inventories, ZIP hashes and all file checksums independently verified:

| Artifact | ZIP SHA-256 | Manifest SHA-256 | Files |
|---|---|---|---:|
| 15995127687 | `3c605f8c29a7bd0f268c97e79ee1fbbc30bf51c16c5171552fa7aaf8d57b7330` | `74a190340c68814726a071610a51ababe033601f626a4f5a483f086ecbdae62f` | 23/23 |
| 15996706533 | `5ef2366195b224455d56f690129bb0dad8851251241b787016b5fd126c79465f` | `3cc943c85d802866991067df3328bcb5126db776defb0294d0de8228597b5efd` | 27/27 |
| 15985305987 | `619ef468e625d70f24c1b25dba73d297976d870836f1bb683c18ce1c349cdef7` | `c0a7466dc9ffb2fef2c231467dcf86c643662c5981f59ca965ee8e9d470c64f5` | 24/24 |
| 15811638805 | `daedccc79c5312c9160c27aa57a194382dd870edfc7b5a61d5988427237cb5e1` | `03c03fc08cf6d7370ec7935972f152ea46bfbd9ed63b013c38e273233edc949d` | 2262/2262 |

Candidate source tar `f57cd2e46c1db8ec8a4598b20d6f742296e8228b881ea0f82bbc7033014294e4`; 443/443 archived src/include/tests/benchmarks/cmake/CMakeLists files match snapshot. Five empty source-status files, compile/preflight exit 0, one target and GMP/GMPXX linkage; runtimeExecution=false. Frozen DEFN `22be7bfb6c94e6a0d04ddea014cea130b628da692c5de928aa2e656480e9dc48`, exact diff `80c62d329a1c29bd36b5f193856fcd0a9632113b20ef8209a705135672285fc7`, manifest `81a8822b012b432dabb5d03727ed7b691be5fe690a1d96bc6faefbc906792f98`, TSV `b37d8bd1e50cbd25d041d2712b912a225c2effef83303311aea09df8cfc156fa`, TB232 TSV `357bc4e17dc625d738adf2a27d247a0aeaf9abfda0d32855d0371844f8655160`, harness `496a77e91a279c70d22744c74902da644d3c5f12c9cf4eb12cde1fdb4565eada`. All match. Header and seven inherited TSV rows byte-identical. Reverse apply reproduces pre blob `568ec82d26a0af1a7016644556be2a9080803099` and SHA-256 `963a9665a4561df21a7307a77bda10cc06c1ad4cb506ac560a6c10f77b0bcfb9`; forward apply reproduces post blob `601489479e9c2005f94061376107ed8b70e5ee6a` and SHA-256 `ff3ca42b5a3f76ab689ad2e8e6ebe71f24e967719dd7f5ea74214d0a606e7e6c`. Only +43/-0 in test source; no validator edit or old test change.

All eight ledger rows: identity, binary, exit 0, single RUN/OK/PASSED, no FAIL/SKIP, raw and normalized SHA-256, expected full log equality, measured resource values and <600 s verified. Pre/postflight true, no unexecuted rows, compile/configure/relink/repair/benchmark false. Normalize only CRLF and GoogleTest elapsed-time suffixes. Seven inherited logs match TB232. Substituting row 7 test identity independently reproduces rows 3, 5 and 8. Normalized hashes:

| Row | SHA-256 |
|---|---|
| 1 | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` |
| 2 | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` |
| 3 | `1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65` |
| 4 | `f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e` |
| 5 | `ecca27ff3e13df4c9541e62b9e13e4bb4eb48fb0054e0b23bf234cd8181ca42a` |
| 6 | `0fb8b1ade6b55a4515e1519e990635f71e4076c502039c22e7e06f07fce246f2` |
| 7 | `d8790bbc4085b6847f1598353ee7b08549d6d3d1e5e5cb449d0631a12345742a` |
| 8 | `a373cf85ed505cf931fb4c50ba99ba85063a96e18c47c3e1f9408cf8ae854500` |

TB220 raw/1110.log SHA-256 `e705fdaf01f314cdc127c2075041fcc71c0d4e7cc9425e5dfdbaae6f076706b4`, 346 lines. Replace only the GoogleTest test/suite identity and normalize elapsed times: byte equality with TB233 row 8. This confirms the silence premise for this invocation, including its callees. No general silence claim.

### Count and non-vacuity

- `tests/SurfaceCellTracingDisplayTests.cpp:7110–7233,7277–7299,11070–11112`: the unchanged builder materializes the sphere chain before optimization and requires complete vertex provenance and chart authority. Options retain all source, provenance, feature-rail and local-sheet requirements. The new test asserts 5974 quads, 5976 positions, 5976 provenance points and 5976 chart records; verifies exact input vector addresses; opens an initially zero tally around one validator call and resets it before assertions. All row 1110 result assertions remain; 5974 replaces >0 with a stronger premise. No test assertion weakened.
- `SourceAuthoritativeMeshValidator.cpp:1219,1296–1300,1324,1486`: the label-support graph build is not in the authority tally; only the public validator prepare call reaches the pass. The face loop and edge axis-aligned bounding box (AABB) candidate checks consume the prepared set. Per-call wrappers at :938–949 are used by optimizer callers, not by this validator. The admitted preparation charges once at :789–791, and the guard at :798–810 charges begun records at exit. An accepted set must finish the loop; a refused set cannot pass strict local-sheet checks on the nonempty faces. The count assertions reject zero, repeated or incomplete preparation. The full result is required, so the test cannot pass by omitting validation. This proves the count only on this invocation; build tally not scoped, H and aggregate production V not measured. Counts are assertions, not separately printed receipts.
- Same-thread, last-in-first-out scope and unchanged input lifetime remain mandatory. Mid-pass refusal count and one-owner relation refusal are static or unwitnessed; hard-feature scope must include wrong-address refusal and a valid two-owner control. CA-4 requires full owner equality, binding and refusal, not lookup alone. No timing or throughput claim. The 35,700,624 → 5976 visit count belongs to the separate TB231 face replay, not an observed production speedup.

### Disposition

CA-6c positive pinned validator count witness accepted. CA-1/CA-2 count scope and CA-3 boundaries preserved; CA-5 slice A remains accepted. Carry CA-5a, CA-6a lifetime obligations, CA-6b, CA-4, H, production V, unmeasured build tally and mid-pass refusal. B1, B3 wiring, B4–B10, R5d and standing obligations retained. No new regression candidate or stable event. Re-hashed CP2 header + 491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` exact prefix of prospective TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`. Membership 1215; projected 1247 (32 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion.

## Recommendation

One bounded successor after formal closeout only. Not begun.

```text
NEXT_TURN: M6-CP3-DEFN-P13-SHARED-CHART-GRAPH-OWNER
Owner: runtime-free definition only, CA-4 shared owner graph; no product change or execution.
Authority: Architecture_M6_CP3_TB_REV_233_Validator_Chart_Authority_Once_Per_Call_Independent_Review_20261206.md; Architecture_M6_CP3_TB_REV_230_Chart_Authority_Cost_Census_Independent_Review_20261206.md CA-4 and AB-2/AB-3; TB230 result 15969494940; TB233 result 15996706533; TB229 AA-3/AA-4; dispatch-component-caller DEFN CA-1/CA-2/CA-3.
Do: freeze the minimum shared graph contract and exact counts, immutable source face/authority/hard-feature binding and lifetime, full canonical identity and refusal equality across every vertex and nonincident chart, source/authority mismatch and invalid hard-feature binding controls. Preserve all owner checks; retain scoped opt-in tally contract and separate CA-6b obligations. Freeze one bounded CB/TB/REV successor, not implementation.
Falsifiers: full owner identity/refusal mismatch; accepted nonincident chart or wrong graph binding; missing required lookup or graph count unlike prediction. Lookup-only success is insufficient.
STOP: missing binding/lifetime proof, weakened checks, timing attribution, production wiring, tier/selector promotion, hidden TB213 RED, unrelated insertion-line work.
Then: CB/TB/REV -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | CP2, TB220, prospective TB221; exact TB232 slice prefix. |
| Decisive claims independently re-derived | All eight logs, template controls, TB220 silence, exact source diff and count premises. |
| Non-vacuity checked | Positive accepted result and nonzero exact counts; same complete vector addresses. |
| Prior obligations discharged/carried | CA-6c pinned call accepted; other obligations carried above. |
| Stable accounting | Unchanged 67/17/50; debt1/deferred81. |
| New candidates/obligations recorded | None; tracker records scoped acceptance and remaining limits. |
| ORIENTATION currency line | TB-REV-233, 2026-12-06 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 updated; no new fixture or recurring defect. |
| CHANGELOG | Review entry added. |
| ROADMAP | Updated scoped evidence and priority; no milestone transition. |
| Selector manifest | Unchanged. |
| LESSONS | Existing non-vacuity and production observation rules apply; no new pattern. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB273 folded verbatim into D3; live links repaired. Current CB274, TB233, comparator and exact pins retained. |
| Successor frozen | M6-CP3-DEFN-P13-SHARED-CHART-GRAPH-OWNER; falsifiers above. Not begun. |
| Turn boundary held | No compile, runtime, test, product, fixture or selector mutation. |
| review_check.py boundary | Local code/test/fixture/build and selector checks PASS; historical rewrite ancestry and ledger checks unavailable (snapshot lacks 8b7299b43). Exact baseline durable headings preserved; document drift audit 0 errors, protected-document warnings for authorized review updates and ORIENTATION size warning. |
| `STATUS` lifecycle maintained | Entry IN_PROGRESS with original timestamp above; final beacon after verified closeout only. |
| Pushed to origin, branch in sync | Prepared against verified snapshot; remote application and final head verification required. No push claimed by this record. |

Procedural limits: first handoff and policy reads preceded explicit snapshot-mode selection; corrected by obtaining exact snapshot. Timer started after initial Library read. Full start checklist and cumulative tool-call ledger not attested; turn-based-coding-agent skill root path returned 404. No independent runtime rerun. These limits are not a product failure. Historical ancestry is not available in the snapshot.

## Adversarial review (AE)

Each claim below was checked against the code by the review agent at the current HEAD (`src/geometry/PureQuadCompletion.cpp`, `src/pipeline/RemeshPipeline.cpp`, `include/directional/geometry/PureQuadCompletion.h`). The file and line numbers are cited from those reads.

- **AE-1 (accept):** The CA-6c pinned count witness and the TB220 row 1110 silence equality are accepted as recorded.

- **AE-2 (realign, existing mechanism):** `PureQuadCompletion.cpp` already has a caller-graph borrowing pattern. The CA-4 DEFN must reuse it, not design a new binding or lifetime contract.
  - `close_lineage_source_authority_with_graph` (`:926–962`): `reuseGraph` (`:938–940`) is true only when `callerGraph != nullptr && callerGraph->borrows(sourceFaceMatrix, sourceAuthority, hardFeatureEdges)`. When true, the guard checks `callerGraph->source_bound()` (`:942`) and uses `*callerGraph`. When false, the guard falls back to `sourceAuthority->matches_source_faces(...)` and builds a local graph (`:955–957`). A graph that does not borrow the inputs is ignored; it is not refused.
  - `validate_completion_domain_ownership` (`:1407`) uses the same pattern: `reuseGraph` at `:1442–1444`, local build at `:1447–1448`. This is the body of the `:1415–1450` region named in the coordinator's message. It is not an overload of the close function.
  - The two `close_completion_lineage_source_authority` overloads (`:1327`, `:1339`) pass `nullptr` and `&sourceTransitions` respectively into the borrowing close function.
  - `canonical_authoritative_identity` (`:3265–3281`, header `PureQuadCompletion.h:765`) has no graph parameter. It builds `const SourceChartTransitionGraph sourceTransitions(...)` unconditionally at `:3269`. The CA-4 wrapper therefore needs a new optional parameter. The borrowing guard itself already exists.
  - Corrected falsifier. The REV-233 falsifier `accepted ... wrong graph binding` (Recommendation, `:60`) should read: a wrong-binding graph must not be used, and the identity must equal the per-call result. Under the existing pattern a wrong-binding graph is ignored and a local graph is built. It is not refused.

- **AE-3 (production callers):** `canonical_authoritative_identity` is called from `src/pipeline/RemeshPipeline.cpp:17307` and `:17396`. Findings from the code, with no timing claim:
  - The `:17307` call is inside a loop over every patch's `vertexLineage` rows (`:17255–17310`). The `:17396` call is inside a loop over `result.outputVertexLineage` rows (`:17386–17400`). Each call builds one `SourceChartTransitionGraph` (`PureQuadCompletion.cpp:3269`). The number of builds is therefore the sum of the two row counts. The phrase "twice per vertex" is not established. It holds only if the patch row count equals the output row count, and I did not measure that on the sphere.
  - The rebuild function `rebuild_aggregate_output_identity_caches` (`:17247`) is called once, at `:19245`. That call sits inside `remesh_surface_cell_components_from_cross_field_aggregate_impl` (`:17459`), which is reached only when the component split finds more than one component (`:17493` returns early for one component).
  - Product reachability, checked by grep. The aggregate path is entered only through `remesh_surface_cell_components_from_cross_field` (`:19441`), which is called from `:19775` (gated by `options.parallelizeComponents && surfaceCellsRequested`) and `:19853` (gated by `parallelizeComponents`). `parallelizeComponents` defaults to `false` (`RemeshPipeline.h:251`). The CLI (`src/cli/RemeshCommand.cpp`), the GUI (`src/gui/GuiRemesh.cpp:68, :135`, set to `false`) and the python bindings do not enable it. `ParallelRemeshPipeline` sets it to `true`, but it has no product caller. The benchmark can enable it through a benchmark option (`src/bench/DirectionalBenchmark.cpp:186`). No product entry point that enables the aggregate path was found.
  - Conclusion: this aggregate path is not reachable from a product entry point as far as the grep shows. Its call count is also not established. The RemeshPipeline call-site hoist is therefore a later DEFN, and it does not block the CA-4 owner work.

- **AE-4 (split):** The REV-233 NEXT_TURN bundled the contract, full identity and refusal equality, mismatch controls and a CB/TB/REV freeze in one DEFN. Split as follows:
  - `DEFN SHARED-CHART-GRAPH-OWNER`: a wrapper overload that takes an optional borrowed graph, using the existing `borrows`/`source_bound` guard. Freeze an exact test-only plus wrapper diff as CB-275. Tests: shared-graph identity equals the per-call identity for every vertex on the pinned sphere; the nonincident-chart refusal is unchanged; a wrong-binding graph is ignored and the result equals the per-call one; the build tally shows 1 build in place of 5976.
  - CB-275 (compile only), then TB-EXEC-234 (a slice), then TB-REV-234.
  - Then a separate DEFN for the RemeshPipeline call-site hoisting (two sites, `:17307` and `:17396`).
  - The rest of the chain is unchanged.

Verdict: AE-1 accepted. AE-2 realigns CA-4 to the existing borrowing mechanism. AE-3 finds that the two production call sites are reached only through the parallel-components aggregate path, which no product entry point enables, and it makes no timing claim. AE-4 splits the successor.

NEXT_TURN (identical in this section, the handoff Mandatory block and the first fenced NEXT_TURN in TODO.md):

```text
NEXT_TURN: M6-CP3-DEFN-P13-SHARED-CHART-GRAPH-OWNER
Owner: runtime-free DEFN only (CA-4 slice A); no product change or execution.
Authority: TB_REV_233 record incl. AE-1..AE-4; TB_REV_230 CA-4/AB-2/AB-3; TB233 result 15996706533.
Do: reuse existing callerGraph borrows()/source_bound() pattern (PureQuadCompletion.cpp close_lineage_source_authority_with_graph); define optional borrowed-graph overload of canonical_authoritative_identity; freeze exact diff (wrapper + tests) as CB-275: per-vertex identity equality vs per-call on pinned sphere, nonincident refusal unchanged, wrong-binding graph ignored (equals per-call), scoped build tally 1 vs 5976.
Falsifiers: identity/refusal mismatch; wrong-binding graph used; build count unlike prediction.
STOP: new binding/lifetime contract beyond existing borrows(); RemeshPipeline call-site change; weakened checks; timing claim; tier/selector promotion; hidden TB213 RED.
Then: CB-275 -> TB-EXEC-234 -> TB-REV-234 -> DEFN pipeline aggregate-identity graph hoist (RemeshPipeline:17307/17396) -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
