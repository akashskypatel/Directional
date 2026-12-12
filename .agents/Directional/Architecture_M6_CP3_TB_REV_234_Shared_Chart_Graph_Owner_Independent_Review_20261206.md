# TB-REV-234 — Independent shared chart graph owner review

## Situation

Accept CA-4 slice A for the pinned sphere fixture only. No build, runtime, product, test, fixture or selector mutation. Entry 2026-12-06T19:32:05Z, commit `0dac4e830275596d7df4fa53be2f9b53686a80c2`. PR #8 open, draft and unmerged.

## Background

Reviewed [execution](Architecture_M6_CP3_TB234_Shared_Chart_Graph_Owner_Slice_Execution_Report_20261206.md), [build](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-235-folded-cb275-2026-12-06-utc), [definition](Architecture_M6_CP3_DEFN_P13_Shared_Chart_Graph_Owner_20261206.md), [exact manifest](gates/Architecture_M6_CP3_CB275_TB234_Shared_Chart_Graph_Owner_Exact_Manifest.md) and [TB-REV-233](Architecture_M6_CP3_TB_REV_233_Validator_Chart_Authority_Once_Per_Call_Independent_Review_20261206.md). Exact snapshot `7f67ea0b04a9b7868d08413708f0a0a91bde4b81`, run 47692101156, job 146216798106, artifact 16006005208; ZIP `fd61e0c13a1f9da41b4172992937103b8065c17f79563da77aa5fefc26998929`, tar `db65a8a532a5f75c452fd6c2e948a756576fdce7e94d266139753e20951c407b`, 6274/6274 checks. Runtime run [47690549987](https://github.com/akashskypatel/Directional/actions/runs/47690549987), job 146211939750, success; compile, Drive apply and noop skipped. Harness and wrapper log ZIP digests match API inventory (16004522749 `c51bc2e6f9706ad2fb1bf1c539105c6a941050c0672ff5ea69d090e17c5f1ed5`; 16004961448 `b851208758d23c1e1c0eb9a4c74ae0ba75dab276036535ae5a2e5a660190cb13`). Wrapper pins executor `772b0bd8345141c22e9bcca40b7d2e17d0c06677`, event `3c2d6ea214768eed26a5498acc5844558eaf589c`, harness `43458122707d7c5e714168d0706cf4950c56e301f07e76870b1f2dc6d6f63768`.

## Assessment

### Independent evidence

| Artifact | ZIP SHA-256 | Manifest SHA-256 | Checks |
|---|---|---|---:|
| 16003248949 | `65a694886461aacd7543473987ba3f62b9759861047470d82427c7a357e5af87` | `c9b134d9da485d229df2b8f14a13e697412a86ec77cd6c794df523ce83b32522` | 23/23 |
| 16004502812 | `fbda25a0ec39ab0dd30811f1ca0f78e9ddaa7c630771574ae18bce62117deefe` | `8cb7e0c9f1ab8329d5691c2a62d43ff5f874feaec3e0ab57c18b75017dfc9d14` | 36/36 |
| 15996706533 | `5ef2366195b224455d56f690129bb0dad8851251241b787016b5fd126c79465f` | `3cc943c85d802866991067df3328bcb5126db776defb0294d0de8228597b5efd` | 27/27 |

Exact inventories, hashes and checks independently verified. Candidate source `afb48d7c88e152a2576828a0f42a0c7470d80fe9`, archive `5e77cfe659ab8570512dbcb4c2503ac1a93bf8ee8368e2ce87e051ce6dc724f3`; all 470 relevant archived source/test/benchmark/cmake files match snapshot. One target, compile-only metadata and GMP/GMPXX linkage. Frozen manifest `78bbac02d5a3496445cd4d407fa1936b635f340168db95d8a9069386d403ee8e`, TSV `b77bc5bc6f429cf78b17e8dbf7df76e485c5569b62a0d4322188f79d6fb69805`; header and eight rows equal TB233 TSV `b37d8bd1e50cbd25d041d2712b912a225c2effef83303311aea09df8cfc156fa`. Diff `263e68edd32f950d21baa9a73dcb956e050a756216833c453d77a3f88bc19f20`. Reverse application in scratch reproduces all three pre blobs and SHA-256 values; forward application reproduces the post bytes. Pre/post blob pairs: header `0f10a7a15088b3c760fd9765c907859eecc6db57` / `ffcb099cb8025ab2ae29c9b28a91f90e5de4157b`; implementation `85187c83e0bedb36614ac694fe63310d8a6d70db` / `358817e8c4d8aba7c0fe3dd0f2f9c063313be1fb`; test `601489479e9c2005f94061376107ed8b70e5ee6a` / `d70e037023966ca6f0e9758710fce92d2c29d338`. No aggregate call-site change.

All eleven ledger identities, binaries, exit codes, single RUN/OK/PASSED records, absence of FAIL/SKIP, raw and normalized SHA-256, measured resource records and cost cap verified. Eight inherited logs independently match TB233 after only CRLF and GoogleTest timing normalization. Row 8 identity substitution independently derives rows 3, 4, 5, 8 (controls), and 9–11 (new). All predictions match the frozen hashes. Preflight/postflight true; no unexecuted row; compile/configure/relink/repair/benchmark false. Sum 283.48 s, max 59.15 s, peak RSS 95580 KiB. These are test process resources, not production performance.

| Row | Normalized SHA-256 | Wall s | Peak RSS KiB |
|---:|---|---:|---:|
| 1 | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` | 19.92 | 33704 |
| 2 | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` | 16.80 | 34300 |
| 3 | `1a4b602432a5ff0fd23923ca25ffdc6c91a1ffb8c26284e585930b91bed23e65` | 55.89 | 44432 |
| 4 | `f48ea13f56d7a08c9593785cf147c6c829e054835c5c3bfc585b23c3d527323e` | 19.76 | 42608 |
| 5 | `ecca27ff3e13df4c9541e62b9e13e4bb4eb48fb0054e0b23bf234cd8181ca42a` | 59.15 | 95580 |
| 6 | `0fb8b1ade6b55a4515e1519e990635f71e4076c502039c22e7e06f07fce246f2` | 17.63 | 46696 |
| 7 | `d8790bbc4085b6847f1598353ee7b08549d6d3d1e5e5cb449d0631a12345742a` | 17.45 | 47556 |
| 8 | `a373cf85ed505cf931fb4c50ba99ba85063a96e18c47c3e1f9408cf8ae854500` | 17.48 | 49184 |
| 9 | `4375977e6f9e4662b015a56a050a00d6ac0673144bc11357ae5befc711e1446b` | 19.80 | 42588 |
| 10 | `8ec3f37921f831d06a375e50f28b1ef473549eb96f7b735602f73537f0ea8333` | 16.83 | 42472 |
| 11 | `b8d37865613f5247bfefb425d1b586a6303842f52c3ce2ef7620ea47bbfaec1f` | 22.77 | 42596 |

### Source and non-vacuity review

- AF-1: `PureQuadCompletion.cpp:3265–3287` resolves the hard-feature reference to the supplied set or the static empty set. Reuse requires nonnull, source-bound graph and `borrows()` of all three exact input addresses and tolerance. Otherwise build locally. `SourceChartTransitions.h:174,272–280,668–674,708` confirms the singleton empty set, pointer/tolerance binding and bound-build charges. The certificate checks at `PureQuadCompletion.cpp:2687–2748` are unchanged: source-face match, availability, incidence, canonical chart equality, region/sheet membership and normalized sets before typed identity. `SurfaceCellOwnership.h:429` compares kind and canonical identity, not a hash.
- AF-2: `SurfaceCellTracingDisplayTests.cpp:10553–10611,10805–10860` builds chart sets by independently enumerating source face incidence of each exact assembled point. The helper builds its own graph before the tally. The stitch identity is a valid row-keyed placeholder, so this is not a production stitch-key proof. Row 9 computes all per-call references outside the tally, then binds one graph in the window and checks all 5976 accepted and equal. One build charges 192 face rows and 288 distinct edges; baseline row 4 asserts 5976 builds, 1147392 face rows and 1721088 edges. Ignoring the valid shared graph would produce 5977 rather than 1. A refused or different identity fails the exact counts. Counts are asserted, not printed receipts.
- AF-3: Row 10 (`:10864–10891`) first requires a valid shared result. It then selects a real nonincident face and appends its canonical chart, region and sheet; the shared and per-call owner checks must both refuse. It does not independently count builds in that row; row 9 and the identical binding establish reuse on this pinned scope. Row 11 (`:10897–10950`) asserts distinct hard-feature-set addresses despite equal empty contents. The wrong graph's own build is counted; each reference call closes the tally and reopens it afterward. 5976 valid/equal results, 5977 builds, 5977 × 192 = 1147584 face rows, 5977 × 288 = 1721376 edge visits. Unconditional reuse would report 1 not 5977; equality by itself would not distinguish the wrong empty graph. This is a binding control, not a nonempty hard-feature test. Source/authority-pointer and tolerance mismatch controls are static-only; unavailable graphs and all other malformed lineage families are not newly witnessed. A tally uses the existing same-thread last-in-first-out scope contract.
- AF-4: `RemeshPipeline.cpp:17307,17396` still uses the four-argument call in the aggregate rebuild. No production wiring or reachability proof, and no measured sum of patch and output lineage rows. AE-3/AE-4 remain binding. The default `parallelizeComponents=false` path is unchanged. No conclusion about aggregate-path wall time or production eligibility.

### Obligations and accepted gate

AE-1 (CA-6c pinned count) retained; AE-2/AE-4 owner wrapper slice discharged as AF-1–AF-3, not the aggregate hoist; AE-3 carried to the next DEFN. CA-1/CA-2 count scope and CA-3 boundaries preserved. CA-5 slice A and CA-6c pinned call remain accepted. CA-5a, CA-6a lifetime, CA-6b hard-feature scope, relation-owner refusal, mid-pass refusal, unmeasured strict-validator graph count, AABB hit count H and production V remain open. Actual aggregate-path call count and reachability remain unproved. B1, B3 production wiring, B4–B10, R5d and other standing obligations remain open. No new regression candidate or accepted-green loss. Membership 1215; projected 1250 (35 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion.

Re-hashed CP2 header + 491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` is the exact prefix of prospective TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`. No registration or selector mutation. TB221 row 1134 silence prediction false remains recorded.

## Recommendation

NEXT_TURN: M6-CP3-DEFN-P13-AGGREGATE-IDENTITY-GRAPH-HOIST only after formal review closeout. This is a frozen successor label and scope, not execution of that definition. The label is selected by this review to identify the already authorized next DEFN unambiguously.

```text
NEXT_TURN: M6-CP3-DEFN-P13-AGGREGATE-IDENTITY-GRAPH-HOIST
Owner: runtime-free DEFN only; no code change, compile, runtime or promotion.
Authority: Architecture_M6_CP3_TB_REV_234_Shared_Chart_Graph_Owner_Independent_Review_20261206.md; TB234 result 16004502812, candidate 16003248949; TB-REV-233 AE-3/AE-4; CA-4 slice A accepted on pinned scope only.
Do: define a bounded aggregate-identity graph hoist at both calls in rebuild_aggregate_output_identity_caches (RemeshPipeline.cpp:17307/17396). Establish exact input and graph lifetime, bindings including actual hard-feature set, reachable multicomponent witness and separate patch/output row counts; derive bound builds and row/edge charges before runtime; freeze exact diff, tests, selector and CB/TB/REV sequence. Preserve four-argument semantics and independent full identity/refusal equality; wrong binding must be ignored. No S2 insertion-line work.
Falsifiers: identity/refusal difference, graph binding or lifetime mismatch, incorrect count prediction, unintended change to default path, or a witness that does not reach both aggregate loops.
STOP: ambiguous actual caller inputs or count/witness, unrelated change, weakened owner check, timing claim, selector/tier promotion, hidden TB213 RED.
Then: CB/TB/REV -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | CP2, TB220, prospective TB221 and exact TB233 slice prefix above. |
| Decisive claims independently re-derived | All 11 identities, log hashes, template controls, exact diff and count arithmetic. |
| Non-vacuity checked | Valid/equal 5976, positive control and real nonincident refusal, 1 vs 5977 build discrimination. |
| Prior obligations discharged/carried | AE-1–AE-4, CA-1–CA-6 and standing obligations as above. |
| Stable accounting | Unchanged 67/17/50; debt1/deferred81; strict TB220 1127/1127, CP2 491/491. |
| New candidates/obligations recorded | None; tracker carries aggregate hoist and residuals. |
| ORIENTATION currency line | TB-REV-234, 2026-12-06 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 updated, superseded priority replaced; §4 and §8 unchanged because no new product witness or recurring defect. |
| CHANGELOG | Review entry added. |
| ROADMAP | Updated scoped evidence and priority, no milestone transition. |
| Selector manifest | Unchanged; no added or accepted selector. |
| LESSONS | Existing non-vacuity and production observation rules apply; no new pattern. |
| Consolidation under CLEAN_UP_POLICY | CB274 full original bytes folded into D3, name/line count/hash indexed, live links repaired; historical evidence links resolve through index. |
| Successor frozen | M6-CP3-DEFN-P13-AGGREGATE-IDENTITY-GRAPH-HOIST; falsifiers and stop rules above; not begun. |
| Turn boundary held | Runtime-free, no compile, product/test/fixture/build or selector mutation. |
| review_check.py boundary | Code/test/fixture/build and selector checks PASS; historical rewrite ancestry/source checks FAIL because snapshot lacks 8b7299b43. Exact snapshot durable headings preserved; drift audit 0 errors, authorized protected-document warnings and existing ORIENTATION size warning. |
| `STATUS` lifecycle maintained | Entry IN_PROGRESS, 2026-12-06T19:32:05Z; final beacon only after verified application and cleanup. |
| Pushed to origin, branch in sync | Prepared against verified snapshot; remote application and head verification required; no push claimed in this prepared record. |

Procedural limitations: initial handoff/policy reads preceded the entry write and explicit snapshot-mode selection. Timer started after initial Library read; use earlier user request time for closeout. Exact local snapshot baseline is synthetic, not historical git ancestry. Full start-checklist and cumulative tool ledger not attested. No runtime rerun. The source comparison and independent artifact checks do not require historical ancestry.

## Adversarial review (AG)

Each claim below was checked against the code at the current HEAD (`src/geometry/PureQuadCompletion.cpp`, `src/pipeline/RemeshPipeline.cpp`, `tests/SurfaceCellTracingDisplayTests.cpp`, `include/directional/pipeline/RemeshPipeline.h`).

- **AG-1 (accept):** CA-4 slice A, the owner wrapper with an optional borrowed graph, is accepted on the pinned scope as recorded in AF-1..AF-3. The current `canonical_authoritative_identity` (`PureQuadCompletion.cpp:3265`) takes `callerGraph`, reuses it only when it is non-null, `source_bound()` and `borrows()` all three input addresses and the hard-feature set, and otherwise builds locally.

- **AG-2 (non-vacuity gap, residual, not blocking):** Confirmed. Row 10, `SphereChainSharedChartGraphOwnerCheckRefusesANonIncidentChart` (`:10864–10896`), has no `ScopedSourceChartTransitionBuildTally`. It asserts only that the shared and per-call checks both refuse. If the shared graph were ignored, row 10 would still pass. Reuse is established only by row 9, `SphereChainOwnerCheckWithASharedChartGraphMatchesThePerCallCheck` (`:10828`), which asserts 5976 accepted and equal, and 1 build, 192 face rows and 288 edges under the tally. Residual: row 10 is a refusal-equality check, not a reuse check. This does not block the CA-4 slice A acceptance.

- **AG-3 (deferred, off the critical path):** Confirmed, with one line correction and one addition.
  - Reachability, rechecked at HEAD. `parallelizeComponents` defaults to `false` (`RemeshPipeline.h:251`). The aggregate path is entered only through `remesh_surface_cell_components_from_cross_field` (`RemeshPipeline.cpp:19441`), which is called at `:19775` and `:19853` only under `parallelizeComponents`. The CLI (`src/cli`) does not reference the field. The GUI sets it to `false` (`src/gui/GuiRemesh.cpp:68, :135`). The Python bindings do not reference it. `DirectionalBenchmark.cpp:186` sets it to `true`. `ParallelRemeshPipeline.cpp:8, :19` sets it to `true` in `parallel_remesh_from_raw_cross_field` and `parallel_remesh_from_mesh`. Nothing under `src`, `include` or `python` calls the `ParallelRemeshPipeline` functions. The only references are `tests/ComponentParallelismTests.cpp` and the files that define them.
  - Single-component input returns early. The check is at `RemeshPipeline.cpp:17492`, and the early return body is at `:17493–17499`. AE-3 cited `:17493` for the check. That line number is off by one.
  - Addition: the test-only reach through `tests/ComponentParallelismTests.cpp` is a witness route that the hoist would need, but it is not a product caller.
  - Deferred obligation recorded as **AG-3/CA-4b**: `M6-CP3-DEFN-P13-AGGREGATE-IDENTITY-GRAPH-HOIST` is deferred, not cancelled. It is re-entered when the aggregate path gains a product caller, through the parallel or 65D wiring. No timing claim is made.

- **AG-4 (S2 insertion-line authority):** The next turn is the S2 insertion-line DEFN. The authority found is as follows.
  - `Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_20261205.md`, D2 row S2 (`:35`): "S2 | R5(e) insertion line. Definition only, at `:14391`, with the B2 product. | DEFN | Some consumer between `:13961` and `:14391` reads a completion product the chain cannot supply exactly."
  - The same DEFN's CA-3 realignment (`:88`, `:98`) puts the order as "Run S3 first, then S1 (rescoped per CA-1/CA-2), then S2", and its realigned NEXT names "S2 insertion-line DEFN".
  - `Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md` (`:30`): R5(e) is the insertion line, candidates completion `:13961` or aggregate lineage `:14391`.
  - `Architecture_M6_CP3_TB_REV_229_Chain_Chart_Set_Independent_Review_20261206.md` (`:83`): the sequence contains "S2 insertion-line DEFN".
  - **Conflict, which the coordinator must resolve:** the same DEFN's D1 table, row R5(e) (`:26`), says the choice is "A choice. ... It is a definition, settled in the 65D flip DEFN with B7." That contradicts D2 S2, which makes the definition a DEFN now at `:14391`. I did not find a later amendment that resolves it. The scope used in the NEXT_TURN below is the D2 S2 row, because it is the only row that defines a DEFN with a falsifier and it is the next item in the CA-3 order. The slug `DISPATCH-COMPONENT-CALLER-S2` is derived from the DEFN name and slice id, because no separate name for S2 exists in any record. If D1 governs, the next turn should be the 65D flip DEFN instead, and this NEXT_TURN is void.
  - The `:13961`/`:14391` anchors were measured at base `3e33da993`. At HEAD, `completionResult` is declared at `:13960` and `aggregateLineageMesh` at `:14388`. The anchors still fall on the candidate lines, but the next DEFN must re-derive them.

- **AG-5 (resolution of the AG-4 conflict; reviewer resolution, not an owner decision):** D1 R5(e) and D2 S2 cover different things, so they are compatible.
  - D1 assigns the choice of insertion line (`:13960` completion vs `:14388` aggregate lineage) to the 65D flip DEFN together with owner B7.
  - D2 S2 defines evidence only: which consumers between those two lines read a completion product that the chain cannot supply exactly.
  - So the S2 DEFN takes a census of those consumers and the products each one reads, and states which products the chain can and cannot supply. That census is what 65D/B7 will choose from.
  - The S2 DEFN must not choose the insertion line and must not wire anything.
  - If the census cannot be frozen as an exact test-only witness, it ends as a static census, with no CB.
  - HEAD anchors, checked by grep: completion result declared `:13960`; completion-result field reads (diagnostics) run through about `:14300`; the product reads are at `:14371–14398` (`completedPatchesProduct`, `preparedComplex`, `descriptors`, `assembly.mesh`); `aggregateLineageMesh` is declared at `:14388`. The census must separate diagnostic reads from product reads.

NEXT_TURN (identical in this section, the handoff Mandatory block and the first fenced NEXT_TURN in TODO.md):

```text
NEXT_TURN: M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER-S2
Owner: runtime-free DEFN only (S2 insertion line); no product change or execution.
Authority: TB_REV_234 record incl. AG-1..AG-5; Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_20261205.md (D2 S2, CA-3 order); Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md (R5(e)); Architecture_M6_CP3_TB_REV_229_Chain_Chart_Set_Independent_Review_20261206.md (S2 sequence).
Do: census every consumer between the completion result and the aggregate lineage mesh in RemeshPipeline.cpp (re-derive lines at HEAD); list each product read and whether the chain supplies it exactly; derive counts on an existing pinned fixture; freeze one exact test-only CB/TB/REV slice if a witness is possible, else end as a static census.
Falsifiers: per authority; any prediction unlike frozen counts.
STOP: choosing the insertion line or wiring (65D/B7 per AG-5), aggregate-hoist work (deferred AG-3/CA-4b), weakened checks, timing claim, tier/selector promotion, hidden TB213 RED, owner decisions B8/B9/B10.
Then: CB/TB/REV -> owner B8/B9/B10 -> hard-feature scope (incl. CA-6b) -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7; re-enter deferred aggregate hoist CA-4b if aggregate path gains product caller) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```
